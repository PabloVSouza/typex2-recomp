<!-- translated from docs/Game-KOF-XIII-Climax.md at 733af81 -->

# The King of Fighters XIII Climax

> **Tradução de 2026-12-23.** Esta página pode estar desatualizada: a [página em inglês](../Game-KOF-XIII-Climax.md) é a referência mais exata e atual. <!-- i18n-notice -->

![The King of Fighters XIII Climax, a correr no typex2-recomp](../images/kof13cl.jpg)

| | |
|---|---|
| Placa | Type X2 (2012, SNK Playmore) |
| id em `games/` | `kof13cl` |
| Estado | **Jogável** no macOS, na app Android e no RetroArch em Android |
| Executável | `game.exe` (dados em `media.kof`, chaves em `TypeXmulti/`) |
| SHA-256 testado | `410566560f6cd9ceb1c8cb6e6e5d57a0e26c785694c6884e69ca9be51e98fbb5` (`game.exe`); ver [executáveis testados](Game-Status.md#tested-executables) |
| Resoluções | 640×480 (a imagem 16:9 entre barras) |

## Controlos {#controls}

O mesmo painel do [KOF XII](Game-KOF-XII.md).

## O que foi preciso {#what-it-needed}

- **Flags entre chamadas.** As funções auxiliares de matemática x87 da CRT do
  MSVC, como `sin`, devolvem resultados nas EFLAGS que quem chama testa. O
  recompilador guarda as flags em variáveis locais de C, por isso `sin()`
  devolvia lixo. Isso estragava a textura de queimadura e fazia piscar
  elementos dos cenários. O `Lifter::analyze_flag_exports` passou a levar as
  flags para fora dessas funções.
- **16:9 dentro de 4:3.** O Climax compõe uma cena de 1280×720 num backbuffer
  de 640×480. O backbuffer é renderizado a 2× (`X2_BB_SCALE`) e os dois front
  ends recortam a faixa 16:9, por isso o ecrã recebe uma imagem verdadeira de
  1280×720.
- **Nativas.** `inflate_fast` do zlib, mais um ciclo de preenchimento de bytes
  não otimizado que dominava o carregamento no Android.
- **Otimização em tempo de ligação.** O jogo foi compilado sem otimizações:
  os seus caminhos críticos chamam getters de uma linha, e cada chamada era
  um spill e reload de todos os registos. O ThinLTO faz inline deles entre os
  ficheiros gerados. No Galaxy Tab A11, os cenários pesados passaram de
  16.5-18 ms por frame (cerca de 50 fps) para 11-13 ms, por isso todos os
  cenários testados mantêm os 60.
- **Ferramenta de arquivos.** O `tools/kofarc` lista e extrai o `media.kof`,
  desencriptando as entradas TXAC com a chave em `TypeXmulti/txac`.

## Problemas conhecidos {#known-issues}

Nenhum em aberto.
