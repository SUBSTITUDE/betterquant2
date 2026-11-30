#!/bin/bash
set -e

# ============================================================================
# BetterQuant 系统依赖初始化脚本（适配 Ubuntu 26.04 / 新版 Debian 系）
# 原版面向 Ubuntu 20.04，此处做了以下适配：
#   1. libpython3.8-dev -> libpython3-dev（26.04 默认 Python 3.14）
#   2. docker-compose 改用 docker compose 插件 + 兼容 shim（不再依赖已失效的 daocloud 镜像）
#   3. TDengine 不再源码编译（原脚本 git clone 到 /tmp 有 bug），改用 Docker 方式启动
# ============================================================================

apt-get update

# --- 编译工具链 ---
apt install -y cmake clang-format
apt install -y gcc g++ make pkg-config
apt install -y git

# --- 数据库/存储相关 ---
apt install -y libmysqlclient-dev

# --- 基础/第三方依赖 ---
apt install -y libacl1-dev libncurses-dev
apt install -y libgflags-dev libprotobuf-dev libprotoc-dev protobuf-compiler libleveldb-dev
apt install -y libsnappy-dev libgoogle-perftools-dev
apt install -y libssl-dev libjsoncpp-dev libc-ares-dev uuid-dev
apt install -y libjansson-dev liblzma-dev libz-dev zlib1g

# --- Python（26.04 默认 3.14，bqstgeng-py 策略引擎需要） ---
apt install -y libpython3-dev
apt install -y black

# --- 工具 ---
apt install -y curl docker.io doxygen

# --- docker-compose 兼容层 ---
# 现代 Docker 已内置 `docker compose` 插件，这里生成一个 docker-compose shim，
# 让项目里残留的 `docker-compose` 命令（docker/*.sh）能继续工作。
if ! command -v docker-compose >/dev/null 2>&1; then
    printf '#!/bin/sh\nexec docker compose "$@"\n' > /usr/local/bin/docker-compose
    chmod +x /usr/local/bin/docker-compose
    echo "已生成 /usr/local/bin/docker-compose shim（转发到 docker compose）"
fi

# --- TDengine 时序库 ---
# 说明：原脚本在此源码编译 TDengine，但 `git clone ... /tmp` 的目标路径有 bug，
# 且源码编译慢、易失败。改用 Docker 方式启动即可（见 bqtdeng/init.sh）：
#   docker run -d --name bqtdeng -p 6041:6041 ... tdengine/tdengine:latest
echo "注意：TDengine 请用 Docker 方式启动（参考 bqtdeng/init.sh），本脚本不再源码编译。"

echo "系统依赖安装完成。下一步：cd betterquant2 && bash build-sln.sh（或 build-sln-all.sh）"
