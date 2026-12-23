<!-- translated from docs/Game-Persona-4-Arena.md at 733af81 -->

# Persona 4 The Ultimate in Mayonaka Arena

> **Tradução de 2026-12-23.** Esta página pode estar desatualizada: a [página em inglês](../Game-Persona-4-Arena.md) é a referência mais precisa e atual. <!-- i18n-notice -->

![Persona 4 The Ultimate in Mayonaka Arena, rodando no typex2-recomp](../images/p4u.jpg)

| | |
|---|---|
| Placa | Type X2, NESiCAxLive (Atlus / Arc System Works; este build: versão 1.03, 2012/9/20) |
| id em `games/` | `p4u` |
| Status | **Jogável** no macOS e no app Android: modo attract com os seus vídeos, título, ficha / start, seleção de personagem, seleção de cor, lutas com som, o menu de teste. As lutas rodam a 60 fps no tablet de teste (cerca de 8,5 ms de trabalho do jogo por frame); o RetroArch ainda não foi testado. |
| Executável | `game.exe` (dumps no formato do TeknoParrot funcionam) |
| SHA-256 testado | `c05040a80dc4573dc5b6aee436175f7afffdfacf688cb10659f33c7f803d0326` (`game.exe`); veja [executáveis testados](Game-Status.md#tested-executables) |
| Resoluções | 1280×768 (HD); 640×480 (SD: a imagem 5:3 entre faixas) |
| Requer | a sua chave de descriptografia: o launcher a busca para `TypeXmulti/txac/` ([Launcher](Launcher.md#decryption-keys)) |

## Controles {#controls}

A B C D (ataque fraco e forte, persona fraca e forte) nos botões SHOT1-4 do
gabinete em linha, como no BlazBlue (o INPUT DEVICE TEST do menu de teste mostra
os botões 1-5): os controles recebem o layout do BlazBlue e o `X2_PAD` usa os
números 1-4. O cartão How to Play do jogo os desenha como A C sobre B D. O menu de
teste abre com o botão de teste (F2, ou segure Select). [Controles](Controls.md).

## O que foi preciso {#what-it-needed}

- **XACT 3**, a engine de som da Microsoft, que o jogo cria via COM: o
  `hle/xact.c` lê as configurações globais, os sound banks (cues, sounds, tracks,
  wave events, variações) e os wave banks em memória (MS ADPCM) e mixa as cues na
  saída do DirectSound. Os banks vêm em arquivos `.pac` (`FPAC`: um wave bank e um
  sound bank cada).
- **O seu cliente NESiCAxLive** responde mais coisas que o do KOF 2002 UM: cada
  resposta começa com um status que o jogo verifica (1 = ok), o hello não traz
  `card_id` (só a chave já significa um cartão, o que leva ao MSXML 4), o estado do
  cartão (requisição 0x2) recebe "sem cartão" (0x106), o início do jogo (0x4)
  recebe 0x110 e o log de receita (0x1d) recebe 0x124 com os 8 primeiros bytes da
  requisição repetidos. O jogo então roda offline ("NESiCA can't be used"). As suas
  cenas esperam até a fila de tarefas do NESiCA ficar vazia, então uma requisição
  sem resposta deixa a tela preta.
- **A sua chave de descriptografia.** Os scripts dos personagens e outros dados
  são criptografados com TXAC; a chave pertence ao gabinete, não ao dump. O
  projeto não contém nenhuma chave: o launcher a baixa (veja acima).
- **Detalhes do Windows:** `d3dx9_40.dll`, `CreateFontA` (uma fonte de verdade: um
  handle substituto deixava o `GetGlyphOutline` sem fonte e o jogo lançava
  `bad_alloc`), base64 no `crypt32.dll`, arquivos de fonte privados
  (`AddFontResourceExA`: as fontes Rodin e Skip do jogo não estão na pasta, fontes
  do sistema as substituem).
- **Texturas de volume** (`D3DXCreateVolumeTextureFromFileInMemoryEx`, um arquivo
  DXT1 de 128×128×8): algumas fases carregam uma, entre elas o estúdio de TV. Antes
  de as texturas de volume serem suportadas, o carregamento falhava e o jogo
  travava ao usar a textura, no início da fase
  ([#12](https://github.com/PabloVSouza/typex2-recomp/issues/12)).

## Problemas conhecidos {#known-issues}

- As fontes próprias do jogo (FOT-NewRodinPro, FOT-Skip) não estão no dump: o
  texto dos menus usa uma fonte do sistema.
- XACT: curvas RPC, efeitos DSP e transições de música ainda não foram feitos.
