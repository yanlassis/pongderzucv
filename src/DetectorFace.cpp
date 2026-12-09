#include "DetectorFace.hpp"
#include <algorithm>
#include <opencv2/imgproc.hpp>
#include <stdexcept>
#include "Config.hpp"

DetectorFace::DetectorFace() {
    const std::string caminho = config::PASTA_ASSETS + "/haarcascade_frontalface_default.xml";
    if (!classificador.load(caminho)) {
        throw std::runtime_error("Nao consegui carregar o detector de face: " + caminho);
    }
}

std::vector<cv::Rect> DetectorFace::detectar(const cv::Mat& frame) {
    std::vector<cv::Rect> faces;
    if (frame.empty()) {
        return faces;
    }

    cv::Mat pequeno;
    cv::resize(frame, pequeno, cv::Size(), config::ESCALA_DETECCAO, config::ESCALA_DETECCAO);

    cv::Mat cinza;
    cv::cvtColor(pequeno, cinza, cv::COLOR_BGR2GRAY);
    cv::equalizeHist(cinza, cinza);

    classificador.detectMultiScale(cinza, faces, 1.1, 5, 0, cv::Size(40, 40));

    for (cv::Rect& f : faces) {
        f.x = static_cast<int>(f.x / config::ESCALA_DETECCAO);
        f.y = static_cast<int>(f.y / config::ESCALA_DETECCAO);
        f.width = static_cast<int>(f.width / config::ESCALA_DETECCAO);
        f.height = static_cast<int>(f.height / config::ESCALA_DETECCAO);
    }
    return faces;
}

std::optional<cv::Rect> DetectorFace::maiorFace(const cv::Mat& frame, int xInicio, int xFim) {
    if (xFim < 0 || xFim > frame.cols) {
        xFim = frame.cols;
    }
    xInicio = std::max(0, xInicio);
    if (xInicio >= xFim) {
        return std::nullopt;
    }

    cv::Mat faixa = frame(cv::Range::all(), cv::Range(xInicio, xFim));
    std::vector<cv::Rect> faces = detectar(faixa);
    if (faces.empty()) {
        return std::nullopt;
    }

    cv::Rect maior = faces[0];
    for (const cv::Rect& f : faces) {
        if (f.area() > maior.area()) {
            maior = f;
        }
    }
    maior.x += xInicio;
    return maior;
}

cv::Point DetectorFace::centro(const cv::Rect& face) {
    return cv::Point(face.x + face.width / 2, face.y + face.height / 2);
}
