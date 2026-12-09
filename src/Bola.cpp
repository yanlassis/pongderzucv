#include "Bola.hpp"
#include <algorithm>
#include <cmath>
#include <opencv2/imgproc.hpp>
#include "Config.hpp"
#include "Raquete.hpp"
#include "Sprite.hpp"

Bola::Bola() : raio(config::BOLA_RAIO), gerador(std::random_device{}()) {
    resetar();
}

Bola::~Bola() = default;

void Bola::resetar(int direcao) {
    x = config::LARGURA / 2.0;
    y = config::ALTURA / 2.0;
    if (direcao == 0) {
        std::uniform_int_distribution<int> moeda(0, 1);
        direcao = moeda(gerador) ? 1 : -1;
    }
    std::uniform_real_distribution<double> sorteioVy(-4.0, 4.0);
    vx = config::BOLA_VEL_INICIAL * direcao;
    vy = sorteioVy(gerador);
}

void Bola::mover() {
    x += vx;
    y += vy;
}

void Bola::quicarNasBordas() {
    if (y - raio <= 0) {
        y = raio;
        vy = std::abs(vy);
    } else if (y + raio >= config::ALTURA) {
        y = config::ALTURA - raio;
        vy = -std::abs(vy);
    }
}

bool Bola::saiuPelaEsquerda() const {
    return x + raio < 0;
}

bool Bola::saiuPelaDireita() const {
    return x - raio > config::LARGURA;
}

void Bola::rebater(const Raquete& raquete) {
    double centroRaquete = raquete.getX() + raquete.getLargura() / 2.0;
    vx = (x < centroRaquete) ? -std::abs(vx) : std::abs(vx);

    double rel = (y - raquete.getY()) / (raquete.getAltura() / 2.0);
    rel = std::clamp(rel, -1.0, 1.0);
    vy = rel * std::abs(vx);

    if (vx > 0) {
        x = raquete.getX() + raquete.getLargura() + raio;
    } else {
        x = raquete.getX() - raio;
    }
    acelerar();
}

void Bola::acelerar() {
    vx *= config::BOLA_ACELERACAO;
    vy *= config::BOLA_ACELERACAO;
    vx = std::clamp(vx, -config::BOLA_VEL_MAX, config::BOLA_VEL_MAX);
    vy = std::clamp(vy, -config::BOLA_VEL_MAX, config::BOLA_VEL_MAX);
}

void Bola::desenhar(cv::Mat& frame) const {
    if (sprite) {
        sprite->desenharCentralizado(frame, x, y);
        return;
    }
    cv::circle(frame, cv::Point(static_cast<int>(x), static_cast<int>(y)), raio, config::AMARELO, cv::FILLED);
}
