// File: da2-video.cpp
// Author: Sri Balaji Yellela
// Purpose: Real-time Depth Map generation using Depth Anything V2 (ONNX model) with webcam feed.

#include <opencv2/opencv.hpp>
#include <iostream>
#include "DA2Network.hpp"  // Wrapper class for Depth Anything V2

int main() {
    // Open webcam
    cv::VideoCapture cap(0, cv::CAP_DSHOW);
    if (!cap.isOpened()) {
        std::cerr << "ERROR: Could not open webcam!" << std::endl;
        return -1;
    }

    // Create Depth Anything network object with model path
    DA2Network depthNet("da2-small.onnx"); // constructor needs the model path

    cv::namedWindow("Webcam Feed", cv::WINDOW_AUTOSIZE);
    cv::namedWindow("Predicted Depth", cv::WINDOW_AUTOSIZE);

    cv::Mat frame, depthImage;
    while (true) {
        cap >> frame;
        if (frame.empty()) {
            std::cerr << "ERROR: Blank frame grabbed!" << std::endl;
            break;
        }

        // Set input and run network properly
        if (depthNet.set_input(frame) == 0) {
            if (depthNet.run_network(depthImage, frame.size()) == 0) {
                cv::imshow("Predicted Depth", depthImage);
            }
            else {
                std::cerr << "Warning: Depth network inference failed!" << std::endl;
            }
        }
        else {
            std::cerr << "Warning: Depth network input set failed!" << std::endl;
        }

        // Also show normal webcam feed
        cv::imshow("Webcam Feed", frame);

        // Handle key input
        char key = static_cast<char>(cv::waitKey(10));
        if (key == 'q') break; // quit
        if (key == 's') {
            // Save depth image
            static int counter = 0;
            std::string filename = "depth_capture_" + std::to_string(counter++) + ".png";
            cv::imwrite(filename, depthImage);
            std::cout << "Saved depth map to: " << filename << std::endl;
        }
    }

    cap.release();
    cv::destroyAllWindows();
    return 0;
}
