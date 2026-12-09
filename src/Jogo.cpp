#include "Jogo.hpp"
#include <iostream>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
#include "Config.hpp"
#include "Sprite.hpp"

namespace {
const char* const NOME_JANELA = "Ping Pong com a Cabeca";
}

Jogo::Jogo(int modo)
    : modo(modo),
      camera(config::CAMERA_INDICE),
      record(config::ARQUIVO_RECORD) {
    raqueteEsq = std::make_unique<RaqueteJogador>(config::RAQUETE_MARGEM);
    double xDir = config::LARGURA - config::RAQUETE_MARGEM - config::RAQUETE_LARGURA;
    if (modo == 1) {
        raqueteDir = std::make_unique<RaqueteCPU>(xDir);
    } else {
        raqueteDir = std::make_unique<RaqueteJogador>(xDir);
    }

    try {
        int diametro = 2 * config::BOLA_RAIO;
        bola.setSprite(std::make_shared<Sprite>(config::PASTA_ASSETS + "/bola.png",
                                                cv::Size(diametro, diametro)));
    } catch (const std::exception& e) {
        std::cerr << "Aviso: " << e.what() << " (usando circulo)\n";
    }
    bola.resetar(-1);
}

bool Jogo::atualizarRaquetes(const cv::Mat& frame) {
    if (modo == 1) {
        faceEsq = detector.maiorFace(frame);
        raqueteEsq->atualizar(faceEsq, bola);
        raqueteDir->atualizar(std::nullopt, bola);
        return faceEsq.has_value();
    }
    faceEsq = detector.maiorFace(frame, 0, config::LARGURA / 2);
    faceDir = detector.maiorFace(frame, config::LARGURA / 2, config::LARGURA);
    raqueteEsq->atualizar(faceEsq, bola);
    raqueteDir->atualizar(faceDir, bola);
    return faceEsq.has_value() && faceDir.has_value();
}

void Jogo::verificarPausa(bool jogadoresDetectados) {
    framesSemFace = jogadoresDetectados ? 0 : framesSemFace + 1;

    if (estado == Estado::Jogando && framesSemFace >= config::FRAMES_SEM_FACE_PARA_PAUSAR) {
        estado = Estado::Pausado;
    } else if (estado == Estado::Pausado && jogadoresDetectados) {
        estado = Estado::Jogando;
    }
}

void Jogo::atualizarBola() {
    bola.mover();
    bola.quicarNasBordas();

    if (bola.getVx() < 0 && raqueteEsq->colideCom(bola)) {
        bola.rebater(*raqueteEsq);
        rebateuNaEsquerda();
    } else if (bola.getVx() > 0 && raqueteDir->colideCom(bola)) {
        bola.rebater(*raqueteDir);
        som.tocar("rebater");
    }

    if (bola.saiuPelaEsquerda()) {
        bolaSaiu(true);
    } else if (bola.saiuPelaDireita()) {
        bolaSaiu(false);
    }
}

void Jogo::rebateuNaEsquerda() {
    som.tocar("rebater");
    if (modo != 1) {
        return;
    }
    placar.somar();
    if (!recordBatido && record.getValor() > 0 && placar.getPontos() > record.getValor()) {
        recordBatido = true;
        som.tocar("record");
    }
}

void Jogo::bolaSaiu(bool pelaEsquerda) {
    if (modo == 1) {
        if (pelaEsquerda) {
            terminarPartida();
        } else {
            som.tocar("ponto");
            bola.resetar(-1);
        }
        return;
    }

    som.tocar("ponto");
    if (pelaEsquerda) {
        placar.somarDireita();
    } else {
        placar.somarEsquerda();
    }
    if (placar.getPontosEsquerda() >= config::PONTOS_PARA_VENCER ||
        placar.getPontosDireita() >= config::PONTOS_PARA_VENCER) {
        terminarPartida();
    } else {
        bola.resetar(pelaEsquerda ? -1 : 1);
    }
}

void Jogo::terminarPartida() {
    estado = Estado::Fim;
    if (modo == 1) {
        record.atualizar(placar.getPontos());
    } else {
        som.tocar("record");
    }
}

void Jogo::reiniciar() {
    placar.zerar();
    recordBatido = false;
    framesSemFace = 0;
    raqueteEsq->centralizar();
    raqueteDir->centralizar();
    bola.resetar(-1);
    estado = Estado::Jogando;
}

void Jogo::desenharFaces(cv::Mat& frame) const {
    if (faceEsq) {
        cv::rectangle(frame, *faceEsq, config::VERDE, 1);
    }
    if (modo == 2 && faceDir) {
        cv::rectangle(frame, *faceDir, config::VERDE, 1);
    }
}

void Jogo::desenharAvisos(cv::Mat& frame) const {
    if (estado == Estado::Jogando) {
        return;
    }
    frame.convertTo(frame, -1, 0.45, 0);

    int meio = config::ALTURA / 2;
    if (estado == Estado::Pausado) {
        Placar::escreverCentralizado(frame, "PROCURANDO JOGADOR...", meio, 1.3, config::AMARELO);
        std::string dica = modo == 1 ? "Fique de frente para a camera"
                                     : "Cada jogador em uma metade da tela";
        Placar::escreverCentralizado(frame, dica, meio + 50, 0.8, config::BRANCO);
        return;
    }

    if (modo == 1) {
        Placar::escreverCentralizado(frame, "FIM DE JOGO", meio - 40, 1.6, config::VERMELHO);
        Placar::escreverCentralizado(frame, "Voce fez " + std::to_string(placar.getPontos()) + " pontos",
                                     meio + 10, 1.0, config::BRANCO);
        if (recordBatido) {
            Placar::escreverCentralizado(frame, "NOVO RECORD!", meio + 55, 1.2, config::AMARELO);
        }
    } else {
        bool esquerdaVenceu = placar.getPontosEsquerda() > placar.getPontosDireita();
        Placar::escreverCentralizado(frame, esquerdaVenceu ? "JOGADOR DA ESQUERDA VENCEU!"
                                                           : "JOGADOR DA DIREITA VENCEU!",
                                     meio - 20, 1.2, config::AMARELO);
    }
    Placar::escreverCentralizado(frame, "ESPACO: jogar de novo   Q: menu", meio + 110, 0.8,
                                 config::BRANCO);
}

void Jogo::desenhar(cv::Mat& frame) const {
    if (modo == 2) {
        for (int y = 0; y < config::ALTURA; y += 30) {
            cv::line(frame, cv::Point(config::LARGURA / 2, y), cv::Point(config::LARGURA / 2, y + 15),
                     config::BRANCO, 2);
        }
    }
    desenharFaces(frame);
    raqueteEsq->desenhar(frame);
    raqueteDir->desenhar(frame);
    bola.desenhar(frame);
    if (modo == 1) {
        placar.desenhar(frame, record.getValor(), recordBatido);
    } else {
        placar.desenharDuplo(frame);
    }
    desenharAvisos(frame);
}

void Jogo::rodar() {
    cv::namedWindow(NOME_JANELA, cv::WINDOW_AUTOSIZE);
    cv::Mat frame;
    while (camera.ler(frame)) {
        bool detectados = atualizarRaquetes(frame);
        verificarPausa(detectados);
        if (estado == Estado::Jogando) {
            atualizarBola();
        }
        desenhar(frame);

        cv::imshow(NOME_JANELA, frame);
        int tecla = cv::waitKey(1) & 0xFF;
        if (tecla == 'q' || tecla == 'Q' || tecla == 27) {
            break;
        }
        if (tecla == ' ' && estado == Estado::Fim) {
            reiniciar();
        }
        if (cv::getWindowProperty(NOME_JANELA, cv::WND_PROP_VISIBLE) < 1) {
            break;
        }
    }
    cv::destroyWindow(NOME_JANELA);
    cv::waitKey(1);
}
