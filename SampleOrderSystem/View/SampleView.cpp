#include "SampleView.h"
#include "Console.h"
#include <iostream>
#include <iomanip>

void SampleView::showMenu() {
    printLine();
    printColored("  [시료 관리]\n", Color::Cyan);
    printLine();
    std::cout << "  [1] 시료 등록\n";
    std::cout << "  [2] 시료 목록\n";
    std::cout << "  [3] 시료 검색\n";
    std::cout << "  [0] 뒤로\n";
    printLine();
    std::cout << "  선택: ";
}

Sample SampleView::promptSampleInput() {
    Sample s;
    printLine();
    printColored("  -- 시료 등록 --\n", Color::Cyan);
    std::cout << "  ID (예: S-006): ";
    std::cin >> s.id;
    std::cin.ignore(1000, '\n');
    std::cout << "  이름: ";
    std::getline(std::cin, s.name);
    std::cout << "  평균 생산시간 (min/ea): ";
    std::cin >> s.avgProdTime;
    std::cout << "  수율 (0.0~1.0): ";
    std::cin >> s.yield;
    std::cout << "  초기 재고 (ea): ";
    std::cin >> s.stock;
    std::cin.ignore(1000, '\n');
    return s;
}

void SampleView::showSampleList(const std::vector<Sample>& samples) {
    printLine();
    printColored("  [시료 목록]\n", Color::Cyan);
    printLine('-', 80);
    std::cout << std::left
              << std::setw(8)  << "  ID"
              << std::setw(28) << "이름"
              << std::setw(16) << "생산시간(min/ea)"
              << std::setw(8)  << "수율"
              << std::setw(10) << "재고(ea)"
              << "\n";
    printLine('-', 80);
    for (const auto& s : samples) {
        std::cout << std::left
                  << "  " << std::setw(6)  << s.id
                  << std::setw(28) << s.name
                  << std::setw(16) << s.avgProdTime
                  << std::setw(8)  << s.yield
                  << std::setw(10) << s.stock
                  << "\n";
    }
    printLine('-', 80);
}

void SampleView::showSampleDetail(const Sample& s) {
    printLine();
    printColored("  [시료 상세]\n", Color::Cyan);
    std::cout << "  ID          : " << s.id << "\n";
    std::cout << "  이름        : " << s.name << "\n";
    std::cout << "  생산시간    : " << s.avgProdTime << " min/ea\n";
    std::cout << "  수율        : " << s.yield << "\n";
    std::cout << "  재고        : " << s.stock << " ea\n";
    printLine();
}

std::string SampleView::promptSearchKeyword() {
    std::string kw;
    std::cout << "  검색어: ";
    std::cin.ignore(1000, '\n');
    std::getline(std::cin, kw);
    return kw;
}

void SampleView::showError(const std::string& msg) {
    printColored("  [오류] " + msg + "\n", Color::Red);
}

void SampleView::showSuccess(const std::string& msg) {
    printColored("  [완료] " + msg + "\n", Color::Green);
}

int SampleView::getMenuChoice() {
    int ch = 0;
    std::cin >> ch;
    std::cin.ignore(1000, '\n');
    return ch;
}
