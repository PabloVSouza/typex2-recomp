<!-- translated from docs/Game-KOF-98-UM.md at 733af81 -->

# The King of Fighters '98 Ultimate Match

> **Tradução de 2026-12-23.** Esta página pode estar desatualizada: a [página em inglês](../Game-KOF-98-UM.md) é a referência mais exata e atual. <!-- i18n-notice -->

![The King of Fighters '98 Ultimate Match, a correr no typex2-recomp](../images/kof98um.jpg)

| | |
|---|---|
| Placa | Type X (2008, SNK Playmore): o primeiro jogo Type X do projeto |
| id em `games/` | `kof98um` |
| Estado | **Jogável** no macOS e no RetroArch em Android: modo attract, moeda / start, seleção de equipa e combates com cenários completos e som; 60 fps no tablet de testes (pior pausa de cerca de 120 ms numa sessão de 5 minutos). A app Android corre um combate com script a 60 fps. |
| Executável | `launcher.exe`. O runtime procura `game.exe` e depois `launcher.exe`. |
| SHA-256 testado | `34df7228c337bfc37bce881bef384a5bc15136b28c2fd7651c3f99fa03d507fa` (`launcher.exe`); ver [executáveis testados](Game-Status.md#tested-executables) |
| Resoluções | 640×480 |

## Controlos {#controls}

O mesmo painel e esquema predefinido do [KOF XII](Game-KOF-XII.md). O INPUT
TEST do jogo confirma A B C D em SHOT1, SHOT4, SHOT2 e SHOT5 da máquina. O
menu de teste abre com o botão de teste (F2, ou mantenha Select premido).

## O que foi preciso {#what-it-needed}

- **Gráficos de pipeline fixo.** O jogo desenha em parte com o pipeline fixo
  do Direct3D (`SetFVF` e texture stage states, sem shaders). O `gfx/ffp.c`
  gera os shaders vs_2_0 / ps_2_0 equivalentes, que seguem depois o caminho
  normal dos shaders. Consulte [Arquitetura](Architecture.md).
- **Os vértices pré-transformados saltam o vertex shader.** Os cenários são
  desenhados com `SetFVF(XYZRHW | DIFFUSE | TEX1)` enquanto o vertex shader
  do próprio jogo continua associado. No D3D9, os vértices pré-transformados
  (XYZRHW) contornam o processamento de vértices, por isso a matriz do
  shader, que mapeia um espaço de 320 de largura, não se pode aplicar a estas
  posições em píxeis de 640×480.
- **Gráficos com paleta.** Os sprites e os tiles dos cenários são texturas de
  índices L8, consultadas numa paleta A4R4G4B4 de 16×256 pelos pixel shaders
  do jogo.
- **Threads de curta duração.** Cada temporizador de som é um `timeSetEvent`
  de disparo único rearmado a cada 16 ms. Cada slot de temporizador mantém
  agora uma thread reutilizável; uma thread por temporizador esgotava a
  tabela de handles do tablet em poucos minutos. As pilhas e os blocos das
  threads também são libertados quando uma thread termina; antes, o espaço
  de endereços esgotava-se ao fim de cerca de 30 segundos.
- **PulseEvent.** As threads de som esperam pelo `PulseEvent` do
  temporizador. A versão antiga set-yield-reset deixava-as à fome, por isso
  não havia som. Quem espera compara agora um contador de pulsos.
- **Peças do Windows.** `PostMessageA`, `wsprintfA`, `GetMessageA`, stubs de
  pintura e de diálogos (uma caixa About por trás de um menu que ninguém
  consegue abrir), `SetCurrentDirectoryA`, o alias do D3DX de depuração
  `d3dx9d_36.dll`, `D3DXGetShaderVersion`.

## Problemas conhecidos {#known-issues}

- O jogo volta a enviar a sua paleta, todos os nove níveis de mip, em cada
  frame. Até agora é inofensivo: o tablet mantém 60 fps com cerca de 3 ms de
  trabalho do jogo por frame.
