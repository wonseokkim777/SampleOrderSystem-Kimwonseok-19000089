#pragma once
#include "../Model/OrderModel.h"
#include "../Model/SampleModel.h"
#include "../View/OrderView.h"
#include "../Service/OrderEventDispatcher.h"

class ReleaseController {
public:
    ReleaseController(OrderModel& orderModel, SampleModel& sampleModel,
                      OrderView& view, OrderEventDispatcher& dispatcher);
    void run();

private:
    OrderModel&           orderModel_;
    SampleModel&          sampleModel_;
    OrderView&            view_;
    OrderEventDispatcher& dispatcher_;
};
