
Project 1: Video Special Effects and Depth Estimation


Author: Sri Yellela

Environment:

- Operating System: Windows 10
- IDE: Visual Studio 2022 (Community Edition)
- OpenCV Version: 4.x (installed in C:/OpenCV/install)
- ONNX Runtime Version: 1.17.1 (installed in C:/onnxruntime)
- Build System: CMake + Ninja (Generator: Ninja)

Instructions for Running:

1. Build the project using Visual Studio 2022 and CMake configuration (x64-Debug) with OpenCV linked manually.

2. Executables:
   - imgDisplay.exe : Displays a static image. Press 'q' to quit.
   - vidDisplay.exe : Displays live webcam feed with keypress-activated effects.
   - da2Video.exe    : (Extension, experimental) for Depth Anything V2 depth map estimation (not fully functional due to ONNX API mismatch).

3. Keys in vidDisplay.exe:
   - 'q' : Quit
   - 's' : Save current frame
   - 'g' : Default OpenCV grayscale
   - 'h' : Alternative custom grayscale
   - 'p' : Apply sepia tone filter
   - 'b' : Apply 5x5 separable blur
   - 'x' : Display Sobel X edges
   - 'y' : Display Sobel Y edges
   - 'm' : Display gradient magnitude
   - 'l' : Display blurred and quantized image
   - 'f' : Activate face detection

4. Important Notes:
   - Haarcascade XML (haarcascade_frontalface_alt2.xml) must be placed in the same folder as vidDisplay.exe.
   - Webcam must be connected before launching vidDisplay.exe.
   - ONNX Runtime not fully integrated due to version mismatch — DA2Network is ready but execution skipped.

Extensions Implemented:

- Alternative grayscale mapping.
- Sepia effect (hand-coded from RGB transformation matrix).
- Manual 5x5 Gaussian blur (both naive and separable versions).
- Custom Sobel edge detectors (X and Y) using separable filters.
- Gradient magnitude image combining Sobel X and Y.
- Real-time face detection using Haar cascades.
- Blur + quantize effect for cartoonization.
- (Extension) Integrated Depth Anything V2 ONNX model framework (pending full runtime compatibility).

Acknowledgments:

- OpenCV official tutorials and documentation.
- Course-provided starter files for face detection.
- Depth Anything GitHub repository for ONNX model.


