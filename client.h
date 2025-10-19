#pragma once

#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

#include "book_keeper.h"
#include "order.h"


/**
 * @brief Client class representing a trading client.
 */
class Client {
public:
    /**
     * @brief Construct a new Client object
     * @param bk Reference to the BookKeeper instance.
     * @param name Name of the client.
     */
    Client(BookKeeper& bk, std::string name);

    /**
     * @brief Subscribe to a topic (e.g., "ORDERS", "TRADES").
     * @param topic Topic to subscribe to.
     */
    void subscribeForTopic(const std::string& topic);

    /**
     * @brief Process an event received on a subscribed topic.
     * @param topic Topic of the event.
     * @param event Event data.
     */
    void processTopicEvent(const std::string& topic, const std::string& event);

    /**
     * @brief Create a new order.
     * @param price Price of the order.
     * @param qty Quantity of the order.
     * @param side Side of the order (BUY/SELL).
     * @return The generated order ID.
     */
    std::string createOrder(double price, double qty, Side side);

    /**
     * @brief Edit an existing order.
     * @param orderId ID of the order to edit.
     * @param newPrice New price for the order.
     * @param newQty New quantity for the order.
     */
    void editOrder(const std::string& orderId, double newPrice, double newQty);

    /**
     * @brief Cancel an existing order.
     * @param orderId ID of the order to cancel.
     */
    void cancelOrder(const std::string& orderId);

private:
    BookKeeper& bookkeeper;
    std::string clientName;
};