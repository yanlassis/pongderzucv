#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio.h"
#include "Som.hpp"
#include <fstream>
#include <iostream>
#include "Config.hpp"

Som::Som() : motor(std::make_unique<ma_engine>()) {
    ok = (ma_engine_init(nullptr, motor.get()) == MA_SUCCESS);
    if (!ok) {
        std::cerr << "Aviso: nao consegui iniciar o audio. O jogo vai rodar sem som.\n";
    }

    for (const char* evento : {"rebater", "ponto", "record"}) {
        std::string caminho = config::PASTA_ASSETS + "/" + evento + ".wav";
        std::ifstream teste(caminho);
        if (teste) {
            arquivos[evento] = caminho;
        } else {
            std::cerr << "Aviso: som nao encontrado: " << caminho << "\n";
        }
    }
}

Som::~Som() {
    if (ok) {
        ma_engine_uninit(motor.get());
    }
}

void Som::tocar(const std::string& evento) {
    if (!ok) {
        return;
    }
    auto it = arquivos.find(evento);
    if (it == arquivos.end()) {
        return;
    }
    ma_engine_play_sound(motor.get(), it->second.c_str(), nullptr);
}
