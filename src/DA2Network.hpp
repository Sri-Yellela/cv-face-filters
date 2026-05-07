#pragma once

#include <array>
#include <onnxruntime_cxx_api.h>
#include <opencv2/opencv.hpp>

class DA2Network {
public:
    DA2Network(const char* network_path);
    DA2Network(const char* network_path,
        const char* input_layer_name,
        const char* output_layer_name);
    ~DA2Network();

    int64_t  in_height()   const { return height_; }
    int64_t  in_width()    const { return width_; }
    int64_t  out_height()  const { return out_height_; }
    int64_t  out_width()   const { return out_width_; }

    // prepare and normalize input
    int set_input(const cv::Mat& src, float scale_factor = 1.0f);

    // run and produce a depth map resized to output_size
    int run_network(cv::Mat& dst, const cv::Size& output_size);

private:
    // input/output dims
    int height_ = 0, width_ = 0;
    int out_height_ = 0, out_width_ = 0;

    // network path + layer names
    char network_path_[256];
    char input_names_[256];
    char output_names_[256];

    // ONNX Runtime objects
    Ort::Env           env_{ ORT_LOGGING_LEVEL_WARNING, "DA2" };
    Ort::Session* session_ = nullptr;

    // input tensor storage
    float* input_data = nullptr;
    Ort::Value         input_tensor_{ nullptr };
    std::array<int64_t, 4> input_shape_{ 1,3,0,0 };  // batch, chan, H, W
};
