<!-- translated from docs/Game-KOF-98-UM.md at 733af81 -->

# The King of Fighters '98 Ultimate Match

> **Tradução de 2026-12-23.** Esta página pode estar desatualizada: a [página em inglês](../Game-KOF-98-UM.md) é a referência mais precisa e atual. <!-- i18n-notice -->

![The King of Fighters '98 Ultimate Match, rodando no typex2-recomp](../images/kof98um.jpg)

| | |
|---|---|
| Placa | Type X (2008, SNK Playmore): o primeiro jogo de Type X do projeto |
| id em `games/` | `kof98um` |
| Status | **Jogável** no macOS e no RetroArch no Android: modo attract, ficha / start, seleção de equipe e lutas com as fases completas e som; 60 fps no tablet de teste (pior pausa de cerca de 120 ms em uma sessão de 5 minutos). O app Android roda uma luta automatizada a 60 fps. |
| Executável | `launcher.exe`. O runtime procura o `game.exe` e depois o `launcher.exe`. |
| SHA-256 testado | `34df7228c337bfc37bce881bef384a5bc15136b28c2fd7651c3f99fa03d507fa` (`launcher.exe`); veja [executáveis testados](Game-Status.md#tested-executables) |
| Resoluções | 640×480 |

## Controles {#controls}

Mesmo painel e mesmo layout padrão do [KOF XII](Game-KOF-XII.md). O INPUT TEST
do jogo confirma A B C D nos botões SHOT1, SHOT4, SHOT2 e SHOT5 do gabinete. O
menu de teste abre com o botão de teste (F2, ou segure Select).

## O que foi preciso {#what-it-needed}

- **Gráficos de função fixa.** O jogo desenha em parte com o pipeline de função
  fixa do Direct3D (`SetFVF` e texture stage states, sem shaders).
  O `gfx/ffp.c` gera os shaders vs_2_0 / ps_2_0 equivalentes, que então seguem o
  caminho normal de shaders. Veja [Arquitetura](Architecture.md).
- **Vértices pré-transformados pulam o vertex shader.** As fases são desenhadas
  com `SetFVF(XYZRHW | DIFFUSE | TEX1)` enquanto o vertex shader do próprio jogo
  ainda está ativo. No D3D9, vértices pré-transformados (XYZRHW) ignoram o
  processamento de vértices, então a matriz do shader, que mapeia um espaço de
  320 de largura, não pode ser aplicada a essas posições de pixel em 640×480.
- **Gráficos com paleta.** Os sprites e os tiles das fases são texturas de índice
  L8, consultadas pelos pixel shaders do jogo em uma paleta A4R4G4B4 de 16×256.
- **Threads de vida curta.** Cada timer de som é um `timeSetEvent` de disparo
  único rearmado a cada 16 ms. Cada slot de timer agora mantém uma thread
  reutilizável; uma thread por timer esgotava a tabela de handles no tablet em
  poucos minutos. As pilhas e os blocos das threads também são liberados quando
  uma thread termina; antes, o espaço de endereçamento acabava depois de cerca de
  30 segundos.
- **PulseEvent.** As threads de som esperam pelo `PulseEvent` do timer. A versão
  antiga de definir-ceder-resetar as deixava sem vez, então não havia som. Quem
  espera agora compara um contador de pulsos.
- **Detalhes do Windows.** `PostMessageA`, `wsprintfA`, `GetMessageA`, stubs de
  pintura e de diálogos (uma caixa About atrás de um menu que ninguém consegue
  abrir), `SetCurrentDirectoryA`, o alias de D3DX de depuração `d3dx9d_36.dll`,
  `D3DXGetShaderVersion`.

## Problemas conhecidos {#known-issues}

- O jogo reenvia a sua paleta, com todos os nove níveis de mip, a cada frame.
  Até agora isso não faz mal: o tablet mantém 60 fps com cerca de 3 ms de
  trabalho do jogo por frame.
