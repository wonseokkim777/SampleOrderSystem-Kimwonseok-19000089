#pragma once
#include "../Model/Order.h"
#include <string>

class IOrderEventListener {
public:
    virtual ~IOrderEventListener() = default;
    virtual void onStatusChanged(const std::string& orderId,
                                 OrderStatus from, OrderStatus to) = 0;
};
