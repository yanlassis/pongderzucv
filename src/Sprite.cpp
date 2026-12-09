#include "Sprite.hpp"
#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>
#include <stdexcept>

Sprite::Sprite(const std::string& caminho, cv::Size tamanho) {
    imagem = cv::imread(caminho, cv::IMREAD_UNCHANGED);
    if (imagem.empty()) {
        throw std::runtime_error("Nao consegui abrir a imagem: " + caminho);
    }
    if (imagem.channels() != 4) {
        throw std::runtime_error("A imagem precisa ser PNG com transparencia (4 canais): " + caminho);
    }
    if (tamanho.area() > 0) {
        cv::resize(imagem, imagem, tamanho, 0, 0, cv::INTER_AREA);
    }
}

void Sprite::desenhar(cv::Mat& frame, int x, int y) const {
    cv::Rect destino(x, y, imagem.cols, imagem.rows);
    cv::Rect visivel = destino & cv::Rect(0, 0, frame.cols, frame.rows);
    if (visivel.empty()) {
        return;
    }
    cv::Rect origem(visivel.x - x, visivel.y - y, visivel.width, visivel.height);

    for (int i = 0; i < visivel.height; i++) {
        const cv::Vec4b* linhaSprite = imagem.ptr<cv::Vec4b>(origem.y + i);
        cv::Vec3b* linhaFrame = frame.ptr<cv::Vec3b>(visivel.y + i);
        for (int j = 0; j < visivel.width; j++) {
            const cv::Vec4b& p = linhaSprite[origem.x + j];
            cv::Vec3b& f = linhaFrame[visivel.x + j];
            double a = p[3] / 255.0;
            if (a <= 0.0) {
                continue;
            }
            for (int c = 0; c < 3; c++) {
                f[c] = cv::saturate_cast<uchar>(a * p[c] + (1.0 - a) * f[c]);
            }
        }
    }
}

void Sprite::desenharCentralizado(cv::Mat& frame, double cx, double cy) const {
    desenhar(frame, static_cast<int>(cx - imagem.cols / 2.0), static_cast<int>(cy - imagem.rows / 2.0));
}
