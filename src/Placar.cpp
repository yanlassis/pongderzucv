#include "Placar.hpp"
#include <opencv2/imgproc.hpp>
#include "Config.hpp"

namespace {
const int FONTE = cv::FONT_HERSHEY_SIMPLEX;
const int ESPESSURA = 2;
}

void Placar::somar() { pontos++; }
void Placar::somarEsquerda() { pontosEsquerda++; }
void Placar::somarDireita() { pontosDireita++; }

void Placar::zerar() {
    pontos = 0;
    pontosEsquerda = 0;
    pontosDireita = 0;
}

void Placar::escreverComContorno(cv::Mat& frame, const std::string& texto, cv::Point pos,
                                 double tamanho, const cv::Scalar& cor) {
    cv::putText(frame, texto, pos, FONTE, tamanho, cv::Scalar(0, 0, 0), ESPESSURA + 4, cv::LINE_AA);
    cv::putText(frame, texto, pos, FONTE, tamanho, cor, ESPESSURA, cv::LINE_AA);
}

void Placar::escreverCentralizado(cv::Mat& frame, const std::string& texto, int y, double tamanho,
                                  const cv::Scalar& cor) {
    int baseline = 0;
    cv::Size t = cv::getTextSize(texto, FONTE, tamanho, ESPESSURA, &baseline);
    escreverComContorno(frame, texto, cv::Point((frame.cols - t.width) / 2, y), tamanho, cor);
}

void Placar::desenhar(cv::Mat& frame, int record, bool recordBatido) const {
    escreverComContorno(frame, "Pontos: " + std::to_string(pontos), cv::Point(70, 40), 1.0, config::BRANCO);

    std::string textoRecord = "Record: " + std::to_string(std::max(record, pontos));
    int baseline = 0;
    cv::Size t = cv::getTextSize(textoRecord, FONTE, 1.0, ESPESSURA, &baseline);
    escreverComContorno(frame, textoRecord, cv::Point(frame.cols - t.width - 70, 40), 1.0, config::BRANCO);

    if (recordBatido) {
        escreverCentralizado(frame, "NOVO RECORD!", 90, 1.2, config::AMARELO);
    }
}

void Placar::desenharDuplo(cv::Mat& frame) const {
    std::string texto = std::to_string(pontosEsquerda) + "  x  " + std::to_string(pontosDireita);
    escreverCentralizado(frame, texto, 50, 1.4, config::BRANCO);
}
