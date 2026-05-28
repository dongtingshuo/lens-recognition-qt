# Developer Guide

## Overview

Lens Recognition is a Qt + OpenCV desktop application for camera-based lens/frame inspection. The codebase is split into camera adapters, image processing utilities, and UI workflows.

## Prerequisites

- CMake >= 3.16
- C++17 toolchain
- Qt 6.x (Widgets / Multimedia / SerialPort)
- OpenCV 4.x
- ToupCam SDK (optional)
- NCNN (optional)

## Build (macOS)

```bash
cmake -S . -B build -DQT_ROOT="/Users/dts/Qt/6.2.3/macos"
cmake --build build
```

## Configuration Flags

- `ENABLE_TOUPCAM=ON|OFF` (default ON)
- `ENABLE_NCNN=ON|OFF` (default OFF)
- `SPDLOG_FETCH=ON|OFF` (default ON)
- `QT_ROOT=/path/to/Qt`
- `TOUPCAM_SDK_ROOT=/path/to/toupcamsdk/mac`

## Structure

- `src/camera/`: Camera adapters and factory
- `src/logging/`: Logging wrappers
- `src/ncnn/`: Optional NCNN integration
- `src/processing/`: Image processing utilities
- `src/ui/`: UI controllers and event handlers
- `ui/`: Qt Designer UI files
- `docs/`: Developer documentation

## Coding Standards

See [docs/CodingStandards.md](CodingStandards.md).

## Versioning

This project follows semantic-style versioning: `X.Y.Z`.