#pragma once
#include "TDSrvRiskPlugin.hpp"
#include "util/Pch.hpp"

namespace bq {
struct OrderInfo;
using OrderInfoSPtr = std::shared_ptr<OrderInfo>;
}  // namespace bq
namespace bq::td::srv {
class TDSrv;

class BOOST_SYMBOL_VISIBLE TDSrvRiskPluginMaxOrderValue
    : public TDSrvRiskPlugin {
 public:
  TDSrvRiskPluginMaxOrderValue(const TDSrvRiskPluginMaxOrderValue&) = delete;
  TDSrvRiskPluginMaxOrderValue& operator=(const TDSrvRiskPluginMaxOrderValue&) =
      delete;
  explicit TDSrvRiskPluginMaxOrderValue(TDSrv* tdSrv);

 private:
  boost::dll::fs::path getLocation() const final;
  int doLoad() final;  // 读配置
  int doOnRiskCtrlConfChg(const std::string& step, const Doc& doc,
                          const std::string& conf, std::uint32_t combNo,
                          std::uint32_t threadNo) final;

  std::tuple<int, std::string> doOnOrder(const OrderInfoSPtr& order,
                                         std::uint32_t combNo,
                                         std::uint32_t threadNo) final;
  std::tuple<int, std::string> doOnCancelOrder(const OrderInfoSPtr& order,
                                               std::uint32_t combNo,
                                               std::uint32_t threadNo) final;
  std::tuple<int, std::string> doOnOrderRet(const OrderInfoSPtr& order,
                                            std::uint32_t combNo,
                                            std::uint32_t threadNo) final;
  std::tuple<int, std::string> doOnCancelOrderRet(const OrderInfoSPtr& order,
                                                  std::uint32_t combNo,
                                                  std::uint32_t threadNo) final;

 private:
  double maxOrderValue_{0};
};
}  // namespace bq::td::srv

inline bq::td::srv::TDSrvRiskPluginMaxOrderValue* Create(
    bq::td::srv::TDSrv* tdSrv) {
  return new bq::td::srv::TDSrvRiskPluginMaxOrderValue(tdSrv);
}
BOOST_DLL_ALIAS_SECTIONED(Create, CreatePlugin, PlugIn)
