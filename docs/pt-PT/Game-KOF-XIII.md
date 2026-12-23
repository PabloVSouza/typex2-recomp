<!-- translated from docs/Game-KOF-XIII.md at 733af81 -->

# The King of Fighters XIII

> **Tradução de 2026-12-23.** Esta página pode estar desatualizada: a [página em inglês](../Game-KOF-XIII.md) é a referência mais exata e atual. <!-- i18n-notice -->

![The King of Fighters XIII, a correr no typex2-recomp](../images/kof13.jpg)

| | |
|---|---|
| Placa | Type X2 (2010, SNK Playmore) |
| id em `games/` | `kof13` |
| Estado | **Jogável** no macOS, na app Android e no RetroArch em Android |
| Executável | `game.exe` (pastas de dados descompactadas: `bg/`, `fighter/`, `ui/`, ...) |
| SHA-256 testado | `48bd1c15976c65cdf059d0fe409af616ac5b443c855e8bf8c84382638ffe6007` (`game.exe`); ver [executáveis testados](Game-Status.md#tested-executables) |
| Resoluções | 1280×768 |

## Controlos {#controls}

O mesmo painel do [KOF XII](Game-KOF-XII.md): A B C D em SHOT1, SHOT4, SHOT2
e SHOT5 da máquina (verificado na seleção de ordem do XIII).

## O que foi preciso {#what-it-needed}

- `inflate_fast` do zlib nativo, partilhado com o XII e o Climax.
- Texto GDI, desenhado com CoreText no macOS e stb_truetype no Android.
  O backend stb_truetype encontra uma fonte CJK, para o texto em japonês.
- Inglês por predefinição: o recompilador altera a predefinição de fábrica
  das definições do operador (`0x43faf0`) de japonês para inglês. Um idioma
  escolhido no menu de teste (SYSTEM SETTINGS → LANGUAGE) é guardado e
  continua a prevalecer; uma cópia que já tenha guardado japonês mantém-no
  até ser mudado aí.

## Problemas conhecidos {#known-issues}

- Nenhum conhecido.
