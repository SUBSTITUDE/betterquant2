#pragma once
#include <cstdint>

namespace bq::md::svc::ctp {

//! 码表「按需收齐」判定：纯状态机，无 I/O / 无全局 CONFIG / 无 CTP 依赖。
//! 从 BQTraderSpi::OnRspQryInstrument 抽出以便单测。
//! wantedTotal = 0 表示「未配置 symbolCodeGroup，退化为等 bIsLast 结束标志」。
class SymbolTableCollector {
 public:
  void reset(std::uint32_t wantedTotal) {
    wantedTotal_ = wantedTotal;
    wantedCount_ = 0;
    done_ = false;
  }

  //! 每收到一条合约响应调用一次；返回 true 表示「已收齐、应结束等待」。
  //! 幂等：返回 true 一次后，后续调用恒返回 true 且不再计数。
  bool onInstrument(bool isWanted, bool bIsLast) {
    if (done_) return true;
    if (wantedTotal_ > 0 && isWanted) {
      ++wantedCount_;
    }
    if (wantedTotal_ > 0 && wantedCount_ >= wantedTotal_) {
      done_ = true;
      return true;
    }
    if (bIsLast) {
      done_ = true;
      return true;
    }
    return false;
  }

  bool done() const { return done_; }
  std::uint32_t wantedCount() const { return wantedCount_; }
  std::uint32_t wantedTotal() const { return wantedTotal_; }

  //! 有需要的合约没回来（done 了但收齐数量不足）
  bool hasMissing() const {
    return done_ && wantedTotal_ > 0 && wantedCount_ < wantedTotal_;
  }

 private:
  std::uint32_t wantedCount_{0};
  std::uint32_t wantedTotal_{0};
  bool done_{false};
};

}  // namespace bq::md::svc::ctp
