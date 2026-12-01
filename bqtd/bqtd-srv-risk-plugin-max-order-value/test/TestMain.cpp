#include <gtest/gtest.h>

// 规则纯逻辑：价格×数量 超过价值上限即拦截
static bool exceedsMaxOrderValue(double price, double size, double maxValue) {
  return price * size > maxValue;
}

TEST(MaxOrderValueTest, PassWhenBelowLimit) {
  EXPECT_FALSE(exceedsMaxOrderValue(5000, 10, 100000));  // 5万 < 10万 放行
}
TEST(MaxOrderValueTest, PassAtBoundaryEqual) {
  EXPECT_FALSE(exceedsMaxOrderValue(5000, 20, 100000));  // 正好 10万，放行
}
TEST(MaxOrderValueTest, RejectWhenExceedLimit) {
  EXPECT_TRUE(exceedsMaxOrderValue(5000, 30, 100000));  // 15万 > 10万 拦截
}
TEST(MaxOrderValueTest, ZeroPriceHasZeroValuePassesPositiveCap) {
  // 价格=0 时价值=0，价值上限拦不住——这是价值规则的盲区，需另行价格校验
  EXPECT_FALSE(exceedsMaxOrderValue(0, 100, 100000));
}

int main(int argc, char** argv) {
  testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
