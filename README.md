# 基于 STM32 的无人机环境监测系统

四旋翼无人机按预设航线自主飞行，机载 STM32 终端采集温湿度、CO 浓度、空气质量与光照强度，经 4G 上传云平台，Android APP 实时显示曲线并在超标时告警。

本科毕业设计 · 昭通学院 物联网工程 2026 届

## 实物与界面

| 整机 | 机载监测终端 |
|---|---|
| ![整机](docs/整机实物.jpg) | ![机载终端](docs/机载终端.jpg) |

| APP 实时数据 | 历史曲线 |
|---|---|
| ![APP](docs/APP实时数据.png) | ![曲线](docs/历史曲线.jpg) |

演示视频（4 分钟，含整机起飞、手机端数据刷新与阈值报警）：[docs/demo.mp4](docs/demo.mp4)

## 系统架构

![环境监测系统架构](docs/环境监测系统架构.png)

![无人机总体架构](docs/无人机总体架构.png)

```
传感器层 → STM32 主控 → AIR780E 4G（DTU 透传）→ 合宙云平台（MQTT）→ Android APP
                     ↘ OLED 本地显示
APM2.8 飞控 ← 3DR 433MHz 数传 ← Mission Planner（航线规划 / 飞行监控）
TS832 5.8G 图传 → 地面接收端 → 现场画面
```

## 硬件

| 模块 | 型号 | 说明 |
|---|---|---|
| 飞行平台 | F450 + APM2.8 | ATmega2560，Auto 模式自主航线 |
| 动力 | DXW2216 电机 + 30A 电调 | 3S 5200mAh |
| 主控 | STM32F103C8T6 | Cortex-M3，72MHz |
| 温湿度 | DHT11 | 单总线，PA3 |
| 一氧化碳 | MQ-7 | ADC，PA1，需预热 |
| 空气质量 | MQ-135 | ADC，PA2 |
| 光照 | BH1750 | I2C，与 OLED 共用 PB6/PB7 |
| 显示 | 0.96″ OLED | I2C 本地显示 |
| 通信 | AIR780E | USART1，115200，DTU 透传 |

## 软件要点

1. **采集调度**：定时器中断每 2 s 触发一轮，主循环完成 DHT11 单总线读时序、MQ-7/MQ-135 的 ADC 采样与浓度换算、BH1750 读取，并刷新 OLED。
2. **低功耗上报**：每 3 个采集周期（约 6 s）打包发送一次，降低 4G 模组唤醒频次与流量。
3. **零协议栈上云**：AIR780E 烧官方 DTU 固件，STM32 只需串口发原始字符串，MQTT 连接与重连由模组完成。
4. **手机端**：uni-app + UTS 插件桥接 Kotlin 原生 MQTT 客户端；Canvas 绘制 24 点趋势曲线；数值分段映射颜色与状态标签，超阈值触发告警。

## 实测结果

| 项目 | 结果 |
|---|---|
| 悬停精度 / 航线偏差 | ±0.5 m / < 2 m |
| 续航 | 15 min（标准载荷） |
| DHT11 误差 | 温度 ≤ 1.6 ℃，湿度 ≤ 2 %RH |
| 4G 端到端时延 | 1–3 s |
| 连续飞行 | 3 次累计 30 min，无死机断链 |
| APP 用例 | 25 项全部通过 |

## 目录结构

```
├── firmware/stm32_terminal   # STM32 机载终端（STM32CubeMX + Keil MDK5）
│   ├── Core/                 # 采集、换算、串口发送、OLED 显示
│   ├── Drivers/              # ST HAL 库
│   ├── MDK-ARM/              # Keil 工程
│   └── Environment_Monitor.ioc
├── app/uni-app               # Android 监控端（uni-app + UTS + Kotlin MQTT）
└── docs/                     # 架构图与实拍
```

主要代码就三个文件：

- `firmware/stm32_terminal/Core/Src/main.c` — 采集调度、浓度换算、串口上报
- `app/uni-app/utils/mqtt/sensor-parser.js` — 云端数据解析
- `app/uni-app/pages/index/index.vue` — 界面、阈值判断与曲线绘制

## 编译与运行

**固件**：Keil MDK5 打开 `firmware/stm32_terminal/MDK-ARM/Environment_Monitor.uvprojx`，编译后经 ST-Link 下载，串口 115200-8-N-1。引脚与时钟配置可用 STM32CubeMX 打开 `.ioc` 查看。

**APP**：HBuilderX 打开 `app/uni-app`，在连接配置里填入自己的 MQTT 服务器、端口与主题后运行到 Android 真机（代码中的主题与设备号已用 `YOUR_DEVICE_ID` 占位）。

## 作者

李易 · 昭通学院 物理与信息工程学院 · 物联网工程 2026 届

本项目获第 19 届中国大学生计算机设计大赛国家级三等奖、云南省级赛二等奖。
