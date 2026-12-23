<!-- translated from docs/Game-KOF-98-UM-FE.md at 733af81 -->

# The King of Fighters '98 Ultimate Match Final Edition

> **Tradução de 2026-12-23.** Esta página pode estar desatualizada: a [página em inglês](../Game-KOF-98-UM-FE.md) é a referência mais exata e atual. <!-- i18n-notice -->

![The King of Fighters '98 Ultimate Match Final Edition, a correr no typex2-recomp](../images/kof98umfe.jpg)

| | |
|---|---|
| Placa | Type X2, NESiCAxLive (SNK Playmore, 2011; esta build: versão 1.10, 2011/11/25) |
| id em `games/` | `kof98umfe` |
| Estado | **Jogável** no macOS e na app Android: modo attract, moeda / start, o aviso NESiCA, How to Play, seleção de modo, membros e ordem, combates, o menu de teste. Os combates correm a 60 fps no tablet de testes (cerca de 3 ms de trabalho do jogo por frame); RetroArch ainda não testado. |
| Executável | `game.exe` (dumps no formato do TeknoParrot funcionam: os ficheiros extra na pasta são ignorados) |
| SHA-256 testado | `61948abaaabb1b4dba9fa443936978e053fef15b741d917f287fea0cb38190ca` (`game.exe`); ver [executáveis testados](Game-Status.md#tested-executables) |
| Resoluções | 640×480 |

## Controlos {#controls}

O INPUT SETTING do menu de teste coloca o soco fraco / forte nos botões A e B
da máquina e o pontapé fraco / forte em D e E (o INPUT TEST mostra A-F em
SHOT1-6): o esquema do KOF XII (SHOT1 SHOT2 sobre SHOT4 SHOT5), por isso os
comandos recebem o esquema do KOF e as letras a-d do `X2_PAD` funcionam como
nos outros jogos KOF. O menu de teste abre com o interruptor de teste (F2, ou
mantenha Select premido). [Controlos](Controls.md).

## O que foi preciso {#what-it-needed}

Quase nada de novo: o jogo é feito como o KOF 2002 UM e usa as mesmas peças.

- **I/O.** Os controlos vêm da placa FAST I/O da Taito (`iDmacDrv32.dll`,
  como no Goketsuji e no KOF 2002 UM); o dispositivo JVS em COM2 é o leitor de
  cartões NESiCA (sem cartão). O pipe do cliente NESiCAxLive é o do
  KOF 2002 UM (`hle/nesys.c`).
- **Shift-JIS.** O aviso NESiCA e o menu de teste são texto em japonês
  desenhado com `GetGlyphOutlineA`: o jogo corre com a página de código 932,
  como os outros jogos NESiCAxLive.
- **Ficheiros BMP no D3DX.** Os ecrãs de logótipos são BMPs de 24 bits
  carregados com `D3DXCreateTextureFromFileExA`, que só lia DDS e PNG. O jogo
  acrescenta cada textura carregada a uma lista sem verificar o resultado,
  por isso um carregamento falhado deixava lá um ponteiro antigo (uma textura
  de paleta), libertado duas vezes quando o modo attract recomeça: um crash
  ao fim de cerca de dois minutos. O D3DX lê agora BMPs sem compressão (8, 24
  e 32 bits). O KOF 2002 UM carrega os mesmos ficheiros e tinha o mesmo
  crash.

## Problemas conhecidos {#known-issues}

- Na seleção de membros, toques com script mais curtos do que cerca de
  10 frames eram perdidos (os mais longos funcionam).
