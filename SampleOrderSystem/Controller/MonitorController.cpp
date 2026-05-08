#include "MonitorController.h"
#include "../View/Console.h"
#include <iostream>
#include <map>

MonitorController::MonitorController(SampleModel& sm, OrderModel& om, MonitorView& v)
    : sampleModel_(sm), orderModel_(om), view_(v) {}

void MonitorController::run() {
    while (true) {
        clearScreen();
        view_.showMenu();
        int ch = view_.getMenuChoice();
        switch (ch) {
        case 1: doOrderSummary(); pausePrompt(); break;
        case 2: doStockSummary(); pausePrompt(); break;
        case 0: return;
        default: break;
        }
    }
}

void MonitorController::doOrderSummary() {
    std::map<std::string, int> cnt;
    cnt["RESERVED"] = cnt["PRODUCING"] = cnt["CONFIRMED"] = cnt["RELEASED"] = 0;
    for (const auto& o : orderModel_.all()) {
        switch (o.status) {
        case OrderStatus::RESERVED:  cnt["RESERVED"]++;  break;
        case OrderStatus::PRODUCING: cnt["PRODUCING"]++; break;
        case OrderStatus::CONFIRMED: cnt["CONFIRMED"]++; break;
        case OrderStatus::RELEASED:  cnt["RELEASED"]++;  break;
        default: break;
        }
    }
    view_.showOrderSummary(cnt);
}

void MonitorController::doStockSummary() {
    auto samples = sampleModel_.all();
    // Phase 7: 부족 판정 기준 = RESERVED 승인 대기 수량
    std::map<std::string, int> reservedMap;
    for (const auto& s : samples)
        reservedMap[s.id] = orderModel_.reservedQtyForSample(s.id);
    view_.showStockSummary(samples, reservedMap);
}
