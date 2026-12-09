#pragma once
#include <opencv2/core.hpp>
#include <opencv2/videoio.hpp>

class Camera {
public:
    explicit Camera(int indice);
    ~Camera();
    bool ler(cv::Mat& frame);

private:
    cv::VideoCapture cap;
};
