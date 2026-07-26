# Common Issues / 常见问题

English | 中文

## Qt not found / 找不到 Qt

- Ensure Qt Widgets is installed and set `QT_ROOT` or `CMAKE_PREFIX_PATH` to the Qt prefix. / 确认已安装 Qt Widgets，并将 `QT_ROOT` 或 `CMAKE_PREFIX_PATH` 指向 Qt 安装前缀。
- Reconfigure CMake with `cmake -S . -B build -DQT_ROOT=/path/to/Qt`. / 使用 `cmake -S . -B build -DQT_ROOT=/path/to/Qt` 重新配置 CMake。

## ToupCam SDK not found / 找不到 ToupCam SDK

- Set `TOUPCAM_SDK_ROOT` to the SDK root containing the library for the current platform. / 将 `TOUPCAM_SDK_ROOT` 指向包含当前平台库文件的 SDK 根目录。
- Or build with `-DENABLE_TOUPCAM=OFF` to skip camera integration. / 或使用 `-DENABLE_TOUPCAM=OFF` 构建以跳过相机集成。

## NCNN headers missing / 缺少 NCNN 头文件

- Build with `-DENABLE_NCNN=OFF` (default), or install ncnn and set its CMake config path. / 使用 `-DENABLE_NCNN=OFF` 构建（默认），或安装 ncnn 并配置其 CMake 路径。

## OpenCV not found / 找不到 OpenCV

- Install OpenCV 4.x and ensure its CMake config directory is in `CMAKE_PREFIX_PATH`. / 安装 OpenCV 4.x，并确保其 CMake 配置目录位于 `CMAKE_PREFIX_PATH` 中。

## spdlog download fails / spdlog 下载失败

- For an offline build, install spdlog locally and configure with `-DSPDLOG_FETCH=OFF`. / 离线构建时请先在本机安装 spdlog，再使用 `-DSPDLOG_FETCH=OFF` 配置。
- The fallback is pinned to a release but still requires network access during first configure. / 回退依赖已锁定版本，但首次配置仍需要网络。

## Camera opens but capture is empty / 相机打开但无法采集

- Confirm that the process has camera permission and that no other application owns the device. / 检查系统相机权限，并确认设备未被其他程序占用。
- For ToupCam, verify that the vendor runtime matches the SDK headers and target architecture. / 使用 ToupCam 时，确认厂商运行库与头文件版本及目标架构一致。
