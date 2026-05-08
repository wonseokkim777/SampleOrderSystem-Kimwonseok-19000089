#include "ReleaseController.h"
#include "../View/Console.h"
#include <iostream>
#include <ctime>

ReleaseController::ReleaseController(OrderModel& om, SampleModel& sm,
                                     OrderView& v, OrderEventDispatcher& dispatcher)
    : orderModel_(om), sampleModel_(sm), view_(v), dispatcher_(dispatcher) {}

void ReleaseController::run() {
    clearScreen();
    auto confirmed = orderModel_.findByStatus(OrderStatus::CONFIRMED);
    if (confirmed.empty()) {
        view_.showError("출고 가능한 주문(CONFIRMED)이 없습니다.");
        pausePrompt();
        return;
    }

    view_.showOrderList(confirmed, "출고 가능 주문 목록 (CONFIRMED)");
    std::cout << "  출고 처리할 주문번호: ";
    std::string orderId;
    std::cin >> orderId;
    std::cin.ignore(1000, '\n');

    auto orderOpt = orderModel_.findById(orderId);
    if (!orderOpt || orderOpt->status != OrderStatus::CONFIRMED) {
        view_.showError("유효한 CONFIRMED 주문번호가 아닙니다.");
        pausePrompt();
        return;
    }
    const Order& o = *orderOpt;

    // Note 4: 재고 차감은 승인 시점에 완료 → 출고는 상태 전환 + 이벤트만
    orderModel_.updateStatus(o.orderId, OrderStatus::RELEASED);
    dispatcher_.dispatch(o.orderId, OrderStatus::CONFIRMED, OrderStatus::RELEASED);

    time_t now = time(nullptr);
    struct tm t;
    localtime_s(&t, &now);
    char buf[20];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &t);

    printLine();
    printColored("  [출고 완료]\n", Color::Cyan);
    std::cout << "  주문번호  : " << o.orderId   << "\n";
    std::cout << "  시료 ID   : " << o.sampleId  << "\n";
    std::cout << "  고객명    : " << o.customer  << "\n";
    std::cout << "  출고 수량 : " << o.quantity  << " ea\n";
    std::cout << "  처리 일시 : " << buf         << "\n";
    std::cout << "  상태 변경 : CONFIRMED → ";
    printColored("RELEASED\n", Color::Cyan);
    printLine();

    pausePrompt();
}
