<!-- translated from docs/Game-BlazBlue-CS.md at 733af81 -->

# BlazBlue: Continuum Shift

> **Tradução de 2026-12-23.** Esta página pode estar desatualizada: a [página em inglês](../Game-BlazBlue-CS.md) é a referência mais precisa e atual. <!-- i18n-notice -->

![BlazBlue: Continuum Shift, rodando no typex2-recomp](../images/bbcs.jpg)

| | |
|---|---|
| Placa | Type X2 (2009, Arc System Works) |
| id em `games/` | `bbcs` |
| Status | **Jogável** no macOS e no RetroArch no Android: vídeo de abertura, arcade e versus a 60 fps. O app Android não foi testado. |
| Executável | `game.exe` (`d3dx9_31.dll`) |
| SHA-256 testado | `52f22a979460431213ba26c1fa6e59f877cb8b21a5cf466a109a2f1ac5a6c74a` (`game.exe`); veja [executáveis testados](Game-Status.md#tested-executables) |
| Resoluções | 1280×768 (HD); 640×480 (SD: a imagem 5:3 entre faixas) |

## Controles {#controls}

Quatro botões, A B C D, nos botões SHOT1-4 do gabinete. O INPUT DEVICE TEST os
chama de BUTTON 1-4.

O layout padrão é o da versão de PS3 (nomes do Xbox entre parênteses):

| Botões do controle | Botões do jogo |
|---|---|
| Square (X), Triangle (Y), Circle (B) | A B C |
| Cross (A) | D |
| R1 | B+C (arremesso) |
| R2 | A+B (barrier) |
| L1 | A+B+C (rapid cancel) |
| L2 | A+B+C+D |

Em um arcade stick de 8 botões cujas fileiras são L1 Y X R1 / L2 B A R2:

```
X2_PAD=l1=1,west=2,north=3,r1=123,l2=4,south=23,east=12,r2=1234
```

## O que foi preciso {#what-it-needed}

- **Efeitos D3DX compilados.**
  - Um parser de fx_2_0 e uma VM de preshaders (`gfx/fx.c`).
  - `ID3DXEffect` controlando o device pela própria vtable
    (`hle/d3dx_effect.c`).
  - O `tools/fxdump` lista todos os efeitos embutidos no executável.
- **Shaders.** O bytecode ps_1_x é reescrito para ps_2_0 antes da tradução,
  com modificadores de deslocamento do resultado. Os shaders vs_1/2 declaram
  todas as saídas legadas, porque os pixel shaders leem saídas não escritas.
- **`StretchRect`** como um blit na GPU.
- **Vídeo de abertura.** O jogo o reproduz pelo seu próprio filtro renderizador
  do DirectShow. O runtime conecta o seu pino de saída RGB24 a esse filtro, e uma
  thread do guest empurra os frames para o pino de entrada do filtro.
- **Recompilador.** As tabelas de handlers `_trandisp` do CRT do MSVC viram
  pontos de entrada.
- **Pausas de carregamento.**
  - Um expansor nativo de RLE de sprites, identificado pelos seus bytes e
    verificado como idêntico pixel a pixel.
  - Texturas BGRA8 são enviadas na ordem de bytes do jogo e trocam os canais ao
    serem amostradas.
  - O `UpdateTexture` envia direto da origem.
  - A pior pausa de transição passou de cerca de 430 ms para cerca de 230 ms.

## Problemas conhecidos {#known-issues}

- Faltam `Get*Array`, blocos de parâmetros e `CloneEffect` nos efeitos D3DX.
  Eles param com um erro identificado se um jogo os chamar; o BlazBlue não chama.
- Os efeitos não salvam nem restauram o estado do device em torno de Begin / End.
  O jogo não depende disso.
- Ainda há pausas de carregamento de até cerca de 230 ms no tablet, fora das lutas.
