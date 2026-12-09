#pragma once
#include <memory>
#include <opencv2/core.hpp>
#include <random>

class Raquete;
class Sprite;

class Bola {
public:
    Bola();
    ~Bola();

    void resetar(int direcao = 0);
    void mover();
    void quicarNasBordas();
    bool saiuPelaEsquerda() const;
    bool saiuPelaDireita() const;
    void rebater(const Raquete& raquete);
    void acelerar();
    void desenhar(cv::Mat& frame) const;

    void setSprite(std::shared_ptr<Sprite> s) { sprite = std::move(s); }

    double getX() const { return x; }
    double getY() const { return y; }
    double getVx() const { return vx; }
    double getVy() const { return vy; }
    int getRaio() const { return raio; }

private:
    double x = 0, y = 0;
    double vx = 0, vy = 0;
    int raio;
    std::shared_ptr<Sprite> sprite;
    std::mt19937 gerador;
};
