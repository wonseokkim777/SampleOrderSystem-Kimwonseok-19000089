#include "ProductionView.h"
#include "Console.h"
#include <iostream>
#include <iomanip>

void ProductionView::showProductionStatus(
    const std::optional<ProductionJob>& current,
    const std::vector<ProductionJob>& pending)
{
    printLine();
    printColored("  [생산라인 현황]\n", Color::Cyan);
    printLine();

    std::cout << "  ▶ 현재 처리 중:\n";
    if (!current) {
        std::cout << "    (없음)\n";
    } else {
        const auto& j = *current;
        std::cout << "    주문번호 : " << j.orderId   << "\n";
        std::cout << "    시료 ID  : " << j.sampleId  << "\n";
        std::cout << "    부족분   : " << j.shortage   << " ea\n";
        std::cout << "    실생산량 : " << j.actualQty  << " ea\n";
        std::cout << "    총생산시간: " << j.totalMinutes << " min\n";
    }

    printLine('-', 60);
    std::cout << "  ▶ 대기 중 (" << pending.size() << "건, FIFO):\n";
    if (pending.empty()) {
        std::cout << "    (없음)\n";
    } else {
        std::cout << "  " << std::left
                  << std::setw(4)  << "순서"
                  << std::setw(22) << "주문번호"
                  << std::setw(8)  << "시료ID"
                  << std::setw(8)  << "부족분"
                  << std::setw(8)  << "실생산량"
                  << "총시간(min)\n";
        int idx = 1;
        for (const auto& j : pending) {
            std::cout << "  " << std::left
                      << std::setw(4)  << idx++
                      << std::setw(22) << j.orderId
                      << std::setw(8)  << j.sampleId
                      << std::setw(8)  << j.shortage
                      << std::setw(8)  << j.actualQty
                      << j.totalMinutes << "\n";
        }
    }
    printLine();
}

void ProductionView::showJobDetail(const ProductionJob& j,
                                   const std::string& sampleName) {
    std::cout << "  시료명   : " << sampleName << "\n";
    std::cout << "  부족분   : " << j.shortage   << " ea\n";
    std::cout << "  실생산량 : " << j.actualQty  << " ea\n";
    std::cout << "  총생산시간: " << j.totalMinutes << " min\n";
}

void ProductionView::showCompleteResult(const ProductionJob& j) {
    printLine();
    printColored("  [생산 완료]\n", Color::Green);
    std::cout << "  주문번호 : " << j.orderId  << "\n";
    std::cout << "  시료 ID  : " << j.sampleId << "\n";
    std::cout << "  생산량   : " << j.actualQty << " ea → 재고 보충 완료\n";
    std::cout << "  주문 상태: ";
    printColored("CONFIRMED\n", Color::Green);
    printLine();
}

std::string ProductionView::promptOrderId() {
    std::string id;
    std::cout << "  완료 처리할 주문번호: ";
    std::cin >> id;
    std::cin.ignore(1000, '\n');
    return id;
}

void ProductionView::showError(const std::string& msg) {
    printColored("  [오류] " + msg + "\n", Color::Red);
}

int ProductionView::getMenuChoice() {
    int ch = 0;
    std::cin >> ch;
    std::cin.ignore(1000, '\n');
    return ch;
}
