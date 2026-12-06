#!/usr/bin/env bash
# 在 WSL2/Linux 上构建 PGP110 的 UniXNU 产物。
# 用法: 在 UniXNU 仓库根目录执行: bash ../unixnu-pgp110/scripts/build-pgp110.sh
set -euo pipefail

ROOT=$(cd "$(dirname "$0")/../.." && pwd)
UNIXNU="$ROOT/UniXNU"
DEVICE="$ROOT/unixnu-pgp110"
UEFI="$DEVICE/platform-firmware"

[ -d "$UNIXNU" ] || { echo "找不到 $UNIXNU"; exit 1; }
[ -f "$DEVICE/board.toml" ] || { echo "找不到 board.toml"; exit 1; }

cd "$UNIXNU"

step() { echo; echo "==> $*"; }

step "工具链检查"
if [ ! -x /opt/unixnu-linux/bin/clang ]; then
  echo "首次构建：安装 UniXNU Linux 工具链（编译 LLVM，30-90 分钟）"
  python3 scripts/linux/setup-toolchain.py --print-packages
  sudo python3 scripts/linux/setup-toolchain.py
fi

step "defconfig"
./unixnu defconfig pgp110_ipados18_defconfig -D "$DEVICE"

step "fetch"
./unixnu fetch -D "$DEVICE"

step "status"
./unixnu status --json -D "$DEVICE" | head -40

step "tree"
./unixnu tree -D "$DEVICE"

step "kernel"
./unixnu build kernel -D "$DEVICE"

step "package"
./unixnu build package -D "$DEVICE"

if [ -d "$UEFI/pgp110Pkg" ]; then
  step "firmware"
  ./unixnu build firmware -D "$DEVICE" --uefi "$UEFI" || echo "固件构建失败：按 derive 脚本打印的清单继续改"
else
  echo "跳过 firmware：还没有 $UEFI/pgp110Pkg"
fi

step "payload"
./unixnu build payload -D "$DEVICE"

step "bootimg"
./unixnu bootimg -D "$DEVICE"

echo
echo "产物：$UNIXNU/out/pgp110/ipados-18.7.10-22H374/pgp110_ipados18/boot/boot.img"
echo "拷到 Windows 桌面后：fastboot boot boot.img"
