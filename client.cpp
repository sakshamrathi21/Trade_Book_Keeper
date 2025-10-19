#include "client.h"

Client::Client(BookKeeper& bk, std::string name) : bookkeeper(bk), clientName(name) {

}

void Client::subscribeForTopic(const std::string& topic) {
    // register the callback with the bookkeeper
    bookkeeper.subscribe(clientName, topic, 
        [this](const std::string& topic, const std::string& event) {
            this->processTopicEvent(topic, event);
        });
}

void Client::processTopicEvent(const std::string& topic, const std::string& event) {
    std::cout << "[" << clientName << "] Processing event on " << topic << ": " << event << std::endl;
}

std::string Client::createOrder(double price, double qty, Side side) {
    return bookkeeper.createOrder(price, qty, side);
}

void Client::editOrder(const std::string& orderId, double newPrice, double newQty) {
    bookkeeper.editOrder(orderId, newPrice, newQty);
}

void Client::cancelOrder(const std::string& orderId) {
    bookkeeper.cancelOrder(orderId);
}
