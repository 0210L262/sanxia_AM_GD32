# 巡检车打药驱动代码（GD32）

基于 GD32F10x 的巡检车打药控制固件，包含主控逻辑、ESP8266 网络通信、MQTT 上报、喷药/继电器控制及各类传感器驱动。

## 工程结构

- `Application/`：主程序、中断、I2C 和 Keil MDK 工程文件
- `Firmware/`：GD32F10x 固件库与 CMSIS 头文件
- `Utilities/`：ESP8266、MQTT、RS485、继电器、舵机、传感器等外设驱动
- `EIDE/`：VS Code + EIDE 工程配置

## 编译方式

- Keil MDK：打开 `Application/project/project.uvprojx`
- VS Code + EIDE：打开 `EIDE/` 目录

## 运行前配置

上传前已将真实 WiFi、MQTT 和设备标识替换为占位符，烧录前请在以下文件中填写实际参数：

- `Utilities/ESP8266/esp8266.c`：`ssid`、`password`
- `Utilities/MQTT/mqtt_handle.c`：MQTT 服务器、客户端 ID、账号密码、主题与设备 ID
- `Utilities/MQTT/mqtt_sample.c`：示例 MQTT 参数（如未使用可忽略）

请勿将真实账号密码、设备密钥或私有服务器地址提交到公开仓库。
