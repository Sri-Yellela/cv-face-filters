#include <cstdio>
#include <cstdlib>
#include <opencv2/opencv.hpp>
#include "DA2Network.hpp"

int main(int argc, char** argv) {
    if (argc < 2) {
        std::fprintf(stderr, "Usage: %s <image-file>\n", argv[0]);
        return -1;
    }
    cv::Mat src = cv::imread(argv[1]);
    if (src.empty()) {
        std::fprintf(stderr, "Failed to read %s\n", argv[1]);
        return -1;
    }

    // load model, apply network
    DA2Network da_net("model_fp16.onnx");
    float scale = 512.0f / std::min(src.rows, src.cols);
    scale = std::min(scale, 1.0f);

    da_net.set_input(src, scale);

    cv::Mat depth, depth_vis;
    da_net.run_network(depth, src.size());
    cv::applyColorMap(depth, depth_vis, cv::COLORMAP_INFERNO);

    cv::imshow("source", src);
    cv::imshow("depth", depth_vis);
    cv::waitKey();
    return 0;
}
