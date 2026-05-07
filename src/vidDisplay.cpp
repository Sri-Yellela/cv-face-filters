// Name: Sri Yellela
// Date: 01/25/2025

#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/videoio.hpp>
#include <opencv2/imgproc.hpp>
#include <iostream>
#include "filters.h"
#include "faceDetect.h"  // <<-- added for face detection

int main() {
    // --- Open camera device ---
    cv::VideoCapture cap(0, cv::CAP_DSHOW);
    if (!cap.isOpened()) {
        cap.open(0, cv::CAP_ANY);
        if (!cap.isOpened()) {
            std::cerr << "Error: Could not open camera." << std::endl;
            return -1;
        }
    }
    // Query and print frame size
    cv::Size refS(
        static_cast<int>(cap.get(cv::CAP_PROP_FRAME_WIDTH)),
        static_cast<int>(cap.get(cv::CAP_PROP_FRAME_HEIGHT))
    );
    std::cout << "Expected size: " << refS.width << " x " << refS.height << "\n";

    cv::namedWindow("Video", cv::WINDOW_AUTOSIZE);

    cv::Mat frame, displayFrame, tempX, tempY;
    char lastKey = 'o';  // 'o' = original

    for (;;) {
        cap >> frame;
        if (frame.empty()) break;

        // Apply the selected effect
        switch (lastKey) {
        case 'g': // standard greyscale
            greyscale(frame, displayFrame);
            break;
        case 'h': // alternative greyscale
            altGreyscale(frame, displayFrame);
            break;
        case 'j': // sepia
            sepia(frame, displayFrame);
            break;
        case 'x': // Sobel X
            sobelX3x3(frame, tempX);
            cv::convertScaleAbs(tempX, displayFrame);
            break;
        case 'y': // Sobel Y
            sobelY3x3(frame, tempY);
            cv::convertScaleAbs(tempY, displayFrame);
            break;
        case 'm': // gradient magnitude
            sobelX3x3(frame, tempX);
            sobelY3x3(frame, tempY);
            magnitude(tempX, tempY, displayFrame);
            cv::convertScaleAbs(displayFrame, displayFrame);
            break;
        case '1': // naïve 5×5 blur
            blur5x5_1(frame, displayFrame);
            break;
        case '2': // separable 5×5 blur
            blur5x5_2(frame, displayFrame);
            break;
        case 'f': { // face detection
            cv::Mat gray;
            cv::cvtColor(frame, gray, cv::COLOR_BGR2GRAY);
            std::vector<cv::Rect> faces;
            detectFaces(gray, faces);
            displayFrame = frame.clone();
            drawBoxes(displayFrame, faces);
            break;
        }
        default:  // original
            displayFrame = frame;
            break;
        }

        cv::imshow("Video", displayFrame);

        // Handle keypress
        char key = static_cast<char>(cv::waitKey(10));
        if (key == 'q') {
            break;  // quit
        }
        else if (key == 's') {
            // save current frame
            std::string fname = "saved_frame.jpg";
            cv::imwrite(fname, displayFrame);
            std::cout << "Frame saved to: " << fname << std::endl;
        }
        else if (key == 'g' || key == 'h' || key == 'j' ||
            key == 'x' || key == 'y' || key == 'm' ||
            key == '1' || key == '2' || key == 'o' ||
            key == 'f') {  // include 'f' for face detection
            lastKey = key;  // switch effect
        }
    }

    cap.release();
    cv::destroyAllWindows();
    return 0;
}
