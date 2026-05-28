# Lens Recognition (MXKJ)

Lens Recognition 是一个基于 Qt + OpenCV 的镜片/镜架视觉检测工具，集成了相机采集、检测流程与界面交互。

## Features

- 相机采集与设备控制（USB / ToupCam 可选）
- 图像处理与缺陷识别的流程框架
- Qt 桌面界面展示与交互
- 可选 NCNN 推理模块（默认关闭）

## Tech Stack

- C++17
- Qt 6.2.3 (Widgets / Multimedia / SerialPort)
- OpenCV 4.x
- spdlog
- ToupCam SDK (可选)
- NCNN (可选)

## Requirements

- CMake >= 3.16
- Qt 6.x (macOS: `~/Qt/6.2.3/macos` 或设置 `QT_ROOT`)
- OpenCV 4.x
- ToupCam SDK（仅在启用 ToupCam 时需要）

## Build (macOS)

```bash
cmake -S . -B build -DQT_ROOT="/Users/dts/Qt/6.2.3/macos"
cmake --build build
```

生成的可执行文件位于：

```
build/MXKJ_LensRecognition.app
```

## Options

- `ENABLE_TOUPCAM=ON|OFF` (默认 ON)
- `ENABLE_NCNN=ON|OFF` (默认 OFF)
- `SPDLOG_FETCH=ON|OFF` (默认 ON)
- `QT_ROOT=/path/to/Qt`
- `TOUPCAM_SDK_ROOT=/path/to/toupcamsdk/mac`

## Project Structure

```
src/
	camera/        Camera adapters and factory
	logging/       Logging wrappers
	ncnn/          Optional NCNN integration
	processing/    Image processing utilities
	ui/            Qt UI logic
ui/              Qt Designer files
docs/            Developer docs
```

## Documentation

- Developer guide: [docs/DeveloperGuide.md](docs/DeveloperGuide.md)
- Common issues: [docs/CommonIssues.md](docs/CommonIssues.md)
- Testing guide: [docs/TestingGuide.md](docs/TestingGuide.md)

## License

MIT. See [LICENSE](LICENSE).
