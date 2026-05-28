// CameraFactory.h
#ifndef CAMERA_FACTORY_H
#define CAMERA_FACTORY_H

#include "ICamera.h"
#include "CUSBCamera.h"
#ifdef ENABLE_TOUPCAM
#include "CToupCamera.h"
#endif

/**
 * @brief CameraFactory 类负责创建相机实例，采用工厂模式和单例模式。
 */
class CameraFactory {
public:
    /**
     * @brief 根据相机类型创建相机实例。
     *
     * @param type 相机类型的字符串 ("USB" 或 "Toup")。
     * @return 指向 ICamera 接口的指针，或 nullptr 如果类型无效。
     */
    static ICamera* createCamera(const std::string& type) {
        if (type == "USB") {
            return &CUSBCamera::getInstance(); // 返回 USB 相机的单例实例
        } else if (type == "Toup") {
    #ifdef ENABLE_TOUPCAM
            return &CToupCamera::getInstance(); // 返回 Toup 相机的单例实例
    #else
            return nullptr;
    #endif
        }
        return nullptr;
    }
};

#endif // CAMERA_FACTORY_H
