<!-- translated from docs/Game-KOF-XII.md at 94cebc6 -->

# The King of Fighters XII

> **Tradução de 2026-12-17.** Esta página pode estar desatualizada: a [página em inglês](../Game-KOF-XII.md) é a referência mais exata e atual. <!-- i18n-notice -->

![The King of Fighters XII, a correr no typex2-recomp](../images/kof12.jpg)

| | |
|---|---|
| Placa | Type X2 (2009, SNK Playmore) |
| id em `games/` | `kof12` |
| Estado | **Jogável** no macOS, na app Android e no RetroArch em Android |
| Executável | `game.exe` (dados em `gamediskimg.arc`, `media/`) |
| Resoluções | 1280×720 (HD); 640×480 (SD: a imagem 16:9 entre barras) |

## Controlos {#controls}

Quatro botões, A B C D. Na máquina ficam em SHOT1 (A), SHOT4 (B), SHOT2 (C)
e SHOT5 (D), e não em SHOT1-4, como mostra o teste de I/O do KOF XII. O
comando predefinido é a disposição Neo Geo "Modern" do FinalBurn Neo, por isso
os remaps do FBNeo no RetroArch funcionam sem alterações. Consulte
[Controlos](Controls.md).

## O que foi preciso {#what-it-needed}

O primeiro jogo do projeto, por isso a maior parte do runtime começou aqui:
- Win32, D3D9, DirectSound, a placa JVS em COM2 e o renderer GL.
- A "JVS Libraly 1.06" deste jogo envia `01 02` para o nó 0 no início de
  cada poll e espera por uma resposta (`jvs.c`).
- O `inflate_fast` do zlib 1.2.3 é substituído por uma rotina nativa
  (velocidade de carregamento no Android).
- O `tools/arc` extrai o `gamediskimg.arc` para inspeção; o próprio jogo lê o
  arquivo.

## Problemas conhecidos {#known-issues}

Nenhum em aberto.
