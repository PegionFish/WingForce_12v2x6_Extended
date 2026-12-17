# NOTICE

本文件说明 `WingForce_12v2x6_Extended` 的项目身份、版权归属、上游关系、商标提示与免责声明。

---

## 1. 项目身份

| 项 | 内容 |
|---|---|
| 项目名称 | `WingForce_12v2x6_Extended` |
| 项目性质 | **社区扩展固件，非 Wing Studio 官方项目** |
| 许可 | **GPL-3.0-only**（全文见 [`LICENSE`](LICENSE)） |
| 事实来源 | [`docs/FACTS.md`](docs/FACTS.md)（核实日期 2026-12-17） |

本项目与 Wing Studio **没有任何隶属、赞助或授权关系**。项目名称中的 `WingForce` / `12v2x6` 仅用于说明所面向的硬件。

---

## 2. 版权声明

Copyright (C) 2026 `WingForce_12v2x6_Extended` contributors.

本项目按 **GNU General Public License v3.0 only（GPL-3.0-only）** 发布。你可以在 GPL-3.0 条款下复制、分发与修改本项目；分发修改版本时，必须同样以 GPL-3.0-only 发布，并提供对应源码。

---

## 3. 上游项目归属

| 项 | 内容 |
|---|---|
| 上游项目名称 | 12V-2X6Ti 智能电源线 |
| 上游作者 | **Wing Studio**（`WINGSTUDIO`） |
| 上游链接 | <https://oshwhub.com/wingstudio/12v-2x6ti-smart-power-cord> |
| 上游授权 | 页面标注 **GPL 3.0** |
| 上游授权核实 | 本地工作区**没有**任何 LICENSE 文件，**授权以上游页面为准**（见 [`docs/FACTS.md`](docs/FACTS.md) §1） |

### 链接抓取说明

核实日期 **2026-12-17**。抓取时上游页面返回「工程未发布或不存在」，页面内容可能已变更（[`docs/FACTS.md`](docs/FACTS.md) §5 第 6 条）。本项目保留该链接以指明来源，请以页面实际内容为准。

### 本项目对上游的改动性质

- 本项目是**独立重写的扩展固件**，目标硬件为上游的 12V-2X6 Ti 智能电源线。
- 本仓库**不包含任何上游源码副本**，也不包含上游文件夹（`主控固件开发工程`、`WingForce开发工程V0.2`、`电脑配套软件WINGFORCE V0.2`、`fw_dump`）。
- 16 MB 闪存备份（`fw_dump/full_16MB.bin`）**不进仓库**。
- 上位机（WPF，C#）工程不属于固件，**不纳入本仓库**。
- 本项目参考了上游固件的行为特征（引脚、器件地址、串口协议、NVS 键），以保持兼容性；这些事实的核实记录见 [`docs/FACTS.md`](docs/FACTS.md)。

---

## 4. 商标与名称提示

- 「**WINGSTUDIO**」「**12V-2X6 Ti**」以及上游页面使用的相关标识，属于上游作者 / 相应权利人的标识。
- 本项目仅在**兼容性引用**的意义上使用这些名称，用于说明本固件所面向的硬件，以及与旧上位机的兼容关系。
- 本项目的使用**不代表**上游作者的认可、授权或官方背书。

### 固件中有意保留的上游标识

下列标识在扩展固件中**有意保留**，唯一目的是兼容旧 WPF 上位机与既有配置：

| 保留项 | 值 | 保留原因 |
|---|---|---|
| 设备名（`*IDN?` 应答） | `WINGSTUDIO 12V-2X6 Ti V1.0` | 旧上位机以 `*IDN?` 握手，标识变化会导致握手失败 |
| NVS 命名空间 | `WingStudioCable` | 既有设备的 10 个配置键（含标定值）存放在该命名空间下 |

保留这些标识**不表示**本固件由 Wing Studio 发布或认可。

---

## 5. 免责声明

- 本项目按**现状（AS IS）**提供，**不提供任何明示或暗示的担保**，包括但不限于适销性、特定用途适用性与不侵权的担保。完整条款见 [`LICENSE`](LICENSE) 的第 15、16、17 节。
- 本项目涉及**显卡 / 电源供电监控**与 **SENSE 切断**（GPIO8，`LOW = 切断 sense`）等操作。
  - 拉低 GPIO8 后显卡 / 电源的实际行为**未经验证**（[`docs/FACTS.md`](docs/FACTS.md) §5 第 5 条）。
  - 按已确认的设计决策，**传感器失效不自动切断 SENSE**，仅报警 / 标记故障。
  - 因使用本固件导致的硬件损坏、数据丢失、供电异常或其它损失，**由使用者自行承担风险**。
- 本固件只应在**可信局域网**内使用：明文 HTTP、无 TLS、写入与 OTA 无 token、串口无鉴权。**不要暴露到公网。** 详见 [`README.md`](README.md) 的「安全说明」。
- 采样率、I2C 速率、OTA 与回滚等能力部分依赖实机验证，未验证项见 [`docs/FACTS.md`](docs/FACTS.md) §5。

---

## 6. 相关文件

| 文件 | 说明 |
|---|---|
| [`LICENSE`](LICENSE) | GPL-3.0-only 全文 |
| [`THIRD_PARTY_NOTICES.md`](THIRD_PARTY_NOTICES.md) | 第三方组件、版本与许可 |
| [`README.md`](README.md) | 项目说明 |
| [`docs/FACTS.md`](docs/FACTS.md) | 唯一事实来源 |
