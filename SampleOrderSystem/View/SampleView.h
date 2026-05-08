#pragma once
#include "../Model/Sample.h"
#include <vector>
#include <string>

class SampleView {
public:
    void showMenu();
    Sample promptSampleInput();
    void showSampleList(const std::vector<Sample>& samples);
    void showSampleDetail(const Sample& s);
    std::string promptSearchKeyword();
    void showError(const std::string& msg);
    void showSuccess(const std::string& msg);
    int  getMenuChoice();
};
