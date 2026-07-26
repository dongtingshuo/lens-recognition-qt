#include "CToupCamera.h"
#include <sstream>

#ifndef E_PENDING
#define E_PENDING ((HRESULT)0x8000000a)
#endif
/**
 * @brief 将 wchar_t 数组转换为 std::string。
 *
 * @param wstr 宽字符数组。
 * @return 转换后的 std::string。
 */
#if defined(_WIN32)
static std::string toString(const wchar_t* wstr) {
    if (!wstr) {
        throw std::invalid_argument("Input wide character string is null.");
    }

    std::wstring wide_string(wstr);
    std::string narrow_string(wide_string.begin(), wide_string.end());
    return narrow_string;
}
#else
static std::string toString(const char* str) {
    return str ? std::string(str) : std::string();
}
#endif


/**
 * @brief 获取 CToupCamera 的单例实例。
 *
 * @return CToupCamera 的唯一实例。
 */
CToupCamera& CToupCamera::getInstance() {
    static CToupCamera instance; // 懒汉式单例

    return instance;
}

/**
 * @brief 打开 Toup 相机。
 *
 * @param index 相机的索引号，默认为 0。
 */
void CToupCamera::open(int index) {
    if (index < 0 || index >= m_toupCount) {
        spdlog::error("Invalid camera index: {}", index);
        return;
    }
    m_curDev = m_arr[index];  // 使用传递的索引获取当前设备
    m_hcam = Toupcam_Open(m_curDev.id); // 打开相机
    if(m_hcam){
        unsigned resolutionIndex = 0;
        Toupcam_get_eSize(m_hcam, &resolutionIndex);
        m_res = static_cast<int>(resolutionIndex);
        m_imgWidth = m_curDev.model->res[m_res].width;
        m_imgHeight = m_curDev.model->res[m_res].height;
        //初始化Toup设置
        // Standardize camera output on OpenCV's BGR byte order.
        Toupcam_put_Option(m_hcam, TOUPCAM_OPTION_BYTEORDER, 1);
        //自动曝光 0:不启用,1:连续模式,2:单次模式
        Toupcam_put_AutoExpoEnable(m_hcam, 1);
        startCamera();
        spdlog::info("Open Toup Success for camera index: {}", index);

    } else {
        spdlog::error("Failed to open Toup camera at index: {}", index);
    }
}

/**
 * @brief 关闭 Toup 相机。
 */
void CToupCamera::close() {
    if (m_hcam) {
        Toupcam_Close(m_hcam);
        m_hcam = nullptr;
    }
    if (m_pData) {
        delete[] m_pData;
        m_pData = nullptr;
    }
    delete pInfo;
    pInfo = nullptr;
    spdlog::info("Toup camera closed.");
}

/**
 * @brief 捕获来自 Toup 相机的图像。
 *
 * @return 包含图像数据的变体，可以是 uint8_t* 或 cv::Mat，捕获失败则返回 nullptr。
 */
ImageData CToupCamera::captureImage() {
    spdlog::info("Capturing image from Toup camera.");

    if (!m_hcam || !m_pData || !pInfo) {
        spdlog::error("Cannot capture: ToupCam is not open.");
        return nullptr;
    }

    // Toupcam_PullImageV4(HToupcam h, void* pImageData, int bStill, int bits, int rowPitch, ToupcamFrameInfoV4* pInfo);
    HRESULT hr  = Toupcam_PullImageV4(m_hcam, m_pData, 0, 24, -1, pInfo);
    // Toupcam_PullImageV2(HToupcam h, void* pImageData, int bits, ToupcamFrameInfoV2* pInfo);
    // HRESULT hr  = Toupcam_PullImageV2(m_hcam, m_pData, 24, pInfo);

    if (SUCCEEDED(hr)) {
        spdlog::info("Image captured successfully.");
        // 将 uint8_t* 转换为 cv::Mat
        cv::Mat image(pInfo->v3.height, pInfo->v3.width, CV_8UC3, m_pData);
        return image.clone();
    } else if(hr == E_PENDING){
        spdlog::debug("No image data available yet (HRESULT: {}).", hr);
    }else {
        spdlog::error("Image capture failed. HRESULT: {}", hr);
    }
    return nullptr;
}

/**
 * @brief 获取相机类型。
 *
 * @return 相机类型的字符串表示。
 */
std::string CToupCamera::getCameraType() const {
    return "Toup";
}


/**
 * @brief 获取可用相机列表。
 *
 * @return 可用相机的字符串表示列表。
 */
std::vector<CameraInfo> CToupCamera::getAvailableCameras() {
    std::vector<CameraInfo> cameraList;
    m_toupCount = Toupcam_EnumV2(m_arr); // 枚举可用相机

    for (int i = 0; i < m_toupCount; ++i) {
        // 将相机 ID 和显示名称添加到列表
        std::string displayName = toString(m_arr[i].displayname);
        std::string id = toString(m_arr[i].id);
        std::cout << id << ":" << displayName;
        cameraList.emplace_back(CameraInfo{id, displayName});
    }
    return cameraList; // 返回可用相机的列表
}

/**
 * @brief CToupCamera 构造函数。
 */
CToupCamera::CToupCamera() {

}

void CToupCamera::startCamera(){
    if (m_pData) {
        delete[] m_pData;
        m_pData = nullptr;
    }
    delete pInfo;
    pInfo = nullptr;
    //启动相机
    if (SUCCEEDED(Toupcam_StartPullModeWithCallback(m_hcam, eventCallBack, this))) {
        m_pData = new unsigned char[TDIBWIDTHBYTES(m_imgWidth * 24) * m_imgHeight];
        pInfo = new ToupcamFrameInfoV4{};
        spdlog::info("Open Toup Success!");

    } else {
        this->close();
    }
}

void CToupCamera::eventCallBack(unsigned int nEvent, void *pCallbackCtx)
{
    // 将传入的上下文指针转换为 CToupCamera 实例
    CToupCamera* pThis = reinterpret_cast<CToupCamera*>(pCallbackCtx);
    // 调用实例的非静态 eventCallBack 方法进行具体事件处理
    pThis->eventCallBack(nEvent);
    spdlog::info("Received event: {}", nEvent);
}

void CToupCamera::eventCallBack(unsigned int nEvent)
{
    // 根据事件类型执行不同的逻辑
    if (TOUPCAM_EVENT_IMAGE == nEvent) {
        // 处理图像事件的逻辑
        // this->captureImage();
    } else if (TOUPCAM_EVENT_DISCONNECTED == nEvent) {
        // 处理相机断开连接的情况
        spdlog::error("Camera disconnected."); // 记录错误信息
    } else if (TOUPCAM_EVENT_STILLIMAGE == nEvent) {
        // 处理静态图像事件
        // pThis->handleImageStill(); // 如果有处理静态图像的函数，可以在此调用

        spdlog::info("Still image event received."); // 记录静态图像事件接收信息
    }
}


/**
 * @brief 获取当前相机可用的分辨率并将其存储在给定的字符串向量中。
 *
 * @param resolutionList 用于存储分辨率的字符串向量引用。
 */
void CToupCamera::getResolution(std::vector<std::string>& resolutionList) {
    // 检查当前设备的模型是否有效
    if (!m_curDev.model) {
        spdlog::error("Current device model is null.");
        return;
    }

    unsigned int resolutionCount = m_curDev.model->preview; // 获取可用分辨率的数量


    for (unsigned int i = 0; i < resolutionCount; ++i) {
        std::ostringstream oss; // 创建字符串流
        // 拼接宽度和高度
        oss << m_curDev.model->res[i].width << "*" << m_curDev.model->res[i].height;
        resolutionList.push_back(oss.str());
    }
}
