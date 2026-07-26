# Lens Recognition / 镜片镜架识别

[English](#english) | [中文](#中文)

A Qt Widgets and OpenCV desktop prototype for camera-based lens and frame inspection. The repository provides USB-camera capture, optional ToupCam integration, logging, and extension points for image processing and NCNN inference.

基于 Qt Widgets 与 OpenCV 的镜片、镜架视觉检测桌面原型，提供 USB 相机采集、可选 ToupCam 接入、日志记录，以及图像处理与 NCNN 推理扩展接口。

> Project status / 项目状态：the camera workflow is functional scaffolding, while defect-detection algorithms and NCNN model integration remain extension points. This repository does not include proprietary ToupCam binaries or inference models. / 相机工作流已具备基础框架；缺陷检测算法与 NCNN 模型接入仍属于扩展接口。仓库不包含 ToupCam 专有二进制文件或推理模型。

## English

### Features

- USB camera capture through OpenCV.
- Optional ToupCam SDK adapter, disabled by default.
- Optional NCNN build path, disabled by default.
- Qt Widgets interface and asynchronous file logging.
- Hardware-independent camera-factory test wired into CTest.

### Requirements

- CMake 3.16 or newer
- A C++17 compiler
- Qt 5.15+ or Qt 6 with the Widgets component
- OpenCV 4.x
- spdlog 1.16 or newer, or network access for the pinned fallback
- Optional: ToupCam SDK and/or NCNN

### Build

The default build does not require proprietary camera hardware or NCNN:

```bash
cmake -S . -B build \
  -DENABLE_TOUPCAM=OFF \
  -DENABLE_NCNN=OFF
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

If Qt is outside the system search path, pass its installation prefix:

```bash
cmake -S . -B build -DCMAKE_PREFIX_PATH="/path/to/Qt"
```

You can also use `cmake --preset default` when Ninja is installed.

### Optional integrations

| Option | Default | Additional requirement |
| --- | ---: | --- |
| `ENABLE_TOUPCAM` | `OFF` | Set `TOUPCAM_SDK_ROOT` to the vendor SDK root containing the platform library. |
| `ENABLE_NCNN` | `OFF` | Install NCNN and expose its CMake package, or install the `ncnn` vcpkg feature. |
| `SPDLOG_FETCH` | `ON` | Set `OFF` for fully offline builds after installing spdlog locally. |
| `QT_ROOT` | empty | Optional Qt installation prefix. |

ToupCam hardware behavior cannot be covered by CI. Validate device enumeration, open, capture, disconnect, and repeated close on each supported OS with the vendor runtime installed.

### Documentation

- [Developer guide](docs/DeveloperGuide.md)
- [Testing guide](docs/TestingGuide.md)
- [Common issues](docs/CommonIssues.md)
- [Coding standards](docs/CodingStandards.md)
- [Contributing](docs/ContributionGuide.md)
- [Security policy](SECURITY.md)

## 中文

### 主要功能

- 通过 OpenCV 采集 USB 相机画面。
- 可选 ToupCam SDK 适配器，默认关闭。
- 可选 NCNN 构建路径，默认关闭。
- Qt Widgets 桌面界面与异步文件日志。
- 已接入 CTest 的无硬件相机工厂测试。

### 环境要求

- CMake 3.16 或更高版本
- 支持 C++17 的编译器
- Qt 5.15+ 或 Qt 6（Widgets 组件）
- OpenCV 4.x
- spdlog 1.16 或更高版本；未安装时需要网络访问以获取锁定版本
- 可选：ToupCam SDK、NCNN

### 构建与测试

默认配置不依赖专有相机硬件或 NCNN：

```bash
cmake -S . -B build \
  -DENABLE_TOUPCAM=OFF \
  -DENABLE_NCNN=OFF
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

如果 Qt 不在系统搜索路径中，可增加 `-DCMAKE_PREFIX_PATH="/path/to/Qt"`。安装 Ninja 后也可使用 `cmake --preset default`。

启用 ToupCam 时，将 `TOUPCAM_SDK_ROOT` 指向包含当前平台动态库的厂商 SDK 根目录。相机枚举、打开、采集、断开与重复关闭等硬件行为无法由 CI 覆盖，必须在各目标平台配合真实设备和厂商运行库验证。

### 项目结构

```text
src/camera/      相机接口、USB 与 ToupCam 适配器
src/logging/     异步日志封装
src/ncnn/        可选 NCNN 扩展
src/processing/  图像处理扩展点
src/ui/          Qt 主窗口逻辑
ui/              Qt Designer 界面
tests/           无硬件自动化测试
docs/            开发与使用文档
```

## License / 许可

MIT. See [LICENSE](LICENSE). The ToupCam SDK, NCNN models, and other third-party assets remain subject to their respective licenses and are not relicensed by this repository. / 本项目采用 MIT 许可；ToupCam SDK、NCNN 模型及其他第三方资产仍受各自许可约束，不因本仓库而重新授权。
