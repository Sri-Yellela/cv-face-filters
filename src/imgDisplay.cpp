// Name: Sri Yellela
// Date: 01/22/2025
// Purpose: Read an image from a file (or prompt via file dialog), display it in a window,
// and quit when the user presses 'q'.

#include <opencv2/core.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/highgui.hpp>
#include <iostream>
#include <string>
#include <windows.h>
#include <commdlg.h>

// Opens a Win32 file‑open dialog and returns the chosen path (ANSI).
std::string openFileDialog(const char* dialogTitle, const char* filter)
{
    OPENFILENAMEA ofn;
    CHAR szFile[MAX_PATH] = { 0 };

    ZeroMemory(&ofn, sizeof(ofn));
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = nullptr;          // no owner window
    ofn.lpstrFilter = filter;
    ofn.lpstrFile = szFile;
    ofn.nMaxFile = MAX_PATH;
    ofn.lpstrTitle = dialogTitle;
    ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST;

    if (GetOpenFileNameA(&ofn))
        return std::string(szFile);
    else {
        std::cerr << "File selection cancelled or failed.\n";
        std::exit(-1);
    }
}

int main(int argc, char** argv) {
    // --- Determine image path ---
    std::string imagePath;
    if (argc >= 2) {
        imagePath = argv[1];
    }
    else {
        imagePath = openFileDialog(
            "Select image to display",
            "Image Files\0*.jpg;*.png;*.bmp\0All Files\0*.*\0"
        );
    }

    // --- Load the image ---
    cv::Mat img = cv::imread(imagePath, cv::IMREAD_COLOR);
    if (img.empty()) {
        std::cerr << "Error: Could not read image: " << imagePath << std::endl;
        return -1;
    }

    // --- Show the image ---
    const char* windowName = "Image Display";
    cv::namedWindow(windowName, cv::WINDOW_AUTOSIZE);
    cv::imshow(windowName, img);
    std::cout << "Press 'q' to quit." << std::endl;

    // --- Wait for 'q' ---
    for (;;) {
        char key = static_cast<char>(cv::waitKey(10));
        if (key == 'q') {
            break;
        }
    }

    return 0;
}
