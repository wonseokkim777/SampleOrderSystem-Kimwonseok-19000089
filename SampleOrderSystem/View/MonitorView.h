#pragma once
#include "../Model/Sample.h"
#include "../Model/Order.h"
#include <vector>
#include <map>
#include <string>

class MonitorView {
public:
    void showMenu();
    void showOrderSummary(const std::map<std::string, int>& statusCounts);
    void showStockSummary(const std::vector<Sample>& samples,
                          const std::map<std::string, int>& reservedQtyMap);
    int  getMenuChoice();
};
