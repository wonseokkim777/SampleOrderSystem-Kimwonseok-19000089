#include "MonitorView.h"
#include "Console.h"
#include <iostream>
#include <iomanip>
#include <string>

void MonitorView::showMenu() {
    printLine();
    printColored("  [모니터링]\n", Color::Cyan);
    printLine();
    std::cout << "  [1] 주문량 확인\n";
    std::cout << "  [2] 재고량 확인\n";
    std::cout << "  [0] 뒤로\n";
    printLine();
    std::cout << "  선택: ";
}

void MonitorView::showOrderSummary(const std::map<std::string, int>& cnt) {
    printLine();
    printColored("  [주문 현황]\n", Color::Cyan);
    printLine('-', 40);

    auto print = [&](const std::string& key, Color c) {
        std::cout << "  " << std::left << std::setw(12) << key << ": ";
        setColor(c);
        auto it = cnt.find(key);
        std::cout << (it != cnt.end() ? it->second : 0) << " 건\n";
        resetColor();
    };

    print("RESERVED",  Color::Default);
    print("PRODUCING", Color::Yellow);
    print("CONFIRMED", Color::Green);
    print("RELEASED",  Color::Cyan);
    printLine('-', 40);
}

void MonitorView::showStockSummary(
    const std::vector<Sample>& samples,
    const std::map<std::string, int>& reservedQtyMap)
{
    printLine();
    printColored("  [재고 현황]\n", Color::Cyan);
    printLine('-', 72);
    std::cout << "  " << std::left
              << std::setw(8)  << "ID"
              << std::setw(26) << "이름"
              << std::setw(10) << "재고(ea)"
              << std::setw(10) << "대기(ea)"
              << "상태\n";
    printLine('-', 72);

    for (const auto& s : samples) {
        int reserved = 0;
        auto it = reservedQtyMap.find(s.id);
        if (it != reservedQtyMap.end()) reserved = it->second;

        // Phase 7: 부족 = stock > 0 && RESERVED 주문 수량 합 > stock
        Color       stColor;
        std::string stLabel;
        if (s.stock == 0) {
            stColor = Color::Red;    stLabel = "고갈";
        } else if (reserved > s.stock) {
            stColor = Color::Yellow; stLabel = "부족";
        } else {
            stColor = Color::Green;  stLabel = "여유";
        }

        // 바 그래프 (max 20칸, 500ea 기준)
        int barMax  = 20;
        int barFill = (s.stock > 0) ? std::min(barMax, s.stock / 50 + 1) : 0;
        std::string bar(barFill, '#');
        bar += std::string(barMax - barFill, '.');

        std::cout << "  " << std::left
                  << std::setw(8)  << s.id
                  << std::setw(26) << s.name
                  << std::setw(10) << s.stock
                  << std::setw(10) << reserved;
        setColor(stColor);
        std::cout << std::setw(6) << stLabel << "[" << bar << "]\n";
        resetColor();
    }
    printLine('-', 72);
}

int MonitorView::getMenuChoice() {
    int ch = 0;
    std::cin >> ch;
    std::cin.ignore(1000, '\n');
    return ch;
}
