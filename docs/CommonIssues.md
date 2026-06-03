# Common Issues / 常见问题

English | 中文

## Qt not found / 找不到 Qt

- Ensure Qt is installed and set `QT_ROOT`, for example `~/Qt/6.2.3/macos`. / 确认已安装 Qt，并设置 `QT_ROOT`，例如 `~/Qt/6.2.3/macos`。
- Reconfigure CMake with `cmake -S . -B build -DQT_ROOT=/path/to/Qt`. / 使用 `cmake -S . -B build -DQT_ROOT=/path/to/Qt` 重新配置 CMake。

## ToupCam SDK not found / 找不到 ToupCam SDK

- Set `TOUPCAM_SDK_ROOT` to the SDK root containing the `x64+arm64` folder. / 将 `TOUPCAM_SDK_ROOT` 指向包含 `x64+arm64` 文件夹的 SDK 根目录。
- Or build with `-DENABLE_TOUPCAM=OFF` to skip camera integration. / 或使用 `-DENABLE_TOUPCAM=OFF` 构建以跳过相机集成。

## NCNN headers missing / 缺少 NCNN 头文件

- Build with `-DENABLE_NCNN=OFF` (default), or install ncnn and set its CMake config path. / 使用 `-DENABLE_NCNN=OFF` 构建（默认），或安装 ncnn 并配置其 CMake 路径。

## OpenCV not found / 找不到 OpenCV

- Install OpenCV 4.x and ensure its CMake config directory is in `CMAKE_PREFIX_PATH`. / 安装 OpenCV 4.x，并确保其 CMake 配置目录位于 `CMAKE_PREFIX_PATH` 中。
