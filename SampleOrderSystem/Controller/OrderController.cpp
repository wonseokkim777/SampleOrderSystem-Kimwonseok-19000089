#include "OrderController.h"
#include "../View/Console.h"
#include <iostream>

OrderController::OrderController(SampleModel& sm, OrderModel& om, OrderView& v)
    : sampleModel_(sm), orderModel_(om), view_(v) {}

void OrderController::run() {
    clearScreen();
    auto samples = sampleModel_.all();
    if (samples.empty()) {
        view_.showError("등록된 시료가 없습니다. 먼저 시료를 등록하세요.");
        pausePrompt();
        return;
    }

    OrderInput in = view_.promptOrderInput(samples);

    // 시료 유효성 확인
    auto sample = sampleModel_.findById(in.sampleId);
    if (!sample) {
        view_.showError("시료 ID [" + in.sampleId + "] 가 존재하지 않습니다.");
        pausePrompt();
        return;
    }
    if (in.quantity <= 0) {
        view_.showError("주문 수량은 1 이상이어야 합니다.");
        pausePrompt();
        return;
    }

    // 확인
    std::cout << "\n  [확인] " << sample->name << " / " << in.customer
              << " / " << in.quantity << " ea  →  등록하시겠습니까? [Y/N]: ";
    char yn;
    std::cin >> yn;
    std::cin.ignore(1000, '\n');
    if (yn != 'Y' && yn != 'y') {
        std::cout << "  취소되었습니다.\n";
        pausePrompt();
        return;
    }

    Order o = orderModel_.reserve(in.sampleId, in.customer, in.quantity);
    view_.showOrderResult(o);
    pausePrompt();
}
