#pragma once
#include "../Model/Order.h"
#include "../Model/Sample.h"
#include <vector>
#include <string>

struct OrderInput {
    std::string sampleId;
    std::string customer;
    int         quantity;
};

class OrderView {
public:
    OrderInput promptOrderInput(const std::vector<Sample>& samples);
    void showOrderResult(const Order& o);
    void showOrderList(const std::vector<Order>& orders, const std::string& title);
    void showError(const std::string& msg);
    int  getMenuChoice();
};
