# Testing Guide / 测试指南

English | 中文

## Status / 当前状态

**EN**: The current `test/` folder contains a manual camera test entry point, but it is not wired into the build system yet.

**中文**：当前 `test/` 目录包含一个手动相机测试入口，但尚未接入构建系统。

## Manual Test (Camera) / 手动测试（相机）

1. Build the app. / 构建应用。
2. Connect a supported camera. / 连接支持的相机。
3. Launch the app and use the capture actions in the UI. / 启动应用，并在界面中使用采集相关操作。

## Planned Automation / 后续自动化计划

- Add CMake targets for tests. / 添加 CMake 测试目标。
- Add CI smoke build on macOS. / 增加 macOS CI 冒烟构建。
