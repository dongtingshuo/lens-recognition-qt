// ncnnContext.h
#ifndef NCNNCONTEXT_H
#define NCNNCONTEXT_H

#include "ncnnModel.h" // 引入 ncnnModel 接口

/**
 * @brief ncnnContext 类用于管理 NCNN 模型的上下文。
 *
 * 该类负责设置模型、选择设备（CPU 或 GPU）、加载模型以及执行推理。
 */
class ncnnContext {
public:
    // 设备类型枚举
    enum DeviceType { CPU, GPU };

    /**
     * @brief 设置用于推理的模型。
     *
     * @param model 指向 ncnnModel 接口的指针，代表需要使用的模型。
     */
    void setModel(ncnnModel* model) {
        model_ = model;
    }

    /**
     * @brief 设置计算设备类型（CPU 或 GPU）。
     *
     * @param device 设备类型枚举值。
     */
    void setDevice(DeviceType device) {
        device_ = device;
        if (device_ == GPU) {
            // ncnn::set_cpu_powersave(0); // 关闭 CPU 节能以提高性能
            // ncnn::set_gpu_device(0); // 选择使用的 GPU 设备
        } else {
            // ncnn::set_cpu_powersave(1); // 开启 CPU 节能
        }
    }

    /**
     * @brief 加载指定路径的模型。
     *
     * @param modelPath 模型文件的路径。
     */
    void loadModel(const std::string& modelPath) {
        if (model_) {
            model_->loadModel(modelPath); // 调用模型的加载方法
        }
    }

    /**
     * @brief 执行推理操作。
     *
     * @param inputData 输入数据的浮点数组。
     * @return 推理结果的浮点数组。
     */
    std::vector<float> infer(const std::vector<float>& inputData) {
        if (model_) {
            ncnn::Mat input = model_->preprocess(inputData); // 预处理输入
            return model_->infer(input); // 执行推理并返回结果
        }
        return {}; // 如果模型未设置，返回空结果
    }

private:
    ncnnModel* model_ = nullptr; // 当前使用的模型指针
    DeviceType device_ = CPU; // 当前设置的设备类型，默认为 CPU
};

#endif // NCNNCONTEXT_H
