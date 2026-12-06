# UniXNU-pgp110

一加 Ace Pro（PGP110 / SM8475 "cape"）的 UniXNU 设备仓库骨架。

- 目标系统：iPadOS 18.7.10（22H374），arm64
- 启动方式：`fastboot boot`（RAM 启动，不动 Android 分区）
- 状态：**骨架，未编译**

## 已确定（本机实测）

| 项 | 值 |
|---|---|
| SoC | Qualcomm Cape / SM8475 |
| 内存 | 16 GB |
| 面板 | BOE RM692E5，1080×2412，DSC cmd |
| 触控 | Synaptics S3910，GENI SPI @0x990000 |
| UFS | KLUFG8RHGB；控制器 0x1d84000 |
| userdata | sda14，4K LBA 0x2B52EC–0x763F7FA |
| super | sda6，4K LBA 0x2208，0x2A0000 |
| 引导 | 已解锁（orange），KernelSU root |

## 目录

- `board.toml` — 设备配置草稿（带 TODO）
- `configs/pgp110_ipados18_defconfig` — 内核配置（从 diting 复制）
- `dts/parts/` — 从本机 FDT 反编译出的真实节点
- `partition-geometry.json` — 分区几何

## 进度

- [x] `dts/pgp110.dts` 初稿（814 行，stub include 下 dtc 语法检查通过）
- [ ] `uefi-pgp110`（关键路径）
- [ ] S3910 驱动
- [ ] phandle 重写
