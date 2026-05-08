#pragma once
#define NOMINMAX
#include <windows.h>
#include <iostream>
#include <string>
#include <cstdlib>

enum class Color : WORD {
    Default = 7,
    White   = 15,
    Green   = 10,
    Yellow  = 14,
    Red     = 12,
    Cyan    = 11,
    Magenta = 13,
};

inline void setColor(Color c) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), static_cast<WORD>(c));
}

inline void resetColor() { setColor(Color::Default); }

inline void printColored(const std::string& text, Color c) {
    setColor(c);
    std::cout << text;
    resetColor();
}

inline void clearScreen() { system("cls"); }

inline void pausePrompt() {
    std::cout << "\n계속하려면 Enter를 누르세요...";
    std::cin.ignore(1000, '\n');
}

inline void printLine(char ch = '-', int len = 60) {
    std::cout << std::string(len, ch) << "\n";
}
