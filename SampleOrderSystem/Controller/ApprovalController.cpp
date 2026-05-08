#include "ApprovalController.h"
#include "../View/Console.h"
#include <iostream>
#include <cmath>
#include <iomanip>

ApprovalController::ApprovalController(SampleModel& sm, OrderModel& om,
                                       ProductionLine& pl, OrderView& ov,
                                       ProductionView& pv,
                                       OrderEventDispatcher& dispatcher)
    : sampleModel_(sm), orderModel_(om), prodLine_(pl),
      orderView_(ov), prodView_(pv), dispatcher_(dispatcher) {}

void ApprovalController::run() {
    clearScreen();
    auto reserved = orderModel_.findByStatus(OrderStatus::RESERVED);
    if (reserved.empty()) {
        orderView_.showError("승인 대기 중인 주문(RESERVED)이 없습니다.");
        pausePrompt();
        return;
    }

    orderView_.showOrderList(reserved, "승인 대기 주문 목록 (RESERVED)");
    std::cout << "  처리할 주문번호: ";
    std::string orderId;
    std::cin >> orderId;
    std::cin.ignore(1000, '\n');

    auto orderOpt = orderModel_.findById(orderId);
    if (!orderOpt || orderOpt->status != OrderStatus::RESERVED) {
        orderView_.showError("유효한 RESERVED 주문번호가 아닙니다.");
        pausePrompt();
        return;
    }
    const Order& o = *orderOpt;

    auto sampleOpt = sampleModel_.findById(o.sampleId);
    if (!sampleOpt) {
        orderView_.showError("시료 정보를 찾을 수 없습니다.");
        pausePrompt();
        return;
    }
    const Sample& s = *sampleOpt;

    // 유효 재고 = 현재 재고 (승인 시 즉시 차감하므로 sample.stock이 순수 가용량)
    int effectiveStock = s.stock;

    printLine();
    std::cout << "  시료    : " << s.name << " (" << s.id << ")\n";
    std::cout << "  현재재고: " << s.stock        << " ea\n";
    std::cout << "  주문수량: " << o.quantity      << " ea\n";

    if (effectiveStock >= o.quantity) {
        printColored("  → 재고 충분 → CONFIRMED 처리 예정\n", Color::Green);
    } else {
        int shortage  = o.quantity - effectiveStock;
        int actualQty = static_cast<int>(std::ceil(
            static_cast<double>(shortage) / (s.yield * 0.9)));
        double totalMin = s.avgProdTime * actualQty;
        printColored("  → 재고 부족 → PRODUCING 처리 예정\n", Color::Yellow);
        std::cout << "  부족분      : " << shortage  << " ea\n";
        std::cout << "  실생산량    : " << actualQty << " ea\n";
        std::cout << "  예상생산시간: " << std::fixed << std::setprecision(1)
                  << totalMin << " min\n";
    }

    printLine();
    std::cout << "  [1] 승인  [2] 거절  [0] 취소  →  선택: ";
    int ch;
    std::cin >> ch;
    std::cin.ignore(1000, '\n');

    if (ch == 1)      doApprove(o);
    else if (ch == 2) doReject(o);
    else              std::cout << "  취소되었습니다.\n";

    pausePrompt();
}

void ApprovalController::doApprove(const Order& o) {
    auto sampleOpt = sampleModel_.findById(o.sampleId);
    if (!sampleOpt) return;
    const Sample& s = *sampleOpt;

    // Note 4: 재고 차감은 승인(CONFIRMED) 시점에만 수행한다.
    if (s.stock >= o.quantity) {
        sampleModel_.updateStock(s.id, -o.quantity);
        orderModel_.updateStatus(o.orderId, OrderStatus::CONFIRMED);
        dispatcher_.dispatch(o.orderId, OrderStatus::RESERVED, OrderStatus::CONFIRMED);
        printColored("  [승인 완료] " + o.orderId + " → CONFIRMED\n", Color::Green);
    } else {
        int shortage  = o.quantity - s.stock;
        int actualQty = static_cast<int>(std::ceil(
            static_cast<double>(shortage) / (s.yield * 0.9)));
        double totalMin = s.avgProdTime * actualQty;

        ProductionJob job{ o.orderId, s.id, shortage, actualQty, totalMin };
        prodLine_.enqueue(job);
        orderModel_.updateStatus(o.orderId, OrderStatus::PRODUCING);
        dispatcher_.dispatch(o.orderId, OrderStatus::RESERVED, OrderStatus::PRODUCING);
        printColored("  [생산 등록] " + o.orderId + " → PRODUCING\n", Color::Yellow);
        prodView_.showJobDetail(job, s.name);
    }
}

void ApprovalController::doReject(const Order& o) {
    orderModel_.updateStatus(o.orderId, OrderStatus::REJECTED);
    dispatcher_.dispatch(o.orderId, OrderStatus::RESERVED, OrderStatus::REJECTED);
    printColored("  [거절 완료] " + o.orderId + " → REJECTED\n", Color::Red);
}
