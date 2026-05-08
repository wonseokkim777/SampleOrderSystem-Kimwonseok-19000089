#include "ProductionController.h"
#include "../View/Console.h"
#include <iostream>

ProductionController::ProductionController(SampleModel& sm, OrderModel& om,
                                           ProductionLine& pl, ProductionView& v,
                                           OrderEventDispatcher& dispatcher)
    : sampleModel_(sm), orderModel_(om), prodLine_(pl), view_(v),
      dispatcher_(dispatcher) {}

void ProductionController::run() {
    clearScreen();
    view_.showProductionStatus(prodLine_.currentJob(), prodLine_.pendingJobs());

    if (!prodLine_.hasWork()) {
        pausePrompt();
        return;
    }

    std::cout << "  [1] 현재 작업 완료 처리  [0] 뒤로  →  선택: ";
    int ch;
    std::cin >> ch;
    std::cin.ignore(1000, '\n');

    if (ch == 1) doComplete();
    pausePrompt();
}

void ProductionController::doComplete() {
    auto current = prodLine_.currentJob();
    if (!current) {
        view_.showError("처리 중인 작업이 없습니다.");
        return;
    }

    std::string orderId = current->orderId;
    auto done = prodLine_.complete(orderId);
    if (!done) {
        view_.showError("완료 처리 실패.");
        return;
    }

    // 생산량만큼 재고 보충 후 즉시 CONFIRMED 차감 (Note 4: 승인 시점에 차감)
    auto orderOpt = orderModel_.findById(orderId);
    sampleModel_.updateStock(done->sampleId, done->actualQty);
    if (orderOpt) sampleModel_.updateStock(done->sampleId, -orderOpt->quantity);

    // 주문 상태 CONFIRMED 전환 및 이벤트 발행
    orderModel_.updateStatus(orderId, OrderStatus::CONFIRMED);
    dispatcher_.dispatch(orderId, OrderStatus::PRODUCING, OrderStatus::CONFIRMED);

    view_.showCompleteResult(*done);
}
