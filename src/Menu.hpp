#pragma once

class Menu {
public:
    void executar();

private:
    void mostrar() const;
    int lerOpcao() const;
};
