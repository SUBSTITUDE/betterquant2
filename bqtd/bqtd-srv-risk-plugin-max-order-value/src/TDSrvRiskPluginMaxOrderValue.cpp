#include "TDSrvRiskPluginMaxOrderValue.hpp"

#include "def/OrderInfoIF.hpp"
#include "def/StatusCode.hpp"
#include "util/Logger.hpp"

namespace bq::td::srv {

boost::dll::fs::path TDSrvRiskPluginMaxOrderValue::getLocation() const {
  return boost::dll::this_line_location();
}

TDSrvRiskPluginMaxOrderValue::TDSrvRiskPluginMaxOrderValue(TDSrv* tdSrv)
    : TDSrvRiskPlugin(tdSrv) {}

int TDSrvRiskPluginMaxOrderValue::doLoad() {
  maxOrderValue_ = node_["maxOrderValue"].as<double>();
  return 0;
}

int TDSrvRiskPluginMaxOrderValue::doOnRiskCtrlConfChg(const std::string& step,
                                                      const Doc& doc,
                                                      const std::string& conf,
                                                      std::uint32_t combNo,
                                                      std::uint32_t threadNo) {
  if (doc.HasMember("data") && doc["data"].IsObject() &&
      doc["data"].HasMember("maxOrderValue") &&
      doc["data"]["maxOrderValue"].IsNumber()) {
    maxOrderValue_ = doc["data"]["maxOrderValue"].GetDouble();
    L_I(logger(), "[{}] maxOrderValue updated to {} in step {}.", name(),
        maxOrderValue_, step);
  }
  return 0;
}

// 核心规则：价格 × 数量 超过价值上限即拦截
std::tuple<int, std::string> TDSrvRiskPluginMaxOrderValue::doOnOrder(
    const OrderInfoSPtr& order, std::uint32_t combNo, std::uint32_t threadNo) {
  const auto orderValue = order->orderPrice_ * order->orderSize_;
  if (orderValue > maxOrderValue_) {
    const auto statusMsg = fmt::format(
        "Order value {} (price {} x size {}) exceed max {}.", orderValue,
        order->orderPrice_, order->orderSize_, maxOrderValue_);
    L_W(logger(), "[{}] {}", name(), statusMsg);
    saveTriggerInfoToDB("risk-plugin-max-order-value",
                        SCODE_TD_SRV_RISK_EXCEED_MAX_ORDER_VALUE, statusMsg,
                        statusMsg);
    return {SCODE_TD_SRV_RISK_EXCEED_MAX_ORDER_VALUE, statusMsg};
  }
  return {0, ""};
}

std::tuple<int, std::string> TDSrvRiskPluginMaxOrderValue::doOnCancelOrder(
    const OrderInfoSPtr&, std::uint32_t, std::uint32_t) {
  return {0, ""};
}
std::tuple<int, std::string> TDSrvRiskPluginMaxOrderValue::doOnOrderRet(
    const OrderInfoSPtr&, std::uint32_t, std::uint32_t) {
  return {0, ""};
}
std::tuple<int, std::string> TDSrvRiskPluginMaxOrderValue::doOnCancelOrderRet(
    const OrderInfoSPtr&, std::uint32_t, std::uint32_t) {
  return {0, ""};
}

}  // namespace bq::td::srv
