# THIRD_PARTY_NOTICES

本文件列出 `WingForce_12v2x6_Extended` 固件所依赖的第三方组件、版本、用途、许可类型与来源。

> 版本与许可类型来自 [`docs/FACTS.md`](docs/FACTS.md) §6（核实日期 2026-12-17，**逐项取自本地已安装包的 `library.properties` / `package.json` / `platform.json` / license 文件首行**）。

---

## 1. 固件依赖的第三方组件

| 组件 | 版本 | 用途 | 许可类型（核实依据） | 来源 |
|---|---|---|---|---|
| TFT_eSPI | 2.5.43 | ILI9488 SPI TFT 屏幕驱动 | 原创代码 **FreeBSD/BSD**；起点库 Adafruit_ILI9341 为 MIT；Adafruit_GFX 函数为 BSD（库内 `license.txt`） | <https://github.com/Bodmer/TFT_eSPI> |
| Adafruit INA3221 Library | 1.0.1 | 2×INA3221 三通道电流 / 电压监测（`0x40` / `0x41`） | **MIT**（库内 `license.txt`） | <https://github.com/adafruit/Adafruit_INA3221> |
| Adafruit TMP117 | 1.0.3 | 2×TMP117 温度传感器（`0x49` 接头 / `0x48` 主板） | **BSD**（库内 `license.txt`） | <https://github.com/adafruit/Adafruit_TMP117> |
| Adafruit BusIO | 1.17.0 | 上述 Adafruit 驱动的 I2C / SPI 抽象层 | **MIT**（库内 `LICENSE`） | <https://github.com/adafruit/Adafruit_BusIO> |
| Adafruit GFX Library | 1.12.0 | 图形绘制基础库（显示相关） | **BSD**（库内 `license.txt`） | <https://github.com/adafruit/Adafruit-GFX-Library> |
| Adafruit Unified Sensor | 1.1.15 | 传感器统一接口抽象 | **Apache-2.0**（库内 `LICENSE.txt`） | <https://github.com/adafruit/Adafruit_Sensor> |
| Adafruit SSD1306 | 2.5.13 | 存在于 `.pio\libdeps`（上游工程依赖，扩展固件未使用） | **BSD**（库内 `license.txt`） | <https://github.com/adafruit/Adafruit_SSD1306> |
| LinkedList | 1.3.1 | 链表容器（`platformio.ini` 钉 `0.0.0-alpha+sha.dac3874d28`） | **MIT**（库内 `LICENSE.txt`） | <https://github.com/ivanseidel/LinkedList> |
| Arduino-ESP32 | **2.0.14** | 固件框架（`framework-arduinoespressif32 @ 3.20014.231204`） | **LGPL-2.1-or-later**（包内 `package.json`） | <https://github.com/espressif/arduino-esp32> |
| ESP-IDF | **4.4.6** | Arduino-ESP32 底层 SDK（`esp_idf_version.h`） | **Apache-2.0**（SDK 头文件 `SPDX-License-Identifier: Apache-2.0`） | <https://github.com/espressif/esp-idf> |

## 2. 仅构建期使用（不随固件分发）

| 组件 | 版本 | 用途 | 许可类型（核实依据） | 来源 |
|---|---|---|---|---|
| toolchain-xtensa-esp32 | 8.4.0+2021r2-patch5 | Xtensa 交叉编译工具链 | GPL-2.0（`share/licenses/gcc/COPYING`）+ GPL-3.0（`COPYING3`）+ **GCC Runtime Library Exception 3.1**（`COPYING.RUNTIME`） | <https://github.com/espressif/crosstool-NG> |
| tool-esptoolpy | 1.40501.0 | 烧写 / 镜像工具 | **GPL-2.0-or-later**（包内 `package.json`；`LICENSE` 为 GPL v2） | <https://github.com/espressif/esptool> |
| PlatformIO Core | 6.2.0 | 构建系统 | **Apache Software License**（`platformio-6.2.0.dist-info/METADATA` 的 `License` 字段） | <https://github.com/platformio/platformio-core> |
| espressif32 平台 | 6.5.0 | PlatformIO 平台定义 | **Apache-2.0**（`platform.json` 的 `license` 字段 + 包内 `LICENSE`） | <https://github.com/platformio/platform-espressif32> |

> 说明：
> - 上表**每一行的版本与许可类型均已本地核实**并回写 [`docs/FACTS.md`](docs/FACTS.md) §6（新增「第三方库版本」「第三方库许可」「平台 / 工具许可」三行）。
> - 各库的 `library.json` **未带 `license` 字段**，因此**许可以库内 license 文件为准**，不采信包元数据。
> - `tool-esptoolpy` 为 **GPL-2.0-or-later**，但**仅构建期使用、不随固件分发**，其产物不携带 GPL 传染性义务。

---

## 3. 许可核查说明

### 3.1 库内许可文件

上述第三方库在本地 `.pio\libdeps` 中**均带有 license 文件**，且均为**宽松许可**（BSD / MIT / Apache-2.0）。

### 3.2 与 GPL-3.0-only 的兼容性

- 宽松许可（BSD / MIT / Apache-2.0）允许在 GPL 项目中链接与分发，**与 GPL-3.0-only 兼容**。
- Arduino-ESP32（LGPL-2.1-or-later）与 ESP-IDF（Apache-2.0）在 ESP32 生态中按惯例与 GPL 固件一同分发；**整体分发时需遵守 GPL 条款**（本项目整体以 GPL-3.0-only 发布）。
- `toolchain-xtensa-esp32`（GCC 运行时例外）与 `tool-esptoolpy`（GPL-2.0-or-later）**仅构建期使用**，其产物不携带 GPL 传染性义务。

### 3.3 包元数据缺许可字段

本地实测：Adafruit 系列库**只有 `library.properties`、没有 `library.json`**；TFT_eSPI 与 LinkedList 有 `library.json`。两类元数据文件**均未带许可字段**（`license` 为空），因此**许可以库内 license 文件为准**，不采信包元数据。

### 3.4 TFT_eSPI 的配置方式

TFT_eSPI 的板级配置通过 `firmware/src/tft_setup.h` 提供（内容取自 `User_Setup_ILI9488.h` 的引脚与速率配置），**不修改 `.pio/libdeps` 下的库文件**，避免依赖重装时丢失改动。

---

## 4. 与上游 GPL 3.0 的关系

| 项 | 内容 |
|---|---|
| 上游授权 | 页面标注 **GPL 3.0**（本地工作区无 LICENSE 文件，授权以上游页面为准，见 [`docs/FACTS.md`](docs/FACTS.md) §1） |
| 本项目授权 | **GPL-3.0-only**（[`LICENSE`](LICENSE)） |
| 源码关系 | 本仓库**不含任何上游源码副本**；为独立重写的扩展固件 |
| 义务 | 本项目为 GPL-3.0-only，**整体分发时需遵守 GPL 条款**（保留许可与声明、公开对应源码、衍生作品同样以 GPL 发布） |

上游归属、商标提示与免责声明见 [`NOTICE.md`](NOTICE.md)。

---

## 5. 未纳入仓库的内容

以下内容**不属于本仓库**，因此不在本文件涵盖范围内：

| 内容 | 说明 |
|---|---|
| 上游源码副本 | `主控固件开发工程`、`WingForce开发工程V0.2`、`电脑配套软件WINGFORCE V0.2`、`fw_dump` 均不纳入（FACTS §1） |
| 上位机 WPF 工程 | WPF + C#，不属于固件，**不纳入本仓库** |
| 16 MB 闪存备份 | `fw_dump/full_16MB.bin`（16,777,216 字节）**不进仓库** |

上游项目请通过其页面获取：<https://oshwhub.com/wingstudio/12v-2x6ti-smart-power-cord>

---

## 6. 相关文件

| 文件 | 说明 |
|---|---|
| [`LICENSE`](LICENSE) | GPL-3.0-only 全文 |
| [`NOTICE.md`](NOTICE.md) | 归属、商标提示、免责声明 |
| [`README.md`](README.md) | 项目说明与安全说明 |
| [`docs/FACTS.md`](docs/FACTS.md) | 唯一事实来源（版本与许可依据） |
| [`licenses/NotoSansSC-OFL.txt`](licenses/NotoSansSC-OFL.txt) | 内嵌字体 Noto Sans SC（思源黑体）的 SIL OFL 1.1 许可原文 |

---

## 7. 固件内嵌字体：Noto Sans SC（思源黑体）16 px 点阵子集

| 项 | 内容 |
|---|---|
| 字体 | Noto Sans SC Regular（思源黑体 / Source Han Sans 同源），`Sans/SubsetOTF/SC/NotoSansSC-Regular.otf` |
| 来源 | <https://github.com/notofonts/noto-cjk/blob/main/Sans/SubsetOTF/SC/NotoSansSC-Regular.otf>（notofonts/noto-cjk 仓库） |
| 许可 | **SIL Open Font License 1.1**（许可原文：[`licenses/NotoSansSC-OFL.txt`](licenses/NotoSansSC-OFL.txt)，取自 <https://raw.githubusercontent.com/notofonts/noto-cjk/main/Sans/LICENSE>） |
| 原字体文件校验 | 8,331,336 B，SHA-256 `FAA6C9DF652116DDE789D351359F3D7E5D2285A2B2A1F04A2D7244DF706D5EA9`；原文件 `tools/fonts/NotoSansSC-Regular.otf` **不纳入版本库**（本地 git 排除） |
| 固件内嵌产物 | `firmware/src/cjk_font_data.h`：按界面用字由 `tools/gen_cjk_font.py` 生成的 16 px（16×16、1-bit、基线第 13 行）点阵**子集**，仅包含 TFT 6 套主题中文界面字符串用到的非 ASCII 字符 |
| 保留字体名 | SIL OFL 1.1 保留字体名条款中的「Source」名称不涵盖 Noto 名称（Noto 为 Google 的字体名，不属于「Source」保留名）；本项目未修改字体本身，仅生成点阵子集 |
| 用途 | TFT_eSPI 屏幕中文绘制（`display_theme.cpp` 混排渲染，`tft_lang` 0 = 中文） |
