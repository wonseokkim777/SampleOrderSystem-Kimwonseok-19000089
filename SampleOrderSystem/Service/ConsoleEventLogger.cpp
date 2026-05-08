#include "ConsoleEventLogger.h"
#include "../Model/Order.h"
#include <iostream>

void ConsoleEventLogger::onStatusChanged(const std::string& orderId,
                                         OrderStatus from, OrderStatus to) {
    std::cout << "  [이벤트] " << orderId << "  "
              << statusToString(from) << " → " << statusToString(to) << "\n";
}
