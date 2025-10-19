#pragma once

#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

/**
 * @brief Side of an order (BUY/SELL).
 */
enum class Side {
    BUY, 
    SELL,
};

/**
 * @brief Status of an order.
 */
enum class OrderStatus {
    NEW, 
    EDITED, 
    CANCELED, 
    FILLED,
    PENDING_CANCEL, // waiting for exchange ack
    PENDING, // waiting for exchange ack
    REJECTED,
    EDIT_REJECTED,
};

/**
 * @brief Representation of an order.
 */
struct Order {
    std::string id;
    double price;
    double qty;
    Side side;
    OrderStatus status;
};

/**
 * @brief Representation of a trade.
 */
struct Trade {
    std::string id;
    double price;
    double qty;
};