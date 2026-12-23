<!-- translated from docs/Game-Persona-4-Arena.md at 733af81 -->

# Persona 4 The Ultimate in Mayonaka Arena

> **Tradução de 2026-12-23.** Esta página pode estar desatualizada: a [página em inglês](../Game-Persona-4-Arena.md) é a referência mais exata e atual. <!-- i18n-notice -->

![Persona 4 The Ultimate in Mayonaka Arena, a correr no typex2-recomp](../images/p4u.jpg)

| | |
|---|---|
| Placa | Type X2, NESiCAxLive (Atlus / Arc System Works; esta build: versão 1.03, 2012/9/20) |
| id em `games/` | `p4u` |
| Estado | **Jogável** no macOS e na app Android: modo attract com os seus vídeos, título, moeda / start, seleção de personagens, seleção de cor, combates com som, o menu de teste. Os combates correm a 60 fps no tablet de testes (cerca de 8.5 ms de trabalho do jogo por frame); RetroArch ainda não testado. |
| Executável | `game.exe` (dumps no formato do TeknoParrot funcionam) |
| SHA-256 testado | `c05040a80dc4573dc5b6aee436175f7afffdfacf688cb10659f33c7f803d0326` (`game.exe`); ver [executáveis testados](Game-Status.md#tested-executables) |
| Resoluções | 1280×768 (HD); 640×480 (SD: a imagem 5:3 entre barras) |
| Requer | a sua chave de desencriptação: o launcher obtém-na para `TypeXmulti/txac/` ([Launcher](Launcher.md#decryption-keys)) |

## Controlos {#controls}

A B C D (ataque fraco e forte, persona fraca e forte) em SHOT1-4 da máquina
em linha, como no BlazBlue (o INPUT DEVICE TEST do menu de teste mostra os
botões 1-5): os comandos recebem o esquema do BlazBlue e o `X2_PAD` usa os
números 1-4. O cartão How to Play do jogo desenha-os como A C sobre B D. O
menu de teste abre com o interruptor de teste (F2, ou mantenha Select
premido). [Controlos](Controls.md).

## O que foi preciso {#what-it-needed}

- **XACT 3**, o motor de som da Microsoft, que o jogo cria através de COM:
  o `hle/xact.c` lê as definições globais, os sound banks (cues, sounds,
  tracks, wave events, variações) e os wave banks em memória (MS ADPCM) e
  mistura as cues na saída DirectSound. Os bancos vêm em ficheiros `.pac`
  (`FPAC`: um wave bank e um sound bank cada).
- **O seu cliente NESiCAxLive** responde a mais do que o do KOF 2002 UM: cada
  resposta começa com um estado que o jogo verifica (1 = ok), o hello não
  traz `card_id` (só a chave já significa um cartão, o que leva ao MSXML 4),
  o estado do cartão (pedido 0x2) recebe "sem cartão" (0x106), o início do
  jogo (0x4) recebe 0x110 e o registo de receitas (0x1d) recebe 0x124 com os
  primeiros 8 bytes do pedido repetidos. O jogo corre então offline ("NESiCA
  can't be used"). As suas cenas esperam até a fila de tarefas NESiCA estar
  vazia, por isso um pedido sem a sua resposta deixa o ecrã preto.
- **A sua chave de desencriptação.** Os scripts das personagens e outros dados
  estão encriptados com TXAC; a chave pertence à máquina, não ao dump. O
  projeto não contém nenhuma chave: o launcher transfere-a (ver acima).
- **Peças do Windows:** `d3dx9_40.dll`, `CreateFontA` (uma fonte real: um
  handle substituto deixava o `GetGlyphOutline` sem fonte e o jogo lançava
  `bad_alloc`), base64 em `crypt32.dll`, ficheiros de fontes privadas
  (`AddFontResourceExA`: as fontes Rodin e Skip do jogo não estão na pasta,
  são substituídas por fontes do sistema).
- **Texturas de volume** (`D3DXCreateVolumeTextureFromFileInMemoryEx`, um
  ficheiro DXT1 de 128×128×8): alguns cenários carregam uma, entre eles o
  estúdio de TV. Antes de os volumes serem suportados, o carregamento falhava
  e o jogo crashava ao usar a textura, no início do cenário
  ([#12](https://github.com/PabloVSouza/typex2-recomp/issues/12)).

## Problemas conhecidos {#known-issues}

- As suas próprias fontes (FOT-NewRodinPro, FOT-Skip) não estão no dump: o
  texto dos menus usa uma fonte do sistema.
- XACT: as curvas RPC, os efeitos DSP e as transições de música ainda não
  estão feitos.
