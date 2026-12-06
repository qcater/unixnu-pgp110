# TODO

## 阻塞项
- [ ] `dts/pgp110.dts`：并入 parts 节点，重写 phandle
- [ ] `uefi-pgp110`：从 ditingPkg 派生，改板名/UFS/GOP/DSI
- [ ] Synaptics S3910 驱动（SPI + 中断 + 固件加载）
- [ ] RM692E5 初始化序列整理（从 panel-rm692e5.dtsi 提取）
- [ ] 22H374 prelink 基址实测

## 配置待核对
- [ ] `board.toml` 里所有 `# TODO`
- [ ] `CONFIG_XNU_DITING_*` → `CONFIG_XNU_PGP110_*`
- [ ] Wi-Fi 芯片型号与固件路径
- [ ] `slide` 值

## 验证
- [ ] `unixnu status` 全绿
- [ ] dtc 编译通过
- [ ] 固件进菜单
- [ ] 内核进 launchd
