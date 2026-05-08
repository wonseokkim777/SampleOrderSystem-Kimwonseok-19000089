#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "Mocks.h"
#include "Service/StockAlertService.h"

using ::testing::_;
using ::testing::Return;
using ::testing::StrictMock;

class StockAlertServiceTest : public ::testing::Test {
protected:
    StrictMock<MockSampleModel> samples;
    StrictMock<MockAlertSink>   sink;

    Sample makeSample(const std::string& id, int stock) {
        return {id, id + "_name", 0.5, 0.92, stock};
    }
};

// ── RED 1: 샘플이 없으면 아무 알림도 발생하지 않는다
TEST_F(StockAlertServiceTest, NoSamples_NoAlerts) {
    EXPECT_CALL(samples, all()).WillOnce(Return(std::vector<Sample>{}));
    // sink에 아무 호출도 없어야 함 (StrictMock이 검증)

    StockAlertService svc(samples, sink);
    EXPECT_EQ(svc.checkAll(100), 0);
}

// ── RED 2: stock == 0 이면 onStockOut 호출
TEST_F(StockAlertServiceTest, StockZero_CallsOnStockOut) {
    EXPECT_CALL(samples, all()).WillOnce(Return(
        std::vector<Sample>{ makeSample("S-005", 0) }
    ));
    EXPECT_CALL(sink, onStockOut("S-005", "S-005_name")).Times(1);

    StockAlertService svc(samples, sink);
    EXPECT_EQ(svc.checkAll(100), 1);
}

// ── RED 3: 0 < stock < threshold 이면 onLowStock 호출
TEST_F(StockAlertServiceTest, StockBelowThreshold_CallsOnLowStock) {
    EXPECT_CALL(samples, all()).WillOnce(Return(
        std::vector<Sample>{ makeSample("S-003", 30) }
    ));
    EXPECT_CALL(sink, onLowStock("S-003", "S-003_name", 30, 50)).Times(1);

    StockAlertService svc(samples, sink);
    EXPECT_EQ(svc.checkAll(50), 1);
}

// ── RED 4: stock >= threshold 이면 알림 없음
TEST_F(StockAlertServiceTest, StockAtThreshold_NoAlert) {
    EXPECT_CALL(samples, all()).WillOnce(Return(
        std::vector<Sample>{ makeSample("S-001", 100) }
    ));
    // sink 호출 없음

    StockAlertService svc(samples, sink);
    EXPECT_EQ(svc.checkAll(100), 0);
}

// ── RED 5: 여러 샘플 중 일부만 경보
TEST_F(StockAlertServiceTest, MultipleSamples_AlertsOnlyLowOnes) {
    EXPECT_CALL(samples, all()).WillOnce(Return(std::vector<Sample>{
        makeSample("S-001", 480),   // 여유
        makeSample("S-003",  30),   // 부족 (< 50)
        makeSample("S-005",   0),   // 고갈
    }));
    EXPECT_CALL(sink, onLowStock("S-003", "S-003_name", 30, 50)).Times(1);
    EXPECT_CALL(sink, onStockOut("S-005", "S-005_name")).Times(1);

    StockAlertService svc(samples, sink);
    EXPECT_EQ(svc.checkAll(50), 2);
}

// ── RED 6: threshold = 0 이면 stock > 0은 모두 여유, stock == 0만 고갈
TEST_F(StockAlertServiceTest, ThresholdZero_OnlyStockOutAlerts) {
    EXPECT_CALL(samples, all()).WillOnce(Return(std::vector<Sample>{
        makeSample("S-001", 100),
        makeSample("S-005",   0),
    }));
    EXPECT_CALL(sink, onStockOut("S-005", "S-005_name")).Times(1);

    StockAlertService svc(samples, sink);
    EXPECT_EQ(svc.checkAll(0), 1);
}

// ── RED 7: checkAll 반환값 = 발생한 알림 총 수
TEST_F(StockAlertServiceTest, ReturnValue_IsAlertCount) {
    EXPECT_CALL(samples, all()).WillOnce(Return(std::vector<Sample>{
        makeSample("S-A",  0),
        makeSample("S-B", 10),
        makeSample("S-C", 10),
    }));
    EXPECT_CALL(sink, onStockOut(_, _)).Times(1);
    EXPECT_CALL(sink, onLowStock(_, _, _, _)).Times(2);

    StockAlertService svc(samples, sink);
    EXPECT_EQ(svc.checkAll(50), 3);
}
