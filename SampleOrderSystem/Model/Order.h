#pragma once
#include <string>

enum class OrderStatus {
    RESERVED,
    REJECTED,
    PRODUCING,
    CONFIRMED,
    RELEASED
};

struct Order {
    std::string orderId;    // "ORD-20260416-0043"
    std::string sampleId;
    std::string customer;
    int         quantity;
    OrderStatus status;
    std::string createdAt;  // "YYYY-MM-DD HH:MM:SS"
};

std::string statusToString(OrderStatus status);
OrderStatus stringToStatus(const std::string& s);
