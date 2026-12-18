<!-- translated from docs/Hardware.md at 94cebc6 -->

# Hardware

> **Tradução de 2026-12-17.** Esta página pode estar desatualizada: a [página em inglês](../Hardware.md) é a referência mais exata e atual. <!-- i18n-notice -->

## Dispositivos de teste {#test-devices}

Todos os valores de estado e de desempenho desta documentação foram medidos
nestas duas máquinas:

| Dispositivo | Detalhes | Utilizado para |
|---|---|---|
| Mac com Apple M3 Pro | macOS, OpenGL 3.3 através da compilação autónoma SDL3 | Desenvolvimento, capturas de ecrã de regressão, testes sem ecrã |
| Samsung Galaxy Tab A11, 8 GB RAM / 128 GB (SM-X130) | MediaTek Helio G99: 2 núcleos grandes + 6 pequenos, Mali-G57 MC2 (GLES 3.2, sem S3TC), Android 16 | Desempenho no Android: RetroArch (driver `gl`) e a app autónoma, iniciados a partir do ES-DE |

O tablet é um dispositivo modesto de gama média, por isso "60 fps no tablet"
deixa margem na maioria dos telemóveis atuais. GPUs mais rápidas devem também
dar conta dos cenários que aqui são limitados pela GPU, como alguns cenários
de SSF4 AE a 50-55 fps.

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

A Type X+ é a mesma placa com uma placa gráfica mais potente.

### Type X2 (2007–2015) {#type-x2-20072015}

| | |
|---|---|
| SO | Windows XP Embedded |
| CPU | LGA 775: Celeron D 352, Pentium 4 651, Core 2 Duo E6400 |
| Chipset | Intel Q965 + ICH8 |
| RAM | DDR2 667/800, 512 MB – 4 GB |
| GPU | PCIe x16: Radeon X1600 Pro / X1300 LE, GeForce 7900 GS / 7600 GS / 7300 GS |
| Saída de vídeo | 640×480, 1280×720, 1920×1080 |
| I/O | 1 JVS, 4 USB 2.0, série, paralela, PS/2, SATA |

A Wikipédia diz que o software não passa entre a Type X e a Type X2, por causa
de diferenças nos drivers do Windows XP Embedded. Isso aqui é irrelevante, já
que os jogos deixaram de correr em Windows.

## O que o runtime emula {#what-the-runtime-emulates}

| Componente da máquina | No typex2-recomp |
|---|---|
| CPU x86 | Código recompilado para C; uma thread do anfitrião por cada thread do guest, a correr em paralelo. Em ARM, as escritas partilhadas são ordenadas para manter a semântica de memória x86 (`X2_TSO`). |
| Windows XP | Implementações no anfitrião das funções importadas: kernel32, user32, gdi32, criptografia do advapi32, ole32, winmm, stubs de Winsock (`runtime/src/hle/`). |
| GPU, Direct3D 9 | Objetos D3D9 / D3DX como objetos COM do anfitrião. Os frames são gravados na thread do jogo e reproduzidos com OpenGL 3.3 / GLES 3.2. Os shaders são traduzidos para GLSL a partir de bytecode, assembly, código HLSL ou efeitos compilados; o pipeline de função fixa passa a shaders gerados. |
| Som | DirectSound misturado pelo runtime, com saída através do SDL3 ou do libretro. |
| Vídeos | Grafos DirectShow descodificados com FFmpeg (WMV / WMA). |
| Placa de I/O JVS | Emulada em COM2 (`runtime/src/jvs.c`): endereçamento, interruptores, moedas, analógico, luzes. Responde também ao handshake de controlador que o BlazBlue CT envia antes do JVS. |
| Botões de teste / serviço, moedeiro | Teclado, comando (Select = moeda, mantenha premido para o teste) ou overlay tátil. |
| Disco rígido | A pasta do jogo. As gravações vão para onde o jogo as escreve (`sv/`, `Ranking/`, ...). |
