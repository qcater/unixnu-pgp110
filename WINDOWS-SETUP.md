# Windows 上的准备（WSL2）

编译在 WSL2 里做，`fastboot` 在 Windows 里做。两边通过 `/mnt/c/...` 传文件。

## 1. 装 WSL2 + Ubuntu 24.04

管理员 PowerShell：

```powershell
wsl --install -d Ubuntu-24.04
wsl --set-default-version 2
```

装完重启，进 Ubuntu 设用户名密码。检查：

```sh
uname -a          # 应该是 ...microsoft-standard-WSL2
df -h /           # 至少留 40 GB
```

磁盘不够就把 WSL 挪到别的盘（`wsl --export` / `--import`）。

## 2. 装依赖

```sh
sudo apt update
sudo apt install -y build-essential git python3 python3-venv dtc mtools \
  lz4 lzfse liblzfse-dev cmake ninja-build clang lld llvm \
  zlib1g-dev libssl-dev uuid-dev libbsd-dev pkg-config
```

## 3. 拉仓库

```sh
mkdir -p ~/unixnu && cd ~/unixnu
git clone --recurse-submodules https://github.com/UniXNU/UniXNU
git clone https://github.com/nagatoquin33/UniXNU-diting
# 把本目录（unixnu-pgp110）放到 ~/unixnu/ 下
```

## 4. 派生固件骨架

```sh
cd ~/unixnu
bash unixnu-pgp110/scripts/derive-uefi-pgp110.sh UniXNU-diting unixnu-pgp110
```

脚本会复制 `ditingPkg` → `pgp110Pkg`、改标识符，最后打印必须手改的文件清单。

## 5. 构建

```sh
cd ~/unixnu/UniXNU
bash ../unixnu-pgp110/scripts/build-pgp110.sh
```

第一次会跑官方 Linux 工具链安装（`scripts/linux/setup-toolchain.py`），要编译 LLVM，**耗时 30–90 分钟**。

## 6. 传输 + 试启动

WSL 里：

```sh
cp out/pgp110/ipados-18.7.10-22H374/pgp110_ipados18/boot/boot.img /mnt/c/Users/<你的用户名>/Desktop/
```

Windows PowerShell（装好 [platform-tools](https://developer.android.com/tools/releases/platform-tools)）：

```powershell
adb devices          # 确认手机已授权
adb reboot bootloader
fastboot devices
fastboot boot boot.img
```

黑屏/卡住就长按电源键重启，回 Android。

## 注意

- WSL2 里直接 `fastboot` 需要 usbipd 转发 USB，麻烦；用 Windows 原生 fastboot 更省事
- 构建产物别放 `/mnt/c`，跨文件系统慢，放 WSL 自己的 `~`
- 首次编译前确认 `df -h` 有 40 GB
