# 基于STM32技术的智能手环系统设计

内蒙古民族大学 · 物理与电子学院 · 应用物理学 2024 级
课程：物联网实践-智能手环（2026-2027 第一学期，64 课时，授课教师：丁元）

仓库包含两部分：

1. `firmware/smartband/` —— 完整实现的手环固件（计时、计步、心率/血氧、OLED 三页界面、蓝牙上报、电池检测、看门狗），Keil 与 GCC 双工程，可直接编译烧录。
2. `firmware/demo_code/` —— 课程提供的 Keil 工程模板，作为对照保留。

底层依赖 ST 官方标准外设库 `libraries/STM32F10x_StdPeriph_Lib_V3.5.0/`。

## 快速开始

手环固件：

- Keil：打开 `firmware/smartband/Project/SmartBand.uvprojx`，Build 即可。
- GCC：`cd firmware/smartband && make`，输出 `build/smartband.hex`。
- 免编译：`firmware/smartband/release/smartband.hex` 为已验证的构建产物，直接烧录到 0x08000000。

接线、蓝牙协议、功能说明见 `firmware/smartband/README.md`。

## 目录结构

```
firmware/
  smartband/                 手环固件（主工程）
    Core/                    main.c、board.h、启动文件、CMSIS、中断
    BSP/                     delay、soft_i2c、oled、mpu6050、max30102、key、buzzer、battery、hc05
    App/                     clock、pedometer、heart_rate、ui、ble_report
    linker/                  GCC 链接脚本
    Project/                 Keil 工程 SmartBand.uvprojx
  demo_code/                 课程原始模板
libraries/
  STM32F10x_StdPeriph_Lib_V3.5.0/   ST 标准外设库
.gitignore.course             课程资料自带 .gitignore
```

## 说明

- 工程按 STM32F103ZE 器件配置（512K Flash / 64K RAM），与指南者 F103VE 内存一致；下载时若提示器件不符，在 Keil 中改选 STM32F103VE。
- 模板与固件库版权归 STMicroelectronics 及原始作者，仅作课程学习用途。
