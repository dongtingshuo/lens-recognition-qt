# Developer Guide / 开发指南

English | 中文

## Overview / 概览

**EN**: Lens Recognition is a Qt + OpenCV desktop application for camera-based lens and frame inspection. The codebase is split into camera adapters, image processing utilities, logging wrappers, optional inference modules, and UI workflows.

**中文**：Lens Recognition 是一个基于 Qt + OpenCV 的桌面应用，用于基于相机的镜片与镜架检测。代码按相机适配、图像处理、日志封装、可选推理模块和界面流程拆分。

## Prerequisites / 前置依赖

- CMake >= 3.16
- C++17 toolchain / C++17 工具链
- Qt 5.15+ or Qt 6 (Widgets)
- OpenCV 4.x
- ToupCam SDK (optional / 可选)
- NCNN (optional / 可选)

## Build (macOS) / 构建（macOS）

```bash
cmake -S . -B build -DENABLE_TOUPCAM=OFF -DENABLE_NCNN=OFF
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

## Configuration Flags / 配置参数

- `ENABLE_TOUPCAM=ON|OFF` (default OFF / 默认 OFF)
- `ENABLE_NCNN=ON|OFF` (default OFF / 默认 OFF)
- `SPDLOG_FETCH=ON|OFF` (default ON / 默认 ON)
- `QT_ROOT=/path/to/Qt`
- `TOUPCAM_SDK_ROOT=/path/to/toupcamsdk`

## Structure / 结构

- `src/camera/`: Camera adapters and factory. / 相机适配器与工厂。
- `src/logging/`: Logging wrappers. / 日志封装。
- `src/ncnn/`: Optional NCNN integration. / 可选 NCNN 集成。
- `src/processing/`: Image processing utilities. / 图像处理工具。
- `src/ui/`: UI controllers and event handlers. / UI 控制器与事件处理。
- `ui/`: Qt Designer UI files. / Qt Designer 界面文件。
- `docs/`: Developer documentation. / 开发文档。

## Coding Standards / 编码规范

See [CodingStandards.md](CodingStandards.md). / 详见 [CodingStandards.md](CodingStandards.md)。

## Versioning / 版本规则

This project follows semantic-style versioning: `X.Y.Z`. / 本项目采用语义化风格版本号：`X.Y.Z`。

## Architecture / 架构

The UI requests a camera implementation from `CameraFactory`; USB frames come from OpenCV, while the optional ToupCam adapter wraps the vendor SDK. Both return BGR `cv::Mat` frames to the UI. Logging is independent of the camera backend, and the processing/NCNN folders are extension points rather than completed inspection algorithms. / UI 通过 `CameraFactory` 获取相机实现；USB 画面由 OpenCV 提供，可选 ToupCam 适配器封装厂商 SDK。两者均向界面返回 BGR 格式的 `cv::Mat`。日志模块与相机后端解耦，processing/NCNN 目录目前是扩展接口，而非完整检测算法。

## Runtime Data / 运行数据

Logs are written to `logs/app.log` relative to the process working directory. Build outputs, logs, proprietary SDK libraries, and model weights must not be committed. / 日志默认写入进程工作目录下的 `logs/app.log`。构建产物、日志、专有 SDK 二进制文件与模型权重不得提交。
