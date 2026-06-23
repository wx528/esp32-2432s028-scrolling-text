# ESP32-2432S028 滚动文字示例

基于 PlatformIO + Arduino 框架的 ESP32-2432S028（CYD）滚动文字演示。

## 硬件

- 开发板：ESP32-2432S028（Cheap Yellow Display）
- 显示屏：ILI9341，240×320，SPI
- USB 转串口：CH340（识别为 COM5）

## 连接确认

在设备管理器中应看到：

```
USB-SERIAL CH340 (COM5)
```

## 编译烧录

```bash
# 使用项目内 venv 中的 PlatformIO
.\.venv\Scripts\pio.exe run --target upload
```

## 串口监视

```bash
.\.venv\Scripts\pio.exe device monitor
```

## 自定义

- 修改滚动内容：编辑 `src/main.cpp` 中的 `scrollText`
- 修改速度：调整 `speed` 变量
- 修改颜色：调整 `textColor` / `bgColor`
- 中文显示：需要额外加载中文字库，默认仅支持 ASCII

## 引脚定义

在 `platformio.ini` 中通过 `build_flags` 配置：

| 功能 | GPIO |
|------|------|
| TFT_MISO | 12 |
| TFT_MOSI | 13 |
| TFT_SCLK | 14 |
| TFT_CS   | 15 |
| TFT_DC   | 2  |
| TFT_RST  | 4  |
| TFT_BL   | 21 |
