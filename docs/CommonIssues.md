
# Common Issues

## Qt not found

- Ensure Qt is installed and set `QT_ROOT` (example: `~/Qt/6.2.3/macos`).
- Reconfigure: `cmake -S . -B build -DQT_ROOT=/path/to/Qt`.

## ToupCam SDK not found

- Set `TOUPCAM_SDK_ROOT` to the SDK root that contains the `x64+arm64` folder.
- Or build with `-DENABLE_TOUPCAM=OFF` to skip camera integration.

## NCNN headers missing

- Build with `-DENABLE_NCNN=OFF` (default), or install ncnn and set its CMake config path.

## OpenCV not found

- Install OpenCV 4.x and ensure its CMake config directory is in `CMAKE_PREFIX_PATH`.
