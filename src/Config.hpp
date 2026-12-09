#pragma once
#include <opencv2/core.hpp>
#include <string>

namespace config {
constexpr int LARGURA = 960;
constexpr int ALTURA = 540;
constexpr int CAMERA_INDICE = 0;

constexpr double ESCALA_DETECCAO = 0.5;

constexpr int RAQUETE_LARGURA = 20;
constexpr int RAQUETE_ALTURA = 120;
constexpr int RAQUETE_MARGEM = 30;
constexpr double SUAVIZACAO_MIN = 0.08;
constexpr double SUAVIZACAO_MAX = 0.5;
constexpr double DISTANCIA_RAPIDA = 120;
constexpr double ZONA_MORTA = 10;
constexpr double CPU_VELOCIDADE_MAX = 6;

constexpr int BOLA_RAIO = 18;
constexpr double BOLA_VEL_INICIAL = 6;
constexpr double BOLA_ACELERACAO = 1.05;
constexpr double BOLA_VEL_MAX = 20;

constexpr int PONTOS_PARA_VENCER = 5;
constexpr int FRAMES_SEM_FACE_PARA_PAUSAR = 15;

const std::string PASTA_ASSETS = ASSETS_DIR;
const std::string ARQUIVO_RECORD = std::string(DADOS_DIR) + "/record.txt";

const cv::Scalar BRANCO(255, 255, 255);
const cv::Scalar VERDE(0, 255, 0);
const cv::Scalar VERMELHO(0, 0, 255);
const cv::Scalar AMARELO(0, 255, 255);
}
