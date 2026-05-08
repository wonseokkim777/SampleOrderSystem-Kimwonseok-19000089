#pragma once
#include "../Model/SampleModel.h"
#include "../Model/OrderModel.h"
#include "../Model/ProductionLine.h"
#include "../View/OrderView.h"
#include "../View/ProductionView.h"
#include "../Service/OrderEventDispatcher.h"

class ApprovalController {
public:
    ApprovalController(SampleModel& sampleModel, OrderModel& orderModel,
                       ProductionLine& prodLine, OrderView& orderView,
                       ProductionView& prodView,
                       OrderEventDispatcher& dispatcher);
    void run();

private:
    SampleModel&          sampleModel_;
    OrderModel&           orderModel_;
    ProductionLine&       prodLine_;
    OrderView&            orderView_;
    ProductionView&       prodView_;
    OrderEventDispatcher& dispatcher_;

    void doApprove(const Order& o);
    void doReject(const Order& o);
};
