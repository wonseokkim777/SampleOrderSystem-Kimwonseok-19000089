#pragma once
#include "Order.h"
#include <vector>
#include <optional>
#include <string>

class IOrderModel {
public:
    virtual ~IOrderModel() = default;
    virtual Order reserve(const std::string& sampleId,
                          const std::string& customer, int qty) = 0;
    virtual std::optional<Order> findById(const std::string& orderId) const = 0;
    virtual std::vector<Order> findByStatus(OrderStatus status) const = 0;
    virtual bool updateStatus(const std::string& orderId, OrderStatus status) = 0;
    virtual std::vector<Order> all() const = 0;
    virtual int totalCount() const = 0;
    virtual int confirmedQtyForSample(const std::string& sampleId) const = 0;
    virtual int reservedQtyForSample(const std::string& sampleId) const = 0;
};
