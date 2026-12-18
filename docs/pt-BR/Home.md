<!-- translated from docs/Home.md at 94cebc6 -->

# Documentação do typex2-recomp

> **Tradução de 2026-12-17.** Esta página pode estar desatualizada: a [página em inglês](../Home.md) é a referência mais precisa e atual. <!-- i18n-notice -->

O typex2-recomp transforma jogos de fliperama da Taito Type X2, que são
programas x86 de 32 bits para Windows XP, em programas nativos para macOS e
Android. É recompilação estática, não emulação:
- O `x2recomp` traduz o `game.exe` do jogo para C, uma única vez, antes de jogar.
- Um runtime em C fornece o que o jogo espera do Windows: memória, threads,
  Win32, Direct3D 9, D3DX, DirectSound, DirectShow e a placa de I/O do fliperama.

Cada jogo então roda de uma de duas formas:
- um app independente (SDL3; aberto pelo ES-DE no Android);
- um core do RetroArch que contém todos os jogos suportados.

### Comparado com o TeknoParrot {#compared-with-teknoparrot}

| | TeknoParrot / OpenParrot | typex2-recomp |
|---|---|---|
| Como | Roda o `game.exe` original no Windows, emulando ao redor dele o hardware do gabinete (placa de I/O, dongle, serviço NESiCAxLive) | Traduz o `game.exe` para código nativo uma única vez; reimplementa o Windows, o Direct3D 9, o som e o hardware do gabinete |
| Roda em | PCs com Windows (x86) | Android (ARM), macOS (Apple Silicon); também há builds para Windows e Linux |
| Gráficos | O próprio Direct3D do PC | Vulkan, Metal ou OpenGL, pelo nosso Direct3D 9 |
| Front ends | O próprio launcher | O próprio launcher e app, RetroArch, ES-DE |
| Jogos | Centenas, de vários PCs de fliperama | Os portados aqui ([Status dos jogos](Game-Status.md)); cada um exige um trabalho próprio |
| Arquivos dos jogos | Seus próprios dumps | Seus próprios dumps; dumps no formato do TeknoParrot funcionam |

Onde o TeknoParrot precisa de um substituto para uma peça do gabinete, este
projeto também precisa, escrito a partir do próprio código do jogo: as placas
JVS e "FAST I/O", o leitor de cartões NESiCA, o cliente NESiCAxLive
([Arquitetura](Architecture.md)).

## Páginas {#pages}

| Página | O que ela cobre |
|---|---|
| [Status dos jogos](Game-Status.md) | Status de cada jogo de Type X / X+ e Type X2, e os próximos candidatos |
| [Problemas conhecidos](Known-Issues.md) | O que ainda não funciona na versão atual |
| [Launcher](Launcher.md) | O app de desktop: jogar, exportar para Android / RetroArch, ferramentas de compilação baixadas |
| [Hardware](Hardware.md) | As placas Type X e Type X2, e como o runtime as substitui |
| [Compilando a partir do código-fonte](Building.md) | Builds de desktop, ferramentas, como contribuir, releases |
| [Arquitetura](Architecture.md) | Funcionamento interno do recompilador e do runtime |
| [Portando um jogo](Porting-a-Game.md) | Passos para colocar um jogo novo para rodar |
| [Controles](Controls.md) | Teclado, controles, `X2_PAD` / `X2_INPUT`, o layout de cada jogo |
| [Save states](Save-States.md) | Salvar e carregar um momento de uma luta, e os limites |
| [Android e RetroArch](Android-and-RetroArch.md) | Compilação, instalação, ES-DE, trabalho de desempenho |
| [Depuração](Debugging.md) | Métodos que encontraram bugs no passado, e os switches de depuração |
| [Registro de progresso](Progress-Log.md) | O que mudou, marco a marco |
| [Proposta: compilar no dispositivo](On-Device-Builds.md) | Uma questão em aberto: um app Android autossuficiente que recompila os jogos sozinho |

Páginas dos jogos:
- [KOF XII](Game-KOF-XII.md)
- [KOF XIII](Game-KOF-XIII.md)
- [KOF XIII Climax](Game-KOF-XIII-Climax.md)
- [SSF4 AE](Game-SSF4-AE.md)
- [BlazBlue CS](Game-BlazBlue-CS.md)
- [BlazBlue CT](Game-BlazBlue-CT.md)
- [KOF '98 UM](Game-KOF-98-UM.md)
- [KOF MI Regulation A](Game-KOF-MI-Regulation-A.md)
- [Samurai Shodown EoD](Game-Samurai-Shodown-EoD.md)
- [Gouketsuji Ichizoku Matsuri](Game-Gouketsuji-Matsuri.md)
- [KOF 2002 UM](Game-KOF-2002-UM.md)

## Início rápido {#quick-start}

Jogadores: o [README](../../README.md) do repositório (download, primeiros
passos), depois [Android e RetroArch](Android-and-RetroArch.md) e
[Controles](Controls.md). Desenvolvedores: [Compilando a partir do código-fonte](Building.md),
e a lista completa de switches `X2_*` em [Depuração](Debugging.md#switches). As regras
para contribuidores e agentes de programação estão em [CLAUDE.md](../../CLAUDE.md).

## Aspectos legais {#legal}

O repositório contém apenas o código e a documentação do próprio projeto. Você
precisa da sua própria cópia de cada jogo. Executáveis, assets e o código C
gerado dos jogos (`games/*/gen/`) nunca entram no repositório; as capturas de tela
mostram os jogos rodando.
