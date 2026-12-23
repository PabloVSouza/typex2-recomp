<!-- translated from docs/Game-BlazBlue-CS.md at 733af81 -->

# BlazBlue: Continuum Shift

> **Tradução de 2026-12-23.** Esta página pode estar desatualizada: a [página em inglês](../Game-BlazBlue-CS.md) é a referência mais exata e atual. <!-- i18n-notice -->

![BlazBlue: Continuum Shift, a correr no typex2-recomp](../images/bbcs.jpg)

| | |
|---|---|
| Placa | Type X2 (2009, Arc System Works) |
| id em `games/` | `bbcs` |
| Estado | **Jogável** no macOS e no RetroArch em Android: vídeo de abertura, arcade e versus a 60 fps. A app Android não está testada. |
| Executável | `game.exe` (`d3dx9_31.dll`) |
| SHA-256 testado | `52f22a979460431213ba26c1fa6e59f877cb8b21a5cf466a109a2f1ac5a6c74a` (`game.exe`); ver [executáveis testados](Game-Status.md#tested-executables) |
| Resoluções | 1280×768 (HD); 640×480 (SD: a imagem 5:3 entre barras) |

## Controlos {#controls}

Quatro botões, A B C D, em SHOT1-4 da máquina. O INPUT DEVICE TEST chama-lhes
BUTTON 1-4.

O esquema predefinido é o da versão PS3 (nomes Xbox entre parênteses):

| Botões do comando | Botões do jogo |
|---|---|
| Square (X), Triangle (Y), Circle (B) | A B C |
| Cross (A) | D |
| R1 | B+C (agarrão) |
| R2 | A+B (barrier) |
| L1 | A+B+C (rapid cancel) |
| L2 | A+B+C+D |

Num arcade stick de 8 botões cujas filas são L1 Y X R1 / L2 B A R2:

```
X2_PAD=l1=1,west=2,north=3,r1=123,l2=4,south=23,east=12,r2=1234
```

## O que foi preciso {#what-it-needed}

- **Efeitos D3DX compilados.**
  - Um parser de fx_2_0 e uma VM de preshaders (`gfx/fx.c`).
  - `ID3DXEffect` a controlar o dispositivo através da sua própria vtable
    (`hle/d3dx_effect.c`).
  - O `tools/fxdump` lista todos os efeitos embutidos no executável.
- **Shaders.** O bytecode ps_1_x é reescrito para ps_2_0 antes da tradução,
  com modificadores de deslocamento do resultado. Os shaders vs_1/2 declaram
  todas as saídas antigas, porque os pixel shaders leem saídas não escritas.
- **`StretchRect`** como blit na GPU.
- **Vídeo de abertura.** O jogo reprodu-lo através do seu próprio filtro de
  renderização DirectShow. O runtime liga o seu pin de saída RGB24 a esse
  filtro, e uma thread do guest envia os frames para o pin de entrada do
  filtro.
- **Recompilador.** As tabelas de handlers `_trandisp` da CRT do MSVC passam a
  ser pontos de entrada.
- **Pausas de carregamento.**
  - Um expansor nativo de RLE de sprites, reconhecido pelos seus bytes e
    verificado como idêntico ao píxel.
  - As texturas BGRA8 são enviadas na ordem de bytes do jogo e trocam os
    canais ao serem amostradas.
  - O `UpdateTexture` envia diretamente a partir da origem.
  - A pior pausa de transição passou de cerca de 430 ms para cerca de 230 ms.

## Problemas conhecidos {#known-issues}

- Faltam `Get*Array`, os parameter blocks e `CloneEffect` nos efeitos D3DX.
  Param com um erro identificado se um jogo os chamar; o BlazBlue não chama.
- Os efeitos não guardam nem restauram o estado do dispositivo à volta de
  Begin / End. O jogo não depende disso.
- No tablet continuam pausas de carregamento de até cerca de 230 ms, fora dos
  combates.
