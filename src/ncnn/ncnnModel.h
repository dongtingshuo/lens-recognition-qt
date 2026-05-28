// ncnnModel.h
#ifndef NCNNMODEL_H
#define NCNNMODEL_H

#include <ncnn/net.h> // NCNN 网络头文件
#include <ncnn/gpu.h> // NCNN GPU 支持头文件
#include <string>
#include <vector>

/**
 * @brief ncnnModel 抽象类定义了 NCNN 模型的基本接口。
 *
 * 该接口用于加载模型、预处理输入数据、执行推理和后处理输出结果。
 */
class ncnnModel {
public:
    virtual ~ncnnModel() {} // 虚析构函数，确保派生类可以正确析构

    /**
     * @brief 加载模型文件。
     *
     * @param modelPath 模型文件的路径。
     */
    virtual void loadModel(const std::string& modelPath) = 0;

    /**
     * @brief 预处理输入数据。
     *
     * @param inputData 输入数据的浮点数组。
     * @return 处理后的 ncnn::Mat 对象，作为推理的输入。
     */
    virtual ncnn::Mat preprocess(const std::vector<float>& inputData) = 0;

    /**
     * @brief 执行推理。
     *
     * @param input 预处理后的 ncnn::Mat 输入数据。
     * @return 推理结果的浮点数组。
     */
    virtual std::vector<float> infer(const ncnn::Mat& input) = 0;

    /**
     * @brief 后处理推理结果。
     *
     * @param output 推理结果的 ncnn::Mat 对象。
     * @return 处理后的浮点数组，作为最终输出。
     */
    virtual std::vector<float> postprocess(const ncnn::Mat& output) = 0;
};

#endif // NCNNMODEL_H
