#pragma once
#include "../Model/ISampleModel.h"
#include "IAlertSink.h"

class StockAlertService {
public:
    StockAlertService(ISampleModel& samples, IAlertSink& sink);

    // 모든 시료를 점검하고 경보 수를 반환한다.
    // stock == 0          → onStockOut
    // 0 < stock < threshold → onLowStock
    int checkAll(int threshold = 100);

private:
    ISampleModel& samples_;
    IAlertSink&   sink_;
};
