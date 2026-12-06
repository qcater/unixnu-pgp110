# 构建与试启动（在电脑上做）

> 手机没法自己 fastboot 自己。以下命令全部在 Linux / macOS 上执行。
> 阶段 3 的 `uefi-pgp110` 还不存在，所以 `build firmware` 现在必然失败——这是预期。

## 0. 准备

- Linux x86_64（或 WSL2）、macOS 都行；≥ 30 GB 空闲
- Python 3.11+、git、dtc、mtools、LLVM
- 一个 iPadOS 18.7.10（22H374）IPSW，约 5 GB

## 1. 拉仓库

```sh
git clone --recurse-submodules https://github.com/UniXNU/UniXNU
git clone https://github.com/nagatoquin33/UniXNU-diting   # 参照
# 把本仓库（unixnu-pgp110）放到 UniXNU 同级目录
```

## 2. 配 defconfig

```sh
cd UniXNU
./unixnu defconfig pgp110_ipados18_defconfig -D ../unixnu-pgp110
./unixnu fetch
./unixnu status --json
```

`status` 会报缺 `Pgp110Platform24` 组件和 `pgp110.dts` 的 SoC include——这就是下一步要补的。

## 3. 构建（固件缺失时停在 firmware）

```sh
./unixnu ipsw fetch -D ../unixnu-pgp110
./unixnu build kernel  -D ../unixnu-pgp110
./unixnu build package -D ../unixnu-pgp110
./unixnu build firmware -D ../unixnu-pgp110 --uefi ../uefi-pgp110   # 需要先建
./unixnu build payload -D ../unixnu-pgp110
./unixnu bootimg       -D ../unixnu-pgp110
```

## 4. 试启动（不写分区）

```sh
fastboot boot out/pgp110/ipados-18.7.10-22H374/pgp110_ipados18/boot/boot.img
```

失败就用 `fastboot reboot` 回 Android。

## 5. 快速试验（可选，信息量小）

用 diting 的 CI 产物或自己构建的 diting `boot.img` 直接 `fastboot boot` 到 PGP110：

- 能进菜单 = cape 平台代码基本兼容，后面主要是面板/触控
- 黑屏 = 面板初始化序列不匹配（预期结果），需要先做 uefi-pgp110

## 已知缺口

- `uefi-pgp110`（Mu-Silicium 端口）：不存在，需要从 ditingPkg 派生
- `Pgp110Platform24` 组件：需要从 DitingPlatform24 派生
- Synaptics S3910 驱动：需要新写
