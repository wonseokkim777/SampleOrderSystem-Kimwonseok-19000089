#pragma once
#include "../Model/SampleModel.h"
#include "../Model/OrderModel.h"
#include "../Model/ProductionLine.h"
#include "../View/ProductionView.h"
#include "../Service/OrderEventDispatcher.h"

class ProductionController {
public:
    ProductionController(SampleModel& sampleModel, OrderModel& orderModel,
                         ProductionLine& prodLine, ProductionView& view,
                         OrderEventDispatcher& dispatcher);
    void run();

private:
    SampleModel&          sampleModel_;
    OrderModel&           orderModel_;
    ProductionLine&       prodLine_;
    ProductionView&       view_;
    OrderEventDispatcher& dispatcher_;

    void doComplete();
};
