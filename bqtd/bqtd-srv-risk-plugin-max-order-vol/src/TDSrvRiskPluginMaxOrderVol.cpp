#include "TDSrvRiskPluginMaxOrderVol.hpp"

#include "def/OrderInfoIF.hpp"
#include "def/StatusCode.hpp"
#include "util/Logger.hpp"

namespace bq::td::srv {

boost::dll::fs::path TDSrvRiskPluginMaxOrderVol::getLocation() const {
  return boost::dll::this_line_location();
}

TDSrvRiskPluginMaxOrderVol::TDSrvRiskPluginMaxOrderVol(TDSrv* tdSrv)
    : TDSrvRiskPlugin(tdSrv) {}

int TDSrvRiskPluginMaxOrderVol::doLoad() {
  maxOrderVol_ = node_["maxOrderVol"].as<double>();  // 读 yaml 里的 100
  return 0;
}

// 核心规则：orderSize 超过配置上限即拦截
std::tuple<int, std::string> TDSrvRiskPluginMaxOrderVol::doOnOrder(
    const OrderInfoSPtr& order, std::uint32_t combNo, std::uint32_t threadNo) {
  if (order->orderSize_ > maxOrderVol_) {
    return {SCODE_TD_SRV_RISK_EXCEED_MAX_ORDER_VOL, ""};
  }
  return {0, ""};
}

std::tuple<int, std::string> TDSrvRiskPluginMaxOrderVol::doOnCancelOrder(
    const OrderInfoSPtr&, std::uint32_t, std::uint32_t) {
  return {0, ""};
}
std::tuple<int, std::string> TDSrvRiskPluginMaxOrderVol::doOnOrderRet(
    const OrderInfoSPtr&, std::uint32_t, std::uint32_t) {
  return {0, ""};
}
std::tuple<int, std::string> TDSrvRiskPluginMaxOrderVol::doOnCancelOrderRet(
    const OrderInfoSPtr&, std::uint32_t, std::uint32_t) {
  return {0, ""};
}

}  // namespace bq::td::srv
