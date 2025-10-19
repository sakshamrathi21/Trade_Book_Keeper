#pragma once

#include <atomic>
#include <condition_variable>
#include <functional>
#include <iostream>
#include <mutex>
#include <queue>
#include <thread>

#include "order.h"

#define NETWORK_DELAY_MIN_MS 100
#define NETWORK_DELAY_MAX_MS 500

/**
 * @brief BookKeeper class to manage orders, trades, and client subscriptions.
 */
class BookKeeper {
public:
    /**
     * @brief Construct a new book keeper
     */
    BookKeeper();

    /**
     * @brief Destroy the book keeper
     */
    ~BookKeeper();

    /**
     * @brief Subscribe a client to a topic (e.g., "ORDERS", "TRADES").
     * @param clientName Name of the client subscribing.
     * @param topic Topic to subscribe to.
     * @param callback Callback function to process events for this topic.
     */
    void subscribe(const std::string& clientName, const std::string& topic, std::function<void(const std::string&, const std::string&)> callback);

    /**
     * @brief Process an incoming event from the exchange.
     * @param topic Topic of the event.
     * @param event Event data.
     */
    void processExchangeEvent(const std::string& topic, const std::string& event);

    /**
     * @brief Create a new order and send it to the exchange.
     * @param price Price of the order.
     * @param qty Quantity of the order.
     * @param side Side of the order (BUY/SELL).
     * @return The generated order ID.
     */
    std::string createOrder(double price, double qty, Side side);

    /**
     * @brief Edit an existing order and send the update to the exchange.
     * @param orderId ID of the order to edit.
     * @param newPrice New price for the order.
     * @param newQty New quantity for the order.
     */
    void editOrder(const std::string& orderId, double newPrice, double newQty);

    /**
     * @brief Cancel an existing order and send the cancellation to the exchange.
     * @param orderId ID of the order to cancel.
     */
    void cancelOrder(const std::string& orderId);

    /**
     * @brief Print the current state of all orders.
     */
    void printOrders();

private:
    void pushEvent(const std::function<void()>& fn);
    void eventLoop();

    std::unordered_map<std::string, Order> _orders;
    int _orderCounter = 0; // simple counter to generate order IDs

    std::vector<Order> _exchange_orders; // orders received from exchange
    std::vector<Trade> _exchange_trades; // trades received from exchange

    std::unordered_map<std::string, std::vector<std::function<void(const std::string&, const std::string&)>>> _subscribers; // topic -> list of callbacks

    std::queue<std::function<void()>> _eventQueue; // queue of events to process
    std::mutex _mtx;
    std::condition_variable _cv;
    std::atomic<bool> _running; // flag to control the worker thread
    std::thread _worker;
};
