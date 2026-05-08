#include "OrderModel.h"
#include "../nlohmann/json.hpp"
#include <ctime>
#include <fstream>

using json = nlohmann::json;

static std::string currentDateTime() {
    time_t now = time(nullptr);
    struct tm t;
    localtime_s(&t, &now);
    char buf[20];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &t);
    return buf;
}

std::string OrderModel::generateOrderId() const {
    time_t now = time(nullptr);
    struct tm t;
    localtime_s(&t, &now);
    char datePart[9];
    strftime(datePart, sizeof(datePart), "%Y%m%d", &t);

    int seq = 0;
    for (const auto& o : orders_)
        if (o.orderId.size() >= 12 && o.orderId.substr(4, 8) == datePart)
            seq++;

    char buf[20];
    sprintf_s(buf, sizeof(buf), "ORD-%s-%04d", datePart, seq + 1);
    return buf;
}

Order OrderModel::reserve(const std::string& sampleId,
                          const std::string& customer, int qty) {
    Order o;
    o.orderId   = generateOrderId();
    o.sampleId  = sampleId;
    o.customer  = customer;
    o.quantity  = qty;
    o.status    = OrderStatus::RESERVED;
    o.createdAt = currentDateTime();
    orders_.push_back(o);
    return o;
}

std::optional<Order> OrderModel::findById(const std::string& orderId) const {
    for (const auto& o : orders_)
        if (o.orderId == orderId) return o;
    return std::nullopt;
}

std::vector<Order> OrderModel::findByStatus(OrderStatus status) const {
    std::vector<Order> result;
    for (const auto& o : orders_)
        if (o.status == status) result.push_back(o);
    return result;
}

bool OrderModel::updateStatus(const std::string& orderId, OrderStatus status) {
    for (auto& o : orders_) {
        if (o.orderId == orderId) { o.status = status; return true; }
    }
    return false;
}

std::vector<Order> OrderModel::all() const { return orders_; }

int OrderModel::totalCount() const { return static_cast<int>(orders_.size()); }

int OrderModel::confirmedQtyForSample(const std::string& sampleId) const {
    int total = 0;
    for (const auto& o : orders_)
        if (o.sampleId == sampleId && o.status == OrderStatus::CONFIRMED)
            total += o.quantity;
    return total;
}

int OrderModel::reservedQtyForSample(const std::string& sampleId) const {
    int total = 0;
    for (const auto& o : orders_)
        if (o.sampleId == sampleId && o.status == OrderStatus::RESERVED)
            total += o.quantity;
    return total;
}

bool OrderModel::save(const std::string& path) const {
    json arr = json::array();
    for (const auto& o : orders_) {
        arr.push_back({
            {"orderId",   o.orderId},
            {"sampleId",  o.sampleId},
            {"customer",  o.customer},
            {"quantity",  o.quantity},
            {"status",    statusToString(o.status)},
            {"createdAt", o.createdAt}
        });
    }
    std::ofstream f(path);
    if (!f) return false;
    f << arr.dump(2);
    return true;
}

bool OrderModel::load(const std::string& path) {
    std::ifstream f(path);
    if (!f) return false;
    json arr;
    try { f >> arr; } catch (...) { return false; }
    orders_.clear();
    for (const auto& j : arr) {
        Order o;
        o.orderId   = j.at("orderId").get<std::string>();
        o.sampleId  = j.at("sampleId").get<std::string>();
        o.customer  = j.at("customer").get<std::string>();
        o.quantity  = j.at("quantity").get<int>();
        o.status    = stringToStatus(j.at("status").get<std::string>());
        o.createdAt = j.at("createdAt").get<std::string>();
        orders_.push_back(o);
    }
    return true;
}
