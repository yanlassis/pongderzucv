#pragma once
#include <opencv2/core.hpp>
#include <string>

class Placar {
public:
    void somar();
    int getPontos() const { return pontos; }

    void somarEsquerda();
    void somarDireita();
    int getPontosEsquerda() const { return pontosEsquerda; }
    int getPontosDireita() const { return pontosDireita; }

    void zerar();

    void desenhar(cv::Mat& frame, int record, bool recordBatido) const;
    void desenharDuplo(cv::Mat& frame) const;

    static void escreverCentralizado(cv::Mat& frame, const std::string& texto, int y,
                                     double tamanho, const cv::Scalar& cor);

private:
    static void escreverComContorno(cv::Mat& frame, const std::string& texto, cv::Point pos,
                                    double tamanho, const cv::Scalar& cor);

    int pontos = 0;
    int pontosEsquerda = 0;
    int pontosDireita = 0;
};
