// YoloA.h
#ifndef YOLOA_H
#define YOLOA_H

#include "ncnn/ncnnModel.h"

class YoloA : public ncnnModel {
public:
    void loadModel(const std::string& modelPath) override;
    ncnn::Mat preprocess(const std::vector<float>& inputData) override;
    std::vector<float> infer(const ncnn::Mat& input) override;
    std::vector<float> postprocess(const ncnn::Mat& output) override;

private:
    ncnn::Net net_;
};

#endif // YOLOA_H
