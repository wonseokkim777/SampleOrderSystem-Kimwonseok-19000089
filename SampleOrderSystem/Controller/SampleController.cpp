#include "SampleController.h"
#include "../View/Console.h"
#include <iostream>

SampleController::SampleController(SampleModel& model, SampleView& view)
    : model_(model), view_(view) {}

void SampleController::run() {
    while (true) {
        clearScreen();
        view_.showMenu();
        int ch = view_.getMenuChoice();
        switch (ch) {
        case 1: doAdd();    break;
        case 2: doList();   break;
        case 3: doSearch(); break;
        case 0: return;
        default: view_.showError("잘못된 입력입니다.");
        }
        pausePrompt();
    }
}

void SampleController::doAdd() {
    Sample s = view_.promptSampleInput();
    if (model_.add(s)) {
        view_.showSuccess("시료 [" + s.id + "] " + s.name + " 이(가) 등록되었습니다.");
    } else {
        view_.showError("ID [" + s.id + "] 가 이미 존재합니다.");
    }
}

void SampleController::doList() {
    auto samples = model_.all();
    if (samples.empty()) {
        std::cout << "  등록된 시료가 없습니다.\n";
    } else {
        view_.showSampleList(samples);
    }
}

void SampleController::doSearch() {
    std::string kw = view_.promptSearchKeyword();
    auto result = model_.findByName(kw);
    if (result.empty()) {
        view_.showError("'" + kw + "' 에 해당하는 시료가 없습니다.");
    } else {
        view_.showSampleList(result);
    }
}
