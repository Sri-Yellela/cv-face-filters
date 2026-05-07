// Name: Sri Yellela
// Date: 01/25/2025

#include <opencv2/core.hpp>
#include <opencv2/imgproc.hpp>
#include <cmath>
#include <algorithm>
#include <numeric>

// Standard greyscale
void greyscale(const cv::Mat& src, cv::Mat& dst) {
    cv::cvtColor(src, dst, cv::COLOR_BGR2GRAY);
    cv::cvtColor(dst, dst, cv::COLOR_GRAY2BGR);
}

// Alternative greyscale (invert red channel)
void altGreyscale(const cv::Mat& src, cv::Mat& dst) {
    dst = src.clone();
    for (int y = 0; y < src.rows; ++y) {
        for (int x = 0; x < src.cols; ++x) {
            cv::Vec3b p = src.at<cv::Vec3b>(y, x);
            uchar inv = 255 - p[2];
            dst.at<cv::Vec3b>(y, x) = cv::Vec3b(inv, inv, inv);
        }
    }
}

// Sepia tone
void sepia(const cv::Mat& src, cv::Mat& dst) {
    dst.create(src.size(), src.type());
    for (int y = 0; y < src.rows; ++y) {
        for (int x = 0; x < src.cols; ++x) {
            cv::Vec3b p = src.at<cv::Vec3b>(y, x);
            float B = p[0], G = p[1], R = p[2];
            uchar b = cv::saturate_cast<uchar>(0.272f * R + 0.534f * G + 0.131f * B);
            uchar g = cv::saturate_cast<uchar>(0.349f * R + 0.686f * G + 0.168f * B);
            uchar r = cv::saturate_cast<uchar>(0.393f * R + 0.769f * G + 0.189f * B);
            dst.at<cv::Vec3b>(y, x) = cv::Vec3b(b, g, r);
        }
    }
}

// 5×5 naïve blur
int blur5x5_1(const cv::Mat& src, cv::Mat& dst) {
    static int k[5][5] = {
        {1,2,4,2,1},
        {2,4,8,4,2},
        {4,8,16,8,4},
        {2,4,8,4,2},
        {1,2,4,2,1}
    };
    int sumK = 0;
    for (int i=0; i<5; ++i)
      for (int j=0; j<5; ++j)
        sumK += k[i][j];
    dst = src.clone();
    for (int y=2; y<src.rows-2; ++y) {
        for (int x=2; x<src.cols-2; ++x) {
            int bb=0,gg=0,rr=0;
            for (int dy=-2; dy<=2; ++dy)
             for (int dx=-2; dx<=2; ++dx) {
                cv::Vec3b p = src.at<cv::Vec3b>(y+dy, x+dx);
                int kv = k[dy+2][dx+2];
                bb += p[0]*kv; gg += p[1]*kv; rr += p[2]*kv;
             }
            dst.at<cv::Vec3b>(y,x) = cv::Vec3b(bb/sumK, gg/sumK, rr/sumK);
        }
    }
    return 0;
}

// Separable 5×5 blur
int blur5x5_2(const cv::Mat& src, cv::Mat& dst) {
    static int k1[5] = {1,2,4,2,1};
    int sumK = std::accumulate(k1, k1+5, 0);
    cv::Mat tmp = src.clone();
    // vertical pass
    for (int y=2; y<src.rows-2; ++y) {
        for (int x=0; x<src.cols; ++x) {
            int bb=0,gg=0,rr=0;
            for (int dy=-2; dy<=2; ++dy) {
                cv::Vec3b p = src.at<cv::Vec3b>(y+dy, x);
                bb += p[0]*k1[dy+2];
                gg += p[1]*k1[dy+2];
                rr += p[2]*k1[dy+2];
            }
            tmp.at<cv::Vec3b>(y,x) = cv::Vec3b(bb/sumK, gg/sumK, rr/sumK);
        }
    }
    // horizontal pass
    dst = tmp.clone();
    for (int y=0; y<src.rows; ++y) {
        for (int x=2; x<src.cols-2; ++x) {
            int bb=0,gg=0,rr=0;
            for (int dx=-2; dx<=2; ++dx) {
                cv::Vec3b p = tmp.at<cv::Vec3b>(y, x+dx);
                bb += p[0]*k1[dx+2];
                gg += p[1]*k1[dx+2];
                rr += p[2]*k1[dx+2];
            }
            dst.at<cv::Vec3b>(y,x) = cv::Vec3b(bb/sumK, gg/sumK, rr/sumK);
        }
    }
    return 0;
}

// Sobel X/Y
int sobelX3x3(const cv::Mat& src, cv::Mat& dst) {
    cv::Mat kx = (cv::Mat_<float>(1,3)<<-1,0,1);
    cv::filter2D(src, dst, CV_16S, kx);
    return 0;
}
int sobelY3x3(const cv::Mat& src, cv::Mat& dst) {
    cv::Mat ky = (cv::Mat_<float>(3,1)<< 1,0,-1);
    cv::filter2D(src, dst, CV_16S, ky);
    return 0;
}

// Gradient magnitude
int magnitude(const cv::Mat& sx, const cv::Mat& sy, cv::Mat& dst) {
    cv::Mat fx, fy;
    sx.convertTo(fx, CV_32F);
    sy.convertTo(fy, CV_32F);
    cv::Mat mag;
    cv::magnitude(fx, fy, mag);
    double mn, mx;
    cv::minMaxLoc(mag, &mn, &mx);
    mag.convertTo(dst, CV_8UC3, 255.0/(mx-mn), -mn*255.0/(mx-mn));
    return 0;
}

// Blur + quantize
int blurQuantize(const cv::Mat& src, cv::Mat& dst, int levels) {
    cv::GaussianBlur(src, dst, cv::Size(5,5), 0);
    double scale = 255.0/levels;
    dst.forEach<cv::Vec3b>([scale](cv::Vec3b &p, const int*) {
      for (int c=0; c<3; ++c)
        p[c] = cv::saturate_cast<uchar>((p[c]/scale)*scale);
    });
    return 0;
}
