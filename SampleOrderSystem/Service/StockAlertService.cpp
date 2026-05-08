#include "StockAlertService.h"

StockAlertService::StockAlertService(ISampleModel& samples, IAlertSink& sink)
    : samples_(samples), sink_(sink) {}

int StockAlertService::checkAll(int threshold) {
    int alertCount = 0;
    for (const auto& s : samples_.all()) {
        if (s.stock == 0) {
            sink_.onStockOut(s.id, s.name);
            ++alertCount;
        } else if (s.stock < threshold) {
            sink_.onLowStock(s.id, s.name, s.stock, threshold);
            ++alertCount;
        }
    }
    return alertCount;
}
