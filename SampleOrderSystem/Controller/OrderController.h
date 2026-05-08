#pragma once
#include "../Model/SampleModel.h"
#include "../Model/OrderModel.h"
#include "../View/OrderView.h"

class OrderController {
public:
    OrderController(SampleModel& sampleModel, OrderModel& orderModel, OrderView& view);
    void run();

private:
    SampleModel& sampleModel_;
    OrderModel&  orderModel_;
    OrderView&   view_;
};
