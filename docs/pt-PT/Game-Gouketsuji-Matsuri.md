<!-- translated from docs/Game-Gouketsuji-Matsuri.md at 733af81 -->

# Gouketsuji Ichizoku Matsuri Senzo Kuyou

> **Tradução de 2026-12-23.** Esta página pode estar desatualizada: a [página em inglês](../Game-Gouketsuji-Matsuri.md) é a referência mais exata e atual. <!-- i18n-notice -->

![Gouketsuji Ichizoku Matsuri Senzo Kuyou, a correr no typex2-recomp](../images/goketsuji.jpg)

| | |
|---|---|
| Placa | Type X2, NESiCAxLive (Atlus / Noise Factory; esta build: versão 1.0.1, 2011/12/1) |
| id em `games/` | `goketsuji` |
| Estado | **Jogável** no macOS e na app Android: modo attract com o vídeo de abertura, moeda / start, seleção de personagens, combates com som e o menu de teste. Os combates correm a 60 fps no tablet de testes, na app e no core do RetroArch (aí, um combate com script). |
| Executável | `Game.exe` (o runtime e o launcher encontram-no independentemente de maiúsculas e minúsculas). |
| SHA-256 testado | `49efbf1cc34ce912eec5385224fdd0ea5be9736cd25cf2fb83e59fc5e3bb509d` (`Game.exe`); ver [executáveis testados](Game-Status.md#tested-executables) |
| Resoluções | 640×480 |

## Controlos {#controls}

O próprio BUTTON SETTINGS do jogo coloca o soco fraco / forte nos botões 1 e
2 da máquina e o pontapé fraco / forte em 4 e 5, os mesmos botões que o A C
sobre B D do KOF, por isso os comandos recebem o esquema do KOF com os botões
chamados LP HP / LK HK. Cada jogador é um nó de I/O separado; o interruptor
de teste (F2, ou mantenha Select premido) abre o menu de teste, que está em
japonês. Esquemas: [Controlos](Controls.md).

## O que foi preciso {#what-it-needed}

- **iDmacDrv32.dll.** As máquinas NESiCAxLive leem os controlos através da
  placa "FAST I/O" da Taito, aberta por ordinal a partir do `iDmacDrv32.dll`
  e consultada como registos: palavras de estado dos nós em 0x4000 / 0x4004
  (os dois nós têm de aparecer como ligados, ou o jogo para em FAST IO
  INITIALIZE ERROR), uma palavra de entrada por jogador em 0x4120 / 0x41a0,
  contadores de moedas em 0x4140 / 0x41c0. O `hle/idmac.c` serve-os a partir
  do mesmo estado de entrada da placa JVS (`jvs_get_switches`). O
  `GetProcAddress` resolve agora ordinais.
- **setjmp / longjmp.** O sistema de tarefas do jogo termina uma tarefa com
  um `longjmp` de volta ao seu escalonador. O recompilador reconhece o
  `_setjmp3` do MSVC e emparelha cada chamada com um `setjmp` do host no mesmo
  frame; quando o `longjmp` do guest salta de volta para o endereço de
  retorno dessa chamada, o dispatcher faz `longjmp` do host para lá
  (`X2_SETJMP`, `dispatch.c`). O KOF XII, XIII, XIII Climax e o SSF4 também
  chamam `_setjmp3` (os seus descodificadores de imagem), sem problemas.
- **ID3DXSprite e ID3DXFont.** Tudo é desenhado com `ID3DXSprite`
  (`hle/d3dx_sprite.c`: quads em espaço de ecrã postos em fila pelo `Draw`,
  desenhados no `End` através dos próprios métodos do dispositivo), e o menu
  de teste com `ID3DXFont` (`hle/d3dx_font.c`: glifos do backend de fontes do
  host numa textura atlas, desenhados como sprites).
- **O vídeo de abertura.** Um sample grabber que pede RGB24 no tamanho do
  vídeo (estava fixo no YV12 a 1280×720 do KOF XII: o jogo copiava 720 linhas
  para uma textura de 480 linhas), um `IVideoWindow`, e um
  `IMediaEvent::WaitForCompletion` que só indica a conclusão no fim (dizia
  "concluído" de imediato, por isso o vídeo parava após um frame).
- **Cliente NESiCAxLive.** O jogo procura o cliente através de um named pipe,
  de memória partilhada e de `HKLM\SOFTWARE\TAITO\NESiCAxLive`; sem nenhum
  deles, joga com as suas predefinições. Os file mappings e as chamadas de
  registo wide estão implementados para ele.
- **Buffers de som como anéis de bytes.** A música e as vozes chegam em blocos
  de 22050 bytes a buffers DirectSound de 56447 bytes (16 bits estéreo) e
  14111 bytes (16 bits mono), tamanhos que não são frames inteiros, em
  offsets que dão a volta ao tamanho do buffer. Após cada volta, os frames
  começam alguns bytes mais à frente; o `hle/dsound.c` acompanha isso
  (`phase`) e lê frames através do fim do buffer. Lê-los a partir de offsets
  alinhados aos frames soava a ruído de banda larga
  ([#13](https://github.com/PabloVSouza/typex2-recomp/issues/13)).
- **Definições.** O `Debug.ini` é lido (e escrito pelo menu de teste) com
  `GetPrivateProfileIntW` / `WritePrivateProfileStringW`.
- **Maiúsculas e minúsculas.** O jogo pede `data\effect\...` na sua pasta
  `Data/Effect`: em armazenamento que distingue maiúsculas de minúsculas
  (Android, Linux), os caminhos são comparados sem as distinguir.
- **60 fps no RetroArch** exigiram três alterações (corria a cerca de 46 nos
  combates):
  - O jogo constrói cada grupo de sprites num target de 2048x1024 na sua
    própria resolução e copia-o para o backbuffer, trocando de target cerca de
    146 vezes por frame. Um backbuffer maior não acrescenta pormenor, por isso
    é renderizado a 1x (o `X2_BB_SCALE` continua a sobrepor-se): cerca de 4 ms
    a menos de tempo de GPU por frame na Mali-G57 do tablet.
  - O core reproduz os frames numa thread própria (todos os jogos), para que
    esse trabalho se sobreponha às esperas de vídeo e áudio do RetroArch em
    vez de se somar a elas.
  - O limitador de frames do próprio jogo (o seu ciclo principal em
    `0x4be530` espera até 15.78 ms após o frame anterior) é desligado no core:
    entrava em batimento com o relógio do RetroArch (o `X2_LIMITER=1`
    mantém-no).

## Problemas conhecidos {#known-issues}

