#pragma once
#include "IOrderModel.h"
#include <string>

class OrderModel : public IOrderModel {
public:
    Order reserve(const std::string& sampleId,
                  const std::string& customer, int qty) override;
    std::optional<Order> findById(const std::string& orderId) const override;
    std::vector<Order> findByStatus(OrderStatus status) const override;
    bool updateStatus(const std::string& orderId, OrderStatus status) override;
    std::vector<Order> all() const override;
    int totalCount() const override;
    int confirmedQtyForSample(const std::string& sampleId) const override;
    int reservedQtyForSample(const std::string& sampleId) const override;

    bool load(const std::string& path);
    bool save(const std::string& path) const;

private:
    std::vector<Order> orders_;
    std::string generateOrderId() const;
};
