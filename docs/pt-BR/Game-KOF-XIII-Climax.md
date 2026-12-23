<!-- translated from docs/Game-KOF-XIII-Climax.md at 733af81 -->

# The King of Fighters XIII Climax

> **Tradução de 2026-12-23.** Esta página pode estar desatualizada: a [página em inglês](../Game-KOF-XIII-Climax.md) é a referência mais precisa e atual. <!-- i18n-notice -->

![The King of Fighters XIII Climax, rodando no typex2-recomp](../images/kof13cl.jpg)

| | |
|---|---|
| Placa | Type X2 (2012, SNK Playmore) |
| id em `games/` | `kof13cl` |
| Status | **Jogável** no macOS, no app Android e no RetroArch no Android |
| Executável | `game.exe` (dados em `media.kof`, chaves em `TypeXmulti/`) |
| SHA-256 testado | `410566560f6cd9ceb1c8cb6e6e5d57a0e26c785694c6884e69ca9be51e98fbb5` (`game.exe`); veja [executáveis testados](Game-Status.md#tested-executables) |
| Resoluções | 640×480 (a imagem 16:9 entre faixas) |

## Controles {#controls}

Mesmo painel do [KOF XII](Game-KOF-XII.md).

## O que foi preciso {#what-it-needed}

- **Flags entre chamadas.** As funções auxiliares de matemática x87 do CRT do
  MSVC, como `sin`, devolvem resultados em EFLAGS que quem as chamou testa. O
  recompilador guarda as flags em variáveis locais do C, então `sin()` devolvia
  lixo. Isso quebrava a textura de queimadura e fazia elementos das fases
  piscarem. O `Lifter::analyze_flag_exports` agora leva as flags para fora
  dessas funções auxiliares.
- **16:9 dentro de 4:3.** O Climax compõe uma cena de 1280×720 em um backbuffer
  de 640×480. O backbuffer é renderizado em 2× (`X2_BB_SCALE`) e os dois front
  ends recortam a faixa 16:9, então a tela recebe uma imagem real de 1280×720.
- **Nativos.** `inflate_fast` do zlib, mais um laço de preenchimento de bytes
  não otimizado que dominava o carregamento no Android.
- **Otimização em tempo de link.** O jogo foi compilado sem otimização: seus
  caminhos mais usados chamam getters de uma linha, e cada chamada salvava e
  recarregava todos os registradores. O ThinLTO os coloca inline entre os
  arquivos gerados. No Galaxy Tab A11, as fases pesadas passaram de 16,5-18 ms
  por frame (cerca de 50 fps) para 11-13 ms, então todas as fases testadas
  mantêm 60.
- **Ferramenta de arquivos.** O `tools/kofarc` lista e extrai o `media.kof`,
  descriptografando as entradas TXAC com a chave em `TypeXmulti/txac`.

## Problemas conhecidos {#known-issues}

Nenhum em aberto.
