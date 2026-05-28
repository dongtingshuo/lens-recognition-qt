#ifndef ICAMERA_H
#define ICAMERA_H

#include <string>
#include <vector>
#include <variant>
#include <opencv2/opencv.hpp>

// 定义一个返回类型的变体，可以是 uint8_t* 或 cv::Mat
using ImageData = std::variant<std::nullptr_t, uint8_t*, cv::Mat>;

// CameraInfo 结构体定义
struct CameraInfo {
    std::string id;
    std::string displayName;
};


/**
 * @brief ICamera 接口定义了相机的基本操作。
 *
 * 该接口为不同类型的相机提供了统一的操作接口。
 */
class ICamera {
public:
    virtual ~ICamera() = default; // 虚析构函数，确保派生类可以正确析构

    /**
     * @brief 打开相机。
     *
     * 该方法必须在使用相机之前调用，以初始化相机设备，默认为 0。
     */
    virtual void open(int index=0) = 0;  // 打开相机

    /**
     * @brief 关闭相机。
     *
     * 该方法用于释放相机资源。
     */
    virtual void close() = 0; // 关闭相机

    /**
     * @brief 捕获图像。
     *
     * 该方法用于从相机捕获一张图像。
     */
    virtual ImageData captureImage() = 0; // 捕获图像

    /**
     * @brief 获取相机类型。
     *
     * @return 相机类型的字符串表示。
     */
    virtual std::string getCameraType() const = 0; // 获取相机类型

    /**
     * @brief 获取可用相机列表。
     *
     * @return 可用相机的字符串表示列表。
     */
    virtual std::vector<CameraInfo> getAvailableCameras() = 0;

    virtual void getResolution(std::vector<std::string>& res) =0;
};

#endif // ICAMERA_H
