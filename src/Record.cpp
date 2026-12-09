#include "Record.hpp"
#include <fstream>
#include <iostream>

Record::Record(std::string caminho) : caminho(std::move(caminho)), valor(carregar()) {}

int Record::carregar() const {
    std::ifstream arquivo(caminho);
    if (!arquivo) {
        return 0;
    }
    int lido = 0;
    if (arquivo >> lido && lido >= 0) {
        return lido;
    }
    return 0;
}

void Record::salvar() const {
    std::ofstream arquivo(caminho);
    if (!arquivo) {
        std::cerr << "Aviso: nao consegui salvar o record em " << caminho << "\n";
        return;
    }
    arquivo << valor << "\n";
}

bool Record::atualizar(int pontos) {
    if (pontos <= valor) {
        return false;
    }
    valor = pontos;
    salvar();
    return true;
}
