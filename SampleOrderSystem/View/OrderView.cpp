#include "OrderView.h"
#include "Console.h"
#include <iostream>
#include <iomanip>

static Color statusColor(OrderStatus s) {
    switch (s) {
    case OrderStatus::CONFIRMED: return Color::Green;
    case OrderStatus::REJECTED:  return Color::Red;
    case OrderStatus::PRODUCING: return Color::Yellow;
    case OrderStatus::RELEASED:  return Color::Cyan;
    default:                     return Color::Default;
    }
}

static std::string statusStr(OrderStatus s) {
    switch (s) {
    case OrderStatus::RESERVED:  return "RESERVED";
    case OrderStatus::REJECTED:  return "REJECTED";
    case OrderStatus::PRODUCING: return "PRODUCING";
    case OrderStatus::CONFIRMED: return "CONFIRMED";
    case OrderStatus::RELEASED:  return "RELEASED";
    default:                     return "UNKNOWN";
    }
}

OrderInput OrderView::promptOrderInput(const std::vector<Sample>& samples) {
    printLine();
    printColored("  [시료 주문 접수]\n", Color::Cyan);

    // 시료 목록 요약 출력
    std::cout << "  등록된 시료:\n";
    for (const auto& s : samples)
        std::cout << "    " << s.id << " : " << s.name
                  << " (재고 " << s.stock << " ea)\n";
    printLine();

    OrderInput in;
    std::cout << "  시료 ID: ";
    std::cin >> in.sampleId;
    std::cin.ignore(1000, '\n');
    std::cout << "  고객명: ";
    std::getline(std::cin, in.customer);
    std::cout << "  주문 수량 (ea): ";
    std::cin >> in.quantity;
    std::cin.ignore(1000, '\n');
    return in;
}

void OrderView::showOrderResult(const Order& o) {
    printLine();
    printColored("  [주문 접수 완료]\n", Color::Green);
    std::cout << "  주문번호  : " << o.orderId << "\n";
    std::cout << "  시료 ID   : " << o.sampleId << "\n";
    std::cout << "  고객명    : " << o.customer << "\n";
    std::cout << "  주문 수량 : " << o.quantity << " ea\n";
    std::cout << "  상태      : ";
    printColored(statusStr(o.status) + "\n", statusColor(o.status));
    std::cout << "  접수 일시 : " << o.createdAt << "\n";
    printLine();
}

void OrderView::showOrderList(const std::vector<Order>& orders,
                              const std::string& title) {
    printLine();
    printColored("  [" + title + "]\n", Color::Cyan);
    if (orders.empty()) {
        std::cout << "  해당 주문이 없습니다.\n";
        printLine();
        return;
    }
    printLine('-', 90);
    std::cout << std::left
              << "  " << std::setw(20) << "주문번호"
              << std::setw(8)  << "시료ID"
              << std::setw(16) << "고객명"
              << std::setw(8)  << "수량"
              << std::setw(11) << "상태"
              << "접수일시\n";
    printLine('-', 90);
    for (const auto& o : orders) {
        std::cout << "  " << std::left << std::setw(20) << o.orderId
                  << std::setw(8)  << o.sampleId
                  << std::setw(16) << o.customer
                  << std::setw(8)  << o.quantity;
        setColor(statusColor(o.status));
        std::cout << std::left << std::setw(11) << statusStr(o.status);
        resetColor();
        std::cout << o.createdAt << "\n";
    }
    printLine('-', 90);
}

void OrderView::showError(const std::string& msg) {
    printColored("  [오류] " + msg + "\n", Color::Red);
}

int OrderView::getMenuChoice() {
    int ch = 0;
    std::cin >> ch;
    std::cin.ignore(1000, '\n');
    return ch;
}
