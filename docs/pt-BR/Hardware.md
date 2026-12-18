<!-- translated from docs/Hardware.md at 94cebc6 -->

# Hardware

> **Tradução de 2026-12-17.** Esta página pode estar desatualizada: a [página em inglês](../Hardware.md) é a referência mais precisa e atual. <!-- i18n-notice -->

## Dispositivos de teste {#test-devices}

Todos os números de status e desempenho desta documentação foram medidos nestas duas
máquinas:

| Dispositivo | Detalhes | Usado para |
|---|---|---|
| Mac com Apple M3 Pro | macOS, OpenGL 3.3 pela build standalone em SDL3 | Desenvolvimento, screenshots de regressão, execuções de teste headless |
| Samsung Galaxy Tab A11, 8 GB de RAM / 128 GB (SM-X130) | MediaTek Helio G99: 2 núcleos grandes + 6 pequenos, Mali-G57 MC2 (GLES 3.2, sem S3TC), Android 16 | Desempenho no Android: RetroArch (driver `gl`) e o app standalone, iniciados pelo ES-DE |

O tablet é um dispositivo intermediário modesto, então "60 fps no tablet" deixa
folga na maioria dos celulares atuais. GPUs mais rápidas também devem dar conta dos estágios que
aqui são limitados pela GPU, como alguns estágios do SSF4 AE a 50-55 fps.

## Placas originais {#original-boards}

As especificações vêm do artigo da Wikipédia
[Taito Type X](https://en.wikipedia.org/wiki/Taito_Type_X).

### Type X / Type X+ (2004–) {#type-x--type-x-2004}

| | |
|---|---|
| SO | Windows XP Embedded |
| CPU | Intel Celeron 2.5 GHz (até um Pentium 4 3.0 GHz) |
| Chipset | Intel 865G |
| RAM | 256 MB DDR (até 2 GB) |
| GPU | AGP 8x: ATI Radeon 9600 SE / 9600 XT / X700 PRO |
| Armazenamento | Disco rígido PATA / SATA |

O Type X+ é a mesma placa com uma placa de vídeo mais forte.

### Type X2 (2007–2015) {#type-x2-20072015}

| | |
|---|---|
| SO | Windows XP Embedded |
| CPU | LGA 775: Celeron D 352, Pentium 4 651, Core 2 Duo E6400 |
| Chipset | Intel Q965 + ICH8 |
| RAM | DDR2 667/800, 512 MB – 4 GB |
| GPU | PCIe x16: Radeon X1600 Pro / X1300 LE, GeForce 7900 GS / 7600 GS / 7300 GS |
| Saída de vídeo | 640×480, 1280×720, 1920×1080 |
| E/S | 1 JVS, 4 USB 2.0, serial, paralela, PS/2, SATA |

A Wikipédia diz que o software não passa entre o Type X e o Type X2, por causa
de diferenças de drivers do Windows XP Embedded. Isso é irrelevante aqui, já que os
jogos não rodam mais no Windows.

## O que o runtime emula {#what-the-runtime-emulates}

| Peça do gabinete | No typex2-recomp |
|---|---|
| CPU x86 | Código recompilado para C; uma thread do host por thread do guest, rodando em paralelo. No ARM, as escritas compartilhadas são ordenadas para manter a semântica de memória do x86 (`X2_TSO`). |
| Windows XP | Implementações no host das funções importadas: kernel32, user32, gdi32, criptografia do advapi32, ole32, winmm, stubs de Winsock (`runtime/src/hle/`). |
| GPU, Direct3D 9 | Objetos D3D9 / D3DX como objetos COM do host. Os frames são gravados na thread do jogo e reproduzidos com OpenGL 3.3 / GLES 3.2. Os shaders são traduzidos para GLSL a partir de bytecode, assembly, código-fonte HLSL ou effects compilados; o pipeline de função fixa vira shaders gerados. |
| Som | DirectSound mixado pelo runtime, com saída por SDL3 ou libretro. |
| Vídeos | Grafos DirectShow decodificados com FFmpeg (WMV / WMA). |
| Placa de E/S JVS | Emulada na COM2 (`runtime/src/jvs.c`): endereçamento, chaves, fichas, analógico, lâmpadas. Ela também responde ao handshake de controlador que o BlazBlue CT envia antes do JVS. |
| Botões de teste / serviço, moedeiro | Teclado, controle (Select = ficha, segure para o teste) ou overlay de toque. |
| Disco rígido | A pasta do jogo. Os saves vão para onde o jogo os grava (`sv/`, `Ranking/`, ...). |
