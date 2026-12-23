<!-- translated from docs/Game-Chaos-Breaker.md at 733af81 -->

# Chaos Breaker

> **Tradução de 2026-12-23.** Esta página pode estar desatualizada: a [página em inglês](../Game-Chaos-Breaker.md) é a referência mais precisa e atual. <!-- i18n-notice -->

![Chaos Breaker, rodando no typex2-recomp](../images/chaosbreaker.jpg)

| | |
|---|---|
| Placa | Type X (Taito, 2004; este build: versão 2.02A, 2004/12/07) |
| id em `games/` | `chaosbreaker` |
| Status | **Jogável** no macOS e no app Android: modo attract, ficha / start, How to Play, seleção de personagem e de ordem, lutas, o menu de teste. As lutas rodam a 60 fps no tablet de teste (cerca de 2,5 ms de trabalho do jogo por frame); o RetroArch ainda não foi testado. |
| Executável | `game.exe` (o `dinput8.dll` e o `Detoured.dll` que alguns dumps trazem são ignorados) |
| SHA-256 testado | `2bd0d01ebb77d3145e42df401dc10952ac5ffc389f9a97574d3a7301471f3b8f` (`game.exe`); veja [executáveis testados](Game-Status.md#tested-executables) |
| Resoluções | 640×480 |

## Controles {#controls}

Quatro botões, A B C D (ataque fraco, médio e forte, blow), nos botões SHOT1-4
do gabinete em linha: o mesmo painel do BlazBlue, então os controles recebem o
layout do BlazBlue e o `X2_PAD` usa os números de botão 1-4. Os ataques de ajuda
são A+B e B+C, os itens C+D. O menu de teste abre com o botão de teste (F2, ou
segure Select). [Controles](Controls.md).

## O que foi preciso {#what-it-needed}

Muito pouco: o primeiro jogo da engine própria da Taito, e o mais antigo aqui.

- **Direct3D 8**, como no KOF Maximum Impact Regulation A: as interfaces do D3D8
  rodam sobre as do D3D9.
- **JVS na COM2**: uma placa de I/O do tipo SEGA, como nos outros jogos de Type X.
- **Duas chamadas Win32:** `SystemParametersInfoA` (a área útil da área de
  trabalho) e `SearchPathA` (para encontrar os próprios arquivos).
- **DirectMusic para a música.** A música de fundo são 38 arquivos MIDI
  (`sound/midi`), tocados pela performance, pelo loader e pelos segmentos do
  DirectMusic; o Windows os sintetiza com o seu conjunto de sons GS (`gm.dls`), que
  não pode ser redistribuído. O `hle/dmusic.c` os toca com o TinySoundFont e o
  GeneralUser GS, uma SoundFont General MIDI livre embutida no build do jogo
  (32 MB), então os instrumentos soam parecidos com os do gabinete, mas não iguais.
  O jogo recria o DirectMusic a cada troca de faixa, define um volume geral e faz
  fade nele. Até isso ser adicionado, o jogo não tinha música nenhuma.
