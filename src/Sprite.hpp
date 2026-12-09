#pragma once
#include <opencv2/core.hpp>
#include <string>

class Sprite {
public:
    explicit Sprite(const std::string& caminho, cv::Size tamanho = cv::Size());

    void desenhar(cv::Mat& frame, int x, int y) const;
    void desenharCentralizado(cv::Mat& frame, double cx, double cy) const;

private:
    cv::Mat imagem;
};
