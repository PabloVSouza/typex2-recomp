<!-- translated from docs/Game-KOF-XIII.md at 733af81 -->

# The King of Fighters XIII

> **Tradução de 2026-12-23.** Esta página pode estar desatualizada: a [página em inglês](../Game-KOF-XIII.md) é a referência mais precisa e atual. <!-- i18n-notice -->

![The King of Fighters XIII, rodando no typex2-recomp](../images/kof13.jpg)

| | |
|---|---|
| Placa | Type X2 (2010, SNK Playmore) |
| id em `games/` | `kof13` |
| Status | **Jogável** no macOS, no app Android e no RetroArch no Android |
| Executável | `game.exe` (pastas de dados extraídas: `bg/`, `fighter/`, `ui/`, ...) |
| SHA-256 testado | `48bd1c15976c65cdf059d0fe409af616ac5b443c855e8bf8c84382638ffe6007` (`game.exe`); veja [executáveis testados](Game-Status.md#tested-executables) |
| Resoluções | 1280×768 |

## Controles {#controls}

Mesmo painel do [KOF XII](Game-KOF-XII.md): A B C D nos botões SHOT1, SHOT4,
SHOT2 e SHOT5 do gabinete (conferido na seleção de ordem do XIII).

## O que foi preciso {#what-it-needed}

- `inflate_fast` nativo do zlib, compartilhado com o XII e o Climax.
- Texto GDI, renderizado com CoreText no macOS e stb_truetype no Android.
  O backend stb_truetype encontra uma fonte CJK, para o texto em japonês.
- Inglês por padrão: o recompilador altera o padrão de fábrica das
  configurações do operador (`0x43faf0`) de japonês para inglês. Um idioma
  escolhido no menu de teste (SYSTEM SETTINGS → LANGUAGE) é salvo e continua
  valendo; uma cópia que já salvou japonês o mantém até ele ser alterado lá.

## Problemas conhecidos {#known-issues}

- Nenhum conhecido.
