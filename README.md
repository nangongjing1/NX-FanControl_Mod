# NX-FanControl

**NX-FanControl** 是一个 Nintendo Switch 自制软件，可以完全自定义主机内部的风扇曲线。
它支持最多 **32 个温度节点**，并提供实时温度 / 转速监控和曲线图。

---

## 功能特性

* **自定义风扇曲线**：按 5℃ 温度步进和 5% 转速步进添加、调整、删除节点。
* **实时监控**：在 overlay 中实时查看 **SoC 温度**、**风扇转速** 和风扇曲线图。
* **掌机 / 底座独立曲线**：可选开启底座独立曲线，主机切换到底座模式时自动使用另一套曲线。
* **刷新参数设置**：可设置高温阈值、低温 / 高温轮询间隔、配置刷新间隔、开关检测间隔和底座检测间隔。
* **配置热重载**：sysmodule 会自动重新读取 `config.ini`，修改曲线或设置后无需重启。
* **风扇转速迟滞**：避免温度小幅波动导致风扇转速频繁跳动。
* **低内存占用**：sysmodule 使用较小的固定堆，并且不再创建额外的风扇线程。
* **开关控制 sysmodule**：overlay 中的开关会直接启动 / 终止 sysmodule，并同步管理 `boot2.flag`。

---

## 环境要求

编译前请先安装并配置好 [**devkitPro 工具链**](https://devkitpro.org/wiki/Getting_Started)（devkitA64 + libnx）。

---

## 从源码构建

克隆仓库（包含 libultrahand 子模块）后执行：

```bash
git clone --recurse-submodules https://github.com/nangongjing1/NX-FanControl_Mod.git
cd NX-FanControl_Mod
make
```

如果已经克隆但未拉取子模块：

```bash
git submodule update --init --recursive
```

构建产物位于 `out/`：

```
out/switch/.overlays/NX-FanControl.ovl
out/atmosphere/contents/00FF0000B378D640/exefs.nsp
out/atmosphere/contents/00FF0000B378D640/toolbox.json
```

构建默认不会创建 `boot2.flag`。在 overlay 中打开开关时，会自动创建
`atmosphere/contents/00FF0000B378D640/flags/boot2.flag` 并启动 sysmodule；
关闭开关时会删除该文件并终止 sysmodule。

---

## 配置文件

overlay 会将配置写入：

```
/config/NX-FanControl/config.ini
```

sysmodule 读取同一个文件并自动热重载。旧版本的二进制 `config.dat` 会在首次打开
overlay 时自动迁移到 `config.ini`。

主要配置项：

```ini
[config]
enabled=1
docked_override=0
high_refresh_temp_c=55
low_temp_interval_ms=50
high_temp_interval_ms=25
config_refresh_interval_ms=2000
enable_refresh_interval_ms=2000
docked_refresh_interval_ms=1000

[defaultCurve]
pointCount=10
p0=25C0%
p1=30C0%
p2=35C0%
p3=40C0%
p4=45C0%
p5=50C30%
p6=55C40%
p7=60C60%
p8=65C70%
p9=70C100%

[dockedCurveOverride]
pointCount=0
```

`[defaultCurve]` 为掌机 / 默认曲线，`[dockedCurveOverride]` 为底座独立曲线。
节点的格式为 `温度C转速%`，例如 `55C40%`。

---

## 使用说明

* 打开 Tesla / Ultrahand 菜单中的 **NX-FanControl** overlay。
* **应用风扇曲线** 开关：
  * 打开：写入 `enabled=1`、创建 `boot2.flag`、启动 sysmodule。
  * 关闭：写入 `enabled=0`、删除 `boot2.flag`、终止 sysmodule。
* 在 **风扇曲线** 中编辑节点；曲线修改会立即保存。
* 在 **设置** 中修改刷新参数；按 `B` 返回时保存。
* 支持 docked profile 时，可以分别编辑掌机曲线和底座曲线。

---

## 常见问题

**问题：风扇一直转**

**解决：** 在你的 Atmosphère 配置中加入以下配置：
[system_settings.ini（GitHub 链接）](https://github.com/dominatorul/Easy-Setup/blob/main/data/Optimizer/EmuNAND/system_settings.ini)

放到：

```
atmosphere/config/
```

---

## 致谢

* **Lightos1** - 上游 NX-FanControl
* **nangongjing1** - 中文汉化 / 维护分支
* **Zathawo**、**Dominatorul** - 早期上游工作
* **CtCaer** - TMP451 温度驱动
* [**libultrahand**](https://github.com/nangongjing1/libultrahand_Edizon) - Overlay UI 框架

---

## 免责声明

本项目为 **自制软件（homebrew）**，与任天堂没有任何关联，也未获得任天堂认可。
使用风险自负——修改风扇行为可能会影响系统稳定性、性能或硬件寿命。

---

## 许可证

本项目基于 **MIT License** 发布。
详见 [LICENSE](./LICENSE)。

[libultrahand](https://github.com/ppkantorski/libultrahand) 基于 [GPLv2](https://github.com/ppkantorski/libultrahand/blob/main/LICENSE) 发布，
其中 [custom library](./overlay/lib/libultrahand/libultra) 使用 [CC-BY-4.0](https://github.com/ppkantorski/libultrahand/blob/main/SUB_LICENSE)。
