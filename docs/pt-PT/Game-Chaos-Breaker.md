<!-- translated from docs/Game-Chaos-Breaker.md at 733af81 -->

# Chaos Breaker

> **Tradução de 2026-12-23.** Esta página pode estar desatualizada: a [página em inglês](../Game-Chaos-Breaker.md) é a referência mais exata e atual. <!-- i18n-notice -->

![Chaos Breaker, a correr no typex2-recomp](../images/chaosbreaker.jpg)

| | |
|---|---|
| Placa | Type X (Taito, 2004; esta build: versão 2.02A, 2004/12/07) |
| id em `games/` | `chaosbreaker` |
| Estado | **Jogável** no macOS e na app Android: modo attract, moeda / start, How to Play, seleção de personagem e de ordem, combates, o menu de teste. Os combates correm a 60 fps no tablet de testes (cerca de 2.5 ms de trabalho do jogo por frame); RetroArch ainda não testado. |
| Executável | `game.exe` (os `dinput8.dll` e `Detoured.dll` que alguns dumps trazem são ignorados) |
| SHA-256 testado | `2bd0d01ebb77d3145e42df401dc10952ac5ffc389f9a97574d3a7301471f3b8f` (`game.exe`); ver [executáveis testados](Game-Status.md#tested-executables) |
| Resoluções | 640×480 |

## Controlos {#controls}

Quatro botões, A B C D (ataque fraco, médio e forte, golpe), em SHOT1-4 da
máquina em linha: o mesmo painel do BlazBlue, por isso os comandos recebem o
esquema do BlazBlue e o `X2_PAD` usa os números de botões 1-4. Os ataques de
ajudante são A+B e B+C, os itens C+D. O menu de teste abre com o interruptor
de teste (F2, ou mantenha Select premido). [Controlos](Controls.md).

## O que foi preciso {#what-it-needed}

Muito pouco: o primeiro jogo do motor da própria Taito, e o mais antigo aqui.

- **Direct3D 8**, como o KOF Maximum Impact Regulation A: as interfaces D3D8
  correm por cima das D3D9.
- **JVS em COM2**: uma placa de I/O do tipo SEGA, como os outros jogos Type X.
- **Duas chamadas Win32:** `SystemParametersInfoA` (a área de trabalho do
  ambiente de trabalho) e `SearchPathA` (para encontrar os seus próprios
  ficheiros).
- **DirectMusic para a música.** A música de fundo são 38 ficheiros MIDI
  (`sound/midi`), reproduzidos através da performance, do loader e dos
  segmentos do DirectMusic; o Windows sintetiza-os com o seu conjunto de sons
  GS (`gm.dls`), que não pode ser redistribuído. O `hle/dmusic.c`
  reprodu-los com o TinySoundFont e o GeneralUser GS, uma SoundFont General
  MIDI livre embutida na build do jogo (32 MB), por isso os instrumentos
  soam parecidos com os da máquina, mas não iguais. O jogo reconstrói o
  DirectMusic em cada mudança de faixa, define um volume geral e faz fades
  com ele. Até isto ser acrescentado, o jogo não tinha música nenhuma.
