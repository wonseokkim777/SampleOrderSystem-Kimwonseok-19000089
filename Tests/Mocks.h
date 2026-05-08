#pragma once
#include <gmock/gmock.h>
#include "Model/ISampleModel.h"
#include "Model/IOrderModel.h"
#include "Service/IAlertSink.h"
#include "Service/IOrderEventListener.h"

class MockSampleModel : public ISampleModel {
public:
    MOCK_METHOD(bool, add, (const Sample&), (override));
    MOCK_METHOD(std::optional<Sample>, findById,
                (const std::string&), (const, override));
    MOCK_METHOD(std::vector<Sample>, findByName,
                (const std::string&), (const, override));
    MOCK_METHOD(std::vector<Sample>, all, (), (const, override));
    MOCK_METHOD(bool, updateStock, (const std::string&, int), (override));
    MOCK_METHOD(int, totalStock, (), (const, override));
    MOCK_METHOD(int, count, (), (const, override));
};

class MockOrderModel : public IOrderModel {
public:
    MOCK_METHOD(Order, reserve,
                (const std::string&, const std::string&, int), (override));
    MOCK_METHOD(std::optional<Order>, findById,
                (const std::string&), (const, override));
    MOCK_METHOD(std::vector<Order>, findByStatus,
                (OrderStatus), (const, override));
    MOCK_METHOD(bool, updateStatus,
                (const std::string&, OrderStatus), (override));
    MOCK_METHOD(std::vector<Order>, all, (), (const, override));
    MOCK_METHOD(int, totalCount, (), (const, override));
    MOCK_METHOD(int, confirmedQtyForSample,
                (const std::string&), (const, override));
    MOCK_METHOD(int, reservedQtyForSample,
                (const std::string&), (const, override));
};

class MockAlertSink : public IAlertSink {
public:
    MOCK_METHOD(void, onLowStock,
                (const std::string&, const std::string&, int, int), (override));
    MOCK_METHOD(void, onStockOut,
                (const std::string&, const std::string&), (override));
};

class MockOrderEventListener : public IOrderEventListener {
public:
    MOCK_METHOD(void, onStatusChanged,
                (const std::string&, OrderStatus, OrderStatus), (override));
};
