#!/usr/bin/env bash
# 从 UniXNU-diting 的 platform-firmware 派生 uefi-pgp110 骨架。
# 用法: bash derive-uefi-pgp110.sh <UniXNU-diting 路径> <unixnu-pgp110 路径>
set -euo pipefail

DITING=${1:?用法: $0 <UniXNU-diting 路径> <unixnu-pgp110 路径>}
OUT=${2:?}
SRC="$DITING/platform-firmware"
DST="$OUT/platform-firmware"
PKG_SRC="$SRC/ditingPkg"
PKG_DST="$DST/pgp110Pkg"

[ -d "$PKG_SRC" ] || { echo "找不到 $PKG_SRC"; exit 1; }

echo "==> 复制 $PKG_SRC -> $PKG_DST"
mkdir -p "$DST"
rsync -a --exclude '*.zip' --exclude '*.tar.gz' --exclude '.git' "$PKG_SRC/" "$PKG_DST/"

echo "==> 文本重命名（diting -> pgp110）"
find "$PKG_DST" -type f \( -name '*.dsc' -o -name '*.fdf' -o -name '*.dec' -o -name '*.inc' \
  -o -name '*.py' -o -name '*.c' -o -name '*.h' -o -name '*.inf' -o -name '*.txt' \) -print0 \
  | xargs -0 sed -i -e 's/diting/pgp110/g' -e 's/Diting/Pgp110/g' -e 's/DITING/PGP110/g'

# 目录/文件名重命名
find "$PKG_DST" -depth -name '*diting*' | while read -r p; do
  n=$(echo "$p" | sed 's/diting/pgp110/g; s/Diting/Pgp110/g')
  mv "$p" "$n"
done

echo "==> 复制到ml/补丁"
cp -f "$SRC/diting.toml" "$DST/pgp110.toml" 2>/dev/null || true
sed -i 's/diting/pgp110/g' "$DST/pgp110.toml" 2>/dev/null || true

echo "==> 替换 FDT 输入（用本机反编译的 live.dts 生成，暂缺 .dtb）"
ls "$DST/pgp110Pkg/FdtBlob/" 2>/dev/null || true

cat <<'TODO'

================= 必须手动改的地方 =================
1. pgp110Pkg/*.dsc / *.fdf
   - 包名、模块名、GUID 路径
2. pgp110Pkg/Library/MemoryMapLib/
   - 内存保留区要对照 unixnu-pgp110/dts/parts/reserved-memory.dtsi 重写
   - diting 的 region 表是 K50 至尊版的，不能直接用
3. 显示初始化（DSI / GOP）
   - 面板换成 BOE RM692E5，初始化序列在 unixnu-pgp110/dts/parts/panel-rm692e5.dtsi
   - diting 是 Xiaomi L12 面板，时序完全不同
4. 触控初始化
   - Synaptics S3910（SPI@0x990000），diting 是 Goodix
5. FdtBlob
   - 用 PG110 自己的 dtb 替换 sm8475-xiaomi-diting.dtb
6. board.toml 里 [firmware] 的 dsc/fd 路径要指向 pgp110Pkg
===================================================
TODO

echo "==> 完成，输出在 $DST"
