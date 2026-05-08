#pragma once
#include "IOrderEventListener.h"
#include <vector>

class OrderEventDispatcher {
public:
    void addListener(IOrderEventListener* listener);
    void removeListener(IOrderEventListener* listener);
    void dispatch(const std::string& orderId,
                  OrderStatus from, OrderStatus to);
    int listenerCount() const;

private:
    std::vector<IOrderEventListener*> listeners_;
};
