[<img src="./assets/logo.png" width="180" />]()

**Better quant today, best quant tomorrow.** 💪

> 本仓库为 [byrnexu/betterquant2](https://github.com/byrnexu/betterquant2) 的二次开发 fork。

## 二次开发改动

基于上游 commit `6839ddb`，主要改动（详见 `doc/`）：

- **环境升级**：Ubuntu 26.04 / gcc 15.2 / boost 1.90 / Python 3.14 下编译适配（含 `boost::asio` API 变更），第三方依赖切换国内镜像。
- **自研风控插件**：新增「单笔最大订单量」「单笔价值上限」两条风控规则插件（Boost.DLL + NVI 框架），含 gtest 单测 + ASan/valgrind。
- **码表按需收齐**：CTP 合约码表加载由「等全市场」改为「按需收齐」，抽取无依赖状态机 `SymbolTableCollector` + gtest。
- **符号冲突修复**：解决 CTP 与 TDengine 库 `version` 符号介入（`LD_PRELOAD`）。
- **账户路由对齐 + 国内期货 demo**：打通「行情 → 策略 → 风控 → 下单 → 柜台回报」仿真闭环。

## 用户手册
参考 [WIKI](https://github.com/byrnexu/betterquant2/wiki)

## 开发手册
参考 PDF [BetterQuant 量化交易系统的设计和实现](./doc/BetterQuant量化交易系统的设计和实现.pdf)

## 编译

在 **Ubuntu 26.04 / gcc 15** 上编译通过（原项目面向 Ubuntu 20.04，已适配新版工具链）：

```bash
cd betterquant2 && sudo bash init-sys.sh && bash build-sln-all.sh
```

> 运行 CTP 网关需预加载 TDengine 的 libtaos 库，解决 CTP 库与 libtaos 的 `version` 符号冲突：
> ```bash
> LD_PRELOAD=/usr/local/taos/driver/libtaos.so.2.6.0.34 ./bqmd-ctp-d --conf=config/bqmd-ctp/bqmd-ctp.yaml
> ```

## 学习笔记
`doc/` 目录包含二次开发笔记：项目学习指南、运行与交易闭环问题、下单链路日志追踪、风控插件设计、面试话术等。
