# Testing Guide / 测试指南

[English](#english) | [中文](#中文)

## English

### Automated test

The default build includes a hardware-independent `camera_factory` CTest. It verifies backend selection without opening a physical device:

```bash
cmake -S . -B build -DENABLE_TOUPCAM=OFF -DENABLE_NCNN=OFF
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

CI performs the same configuration on macOS.

### Manual hardware matrix

Before a release, validate each enabled backend on every supported target:

| Scenario | Expected result |
| --- | --- |
| No camera attached | Application starts and capture reports a user-facing error without crashing. |
| USB camera | Open, capture repeatedly, switch devices, and close cleanly. |
| ToupCam | Enumerate, open, capture repeatedly, disconnect, reconnect, and close cleanly. |
| Permissions denied | Application remains responsive and explains that no frame was received. |
| App shutdown with camera open | Camera and frame buffers are released without an error. |

Do not treat a successful compilation as hardware validation. Proprietary SDK runtime and device behavior are outside CI.

## 中文

### 自动化测试

默认构建包含不依赖真实硬件的 `camera_factory` CTest，用于验证后端选择逻辑：

```bash
cmake -S . -B build -DENABLE_TOUPCAM=OFF -DENABLE_NCNN=OFF
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

CI 会在 macOS 上执行同等配置。

### 人工硬件测试

发布前必须在每个目标平台验证：无设备启动、USB 相机连续采集、ToupCam 枚举与采集、设备断开重连、权限拒绝，以及相机打开状态下退出应用。成功编译不等于硬件验证；专有 SDK 运行库和真实设备行为不在 CI 覆盖范围内。
