#ifndef USB_CAMERA_H
#define USB_CAMERA_H

#include "ICamera.h"
#include <iostream>
#include <opencv2/opencv.hpp>
#include <vector>

/**
 * @brief CUSBCamera 类实现了 ICamera 接口，表示 USB 类型的相机。
 */
class CUSBCamera : public ICamera {
public:
    /**
     * @brief 获取 USBCamera 的单例实例。
     *
     * @return USBCamera 的唯一实例。
     */
    static CUSBCamera& getInstance() {
        static CUSBCamera instance; // 懒汉式单例，确保只有一个实例
        return instance;
    }

    /**
     * @brief 打开 USB 相机。
     *
     * @param index 相机的索引号，默认为 0。
     */
    void open(int index = 0) override {
        m_capture.open(index);
        if (!m_capture.isOpened()) {
            std::cerr << "Error: Unable to open USB camera." << std::endl;
        } else {
            std::cout << "USB camera opened." << std::endl;
        }
    }

    /**
     * @brief 关闭 USB 相机。
     */
    void close() override {
        m_capture.release();
        std::cout << "USB camera closed." << std::endl;
    }

    /**
     * @brief 捕获来自 USB 相机的图像。
     *
     * @return 捕获的图像数据。
     */
    ImageData captureImage() override {
        if (!m_capture.isOpened()) {
            std::cerr << "Error: Camera is not opened." << std::endl;
            return nullptr;
        }

        cv::Mat frame;
        m_capture >> frame; // 从相机捕获一帧图像

        if (frame.empty()) {
            std::cerr << "Error: Captured frame is empty." << std::endl;
            return nullptr;
        }

        // 将 cv::Mat 转换为 ImageData，假设 ImageData 能接受 cv::Mat
        return frame;
    }

    /**
     * @brief 获取相机类型。
     *
     * @return 相机类型的字符串表示。
     */
    std::string getCameraType() const override {
        return "USB Camera";
    }

    /**
     * @brief 获取可用相机列表。
     *
     * @return 可用相机的字符串表示列表。
     */
    std::vector<CameraInfo> getAvailableCameras() override {
        std::vector<CameraInfo> cameraList;

        // 这里可以实现相机枚举逻辑，返回可用相机的信息
        // 例如，假设我们知道有两个相机
        // for (int i = 0; i < 2; ++i) {
        //     CameraInfo info;
        //     info.id = i;
        //     info.displayName = "USB Camera " + std::to_string(i);
        //     cameraList.push_back(info);
        // }

        return cameraList;
    }

    /**
     * @brief 获取相机分辨率。
     *
     * @param res 用于存储可用分辨率的字符串列表。
     */
    void getResolution(std::vector<std::string>& res) override {
        if (m_capture.isOpened()) {
            int width = static_cast<int>(m_capture.get(cv::CAP_PROP_FRAME_WIDTH));
            int height = static_cast<int>(m_capture.get(cv::CAP_PROP_FRAME_HEIGHT));
            res.push_back(std::to_string(width) + "x" + std::to_string(height));
        } else {
            std::cerr << "Error: Camera is not opened." << std::endl;
        }
    }

private:
    CUSBCamera() {} // 私有构造函数，防止外部实例化
    CUSBCamera(const CUSBCamera&) = delete; // 禁止拷贝构造
    CUSBCamera& operator=(const CUSBCamera&) = delete; // 禁止赋值

    cv::VideoCapture m_capture; // OpenCV 的 VideoCapture 对象
};

#endif // USB_CAMERA_H
