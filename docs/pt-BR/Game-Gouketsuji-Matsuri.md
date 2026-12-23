<!-- translated from docs/Game-Gouketsuji-Matsuri.md at 733af81 -->

# Gouketsuji Ichizoku Matsuri Senzo Kuyou

> **Tradução de 2026-12-23.** Esta página pode estar desatualizada: a [página em inglês](../Game-Gouketsuji-Matsuri.md) é a referência mais precisa e atual. <!-- i18n-notice -->

![Gouketsuji Ichizoku Matsuri Senzo Kuyou, rodando no typex2-recomp](../images/goketsuji.jpg)

| | |
|---|---|
| Placa | Type X2, NESiCAxLive (Atlus / Noise Factory; este build: versão 1.0.1, 2011/12/1) |
| id em `games/` | `goketsuji` |
| Status | **Jogável** no macOS e no app Android: modo attract com o vídeo de abertura, ficha / start, seleção de personagens, lutas com som, e o menu de teste. As lutas rodam a 60 fps no tablet de teste, no app e no core do RetroArch (lá, uma luta automatizada). |
| Executável | `Game.exe` (o runtime e o launcher o encontram independentemente de maiúsculas e minúsculas). |
| SHA-256 testado | `49efbf1cc34ce912eec5385224fdd0ea5be9736cd25cf2fb83e59fc5e3bb509d` (`Game.exe`); veja [executáveis testados](Game-Status.md#tested-executables) |
| Resoluções | 640×480 |

## Controles {#controls}

O próprio BUTTON SETTINGS do jogo coloca o soco fraco / forte nos botões 1 e 2
do gabinete e o chute fraco / forte nos 4 e 5, os mesmos botões do A C sobre
B D do KOF, então os controles recebem o layout do KOF com os botões chamados
LP HP / LK HK. Cada jogador é um nó de I/O separado; o botão de teste (F2, ou
segure Select) abre o menu de teste, que está em japonês. Layouts:
[Controles](Controls.md).

## O que foi preciso {#what-it-needed}

- **iDmacDrv32.dll.** Os gabinetes NESiCAxLive leem os controles pela placa
  "FAST I/O" da Taito, aberta por ordinal a partir do `iDmacDrv32.dll` e
  consultada como registradores: words de status dos nós em 0x4000 / 0x4004 (os
  dois nós precisam aparecer como conectados, ou o jogo para em FAST IO
  INITIALIZE ERROR), uma word de entrada por jogador em 0x4120 / 0x41a0,
  contadores de fichas em 0x4140 / 0x41c0. O `hle/idmac.c` os serve a partir do
  mesmo estado de entrada da placa JVS (`jvs_get_switches`). O `GetProcAddress`
  agora resolve ordinais.
- **setjmp / longjmp.** O sistema de tarefas do jogo termina uma tarefa com
  `longjmp` de volta para o seu escalonador. O recompilador reconhece o
  `_setjmp3` do MSVC e pareia cada chamada a ele com um `setjmp` do host no mesmo
  frame; quando o `longjmp` do guest pula de volta para o endereço de retorno
  dessa chamada, o dispatcher faz `longjmp` do host para lá (`X2_SETJMP`,
  `dispatch.c`). O KOF XII, o XIII, o XIII Climax e o SSF4 também chamam o
  `_setjmp3` (nos seus decodificadores de imagem), sem problemas.
- **ID3DXSprite e ID3DXFont.** Tudo é desenhado com `ID3DXSprite`
  (`hle/d3dx_sprite.c`: quads em espaço de tela enfileirados pelo `Draw`,
  desenhados no `End` pelos próprios métodos do device), e o menu de teste com
  `ID3DXFont` (`hle/d3dx_font.c`: glifos do backend de fontes do host em uma
  textura atlas, desenhados como sprites).
- **O vídeo de abertura.** Um sample grabber pedindo RGB24 no tamanho do vídeo
  (ele estava fixo no YV12 em 1280×720 do KOF XII: o jogo copiava 720 linhas para
  uma textura de 480 linhas), um `IVideoWindow`, e o
  `IMediaEvent::WaitForCompletion` informando a conclusão só no final (ele dizia
  "complete" de imediato, então o vídeo parava depois de um frame).
- **Cliente NESiCAxLive.** O jogo procura o cliente por um named pipe, memória
  compartilhada e `HKLM\SOFTWARE\TAITO\NESiCAxLive`; sem nenhum deles, ele roda
  com os seus padrões. Os file mappings e as chamadas wide do registro foram
  implementados para ele.
- **Buffers de som como anéis de bytes.** A música e as vozes são transmitidas em
  blocos de 22050 bytes para buffers do DirectSound de 56447 bytes (estéreo de
  16 bits) e 14111 bytes (mono de 16 bits), tamanhos que não são frames inteiros,
  em offsets que dão a volta no tamanho do buffer. Depois de cada volta, os frames
  começam alguns bytes mais adiante; o `hle/dsound.c` acompanha isso (`phase`) e
  lê frames que atravessam o fim do buffer. Lê-los a partir de offsets alinhados
  aos frames tocava como ruído de banda larga
  ([#13](https://github.com/PabloVSouza/typex2-recomp/issues/13)).
- **Configurações.** O `Debug.ini` é lido (e gravado pelo menu de teste) com
  `GetPrivateProfileIntW` / `WritePrivateProfileStringW`.
- **Maiúsculas e minúsculas.** O jogo pede `data\effect\...` na sua pasta
  `Data/Effect`: em armazenamento que diferencia maiúsculas de minúsculas
  (Android, Linux), os caminhos são comparados sem diferenciar.
- **60 fps no RetroArch** exigiu três mudanças (rodava a cerca de 46 nas lutas):
  - O jogo monta cada grupo de sprites em um target de 2048x1024 na sua própria
    resolução e o copia para o backbuffer, trocando de target cerca de 146 vezes
    por frame. Um backbuffer maior não acrescenta detalhe, então ele é
    renderizado em 1x (`X2_BB_SCALE` ainda tem prioridade): cerca de 4 ms a menos
    de tempo de GPU por frame na Mali-G57 do tablet.
  - O core reproduz os frames em uma thread própria (todos os jogos), então esse
    trabalho se sobrepõe às esperas de vídeo e áudio do RetroArch em vez de se
    somar a elas.
  - O limitador de frames do próprio jogo (o seu laço principal em `0x4be530`
    espera até 15,78 ms depois do frame anterior) é desligado no core: ele entrava
    em conflito com o relógio do RetroArch (`X2_LIMITER=1` o mantém).

## Problemas conhecidos {#known-issues}
