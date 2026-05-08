#pragma once
#include "../Model/ProductionJob.h"
#include "../Model/Order.h"
#include <vector>
#include <optional>
#include <string>

class ProductionView {
public:
    void showProductionStatus(const std::optional<ProductionJob>& current,
                              const std::vector<ProductionJob>& pending);
    void showJobDetail(const ProductionJob& job, const std::string& sampleName);
    void showCompleteResult(const ProductionJob& job);
    std::string promptOrderId();
    void showError(const std::string& msg);
    int  getMenuChoice();
};
