# SmartBand — 基于 STM32F103 的智能手环固件

课程「基于STM32技术的智能手环系统设计」的完整实现：计时、计步、心率/血氧、OLED 多页界面、蓝牙数据上报、电池检测与看门狗。

## 功能

- 时钟：LSE 32.768kHz + RTC，掉电由纽扣电池维持；LSE 起振失败自动退回 LSI
- 计步：MPU6050 50Hz 采样，重力低通 + 动态阈值 + 280ms 不应期，步数存备份寄存器
- 心率：MAX30102 PPG，上升沿过零检测 + 心动周期平滑；血氧用红光/红外 AC/DC 比值估算
- 显示：SSD1306 128x64（软件 I2C，1KB 显存），三页界面 8 秒自动轮播
  - 时钟页：时间、日期、星期、电量
  - 运动页：步数、距离、卡路里、目标进度条
  - 心率页：BPM、SpO2、电量、手指在位
- 交互：KEY1 短按切页 / 长按息屏，KEY2 长按清零步数，蜂鸣器提示
- 蓝牙：HC-05 9600bps，1Hz 上报 JSON；支持 TIME/RESET/PAGE/PING 指令
- 电源：电池 1/2 分压采样，3.3–4.2V 映射 0–100%
- 可靠性：独立看门狗 4s，主循环 20ms 帧调度，空闲 WFI

## 接线

| 外设 | 引脚 | 说明 |
| --- | --- | --- |
| OLED / MPU6050 / MAX30102 | PB6=SCL，PB7=SDA | 软件 I2C，需 4.7k 上拉 |
| KEY1 | PA0 | 按下接地 |
| KEY2 | PC13 | 按下接地 |
| 蜂鸣器 | PB5 | 低电平鸣叫 |
| 运行灯 | PB0 | 低电平点亮 |
| HC-05 | PA9=TX，PA10=RX | 9600 8N1 |
| 电池检测 | PA1 | ADC1_IN1，1/2 分压 |

引脚集中在 `Core/board.h`，换板只改这一处。

## 编译

### Keil MDK
打开 `Project/SmartBand.uvprojx`，直接 Build。工程按 STM32F103ZE 器件配置（512K Flash / 64K RAM，与 F103VE 相同）；若下载时提示器件不匹配，在 Options → Device 改选 STM32F103VE 即可。

### GCC
```bash
# 需要 arm-none-eabi-gcc
make            # 输出 build/smartband.hex / .bin
```
Windows：
```powershell
powershell -ExecutionPolicy Bypass -File build.ps1 -GccRoot "C:\path\to\arm-none-eabi"
```

已用 arm-none-eabi-gcc 13.2 完整编译通过：text 22400 B，data 144 B，bss 3488 B。编译好的 `release/smartband.hex` 与 `release/smartband.bin` 可直接烧录（0x08000000）。

链接脚本 `linker/stm32f103vet6.ld`：Flash 512K @0x08000000，RAM 64K @0x20000000。

## 蓝牙协议

每秒一行 JSON：

```json
{"t":"2026-12-09 12:00:00","steps":1234,"dist":863,"kcal":49,"hr":72,"spo2":98,"bat":87}
```

下行指令（以换行结尾）：

| 指令 | 作用 |
| --- | --- |
| `TIME=1765000000` | 设置 RTC（Unix 秒） |
| `RESET` | 步数清零 |
| `PAGE=0/1/2` | 切换显示页 |
| `PING` | 返回 `{"ack":"pong"}` |

## 目录

```
Core/    main.c、board.h、启动文件、CMSIS、中断
BSP/     delay、soft_i2c、oled(+字库)、mpu6050、max30102、key、buzzer、battery、hc05
App/     clock、pedometer、heart_rate、ui、ble_report
linker/  GCC 链接脚本
Project/ Keil 工程
```

## 说明

- 血氧为比值法估算值，未做定标，不能作为医疗依据。
- 计步阈值按腕上佩戴调，放在桌面晃动会误计。
- 字库取自 afiskon/stm32-ssd1306（MIT）。
