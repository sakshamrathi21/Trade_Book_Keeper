#include "book_keeper.h"

int get_random_network_delay() {
    return NETWORK_DELAY_MIN_MS + rand() % (NETWORK_DELAY_MAX_MS - NETWORK_DELAY_MIN_MS);
}

Order parse_string_to_order(const std::string& order_str) {
    // Format: "order1: price=101.5 qty=2 side=BUY"
    Order order{};
    size_t pos = order_str.find(':');
    if (pos == std::string::npos) return order; // invalid format
    order.id = order_str.substr(0, pos);
    size_t start = pos + 1;
    while (start < order_str.size()) {
        size_t end = order_str.find(' ', start);
        std::string token = (end == std::string::npos) ? order_str.substr(start) : order_str.substr(start, end - start);
        size_t eq_pos = token.find('=');
        if (eq_pos != std::string::npos) {
            std::string key = token.substr(0, eq_pos);
            std::string value = token.substr(eq_pos + 1);
            if (key == "price") order.price = std::stod(value);
            else if (key == "qty") order.qty = std::stod(value);
            else if (key == "side") order.side = (value == "BUY") ? Side::BUY : Side::SELL;
        }
        if (end == std::string::npos) break;
        start = end + 1;
    }
    order.status = OrderStatus::NEW; // default status
    return order;
}



Trade parse_string_to_trade(const std::string& trade_str) {
    // Format: "trade1: price=101.5 qty=2"
    Trade trade{};
    size_t pos = trade_str.find(':');
    if (pos == std::string::npos) return trade; // invalid format
    trade.id = trade_str.substr(0, pos);
    size_t start = pos + 1;
    while (start < trade_str.size()) {
        size_t end = trade_str.find(' ', start);
        std::string token = (end == std::string::npos) ? trade_str.substr(start) : trade_str.substr(start, end - start);
        size_t eq_pos = token.find('=');
        if (eq_pos != std::string::npos) {
            std::string key = token.substr(0, eq_pos);
            std::string value = token.substr(eq_pos + 1);
            if (key == "price") trade.price = std::stod(value);
            else if (key == "qty") trade.qty = std::stod(value);
        }
        if (end == std::string::npos) break;
        start = end + 1;
    }
    return trade;
}



// Start the background worker thread which runs the event loop
BookKeeper::BookKeeper() : _running(true), _worker(&BookKeeper::eventLoop, this) {}

BookKeeper::~BookKeeper() {
    _running = false; // so that event loop can exit
    _cv.notify_all(); // wake up the worker if waiting
    if (_worker.joinable()) _worker.join(); // join the worker thread
}

void BookKeeper::pushEvent(const std::function<void()>& fn) {
    {
        // lock the queue, while modifying it for thread safety
        std::lock_guard<std::mutex> lock(_mtx);
        // push the new event
        _eventQueue.push(fn);
    }
    _cv.notify_one(); // notify the worker thread
}

void BookKeeper::eventLoop() {
    while (_running) {
        std::function<void()> task;
        {
            std::unique_lock<std::mutex> lock(_mtx);
            _cv.wait(lock, [&] { return !_eventQueue.empty() || !_running; });
            if (!_running) break;
            task = _eventQueue.front();
            _eventQueue.pop();
        }
        task(); // execute the task asynchronously, lock not held here because task() may take time
    }
}

void BookKeeper::subscribe(const std::string& clientName, const std::string& topic,std::function<void(const std::string&, const std::string&)> callback) {
    std::lock_guard<std::mutex> lock(_mtx);
    _subscribers[topic].push_back(callback);
    std::cout << "[Bookkeeper] Client " << clientName << " subscribed to " << topic << std::endl;
}

void BookKeeper::processExchangeEvent(const std::string& topic, const std::string& event) {
    pushEvent([=]() {
        std::cout << "[BookKeeper] Event on " << topic << ": " << event << std::endl;
        auto it = _subscribers.find(topic);
        if (it != _subscribers.end()) {
            for (auto& cb : it->second) {
                cb(topic, event); // notify each subscriber by calling their callback
            }
        }
        // store the event data after parsing
        if (topic == "ORDERS") {
            _exchange_orders.push_back(parse_string_to_order(event));
        }
        else if (topic == "TRADES") {
            _exchange_trades.push_back(parse_string_to_trade(event));
        }
    });
}

std::string BookKeeper::createOrder(double price, double qty, Side side) {
    std::string id = "order" + std::to_string(++_orderCounter);
    _orders[id] = {id, price, qty, side, OrderStatus::PENDING};
    pushEvent([=]() {
        std::this_thread::sleep_for(std::chrono::milliseconds(get_random_network_delay())); // simulate network delay
        if (rand() % 10 == 0) {
            // order rejected with a 10% chance, considering network issues to the exchange
            _orders[id].status = OrderStatus::REJECTED;
            std::cout << "[Bookkeeper] Exchange rejected order " << id << std::endl;
        }
        else {
            _orders[id] = {id, price, qty, side, OrderStatus::NEW};
            std::cout << "[Bookkeeper] Exchange confirmed order " << id << std::endl;
        }
    });
    return id;
}

void BookKeeper::editOrder(const std::string& orderId, double newPrice, double newQty) {
    pushEvent([=]() {
        if (_orders.find(orderId) != _orders.end()) {
            _orders[orderId].status = OrderStatus::PENDING;
            std::this_thread::sleep_for(std::chrono::milliseconds(get_random_network_delay())); // simulate network delay
            if (rand() % 10 == 0) {
                // edit rejected with a 10% chance, considering network issues to the exchange
                _orders[orderId].status = OrderStatus::EDIT_REJECTED;
                std::cout << "[Bookkeeper] Edit rejected for " << orderId << std::endl;
            } 
            else {
                _orders[orderId].price  = newPrice;
                _orders[orderId].qty    = newQty;
                _orders[orderId].status = OrderStatus::EDITED;
                std::cout << "[Bookkeeper] Edited order " << orderId << std::endl;
            }
        }
    });
}

void BookKeeper::cancelOrder(const std::string& orderId) {
    pushEvent([=]() {
        if (_orders.find(orderId) != _orders.end()) {
            _orders[orderId].status = OrderStatus::PENDING_CANCEL;
            std::this_thread::sleep_for(std::chrono::milliseconds(get_random_network_delay())); // simulate network delay
            if (rand() % 10 == 0) {
                // cancel rejected with a 10% chance, considering network issues to the exchange
                _orders[orderId].status = OrderStatus::NEW; // revert back to NEW
                std::cout << "[Bookkeeper] Cancel rejected for " << orderId << std::endl;
            } 
            else {
                _orders[orderId].status = OrderStatus::CANCELED;
                std::cout << "[Bookkeeper] Cancel confirmed for " << orderId << std::endl;
            }
        }
    });
}

void BookKeeper::printOrders() {
    pushEvent([=]() {
        std::cout << "--- Current Orders ---\n";
        for (auto &kv : _orders) {
            std::cout << kv.second.id << " price=" << kv.second.price << " qty=" << kv.second.qty << " status=" << (int)kv.second.status << std::endl;
        }
    });
}
