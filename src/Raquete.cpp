#include "Raquete.hpp"
#include <algorithm>
#include <cmath>
#include <opencv2/imgproc.hpp>
#include "Bola.hpp"
#include "Config.hpp"

Raquete::Raquete(double x)
    : x(x), y(config::ALTURA / 2.0), largura(config::RAQUETE_LARGURA), altura(config::RAQUETE_ALTURA) {}

void Raquete::limitarNaTela() {
    y = std::clamp(y, altura / 2.0, config::ALTURA - altura / 2.0);
}

void Raquete::desenhar(cv::Mat& frame) const {
    cv::Point p1(static_cast<int>(x), static_cast<int>(topo()));
    cv::Point p2(static_cast<int>(x + largura), static_cast<int>(base()));
    cv::rectangle(frame, p1, p2, config::BRANCO, cv::FILLED);
    cv::rectangle(frame, p1, p2, cor(), 3);
}

void Raquete::centralizar() {
    y = config::ALTURA / 2.0;
}

cv::Scalar RaqueteJogador::cor() const {
    return config::VERDE;
}

cv::Scalar RaqueteCPU::cor() const {
    return config::VERMELHO;
}

bool Raquete::colideCom(const Bola& bola) const {
    double maisProxX = std::clamp(bola.getX(), x, x + largura);
    double maisProxY = std::clamp(bola.getY(), topo(), base());
    double dx = bola.getX() - maisProxX;
    double dy = bola.getY() - maisProxY;
    return dx * dx + dy * dy <= bola.getRaio() * bola.getRaio();
}

void RaqueteJogador::atualizar(const std::optional<cv::Rect>& face, const Bola&) {
    if (!face) {
        return;
    }
    double yAlvo = face->y + face->height / 2.0;
    double diferenca = yAlvo - y;
    double distancia = std::abs(diferenca);

    if (distancia < config::ZONA_MORTA) {
        return;
    }

    double fator = std::min(distancia / config::DISTANCIA_RAPIDA, 1.0);
    double a = config::SUAVIZACAO_MIN + fator * (config::SUAVIZACAO_MAX - config::SUAVIZACAO_MIN);
    y += a * diferenca;
    limitarNaTela();
}

void RaqueteCPU::atualizar(const std::optional<cv::Rect>&, const Bola& bola) {
    double alvo = config::ALTURA / 2.0;
    if (bola.getVx() > 0) {
        alvo = bola.getY();
    }
    double diferenca = alvo - y;
    y += std::clamp(diferenca, -config::CPU_VELOCIDADE_MAX, config::CPU_VELOCIDADE_MAX);
    limitarNaTela();
}
