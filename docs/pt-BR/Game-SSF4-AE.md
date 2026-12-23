<!-- translated from docs/Game-SSF4-AE.md at 733af81 -->

# Super Street Fighter IV Arcade Edition

> **Tradução de 2026-12-23.** Esta página pode estar desatualizada: a [página em inglês](../Game-SSF4-AE.md) é a referência mais precisa e atual. <!-- i18n-notice -->

![Super Street Fighter IV Arcade Edition, rodando no typex2-recomp](../images/ssf4ae.jpg)

| | |
|---|---|
| Placa | Type X2 (2010, Capcom) |
| id em `games/` | `ssf4ae` |
| Status | **Jogável** no macOS. **Jogável** no RetroArch no Android: 60 fps com Vulkan (GPU em cerca de 12 ms por frame nas lutas no Galaxy Tab A11). O app Android não foi testado. |
| Executável | `game.exe` |
| SHA-256 testado | `23b91933652b62d35ce86c268bea4d57f7497d786dd267e266416d8df4203f3e` (`game.exe`); veja [executáveis testados](Game-Status.md#tested-executables) |
| Resoluções | 1280×720 (HD); 640×480 (SD, uma imagem 4:3) |

## Controles {#controls}

Seis botões:

| Botão do gabinete | Golpe |
|---|---|
| SHOT1 | LP |
| SHOT2 | MP |
| SHOT3 | HP |
| SHOT4 | LK |
| SHOT5 | MK |
| SHOT6 | HK |

Layout padrão do controle:

| Botões do controle | Golpes |
|---|---|
| Y X R1 | LP MP HP |
| B A R2 | LK MK HK |
| L1 | os três socos |
| L2 | os três chutes |

Em um arcade stick de 8 botões cujas fileiras são L1 Y X R1 / L2 B A R2, o layout
padrão já serve (L1 / L2 todos os socos / chutes), como no RetroArch:

```
X2_PAD=l1=123,west=1,north=2,r1=3,l2=456,south=4,east=5,r2=6
```

## O que foi preciso {#what-it-needed}

- **Shaders.** Assembly de shaders do D3D9 (`gfx/d3dasm.c`), traduzido como o
  bytecode.
- **Múltiplos render targets.** Sem eles o bloom não aparecia.
- **Rede.** Stubs do Winsock informam que a rede está fora do ar. Este build é o
  build "stand-alone", então o jogo em rede (link) fica desligado.
- **Limitador de frames.** O jogo fica girando em `QueryPerformanceCounter` até
  passar 1/60 s. Contra o próprio relógio do RetroArch isso perdia frames, então
  um patch de bytes em `lift.rs` pula essa espera.
- **Thread de áudio.** O mixer de áudio roda com prioridade TIME_CRITICAL.
  Respeitar o `SetThreadPriority` o coloca nos núcleos grandes, então a thread
  principal espera menos pelos seus locks.
- **Trabalho de GPU no Android.**
  - O alpha test só é compilado nas variantes de shader que precisam dele, o que
    mantém o early-Z ligado: as lutas passaram de 15,0 para 11,6 ms de tempo de
    GPU por frame.
  - Pixel shaders em fp16.
  - RGB565 para texturas DXT1 opacas.

## Problemas conhecidos {#known-issues}

- Com OpenGL (`X2_RENDERER=gl`) algumas fases ficam limitadas pela GPU a 50-55 fps no Galaxy Tab A11 (Mali-G57 MC2).
- Apenas a versão final (2012, 1.1) é suportada. Builds anteriores, como a v1.0 Export, criptografam
  seus arquivos de dados (TXAC) com uma chave que o launcher não busca, e param em
  "Initializing..." ([#11](https://github.com/PabloVSouza/typex2-recomp/issues/11)).
- O jogo em rede (link) fica desligado: este é o build stand-alone.
- A faixa de áudio separada em inglês do vídeo de abertura não está nos arquivos deste build.
- RetroArch no Android: MP+MK (Focus Attack) e os arremessos precisam do *Input Block Timeout*
  do RetroArch em 2 ms. No padrão dele, 0, um arcade stick que informa os dois botões no mesmo instante
  faz com que eles cheguem ao core com 16-31 ms de diferença (`X2_PADLOG=1` comparado ao `getevent`),
  o que o jogo entende como dois toques ([detalhes](Android-and-RetroArch.md#the-retroarch-core)).
