# WeatherApp - 基于 Qt 6 的桌面天气软件

WeatherApp 是一款轻量级、界面友好的 Windows 桌面端天气应用。它通过调用第三方天气 API 获取实时数据，并利用 Qt Charts 提供直观的天气趋势可视化图表。（本软件以 和风天气API 获取实时数据，代码中的API_Host和API_KEY 已去除，请自行前往 和风天气 进行获取）

## 核心特性

- **实时天气**：通过 `Qt6Network` 模块请求外部 API，获取最新天气数据。
- **数据可视化**：集成 `Qt6Charts`，支持温度折线图、AQI折线图等趋势展示。
- **日志系统**：程序运行时的错误（如网络超时、API 解析失败）会自动记录到根目录的 `weather_error.log` 中，方便排查问题。

## 技术栈与依赖

- **开发语言**：C++ 
- **UI 框架**：Qt 6 (Widgets, Network, Charts等)
- **编译环境**：MinGW 13.1.0 64-bit
- **打包工具**：`windeployqt`

## 快速开始
1. 克隆本项目到本地：
   ```bash
   git clone https://github.com/Whalefall-prog/WeatherApp.git
   ```
2. 使用 **Qt Creator** 打开项目工程文件（`CMakeLists.txt`）。
3. 配置 **MinGW 13.1.0 64-bit** 编译套件（建议使用 Qt 6.2 及以上版本）。
4. 编译并运行。
5. 如果需要发布，请在编译生成 `Release` 版本后，在终端执行：
   ```bash
   windeployqt WeatherApp.exe
   ```

## ⚠️ 注意事项 & FAQ
- **API 密钥配置**：如果您的版本需要配置天气 API Key，请在源码中查找相关配置文件或宏定义进行替换。请勿将私人的 API Key 硬编码后直接开源。
- **日志文件**：如果程序异常退出或无法获取天气，请优先查看 `weather_error.log` 文件以获取详细报错信息。
- **参数问题**：如果您需要使用其他参数以便于实现其他功能，可下载源码自行修改和添加。
- **图标问题**：可下载源码后，自行替换。
- **设置模块问题**：由于时间和精力问题，设置模块可能过一段时间才上线。

## 📄 开源协议
本项目基于 [MIT License](LICENSE) 协议开源。
---
