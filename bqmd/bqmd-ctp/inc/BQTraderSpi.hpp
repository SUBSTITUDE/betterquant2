/*!
 * \file BQTraderSpi.hpp
 * \project BetterQuant
 *
 * \author byrnexu
 * \date 2022/12/20
 *
 * \brief
 */
#pragma once

#include "API.hpp"
#include "util/Pch.hpp"

namespace bq::md::svc {
class MDSvcOfCN;
}

namespace bq::md::svc::ctp {

class BQTraderSpi : public CThostFtdcTraderSpi {
 public:
  BQTraderSpi(MDSvcOfCN* mdSvc, CThostFtdcTraderApi* api);
  ~BQTraderSpi();

  //! 当客户端与交易后台建立起通信连接时（还未登录前），该方法被调用。
  void OnFrontConnected() final;

  //! 当客户端与交易后台通信连接断开时，该方法被调用。当发生这个情况后，API会自
  //! 动重新连接，客户端可不做处理。
  void OnFrontDisconnected(int nReason) final;

  //! 心跳超时警告。当长时间未收到报文时，该方法被调用。
  void OnHeartBeatWarning(int nTimeLapse) final;

  //! 客户端认证响应
  void OnRspAuthenticate(CThostFtdcRspAuthenticateField* pRspAuthenticateField,
                         CThostFtdcRspInfoField* pRspInfo, int nRequestID,
                         bool bIsLast) final;

  //! 登录请求响应
  void OnRspUserLogin(CThostFtdcRspUserLoginField* pRspUserLogin,
                      CThostFtdcRspInfoField* pRspInfo, int nRequestID,
                      bool bIsLast) final;

  //! 登出请求响应
  void OnRspUserLogout(CThostFtdcUserLogoutField* pUserLogout,
                       CThostFtdcRspInfoField* pRspInfo, int nRequestID,
                       bool bIsLast) final;

  //! 投资者结算结果确认响应
  void OnRspSettlementInfoConfirm(
      CThostFtdcSettlementInfoConfirmField* pSettlementInfoConfirm,
      CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast) final;

  //! 请求查询合约响应
  void OnRspQryInstrument(CThostFtdcInstrumentField* pInstrument,
                          CThostFtdcRspInfoField* pRspInfo, int nRequestID,
                          bool bIsLast) final;

  //! 错误应答
  void OnRspError(CThostFtdcRspInfoField* pRspInfo, int nRequestID,
                  bool bIsLast) final;

 private:
  //! 判断合约是否在配置的 symbolCodeGroup 中（未配置则加载全部）
  static bool isSymbolCodeWanted(const std::string& exchSymbolCode);

  //! 码表查询结束：所有相关合约收齐（或收到 bIsLast）时通知 startGateway
  void setSymbolTableDone();

 private:
  MDSvcOfCN* mdSvc_{nullptr};
  CThostFtdcTraderApi* api_{nullptr};

  std::atomic_int requestID_{0};

  //! 相关合约已收齐的数量 / 配置要求的数量
  std::uint32_t wantedSymbolCount_{0};
  std::uint32_t wantedSymbolTotal_{0};
  //! 防止 set_value 被重复调用
  bool symbolTableDone_{false};
};

}  // namespace bq::md::svc::ctp
