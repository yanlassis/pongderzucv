#pragma once
#include <string>

class Record {
public:
    explicit Record(std::string caminho);

    int getValor() const { return valor; }

    bool atualizar(int pontos);

private:
    int carregar() const;
    void salvar() const;

    std::string caminho;
    int valor;
};
