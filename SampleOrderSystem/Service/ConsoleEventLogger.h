#pragma once
#include "IOrderEventListener.h"

// 주문 상태 변경을 콘솔에 출력하는 구체 리스너
class ConsoleEventLogger : public IOrderEventListener {
public:
    void onStatusChanged(const std::string& orderId,
                         OrderStatus from, OrderStatus to) override;
};
