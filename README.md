# 🏓 Pong com a Cabeça

Alunos: Yan Lemos e Eduardo Travassos

Jogo de ping pong em que a raquete é controlada pelo **movimento da cabeça**, detectado pela webcam com **OpenCV**.
Feito em **C++17** para a disciplina de Linguagem de Programação I (2026.2).

## Modos de jogo

| Modo | Como funciona |
|---|---|
| **1 jogador** | Você contra o computador. Cada rebatida vale 1 ponto, e o jogo acaba quando a bola passa por você. O recorde fica salvo em arquivo. |
| **2 jogadores** | Cada pessoa fica em uma metade da câmera e controla uma raquete. Vence quem fizer 5 pontos primeiro. |

## Controles

| Ação | Comando |
|---|---|
| Mover a raquete | Mexer a cabeça para cima e para baixo |
| Jogar de novo (após o fim) | `ESPAÇO` |
| Voltar ao menu | `Q` ou `ESC` |
| Sair do programa | Opção `0` no menu |

## Como compilar e rodar

**Dependências (Ubuntu/Debian):**

```bash
sudo apt install -y g++ cmake libopencv-dev
```

**Compilar e executar:**

```bash
cmake -S . -B build
cmake --build build -j
./build/pingpong
```

> Se a câmera não abrir, troque `CAMERA_INDICE` em [`src/Config.hpp`](src/Config.hpp) para `1`.

## Especificações atendidas

| # | Especificação | Onde está |
|---|---|---|
| 1 | Diagrama UML de classes | [`docs/UML.md`](docs/UML.md) |
| 2 | Uso de bastante métodos | ~75 métodos em 11 classes (`src/*.hpp`) |
| 3 | Roda até o usuário sair, com menu | `Menu::executar()` em [`src/Menu.cpp`](src/Menu.cpp) |
| 4 | Pontuação, recorde na tela, aviso de recorde batido e recorde salvo em arquivo | [`src/Placar.cpp`](src/Placar.cpp), [`src/Record.cpp`](src/Record.cpp) → `record.txt` |
| 5 | Imagens com fundo transparente | `assets/bola.png` + *alpha blending* em [`src/Sprite.cpp`](src/Sprite.cpp) |
| 6 | Detecção do jogador com OpenCV | Haar Cascade em [`src/DetectorFace.cpp`](src/DetectorFace.cpp) |
| 7 | Jogabilidade | Suavização com zona morta, ângulo de rebatida, aceleração da bola, CPU vencível |
| 8 | Vídeo em modo espelho | `cv::flip` em [`src/Camera.cpp`](src/Camera.cpp) |
| 9 | Detecção em todo o vídeo | Pausa automática ("PROCURANDO JOGADOR...") em `Jogo::verificarPausa()` |
| 10 | Som em eventos | Rebatida, ponto e recorde em [`src/Som.cpp`](src/Som.cpp) |

## Como funciona

1. **Câmera:** cada quadro é capturado, espelhado e redimensionado para 960×540.
2. **Detecção:** o quadro é reduzido pela metade e convertido para tons de cinza, e o Haar Cascade procura rostos. O maior rosto é o jogador (no modo 2, procura um em cada metade da tela).
3. **Raquete:** segue o centro do rosto com uma **suavização adaptativa**. Variações pequenas (ruído da detecção) são ignoradas, e movimentos grandes são acompanhados rapidamente.
4. **Bola:** a colisão com a raquete usa o ponto do retângulo mais próximo do centro do círculo. O ângulo de saída depende de onde a bola bate, e a velocidade aumenta a cada rebatida.
5. **Estados:** `Jogando` → `Pausado` (rosto sumiu por 15 quadros) → `Fim` (bola passou ou alguém fez 5 pontos).

## Estrutura do projeto

```
├── CMakeLists.txt
├── src/
│   ├── main.cpp          ponto de entrada
│   ├── Menu.*            menu em modo texto
│   ├── Jogo.*            loop principal, regras e estados
│   ├── Camera.*          captura e espelhamento do vídeo
│   ├── DetectorFace.*    detecção de rosto (OpenCV)
│   ├── Raquete.*         Raquete (abstrata), RaqueteJogador, RaqueteCPU
│   ├── Bola.*            movimento, colisão e rebatida
│   ├── Sprite.*          imagens PNG com transparência
│   ├── Placar.*          pontuação na tela
│   ├── Record.*          recorde salvo em arquivo
│   ├── Som.*             efeitos sonoros
│   └── Config.hpp        constantes ajustáveis do jogo
├── assets/               imagem da bola, sons e modelo do detector de rosto
├── third_party/          miniaudio (biblioteca de áudio)
└── docs/UML.md           diagrama de classes
```

## Ajustes

Todos os parâmetros de jogabilidade ficam em [`src/Config.hpp`](src/Config.hpp):

| Constante | O que controla |
|---|---|
| `ZONA_MORTA` | Quanto o rosto precisa mexer para a raquete se mover |
| `SUAVIZACAO_MIN` / `SUAVIZACAO_MAX` | Suavidade e velocidade de resposta da raquete |
| `CPU_VELOCIDADE_MAX` | Dificuldade do computador |
| `BOLA_VEL_INICIAL` / `BOLA_ACELERACAO` / `BOLA_VEL_MAX` | Velocidade da bola |
| `PONTOS_PARA_VENCER` | Pontos para vencer no modo 2 jogadores |

## Bibliotecas

- [OpenCV](https://opencv.org/): captura de vídeo, detecção de rosto e desenho.
- [miniaudio](https://miniaud.io/): reprodução de som (arquivo único, domínio público / MIT-0).

## Uso de IA

- Utilizamos IA para criar o diagrama de classes e organizar o README
