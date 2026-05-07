cmake_minimum_required(VERSION 3.10)
project(FaceFilters LANGUAGES CXX)

# ——————————————————————————————————————————
# Use C++17
# ——————————————————————————————————————————
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ——————————————————————————————————————————
# Locate OpenCV (OpenCV_DIR set via CMakeSettings.json)
# ——————————————————————————————————————————
find_package(OpenCV REQUIRED
    core imgcodecs highgui videoio imgproc objdetect dnn
)
message(STATUS "Found OpenCV ${OpenCV_VERSION} in ${OpenCV_DIR}")
message(STATUS "  includes: ${OpenCV_INCLUDE_DIRS}")
message(STATUS "  libs:     ${OpenCV_LIBS}")

include_directories(${OpenCV_INCLUDE_DIRS})

# ——————————————————————————————————————————
# Locate ONNX Runtime
# ——————————————————————————————————————————
# Hardcoded ONNX Runtime install path
set(ONNXRUNTIME_DIR "C:/onnxruntime" CACHE PATH "Root of your ONNX Runtime install")

if(NOT EXISTS "${ONNXRUNTIME_DIR}/include/onnxruntime_cxx_api.h")
  message(FATAL_ERROR "ONNX Runtime headers not found in ${ONNXRUNTIME_DIR}/include")
endif()

set(ONNXRUNTIME_LIB_PATH "${ONNXRUNTIME_DIR}/lib")
if(NOT EXISTS "${ONNXRUNTIME_LIB_PATH}/onnxruntime.lib")
  message(FATAL_ERROR "ONNX Runtime library not found in ${ONNXRUNTIME_LIB_PATH}")
endif()

add_library(onnxruntime_lib STATIC IMPORTED)
set_target_properties(onnxruntime_lib PROPERTIES
  IMPORTED_LOCATION "${ONNXRUNTIME_LIB_PATH}/onnxruntime.lib"
  INTERFACE_INCLUDE_DIRECTORIES "${ONNXRUNTIME_DIR}/include"
)

message(STATUS "  ONNXRT include: ${ONNXRUNTIME_DIR}/include")
message(STATUS "  ONNXRT lib:     ${ONNXRUNTIME_LIB_PATH}/onnxruntime.lib")


# ——————————————————————————————————————————
# imgDisplay
# ——————————————————————————————————————————
add_executable(imgDisplay
    src/imgDisplay.cpp
)
target_link_libraries(imgDisplay PRIVATE ${OpenCV_LIBS})

# ——————————————————————————————————————————
# vidDisplay + filters + faceDetect
# ——————————————————————————————————————————
add_executable(vidDisplay
    src/vidDisplay.cpp
    src/filters.cpp
    src/faceDetect.cpp
)
target_link_libraries(vidDisplay PRIVATE ${OpenCV_LIBS})

# ——————————————————————————————————————————
# DA2 examples
# ——————————————————————————————————————————
add_executable(da2Example
    src/da2-image.cpp
    src/DA2Network.cpp
)
target_link_libraries(da2Example PRIVATE
    ${OpenCV_LIBS}
    onnxruntime_lib
)
target_include_directories(da2Example PRIVATE src)

add_executable(da2Video
    src/da2-video.cpp
    src/DA2Network.cpp
)
target_link_libraries(da2Video PRIVATE
    ${OpenCV_LIBS}
    onnxruntime_lib
)
target_include_directories(da2Video PRIVATE src)
