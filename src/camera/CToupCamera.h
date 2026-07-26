#ifndef TOUP_CAMERA_H
#define TOUP_CAMERA_H

#include "ICamera.h"
#include "toupcam.h"
#include <spdlog/spdlog.h>
#include <string>
#include <iostream>
#include <opencv2/opencv.hpp>
/**
 * @brief CToupCamera 类实现了 ICamera 接口，表示 Toup 类型的相机。
 */
class CToupCamera : public ICamera {
public:
    /**
     * @brief 获取 CToupCamera 的单例实例。
     *
     * @return CToupCamera 的唯一实例。
     */
    static CToupCamera& getInstance();

    /**
     * @brief 打开 Toup 相机。
     *
     * @param index 相机的索引号，默认为 0。
     */
    void open(int index=0) override;

    /**
     * @brief 关闭 Toup 相机。
     */
    void close() override;

    /**
     * @brief 捕获来自 Toup 相机的图像。
     */
    ImageData captureImage() override;

    /**
     * @brief 获取相机类型。
     *
     * @return 相机类型的字符串表示。
     */
    std::string getCameraType() const override;

    /**
     * @brief 获取可用相机列表。
     *
     * @return 可用相机的字符串表示列表。
     */
    std::vector<CameraInfo> getAvailableCameras() override;

    /**
     * @brief 获取当前相机可用的分辨率并将其存储在给定的字符串向量中。
     *
     * @param resolutionList 用于存储分辨率的字符串向量引用。
     */
    void getResolution(std::vector<std::string>& res) override;


private:
    CToupCamera(); // 私有构造函数，防止外部实例化
    CToupCamera(const CToupCamera&) = delete; // 禁止拷贝构造
    CToupCamera& operator=(const CToupCamera&) = delete; // 禁止赋值
    void startCamera();
    /**
     * @brief 静态回调函数，用于处理相机事件。
     *
     * @param nEvent 事件的类型。
     * @param pCallbackCtx 回调上下文，通常为指向 CToupCamera 实例的指针。
     */
    static void eventCallBack(unsigned nEvent, void* pCallbackCtx);

    /**
     * @brief 实际的事件处理函数，根据不同的事件类型执行相应操作。
     *
     * @param nEvent 事件的类型，指示发生了什么事件。
     */
    void eventCallBack(unsigned nEvent);
    // Toupcam 相关成员
    HToupcam m_hcam = nullptr; // 相机句柄
    ToupcamDeviceV2 m_curDev{}; // 当前设备
    uint8_t* m_pData = nullptr; // 图像数据指针
    int m_res = 0; // 分辨率
    unsigned m_imgWidth = 0; // 图像宽度
    unsigned m_imgHeight = 0; // 图像高度
    unsigned m_toupCount = 0; // Toup 相机数量
    unsigned m_cameraIndex = 0;
    ToupcamFrameInfoV4* pInfo = nullptr; // 帧信息
    ToupcamDeviceV2 m_arr[TOUPCAM_MAX]{}; // 枚举所有相机
};

#endif // TOUP_CAMERA_H
