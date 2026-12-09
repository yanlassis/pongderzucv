#include "Camera.hpp"
#include <opencv2/imgproc.hpp>
#include <stdexcept>
#include <string>
#include "Config.hpp"

#ifdef __linux__
constexpr int BACKEND = cv::CAP_V4L2;
#else
constexpr int BACKEND = cv::CAP_ANY;
#endif

Camera::Camera(int indice) : cap(indice, BACKEND) {
    if (!cap.isOpened()) {
        throw std::runtime_error("Nao consegui abrir a camera " + std::to_string(indice) + ". Tente mudar CAMERA_INDICE no Config.hpp.");
    }
}

Camera::~Camera() {
    cap.release();
}

bool Camera::ler(cv::Mat& frame) {
    cv::Mat bruto;
    if (!cap.read(bruto) || bruto.empty()) {
        return false;
    }
    cv::flip(bruto, bruto, 1);
    cv::resize(bruto, frame, cv::Size(config::LARGURA, config::ALTURA));
    return true;
}
