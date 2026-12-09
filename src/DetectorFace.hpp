#pragma once
#include <opencv2/core.hpp>
#include <opencv2/objdetect.hpp>
#include <optional>
#include <vector>

class DetectorFace {
public:
    DetectorFace();

    std::vector<cv::Rect> detectar(const cv::Mat& frame);

    std::optional<cv::Rect> maiorFace(const cv::Mat& frame, int xInicio = 0, int xFim = -1);

    static cv::Point centro(const cv::Rect& face);

private:
    cv::CascadeClassifier classificador;
};
