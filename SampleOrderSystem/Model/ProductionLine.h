#pragma once
#include "ProductionJob.h"
#include <queue>
#include <optional>
#include <vector>
#include <string>

class ProductionLine {
public:
    void enqueue(const ProductionJob& job);
    // 현재 작업 완료 처리 후 완료된 job 반환
    std::optional<ProductionJob> complete(const std::string& orderId);
    std::optional<ProductionJob> currentJob() const;
    std::vector<ProductionJob> pendingJobs() const;
    int pendingCount() const;
    bool hasWork() const;

private:
    std::optional<ProductionJob> current_;
    std::queue<ProductionJob>    queue_;

    void advance();
};
