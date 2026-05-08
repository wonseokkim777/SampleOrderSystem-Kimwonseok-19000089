#include <gtest/gtest.h>
#include "Model/ProductionLine.h"
#include <cmath>

class ProductionLineTest : public ::testing::Test {
protected:
    ProductionLine line;

    ProductionJob makeJob(const std::string& orderId, int shortage,
                          double yield, double avgTime) {
        int actualQty = static_cast<int>(std::ceil(
            static_cast<double>(shortage) / (yield * 0.9)));
        double totalMin = avgTime * actualQty;
        return {orderId, "S-001", shortage, actualQty, totalMin};
    }
};

TEST_F(ProductionLineTest, Enqueue_FirstJob_BecomesCurrent) {
    ProductionJob j = makeJob("ORD-001", 100, 0.92, 0.5);
    line.enqueue(j);
    ASSERT_TRUE(line.currentJob().has_value());
    EXPECT_EQ(line.currentJob()->orderId, "ORD-001");
    EXPECT_EQ(line.pendingCount(), 0);
}

TEST_F(ProductionLineTest, Enqueue_SecondJob_GoesToQueue) {
    line.enqueue(makeJob("ORD-001", 100, 0.92, 0.5));
    line.enqueue(makeJob("ORD-002",  50, 0.92, 0.5));
    EXPECT_EQ(line.currentJob()->orderId, "ORD-001");
    EXPECT_EQ(line.pendingCount(), 1);
}

TEST_F(ProductionLineTest, PendingJobs_ReturnsFifoOrder) {
    line.enqueue(makeJob("ORD-001", 10, 0.92, 0.5));
    line.enqueue(makeJob("ORD-002", 20, 0.92, 0.5));
    line.enqueue(makeJob("ORD-003", 30, 0.92, 0.5));

    auto pending = line.pendingJobs();
    ASSERT_EQ(pending.size(), 2u);
    EXPECT_EQ(pending[0].orderId, "ORD-002");  // FIFO: 먼저 들어온 것
    EXPECT_EQ(pending[1].orderId, "ORD-003");
}

TEST_F(ProductionLineTest, Complete_CurrentJob_AdvancesToNext) {
    line.enqueue(makeJob("ORD-001", 100, 0.92, 0.5));
    line.enqueue(makeJob("ORD-002",  50, 0.92, 0.5));

    auto done = line.complete("ORD-001");
    ASSERT_TRUE(done.has_value());
    EXPECT_EQ(done->orderId, "ORD-001");
    EXPECT_EQ(line.currentJob()->orderId, "ORD-002");
    EXPECT_EQ(line.pendingCount(), 0);
}

TEST_F(ProductionLineTest, Complete_LastJob_NoCurrentJob) {
    line.enqueue(makeJob("ORD-001", 100, 0.92, 0.5));
    line.complete("ORD-001");
    EXPECT_FALSE(line.currentJob().has_value());
    EXPECT_FALSE(line.hasWork());
}

TEST_F(ProductionLineTest, Complete_WrongOrderId_ReturnsNullopt) {
    line.enqueue(makeJob("ORD-001", 100, 0.92, 0.5));
    auto result = line.complete("ORD-999");
    EXPECT_FALSE(result.has_value());
    EXPECT_TRUE(line.currentJob().has_value());  // 여전히 ORD-001
}

TEST_F(ProductionLineTest, ActualQty_UsesYieldCorrection) {
    // 부족분=170, 수율=0.92: ceil(170 / (0.92 * 0.9)) = ceil(205.6) = 206
    ProductionJob j = makeJob("ORD-001", 170, 0.92, 0.8);
    EXPECT_EQ(j.actualQty, 206);
    EXPECT_DOUBLE_EQ(j.totalMinutes, 0.8 * 206);
}

TEST_F(ProductionLineTest, HasWork_EmptyLine_ReturnsFalse) {
    EXPECT_FALSE(line.hasWork());
}
