#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "Model/SampleModel.h"
#include "Model/OrderModel.h"
#include "Model/ProductionLine.h"

using ::testing::_;
using ::testing::Return;

// ---------------------------------------------------------------
// 승인 핵심 로직을 순수 함수로 추출하여 테스트
// (ApprovalController::doApprove 와 동일한 분기 로직)
// ---------------------------------------------------------------
struct ApprovalDecision {
    bool confirmed;       // true=CONFIRMED, false=PRODUCING
    int  shortage;        // PRODUCING일 때만 의미 있음
    int  actualQty;
    double totalMinutes;
};

ApprovalDecision decideApproval(const Sample& s, const Order& o) {
    if (s.stock >= o.quantity) {
        return {true, 0, 0, 0.0};
    }
    int shortage  = o.quantity - s.stock;
    int actualQty = static_cast<int>(std::ceil(
        static_cast<double>(shortage) / (s.yield * 0.9)));
    double totalMin = s.avgProdTime * actualQty;
    return {false, shortage, actualQty, totalMin};
}

// ---------------------------------------------------------------
// ApprovalLogicTest
// ---------------------------------------------------------------
class ApprovalLogicTest : public ::testing::Test {
protected:
    Sample makeSample(int stock, double yield = 0.92) {
        return {"S-001", "테스트 시료", 0.5, yield, stock};
    }
    Order makeOrder(int qty) {
        Order o;
        o.orderId   = "ORD-TEST-0001";
        o.sampleId  = "S-001";
        o.customer  = "테스트 고객";
        o.quantity  = qty;
        o.status    = OrderStatus::RESERVED;
        o.createdAt = "2026-05-08 00:00:00";
        return o;
    }
};

TEST_F(ApprovalLogicTest, SufficientStock_ReturnsConfirmed) {
    Sample s = makeSample(100);
    Order  o = makeOrder(50);
    auto   d = decideApproval(s, o);
    EXPECT_TRUE(d.confirmed);
}

TEST_F(ApprovalLogicTest, ExactStock_ReturnsConfirmed) {
    Sample s = makeSample(50);
    Order  o = makeOrder(50);
    EXPECT_TRUE(decideApproval(s, o).confirmed);
}

TEST_F(ApprovalLogicTest, InsufficientStock_ReturnsProducing) {
    Sample s = makeSample(30);
    Order  o = makeOrder(200);
    auto   d = decideApproval(s, o);
    EXPECT_FALSE(d.confirmed);
    EXPECT_EQ(d.shortage, 170);
}

TEST_F(ApprovalLogicTest, ActualQty_CeilFormula_IsCorrect) {
    // 부족분=170, yield=0.92: ceil(170 / (0.92*0.9)) = ceil(205.56) = 206
    Sample s = makeSample(30, 0.92);
    Order  o = makeOrder(200);
    auto   d = decideApproval(s, o);
    EXPECT_EQ(d.actualQty, 206);
}

TEST_F(ApprovalLogicTest, TotalMinutes_IsAvgTimeMulActualQty) {
    Sample s = makeSample(30, 0.92);  // avgProdTime=0.5
    Order  o = makeOrder(200);
    auto   d = decideApproval(s, o);
    EXPECT_DOUBLE_EQ(d.totalMinutes, 0.5 * d.actualQty);
}

// ---------------------------------------------------------------
// 통합 테스트: 실제 Model 객체 사용 (gMock 없이)
// ---------------------------------------------------------------
class ApprovalIntegrationTest : public ::testing::Test {
protected:
    SampleModel    sampleModel;
    OrderModel     orderModel;
    ProductionLine prodLine;

    void SetUp() override {
        sampleModel.add({"S-001", "실리콘 웨이퍼", 0.5, 0.92, 100});
        sampleModel.add({"S-003", "SiC 파워기판",  0.8, 0.92,  30});
    }
};

TEST_F(ApprovalIntegrationTest, ApproveOrder_SufficientStock_StockDecreases) {
    Order o = orderModel.reserve("S-001", "고객A", 50);
    // 승인 처리 시뮬레이션
    auto sOpt = sampleModel.findById(o.sampleId);
    ASSERT_TRUE(sOpt.has_value());
    if (sOpt->stock >= o.quantity) {
        sampleModel.updateStock(o.sampleId, -o.quantity);
        orderModel.updateStatus(o.orderId, OrderStatus::CONFIRMED);
    }
    EXPECT_EQ(sampleModel.findById("S-001")->stock, 50);
    EXPECT_EQ(orderModel.findById(o.orderId)->status, OrderStatus::CONFIRMED);
}

TEST_F(ApprovalIntegrationTest, ApproveOrder_InsufficientStock_EnqueuesProduction) {
    Order o = orderModel.reserve("S-003", "고객B", 200);
    auto sOpt = sampleModel.findById(o.sampleId);
    ASSERT_TRUE(sOpt.has_value());
    const Sample& s = *sOpt;
    if (s.stock < o.quantity) {
        int shortage  = o.quantity - s.stock;
        int actualQty = static_cast<int>(std::ceil(
            static_cast<double>(shortage) / (s.yield * 0.9)));
        ProductionJob job{o.orderId, s.id, shortage, actualQty, s.avgProdTime * actualQty};
        prodLine.enqueue(job);
        orderModel.updateStatus(o.orderId, OrderStatus::PRODUCING);
    }
    EXPECT_EQ(orderModel.findById(o.orderId)->status, OrderStatus::PRODUCING);
    ASSERT_TRUE(prodLine.currentJob().has_value());
    EXPECT_EQ(prodLine.currentJob()->shortage, 170);
}

TEST_F(ApprovalIntegrationTest, Note4_StockNotDeductedAtRelease) {
    Order o = orderModel.reserve("S-001", "고객A", 50);
    sampleModel.updateStock("S-001", -50);                         // 승인 시 차감
    orderModel.updateStatus(o.orderId, OrderStatus::CONFIRMED);
    int stockBeforeRelease = sampleModel.findById("S-001")->stock;

    // 출고: 재고 차감 없이 상태만 전환 (Note 4)
    orderModel.updateStatus(o.orderId, OrderStatus::RELEASED);
    EXPECT_EQ(sampleModel.findById("S-001")->stock, stockBeforeRelease);
}
