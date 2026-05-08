#include <gtest/gtest.h>
#include "Model/SampleModel.h"

class SampleModelTest : public ::testing::Test {
protected:
    SampleModel model;

    void SetUp() override {
        model.add({"S-001", "실리콘 웨이퍼-8인치", 0.5, 0.92, 480});
        model.add({"S-002", "GaN 에피택셀-4인치",  0.3, 0.78, 220});
        model.add({"S-003", "SiC 파워기판-6인치",  0.8, 0.92,  30});
    }
};

TEST_F(SampleModelTest, Add_NewSample_Succeeds) {
    Sample s{"S-099", "테스트 시료", 0.4, 0.90, 100};
    EXPECT_TRUE(model.add(s));
    EXPECT_EQ(model.count(), 4);
}

TEST_F(SampleModelTest, Add_DuplicateId_ReturnsFalse) {
    Sample dup{"S-001", "중복 시료", 0.1, 0.5, 10};
    EXPECT_FALSE(model.add(dup));
    EXPECT_EQ(model.count(), 3);
}

TEST_F(SampleModelTest, FindById_ExistingId_ReturnsSample) {
    auto result = model.findById("S-002");
    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result->name, "GaN 에피택셀-4인치");
    EXPECT_DOUBLE_EQ(result->yield, 0.78);
}

TEST_F(SampleModelTest, FindById_NonExistentId_ReturnsNullopt) {
    EXPECT_FALSE(model.findById("S-999").has_value());
}

TEST_F(SampleModelTest, FindByName_Keyword_ReturnsMatchingItems) {
    // "웨이퍼" 포함: S-001(실리콘 웨이퍼-8인치) 1건
    auto results = model.findByName("웨이퍼");
    ASSERT_EQ(results.size(), 1u);
    EXPECT_EQ(results[0].id, "S-001");

    // "에피" 포함: S-002(GaN 에피택셀-4인치) 1건
    auto results2 = model.findByName("에피");
    ASSERT_EQ(results2.size(), 1u);
    EXPECT_EQ(results2[0].id, "S-002");

    // 존재하지 않는 키워드
    EXPECT_TRUE(model.findByName("없는키워드").empty());
}

TEST_F(SampleModelTest, UpdateStock_AddDelta_IncreasesStock) {
    EXPECT_TRUE(model.updateStock("S-001", 100));
    EXPECT_EQ(model.findById("S-001")->stock, 580);
}

TEST_F(SampleModelTest, UpdateStock_SubtractDelta_DecreasesStock) {
    EXPECT_TRUE(model.updateStock("S-001", -80));
    EXPECT_EQ(model.findById("S-001")->stock, 400);
}

TEST_F(SampleModelTest, UpdateStock_InvalidId_ReturnsFalse) {
    EXPECT_FALSE(model.updateStock("S-999", 10));
}

TEST_F(SampleModelTest, TotalStock_ReturnsCorrectSum) {
    EXPECT_EQ(model.totalStock(), 480 + 220 + 30);
}

TEST_F(SampleModelTest, All_ReturnsAllSamples) {
    EXPECT_EQ(model.all().size(), 3u);
}
