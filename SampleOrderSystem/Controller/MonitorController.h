#pragma once
#include "../Model/SampleModel.h"
#include "../Model/OrderModel.h"
#include "../View/MonitorView.h"

class MonitorController {
public:
    MonitorController(SampleModel& sampleModel, OrderModel& orderModel, MonitorView& view);
    void run();

private:
    SampleModel& sampleModel_;
    OrderModel&  orderModel_;
    MonitorView& view_;

    void doOrderSummary();
    void doStockSummary();
};
