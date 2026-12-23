<!-- translated from docs/Game-SSF4-AE.md at 733af81 -->

# Super Street Fighter IV Arcade Edition

> **Tradução de 2026-12-23.** Esta página pode estar desatualizada: a [página em inglês](../Game-SSF4-AE.md) é a referência mais exata e atual. <!-- i18n-notice -->

![Super Street Fighter IV Arcade Edition, a correr no typex2-recomp](../images/ssf4ae.jpg)

| | |
|---|---|
| Placa | Type X2 (2010, Capcom) |
| id em `games/` | `ssf4ae` |
| Estado | **Jogável** no macOS. **Jogável** no RetroArch em Android: 60 fps com Vulkan (GPU com cerca de 12 ms por frame nos combates no Galaxy Tab A11). A app Android não está testada. |
| Executável | `game.exe` |
| SHA-256 testado | `23b91933652b62d35ce86c268bea4d57f7497d786dd267e266416d8df4203f3e` (`game.exe`); ver [executáveis testados](Game-Status.md#tested-executables) |
| Resoluções | 1280×720 (HD); 640×480 (SD, uma imagem 4:3) |

## Controlos {#controls}

Seis botões:

| Botão da máquina | Golpe |
|---|---|
| SHOT1 | LP |
| SHOT2 | MP |
| SHOT3 | HP |
| SHOT4 | LK |
| SHOT5 | MK |
| SHOT6 | HK |

Esquema predefinido do comando:

| Botões do comando | Golpes |
|---|---|
| Y X R1 | LP MP HP |
| B A R2 | LK MK HK |
| L1 | os três socos |
| L2 | os três pontapés |

Num arcade stick de 8 botões cujas filas são L1 Y X R1 / L2 B A R2, o esquema
predefinido já encaixa (L1 / L2 todos os socos / pontapés), como no RetroArch:

```
X2_PAD=l1=123,west=1,north=2,r1=3,l2=456,south=4,east=5,r2=6
```

## O que foi preciso {#what-it-needed}

- **Shaders.** Assembly de shaders D3D9 (`gfx/d3dasm.c`), traduzido como o
  bytecode.
- **Vários render targets.** Sem eles, faltava o bloom.
- **Rede.** Stubs de Winsock indicam que a rede está em baixo. Esta é a build
  "stand-alone", por isso o jogo em rede está desligado.
- **Limitador de frames.** O jogo fica em espera ativa em
  `QueryPerformanceCounter` até passar 1/60 s. Contra o relógio do próprio
  RetroArch isso perdia frames, por isso um patch de bytes em `lift.rs`
  salta essa espera.
- **Thread de áudio.** O misturador de áudio corre com prioridade
  TIME_CRITICAL. Respeitar o `SetThreadPriority` coloca-o nos núcleos
  grandes, por isso a thread principal espera menos pelos seus locks.
- **Trabalho de GPU no Android.**
  - O alpha test só é compilado nas variantes de shaders que precisam dele, o
    que mantém o early-Z ligado: os combates passaram de 15.0 para 11.6 ms de
    tempo de GPU por frame.
  - Pixel shaders em fp16.
  - RGB565 para texturas DXT1 opacas.

## Problemas conhecidos {#known-issues}

- Com OpenGL (`X2_RENDERER=gl`) alguns cenários ficam limitados pela GPU a 50-55 fps no Galaxy Tab A11 (Mali-G57 MC2).
- Só a versão final (2012, 1.1) é suportada. Builds anteriores, como a v1.0 Export, encriptam
  os seus ficheiros de dados (TXAC) com uma chave que o launcher não obtém, e param em
  "Initializing..." ([#11](https://github.com/PabloVSouza/typex2-recomp/issues/11)).
- O jogo em rede está desligado: esta é a build stand-alone.
- A faixa de áudio em inglês separada do vídeo de abertura não está nos ficheiros desta build.
- RetroArch no Android: MP+MK (Focus Attack) e os agarrões precisam do *Input Block Timeout*
  do RetroArch a 2 ms. Com a predefinição de 0, um stick que comunica os dois botões no mesmo instante chega ao
  core com eles separados por 16-31 ms (`X2_PADLOG=1` comparado com `getevent`), o que o jogo interpreta como dois
  toques ([pormenores](Android-and-RetroArch.md#the-retroarch-core)).
