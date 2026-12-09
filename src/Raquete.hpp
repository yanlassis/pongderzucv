#pragma once
#include <opencv2/core.hpp>
#include <optional>

class Bola;

class Raquete {
public:
    explicit Raquete(double x);
    virtual ~Raquete() = default;

    virtual void atualizar(const std::optional<cv::Rect>& face, const Bola& bola) = 0;
    virtual cv::Scalar cor() const = 0;

    void desenhar(cv::Mat& frame) const;
    bool colideCom(const Bola& bola) const;
    void centralizar();

    double getX() const { return x; }
    double getY() const { return y; }
    double topo() const { return y - altura / 2.0; }
    double base() const { return y + altura / 2.0; }
    int getLargura() const { return largura; }
    int getAltura() const { return altura; }

protected:
    void limitarNaTela();

    double x;
    double y;
    int largura;
    int altura;
};

class RaqueteJogador : public Raquete {
public:
    using Raquete::Raquete;
    void atualizar(const std::optional<cv::Rect>& face, const Bola& bola) override;
    cv::Scalar cor() const override;
};

class RaqueteCPU : public Raquete {
public:
    using Raquete::Raquete;
    void atualizar(const std::optional<cv::Rect>& face, const Bola& bola) override;
    cv::Scalar cor() const override;
};
