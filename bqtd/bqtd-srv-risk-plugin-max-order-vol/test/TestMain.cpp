#include <gtest/gtest.h>

// 规则纯逻辑：orderSize 超过上限即拦截（等价于 doOnOrder 里的判断）
static bool exceedsMaxOrderVol(double orderSize, double maxVol) {
  return orderSize > maxVol;
}

TEST(MaxOrderVolTest, PassWhenBelowLimit) {
  EXPECT_FALSE(exceedsMaxOrderVol(99, 100));  // 99 < 100 放行
}

TEST(MaxOrderVolTest, PassAtBoundaryEqual) {
  EXPECT_FALSE(exceedsMaxOrderVol(100, 100));  // 等于上限，放行（边界）
}

TEST(MaxOrderVolTest, RejectWhenExceedLimit) {
  EXPECT_TRUE(exceedsMaxOrderVol(101, 100));  // 101 > 100 拦截
}

TEST(MaxOrderVolTest, RejectWhenLimitIsZero) {
  EXPECT_TRUE(exceedsMaxOrderVol(1, 0));  // 上限为 0，任何单都拦截（异常场景）
}

int main(int argc, char** argv) {
  testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
