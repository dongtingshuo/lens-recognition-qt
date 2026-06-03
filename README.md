# Lens Recognition (MXKJ) / 镜片镜架识别系统

English | 中文

## Overview / 项目简介

**EN**: Lens Recognition is a Qt + OpenCV desktop visual inspection tool for lenses and frames. It integrates camera capture, inspection workflow orchestration, and desktop UI interaction.

**中文**：Lens Recognition 是一个基于 Qt + OpenCV 的镜片/镜架视觉检测工具，集成了相机采集、检测流程与界面交互。

## Features / 功能特性

- Camera capture and device control, with optional USB / ToupCam support. / 相机采集与设备控制，支持 USB / ToupCam 可选接入。
- Image processing and defect recognition workflow framework. / 图像处理与缺陷识别流程框架。
- Qt desktop UI display and interaction. / Qt 桌面界面展示与交互。
- Optional NCNN inference module, disabled by default. / 可选 NCNN 推理模块，默认关闭。

## Tech Stack / 技术栈

- C++17
- Qt 6.2.3 (Widgets / Multimedia / SerialPort)
- OpenCV 4.x
- spdlog
- ToupCam SDK (optional / 可选)
- NCNN (optional / 可选)

## Requirements / 环境要求

- CMake >= 3.16
- Qt 6.x (macOS: `~/Qt/6.2.3/macos`, or set `QT_ROOT`) / Qt 6.x（macOS：`~/Qt/6.2.3/macos`，或设置 `QT_ROOT`）
- OpenCV 4.x
- ToupCam SDK, only required when ToupCam is enabled. / ToupCam SDK，仅启用 ToupCam 时需要。

## Build (macOS) / 构建（macOS）

```bash
cmake -S . -B build -DQT_ROOT="/Users/dts/Qt/6.2.3/macos"
cmake --build build
```

The generated app is located at / 生成的可执行应用位于：

```text
build/MXKJ_LensRecognition.app
```

## Options / 构建选项

- `ENABLE_TOUPCAM=ON|OFF` (default ON / 默认 ON)
- `ENABLE_NCNN=ON|OFF` (default OFF / 默认 OFF)
- `SPDLOG_FETCH=ON|OFF` (default ON / 默认 ON)
- `QT_ROOT=/path/to/Qt`
- `TOUPCAM_SDK_ROOT=/path/to/toupcamsdk/mac`

## Project Structure / 项目结构

```text
src/
  camera/        Camera adapters and factory / 相机适配器与工厂
  logging/       Logging wrappers / 日志封装
  ncnn/          Optional NCNN integration / 可选 NCNN 集成
  processing/    Image processing utilities / 图像处理工具
  ui/            Qt UI logic / Qt 界面逻辑
ui/              Qt Designer files / Qt Designer 文件
docs/            Developer docs / 开发文档
```

## Documentation / 文档

- Developer guide / 开发指南：[docs/DeveloperGuide.md](docs/DeveloperGuide.md)
- Common issues / 常见问题：[docs/CommonIssues.md](docs/CommonIssues.md)
- Testing guide / 测试指南：[docs/TestingGuide.md](docs/TestingGuide.md)
- Coding standards / 编码规范：[docs/CodingStandards.md](docs/CodingStandards.md)
- Contribution guide / 贡献指南：[docs/ContributionGuide.md](docs/ContributionGuide.md)

## License / 许可

MIT. See [LICENSE](LICENSE).
