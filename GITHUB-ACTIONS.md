# 用 GitHub Actions 构建（4 GB 电脑也能用）

编译全部在云端跑（macOS runner，自带 Xcode），你本地只负责 `fastboot boot`。

## 1. 建仓库

GitHub 网页 → New repository：
- 名字：`unixnu-pgp110`
- 选 **Public**（公开仓库的 Actions 分钟数不限）
- 不要勾「Add a README」

## 2. 推代码

仓库已经在手机上初始化好了（1 个 commit）。在手机终端里：

```sh
cd /root/workspace/unixnu-pgp110
git remote add origin https://github.com/<你的用户名>/unixnu-pgp110.git
git push -u origin main
```

要输密码时用 **Personal Access Token**（GitHub → Settings → Developer settings → Tokens，勾 `repo` 权限），不要用账号密码。

> 注意：token 会明文存在 `.git/config` 里。推完可以：
> `git remote set-url origin https://github.com/<你的用户名>/unixnu-pgp110.git`

## 3. 跑构建

仓库页面 → **Actions** → 左边 `build-pgp110` → 右边 **Run workflow** → Run。

第一次会跑 30–60 分钟（macOS runner 要装 brew 依赖、拉 UniXNU 子模块）。

## 4. 下载产物

跑完在 run 页面底部 **Artifacts** 下载 `pgp110-out.zip`，里面有：

```
out/pgp110/ipados-18.7.10-22H374/pgp110_ipados18/
  kernel/kernel.macho
  package/...
  boot/boot.img        ← 固件编成功才有
```

解压后把 `boot.img` 拷到 Windows，`fastboot boot boot.img`。

## 5. 现在的预期

第一次跑**大概率在「解析配置」这一步就失败**——因为：

- `board.toml` 引用的 `Pgp110Platform24` 组件还不存在
- `dts/pgp110.dts` 里的 phandle 还没重写
- 固件包还没改完

失败不是白跑：日志会列出缺哪些文件，把失败那一步的日志贴给我，我按报错补。

## 常见问题

| 现象 | 原因 |
|---|---|
| `workflow not found` | yml 没推到 main 分支 |
| 卡在 brew install | 正常，第一次装依赖慢 |
| `unixnu: command not found` | UniXNU 没克隆成功，看第一步日志 |
| Artifact 为空 | 构建在早期就失败了，看日志 |
