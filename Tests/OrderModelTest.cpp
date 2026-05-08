#include <gtest/gtest.h>
#include "Model/OrderModel.h"

class OrderModelTest : public ::testing::Test {
protected:
    OrderModel model;
};

TEST_F(OrderModelTest, Reserve_CreatesOrderWithReservedStatus) {
    Order o = model.reserve("S-001", "삼성전자", 100);
    EXPECT_EQ(o.status, OrderStatus::RESERVED);
    EXPECT_EQ(o.sampleId, "S-001");
    EXPECT_EQ(o.customer, "삼성전자");
    EXPECT_EQ(o.quantity, 100);
    EXPECT_FALSE(o.orderId.empty());
}

TEST_F(OrderModelTest, Reserve_OrderId_MatchesPattern) {
    Order o = model.reserve("S-001", "고객A", 50);
    // ORD-YYYYMMDD-NNNN (길이 17)
    EXPECT_EQ(o.orderId.substr(0, 4), "ORD-");
    EXPECT_EQ(o.orderId.size(), 17u);
}

TEST_F(OrderModelTest, Reserve_SequentialOrders_IncrementSequence) {
    Order o1 = model.reserve("S-001", "고객A", 10);
    Order o2 = model.reserve("S-001", "고객B", 20);
    // 같은 날: 마지막 4자리가 0001, 0002
    EXPECT_EQ(o1.orderId.substr(13), "0001");
    EXPECT_EQ(o2.orderId.substr(13), "0002");
}

TEST_F(OrderModelTest, FindById_ExistingOrder_ReturnsOrder) {
    Order o = model.reserve("S-002", "SK하이닉스", 200);
    auto found = model.findById(o.orderId);
    ASSERT_TRUE(found.has_value());
    EXPECT_EQ(found->customer, "SK하이닉스");
}

TEST_F(OrderModelTest, FindById_NonExistent_ReturnsNullopt) {
    EXPECT_FALSE(model.findById("ORD-99999999-9999").has_value());
}

TEST_F(OrderModelTest, FindByStatus_FiltersCorrectly) {
    model.reserve("S-001", "고객A", 10);
    model.reserve("S-002", "고객B", 20);
    model.updateStatus(model.all()[0].orderId, OrderStatus::CONFIRMED);

    EXPECT_EQ(model.findByStatus(OrderStatus::RESERVED).size(),  1u);
    EXPECT_EQ(model.findByStatus(OrderStatus::CONFIRMED).size(), 1u);
}

TEST_F(OrderModelTest, UpdateStatus_ChangesStatusCorrectly) {
    Order o = model.reserve("S-001", "고객A", 10);
    EXPECT_TRUE(model.updateStatus(o.orderId, OrderStatus::CONFIRMED));
    EXPECT_EQ(model.findById(o.orderId)->status, OrderStatus::CONFIRMED);
}

TEST_F(OrderModelTest, UpdateStatus_InvalidId_ReturnsFalse) {
    EXPECT_FALSE(model.updateStatus("ORD-00000000-0000", OrderStatus::CONFIRMED));
}

TEST_F(OrderModelTest, ConfirmedQtyForSample_SumsConfirmedOnly) {
    Order o1 = model.reserve("S-001", "고객A", 100);
    Order o2 = model.reserve("S-001", "고객B", 200);
    model.updateStatus(o1.orderId, OrderStatus::CONFIRMED);
    // o2는 RESERVED 유지

    EXPECT_EQ(model.confirmedQtyForSample("S-001"), 100);
}

TEST_F(OrderModelTest, ReservedQtyForSample_SumsReservedOnly) {
    Order o1 = model.reserve("S-001", "고객A", 100);
    Order o2 = model.reserve("S-001", "고객B", 200);
    model.updateStatus(o1.orderId, OrderStatus::CONFIRMED);

    EXPECT_EQ(model.reservedQtyForSample("S-001"), 200);
}

TEST_F(OrderModelTest, TotalCount_ReturnsAllOrders) {
    model.reserve("S-001", "A", 10);
    model.reserve("S-002", "B", 20);
    EXPECT_EQ(model.totalCount(), 2);
}
