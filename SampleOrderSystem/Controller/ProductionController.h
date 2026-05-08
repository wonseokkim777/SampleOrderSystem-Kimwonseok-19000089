#pragma once
#include "../Model/SampleModel.h"
#include "../Model/OrderModel.h"
#include "../Model/ProductionLine.h"
#include "../View/ProductionView.h"

class ProductionController {
public:
    ProductionController(SampleModel& sampleModel, OrderModel& orderModel,
                         ProductionLine& prodLine, ProductionView& view);
    void run();

private:
    SampleModel&    sampleModel_;
    OrderModel&     orderModel_;
    ProductionLine& prodLine_;
    ProductionView& view_;

    void doComplete();
};
