#include "OrderEventDispatcher.h"
#include <algorithm>

void OrderEventDispatcher::addListener(IOrderEventListener* listener) {
    listeners_.push_back(listener);
}

void OrderEventDispatcher::removeListener(IOrderEventListener* listener) {
    listeners_.erase(
        std::remove(listeners_.begin(), listeners_.end(), listener),
        listeners_.end()
    );
}

void OrderEventDispatcher::dispatch(const std::string& orderId,
                                    OrderStatus from, OrderStatus to) {
    for (auto* l : listeners_)
        l->onStatusChanged(orderId, from, to);
}

int OrderEventDispatcher::listenerCount() const {
    return static_cast<int>(listeners_.size());
}
