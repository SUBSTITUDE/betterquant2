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

int TDSrvRiskPluginMaxOrderVol::doOnRiskCtrlConfChg(const std::string& step,
                                                    const Doc& doc,
                                                    const std::string& conf,
                                                    std::uint32_t combNo,
                                                    std::uint32_t threadNo) {
  // 基类 onRiskCtrlConfChg 已按 step/pluginName 过滤后回调到这里；
  // doc 是 rapidjson，规则参数若随消息携带则重新读取（热更新）
  if (doc.HasMember("data") && doc["data"].IsObject() &&
      doc["data"].HasMember("maxOrderVol") &&
      doc["data"]["maxOrderVol"].IsNumber()) {
    maxOrderVol_ = doc["data"]["maxOrderVol"].GetDouble();
    L_I(logger(), "[{}] maxOrderVol updated to {} in step {}.", name(),
        maxOrderVol_, step);
  }
  return 0;
}

std::tuple<int, std::string> TDSrvRiskPluginMaxOrderVol::doOnOrder(
    const OrderInfoSPtr& order, std::uint32_t combNo, std::uint32_t threadNo) {
  if (order->orderSize_ > maxOrderVol_) {
    const auto statusMsg = fmt::format("Order size {} exceed max {}.",
                                       order->orderSize_, maxOrderVol_);
    L_W(logger(), "[{}] {}", name(), statusMsg);
    saveTriggerInfoToDB("risk-plugin-max-order-vol",
                        SCODE_TD_SRV_RISK_EXCEED_MAX_ORDER_VOL, statusMsg,
                        statusMsg);
    return {SCODE_TD_SRV_RISK_EXCEED_MAX_ORDER_VOL, statusMsg};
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
