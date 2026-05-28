// YoloA.cpp
#include "ncnn/YoloA.h"

void YoloA::loadModel(const std::string& modelPath) {
    net_.load_param((modelPath + ".param").c_str());
    net_.load_model((modelPath + ".bin").c_str());
}

ncnn::Mat YoloA::preprocess(const std::vector<float>& inputData) {
    // return ncnn::Mat::from_float(inputData.data(), 1, inputData.size());
    ncnn::Mat mat;
    return mat;
}

std::vector<float> YoloA::infer(const ncnn::Mat& input) {
    ncnn::Extractor ex = net_.create_extractor();
    ex.input("input", input);

    ncnn::Mat output;
    ex.extract("output", output);
    return postprocess(output);
}

std::vector<float> YoloA::postprocess(const ncnn::Mat& output) {
    std::vector<float> result(output.w);
    memcpy(result.data(), output.data, output.w * sizeof(float));
    return result;
}
