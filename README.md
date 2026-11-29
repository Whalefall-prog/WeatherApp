# WeatherApp - 基于 Qt 6 的桌面天气软件

WeatherApp 是一款轻量级、界面友好的 Windows 桌面端天气应用。它通过调用第三方天气 API 获取实时数据，并利用 Qt Charts 提供直观的天气趋势可视化图表。

> **ℹ️ 提示：** 本软件以 **和风天气 API** 获取实时数据。源码中的 `API_Host` 和 `API_KEY` 已去除，请在编译前自行前往 [和风天气开发者平台](https://dev.qweather.com/) 申请并替换。

## 核心特性

- **实时天气**：通过 `Qt6Network` 模块请求外部 API，获取最新天气数据。
- **数据可视化**：集成 `Qt6Charts`，支持温度折线图、AQI 折线图等趋势展示。
- **日志系统**：程序运行时的错误（如网络超时、API 解析失败）会自动记录到根目录的 `weather_error.log` 中，方便排查问题。

## 技术栈与依赖

- **开发语言**：C++ 
- **UI 框架**：Qt 6 (Widgets, Network, Charts 等)
- **编译环境**：MinGW 13.1.0 64-bit
- **构建工具**：CMake
- **打包工具**：`windeployqt`

## 软件截图 (Screenshots)
<img width="1318" height="873" alt="ScreenShot_2026-11-29_211104_967" src="https://github.com/user-attachments/assets/9093eb3b-7bce-41a9-ac46-6cd36326e44a" />
<img width="1318" height="873" alt="ScreenShot_2026-11-29_211113_880" src="https://github.com/user-attachments/assets/7f122f97-b246-4210-83fb-83964576f3f2" />
<img width="1318" height="873" alt="ScreenShot_2026-11-29_211119_990" src="https://github.com/user-attachments/assets/f7635fbb-91d5-438c-8c75-0ac6593562b9" />
<img width="1318" height="873" alt="ScreenShot_2026-11-29_211131_491" src="https://github.com/user-attachments/assets/0d065e00-4e70-439e-b0ce-565c8a8f35fd" />
<img width="1318" height="873" alt="ScreenShot_2026-11-29_211137_527" src="https://github.com/user-attachments/assets/d94b38ed-b223-41f0-a631-f626f50cedd7" />

## 快速开始

### 1. 克隆项目
```bash
git clone https://github.com/Whalefall-prog/WeatherApp.git
```

### 2. 编译运行
1. 使用 **Qt Creator** 打开项目工程文件（`CMakeLists.txt`）。
2. 配置 **MinGW 13.1.0 64-bit** 编译套件（建议使用 Qt 6.2 及以上版本）。
3. 在源码中找到配置 API 密钥的位置，填入您申请的和风天气 `API_Host` 和 `API_KEY`。
4. 编译并运行。

### 3. 发布打包
如果需要发布，请在编译生成 `Release` 版本后，在终端执行：
```bash
windeployqt WeatherApp.exe
```

---

## 注意事项 & FAQ

- **API 密钥配置**：如果您的版本需要配置天气 API Key，请在源码中查找相关配置文件或宏定义进行替换。**请勿将私人的 API Key 硬编码后直接开源**。
- **日志文件**：如果程序异常退出或无法获取天气，请优先查看 `weather_error.log` 文件以获取详细报错信息。
- **参数问题**：如果您需要使用其他参数以便于实现其他功能，可下载源码自行修改和添加。
- **图标问题**：可下载源码后，自行替换图标资源。
- **设置模块问题**：由于时间和精力问题，设置模块可能过一段时间才上线，敬请期待。

---

## 📄 开源协议

本项目基于 **MIT License** 协议开源。详情请参阅 [LICENSE](LICENSE) 文件。
