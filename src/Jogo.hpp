#pragma once
#include <memory>
#include <optional>
#include "Bola.hpp"
#include "Camera.hpp"
#include "DetectorFace.hpp"
#include "Placar.hpp"
#include "Raquete.hpp"
#include "Record.hpp"
#include "Som.hpp"

enum class Estado { Jogando, Pausado, Fim };

class Jogo {
public:
    explicit Jogo(int modo);
    void rodar();

private:
    bool atualizarRaquetes(const cv::Mat& frame);
    void verificarPausa(bool jogadoresDetectados);
    void atualizarBola();
    void rebateuNaEsquerda();
    void bolaSaiu(bool pelaEsquerda);
    void terminarPartida();
    void reiniciar();
    void desenhar(cv::Mat& frame) const;
    void desenharFaces(cv::Mat& frame) const;
    void desenharAvisos(cv::Mat& frame) const;

    int modo;
    Camera camera;
    DetectorFace detector;
    Bola bola;
    Placar placar;
    Record record;
    Som som;

    std::unique_ptr<Raquete> raqueteEsq;
    std::unique_ptr<Raquete> raqueteDir;

    std::optional<cv::Rect> faceEsq;
    std::optional<cv::Rect> faceDir;

    Estado estado = Estado::Jogando;
    bool recordBatido = false;
    int framesSemFace = 0;
};
