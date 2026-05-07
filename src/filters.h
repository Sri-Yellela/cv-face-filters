// Name: Sri Yellela
// Date: 01/22/2025
// filters.h
#pragma once
#include <opencv2/core.hpp>

void greyscale(const cv::Mat& src, cv::Mat& dst);
void altGreyscale(const cv::Mat& src, cv::Mat& dst);
void sepia(const cv::Mat& src, cv::Mat& dst);
int  blur5x5_1(const cv::Mat& src, cv::Mat& dst);
int  blur5x5_2(const cv::Mat& src, cv::Mat& dst);
int  sobelX3x3(const cv::Mat& src, cv::Mat& dst);
int  sobelY3x3(const cv::Mat& src, cv::Mat& dst);
int  magnitude(const cv::Mat& sx, const cv::Mat& sy, cv::Mat& dst);
int  blurQuantize(const cv::Mat& src, cv::Mat& dst, int levels);
