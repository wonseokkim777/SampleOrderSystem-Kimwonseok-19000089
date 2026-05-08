#pragma once
#include "Order.h"
#include <vector>
#include <optional>
#include <string>

class OrderModel {
public:
    Order reserve(const std::string& sampleId, const std::string& customer, int qty);
    std::optional<Order> findById(const std::string& orderId) const;
    std::vector<Order> findByStatus(OrderStatus status) const;
    bool updateStatus(const std::string& orderId, OrderStatus status);
    std::vector<Order> all() const;
    int totalCount() const;
    // CONFIRMED 상태 중 동일 시료의 주문 수량 합산 (출고 대기분)
    int confirmedQtyForSample(const std::string& sampleId) const;
    // RESERVED 상태 중 동일 시료의 주문 수량 합산 (승인 대기분)
    int reservedQtyForSample(const std::string& sampleId) const;

    bool load(const std::string& path);
    bool save(const std::string& path) const;

private:
    std::vector<Order> orders_;
    std::string generateOrderId() const;
};
