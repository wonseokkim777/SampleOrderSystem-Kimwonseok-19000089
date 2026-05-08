#pragma once
#include <string>

class IAlertSink {
public:
    virtual ~IAlertSink() = default;
    virtual void onLowStock(const std::string& id, const std::string& name,
                            int stock, int threshold) = 0;
    virtual void onStockOut(const std::string& id, const std::string& name) = 0;
};
