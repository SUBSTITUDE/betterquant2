#include <gtest/gtest.h>

#include "SymbolTableCollector.hpp"

using bq::md::svc::ctp::SymbolTableCollector;

// 提前收齐：需要的合约到齐即结束，不必等 bIsLast（改造核心收益）
TEST(SymbolTableCollectorTest, DoneEarlyWhenAllWantedArrive) {
  SymbolTableCollector c;
  c.reset(3);
  EXPECT_FALSE(c.onInstrument(true, false));
  EXPECT_FALSE(c.onInstrument(true, false));
  EXPECT_TRUE(
      c.onInstrument(true, false));  // 第 3 个到齐，bIsLast 还没来就结束
  EXPECT_TRUE(c.done());
  EXPECT_FALSE(c.hasMissing());
}

// 乱序返回：按数量判定，与到达顺序无关
TEST(SymbolTableCollectorTest, OutOfOrderArrival) {
  SymbolTableCollector c;
  c.reset(2);
  EXPECT_FALSE(c.onInstrument(false, false));  // 无关合约
  EXPECT_FALSE(c.onInstrument(true, false));   // 需要 A
  EXPECT_FALSE(c.onInstrument(false, false));  // 无关合约
  EXPECT_TRUE(c.onInstrument(true, false));    // 需要 B 到齐
  EXPECT_TRUE(c.done());
  EXPECT_EQ(c.wantedCount(), 2u);
}

// 缺合约：需要的没回来，靠 bIsLast 兜底结束，且能检测到缺失
TEST(SymbolTableCollectorTest, MissingContractFallsBackToBIsLast) {
  SymbolTableCollector c;
  c.reset(3);
  EXPECT_FALSE(c.onInstrument(true, false));
  EXPECT_FALSE(c.onInstrument(true, false));
  EXPECT_TRUE(c.onInstrument(false, true));  // bIsLast 兜底
  EXPECT_TRUE(c.done());
  EXPECT_TRUE(c.hasMissing());  // 3 缺 1，可检测
  EXPECT_EQ(c.wantedCount(), 2u);
}

// 未配置过滤：wantedTotal=0，退化为等 bIsLast
TEST(SymbolTableCollectorTest, NotConfiguredWaitsForBIsLast) {
  SymbolTableCollector c;
  c.reset(0);
  EXPECT_FALSE(c.onInstrument(true, false));
  EXPECT_FALSE(c.onInstrument(true, false));
  EXPECT_FALSE(c.done());
  EXPECT_TRUE(c.onInstrument(true, true));
  EXPECT_TRUE(c.done());
  EXPECT_EQ(c.wantedCount(), 0u);
}

// 幂等：结束后继续收到响应，不会重复触发、不会超计数
TEST(SymbolTableCollectorTest, IdempotentAfterDone) {
  SymbolTableCollector c;
  c.reset(1);
  EXPECT_TRUE(c.onInstrument(true, false));
  EXPECT_TRUE(c.onInstrument(true, false));  // 结束后再来，不再计数
  EXPECT_EQ(c.wantedCount(), 1u);
}

// 无关合约不计数、不触发结束
TEST(SymbolTableCollectorTest, UnwantedSymbolIgnored) {
  SymbolTableCollector c;
  c.reset(1);
  EXPECT_FALSE(c.onInstrument(false, false));
  EXPECT_FALSE(c.onInstrument(false, false));
  EXPECT_FALSE(c.done());
  EXPECT_EQ(c.wantedCount(), 0u);
}

int main(int argc, char** argv) {
  testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
