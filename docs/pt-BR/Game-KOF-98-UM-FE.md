<!-- translated from docs/Game-KOF-98-UM-FE.md at 733af81 -->

# The King of Fighters '98 Ultimate Match Final Edition

> **Tradução de 2026-12-23.** Esta página pode estar desatualizada: a [página em inglês](../Game-KOF-98-UM-FE.md) é a referência mais precisa e atual. <!-- i18n-notice -->

![The King of Fighters '98 Ultimate Match Final Edition, rodando no typex2-recomp](../images/kof98umfe.jpg)

| | |
|---|---|
| Placa | Type X2, NESiCAxLive (SNK Playmore, 2011; este build: versão 1.10, 2011/11/25) |
| id em `games/` | `kof98umfe` |
| Status | **Jogável** no macOS e no app Android: modo attract, ficha / start, o aviso do NESiCA, How to Play, seleção de modo, de membros e de ordem, lutas, o menu de teste. As lutas rodam a 60 fps no tablet de teste (cerca de 3 ms de trabalho do jogo por frame); o RetroArch ainda não foi testado. |
| Executável | `game.exe` (dumps no formato do TeknoParrot funcionam: os arquivos extras na pasta são ignorados) |
| SHA-256 testado | `61948abaaabb1b4dba9fa443936978e053fef15b741d917f287fea0cb38190ca` (`game.exe`); veja [executáveis testados](Game-Status.md#tested-executables) |
| Resoluções | 640×480 |

## Controles {#controls}

O INPUT SETTING do menu de teste coloca o soco fraco / forte nos botões A e B do
gabinete e o chute fraco / forte nos D e E (o INPUT TEST mostra A-F em SHOT1-6):
o layout do KOF XII (SHOT1 SHOT2 sobre SHOT4 SHOT5), então os controles recebem o
layout do KOF e as letras a-d do `X2_PAD` funcionam como nos outros jogos de KOF.
O menu de teste abre com o botão de teste (F2, ou segure Select).
[Controles](Controls.md).

## O que foi preciso {#what-it-needed}

Quase nada de novo: o jogo é feito como o KOF 2002 UM e usa as mesmas peças.

- **I/O.** Os controles vêm da placa FAST I/O da Taito (`iDmacDrv32.dll`, como no
  Goketsuji e no KOF 2002 UM); o dispositivo JVS na COM2 é o leitor de cartões
  NESiCA (sem cartão). O pipe do cliente NESiCAxLive é o do KOF 2002 UM
  (`hle/nesys.c`).
- **Shift-JIS.** O aviso do NESiCA e o menu de teste são texto em japonês
  desenhado com `GetGlyphOutlineA`: o jogo roda com a code page 932, como os
  outros jogos NESiCAxLive.
- **Arquivos BMP no D3DX.** As telas de logo são BMPs de 24 bits carregados com
  `D3DXCreateTextureFromFileExA`, que só lia DDS e PNG. O jogo adiciona cada
  textura carregada a uma lista sem verificar o resultado, então um carregamento
  que falhava colocava ali um ponteiro inválido (uma textura de paleta), liberado
  duas vezes quando o modo attract recomeça: um travamento depois de cerca de dois
  minutos. O D3DX agora lê BMPs sem compressão (8, 24 e 32 bits). O KOF 2002 UM
  carrega os mesmos arquivos e tinha o mesmo travamento.

## Problemas conhecidos {#known-issues}

- Na seleção de membros, toques automatizados mais curtos que cerca de
  10 frames não eram registrados (os mais longos funcionam).
