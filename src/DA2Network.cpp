#include "DA2Network.hpp"
#include <cstring>
#include <filesystem> 
#define _CRT_SECURE_NO_WARNINGS

DA2Network::DA2Network(const char* np)
{
    std::strncpy(network_path_, np, 255);
    std::strncpy(input_names_, "pixel_values", 255);
    std::strncpy(output_names_, "predicted_depth", 255);

    Ort::SessionOptions opts;
    opts.SetGraphOptimizationLevel(ORT_ENABLE_EXTENDED);
    // convert narrow path to wide (UTF-16) so Ort::Session can find it on Windows:
    std::wstring wpath = std::filesystem::path(network_path_).wstring();
    session_ = new Ort::Session(env_, wpath.c_str(), opts);
}


DA2Network::DA2Network(const char* np,
    const char* inl,
    const char* outl)
{
    std::strncpy(network_path_, np, 255);
    std::strncpy(input_names_, inl, 255);
    std::strncpy(output_names_, outl, 255);

    Ort::SessionOptions opts;
    opts.SetGraphOptimizationLevel(ORT_ENABLE_EXTENDED);
    std::wstring wpath = std::filesystem::path(network_path_).wstring();
    session_ = new Ort::Session(env_, wpath.c_str(), opts);
}


DA2Network::~DA2Network()
{
    delete[] input_data;
    delete session_;
}

int DA2Network::set_input(const cv::Mat& src, float scale_factor)
{
    cv::Mat tmp = src;
    if (scale_factor != 1.0f)
        cv::resize(src, tmp, {}, scale_factor, scale_factor);

    if (tmp.rows != height_ || tmp.cols != width_) {
        height_ = tmp.rows; width_ = tmp.cols;
        input_shape_[2] = height_;
        input_shape_[3] = width_;
        delete[] input_data;
        input_data = new float[height_ * width_ * 3];

        auto mem_info = Ort::MemoryInfo::CreateCpu(OrtDeviceAllocator, OrtMemTypeCPU);
        input_tensor_ = Ort::Value::CreateTensor<float>(
            mem_info, input_data,
            height_ * width_ * 3,
            input_shape_.data(), input_shape_.size()
        );
    }

    const int image_size = height_ * width_;
    for (int i = 0; i < height_; ++i) {
        const auto ptr = tmp.ptr<cv::Vec3b>(i);
        auto fR = input_data + i * width_;
        auto fG = input_data + image_size + i * width_;
        auto fB = input_data + image_size * 2 + i * width_;
        for (int j = 0; j < width_; ++j) {
            fR[j] = ((ptr[j][2] / 255.0f) - 0.485f) / 0.229f;
            fG[j] = ((ptr[j][1] / 255.0f) - 0.456f) / 0.224f;
            fB[j] = ((ptr[j][0] / 255.0f) - 0.406f) / 0.225f;
        }
    }
    return 0;
}

int DA2Network::run_network(cv::Mat& dst, const cv::Size& outSz)
{
    Ort::RunOptions run_opts;
    const char* inNames[] = { input_names_ };
    const char* outNames[] = { output_names_ };
    auto outputs = session_->Run(run_opts,
        inNames, &input_tensor_, 1,
        outNames, 1);

    auto info = outputs[0].GetTensorTypeAndShapeInfo();
    out_height_ = info.GetShape()[1];
    out_width_ = info.GetShape()[2];

    const float* T = outputs[0].GetTensorData<float>();
    cv::Mat tmp(out_height_, out_width_, CV_8UC1);
    float minv = 1e6f, maxv = -1e6f;
    for (int i = 0, N = out_height_ * out_width_; i < N; ++i) {
        minv = std::min(minv, T[i]);
        maxv = std::max(maxv, T[i]);
    }

    for (int i = 0, k = 0; i < out_height_; ++i) {
        auto row = tmp.ptr<uchar>(i);
        for (int j = 0; j < out_width_; ++j, ++k) {
            float v = 255.0f * (T[k] - minv) / (maxv - minv);
            row[j] = uchar(std::clamp(v, 0.0f, 255.0f));
        }
    }

    cv::resize(tmp, dst, outSz);
    return 0;
}
