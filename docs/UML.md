# Diagrama de classes (UML)

O GitHub desenha o diagrama abaixo automaticamente. Para exportar como imagem,
cole o bloco em https://mermaid.live e baixe em PNG/SVG.

Legenda: `+` público, `-` privado, `#` protegido, *itálico* = abstrato.

```mermaid
classDiagram
    direction LR

    class Menu {
        +executar() void
        -mostrar() void
        -lerOpcao() int
    }

    class Jogo {
        -modo : int
        -estado : Estado
        -recordBatido : bool
        -framesSemFace : int
        -faceEsq : optional~Rect~
        -faceDir : optional~Rect~
        +Jogo(modo : int)
        +rodar() void
        -atualizarRaquetes(frame) bool
        -verificarPausa(jogadoresDetectados : bool) void
        -atualizarBola() void
        -rebateuNaEsquerda() void
        -bolaSaiu(pelaEsquerda : bool) void
        -terminarPartida() void
        -reiniciar() void
        -desenhar(frame) void
        -desenharFaces(frame) void
        -desenharAvisos(frame) void
    }

    class Estado {
        <<enumeration>>
        Jogando
        Pausado
        Fim
    }

    class Camera {
        -cap : VideoCapture
        +Camera(indice : int)
        +~Camera()
        +ler(frame : Mat&) bool
    }

    class DetectorFace {
        -classificador : CascadeClassifier
        +detectar(frame) vector~Rect~
        +maiorFace(frame, xInicio, xFim) optional~Rect~
        +centro(face)$ Point
    }

    class Raquete {
        <<abstract>>
        #x : double
        #y : double
        #largura : int
        #altura : int
        +atualizar(face, bola)* void
        +cor()* Scalar
        +desenhar(frame) void
        +colideCom(bola) bool
        +centralizar() void
        +topo() double
        +base() double
        #limitarNaTela() void
    }

    class RaqueteJogador {
        +atualizar(face, bola) void
        +cor() Scalar
    }

    class RaqueteCPU {
        +atualizar(face, bola) void
        +cor() Scalar
    }

    class Bola {
        -x, y : double
        -vx, vy : double
        -raio : int
        -gerador : mt19937
        +resetar(direcao : int) void
        +mover() void
        +quicarNasBordas() void
        +saiuPelaEsquerda() bool
        +saiuPelaDireita() bool
        +rebater(raquete) void
        +acelerar() void
        +desenhar(frame) void
        +setSprite(sprite) void
    }

    class Sprite {
        -imagem : Mat (BGRA)
        +Sprite(caminho, tamanho)
        +desenhar(frame, x, y) void
        +desenharCentralizado(frame, cx, cy) void
    }

    class Placar {
        -pontos : int
        -pontosEsquerda : int
        -pontosDireita : int
        +somar() void
        +somarEsquerda() void
        +somarDireita() void
        +zerar() void
        +desenhar(frame, record, recordBatido) void
        +desenharDuplo(frame) void
        +escreverCentralizado(frame, texto, y, tamanho, cor)$ void
        -escreverComContorno(frame, texto, pos, tamanho, cor)$ void
    }

    class Record {
        -caminho : string
        -valor : int
        +getValor() int
        +atualizar(pontos : int) bool
        -carregar() int
        -salvar() void
    }

    class Som {
        -motor : ma_engine
        -ok : bool
        -arquivos : map~string, string~
        +tocar(evento : string) void
    }

    Menu ..> Jogo : cria
    Menu ..> Record : consulta
    Jogo *-- Camera
    Jogo *-- DetectorFace
    Jogo *-- Bola
    Jogo *-- Placar
    Jogo *-- Record
    Jogo *-- Som
    Jogo *-- "2" Raquete
    Jogo --> Estado
    Raquete <|-- RaqueteJogador
    Raquete <|-- RaqueteCPU
    Raquete ..> Bola : usa
    Bola o-- "0..1" Sprite
```

## Relações

| Relação | Onde | Por quê |
|---|---|---|
| **Herança** | `RaqueteJogador` e `RaqueteCPU` herdam de `Raquete` | As duas desenham e colidem igual; só o movimento muda. |
| **Polimorfismo** | `Raquete::atualizar()` e `cor()` são virtuais puros | O `Jogo` guarda `unique_ptr<Raquete>` e não precisa saber qual é qual. Trocar CPU por jogador (modo 2) é só criar outro objeto. |
| **Composição** (◆) | `Jogo` tem `Camera`, `DetectorFace`, `Bola`, `Placar`, `Record`, `Som` e 2 raquetes | Essas peças nascem e morrem com a partida. |
| **Agregação** (◇) | `Bola` usa um `Sprite` (`shared_ptr`) | A imagem pode ser compartilhada e existe independente da bola. |
| **Dependência** (⇢) | `Menu` cria `Jogo`; `Raquete` usa `Bola` | Uso temporário, sem guardar o objeto. |

## Fluxo de um frame (`Jogo::rodar`)

```mermaid
flowchart LR
    A[Camera::ler<br/>espelha e redimensiona] --> B[DetectorFace::maiorFace]
    B --> C[Raquete::atualizar<br/>suavização]
    C --> D{Estado}
    D -- Jogando --> E[Bola::mover / quicar<br/>colisão / rebater]
    D -- Pausado/Fim --> F
    E --> F[desenhar<br/>raquetes, bola, placar, avisos]
    F --> G[imshow + waitKey<br/>Q sai, ESPAÇO reinicia]
    G --> A
```
