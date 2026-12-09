#include "Menu.hpp"
#include <iostream>
#include <limits>
#include "Config.hpp"
#include "Jogo.hpp"
#include "Record.hpp"

void Menu::mostrar() const {
    std::cout << "\n"
              << "=================================\n"
              << "     PING PONG COM A CABECA\n"
              << "=================================\n"
              << "  1 - Jogar contra o computador\n"
              << "  2 - Dois jogadores\n"
              << "  3 - Ver record\n"
              << "  0 - Sair\n"
              << "=================================\n";
}

int Menu::lerOpcao() const {
    while (true) {
        std::cout << "Escolha: " << std::flush;
        int opcao;
        if (std::cin >> opcao) {
            if (opcao >= 0 && opcao <= 3) {
                return opcao;
            }
            std::cout << "Opcao invalida. Digite 0, 1, 2 ou 3.\n";
            continue;
        }
        if (std::cin.eof()) {
            return 0;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Digite um numero.\n";
    }
}

void Menu::executar() {
    while (true) {
        mostrar();
        int opcao = lerOpcao();
        if (opcao == 0) {
            std::cout << "Ate mais!\n";
            break;
        }
        try {
            if (opcao == 1) {
                std::cout << "Mexa a cabeca para cima e para baixo. Q ou ESC volta ao menu.\n";
                Jogo(1).rodar();
            } else if (opcao == 2) {
                std::cout << "Cada jogador em uma metade da tela. Q ou ESC volta ao menu.\n";
                Jogo(2).rodar();
            } else if (opcao == 3) {
                std::cout << "Record: " << Record(config::ARQUIVO_RECORD).getValor() << " pontos\n";
            }
        } catch (const std::exception& e) {
            std::cerr << "Erro: " << e.what() << "\n";
        }
    }
}
