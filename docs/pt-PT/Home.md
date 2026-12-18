<!-- translated from docs/Home.md at 94cebc6 -->

# Documentação do typex2-recomp

> **Tradução de 2026-12-17.** Esta página pode estar desatualizada: a [página em inglês](../Home.md) é a referência mais exata e atual. <!-- i18n-notice -->

O typex2-recomp transforma jogos arcade Taito Type X2, que são programas
Windows XP x86 de 32 bits, em programas nativos para macOS e Android. É
recompilação estática, não emulação:
- O `x2recomp` traduz o `game.exe` do jogo para C, uma única vez, antecipadamente.
- Um runtime em C fornece aquilo que o jogo espera do Windows: memória, threads,
  Win32, Direct3D 9, D3DX, DirectSound, DirectShow e a placa de I/O da arcada.

Cada jogo corre depois de uma de duas formas:
- uma aplicação autónoma (SDL3; iniciada pelo ES-DE no Android);
- um core do RetroArch que contém todos os jogos suportados.

### Comparação com o TeknoParrot {#compared-with-teknoparrot}

| | TeknoParrot / OpenParrot | typex2-recomp |
|---|---|---|
| Como | Executa o `game.exe` original no Windows, emulando o hardware da máquina à sua volta (placa de I/O, dongle, serviço NESiCAxLive) | Traduz o `game.exe` para código nativo uma vez; reimplementa o Windows, o Direct3D 9, o som e o hardware da máquina |
| Corre em | PCs Windows (x86) | Android (ARM), macOS (Apple Silicon); também há builds para Windows e Linux |
| Gráficos | O Direct3D do próprio PC | Vulkan, Metal ou OpenGL, através do nosso Direct3D 9 |
| Front ends | O seu próprio launcher | O seu próprio launcher e app, RetroArch, ES-DE |
| Jogos | Centenas, de muitos PCs arcade | Os portados aqui ([Estado dos jogos](Game-Status.md)); cada um exige trabalho próprio |
| Ficheiros do jogo | Os seus próprios dumps | Os seus próprios dumps; dumps no formato do TeknoParrot funcionam |

Onde o TeknoParrot precisa de um substituto para uma peça da máquina, este
projeto também precisa, escrito a partir do próprio código do jogo: as placas
JVS e "FAST I/O", o leitor de cartões NESiCA, o cliente NESiCAxLive
([Arquitetura](Architecture.md)).

## Páginas {#pages}

| Página | O que aborda |
|---|---|
| [Estado dos jogos](Game-Status.md) | Estado de todos os jogos Type X / X+ e Type X2, e os próximos candidatos |
| [Problemas conhecidos](Known-Issues.md) | O que ainda não funciona na versão atual |
| [Launcher](Launcher.md) | A aplicação de computador: jogar, exportar para Android / RetroArch, ferramentas de compilação transferidas |
| [Hardware](Hardware.md) | As placas Type X e Type X2, e como o runtime as substitui |
| [Compilar a partir do código-fonte](Building.md) | Builds para computador, ferramentas, contribuir, versões |
| [Arquitetura](Architecture.md) | Funcionamento interno do recompilador e do runtime |
| [Portar um jogo](Porting-a-Game.md) | Passos para pôr um novo jogo a funcionar |
| [Controlos](Controls.md) | Teclado, comandos, `X2_PAD` / `X2_INPUT`, o esquema de cada jogo |
| [Estados guardados](Save-States.md) | Guardar e carregar um momento de um combate, e os limites |
| [Android e RetroArch](Android-and-RetroArch.md) | Compilar, instalar, ES-DE, trabalho de desempenho |
| [Depuração](Debugging.md) | Métodos que encontraram bugs no passado, e os switches de depuração |
| [Registo de progresso](Progress-Log.md) | O que mudou, marco a marco |
| [Proposta: compilar no dispositivo](On-Device-Builds.md) | Uma questão em aberto: uma app Android autónoma que recompila os próprios jogos |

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

Jogadores: o [README](../../README.md) do repositório (transferência,
primeiros passos), depois [Android e RetroArch](Android-and-RetroArch.md) e
[Controlos](Controls.md). Programadores: [Compilar a partir do código-fonte](Building.md),
e a lista completa de switches `X2_*` em [Depuração](Debugging.md#switches). As
regras para contribuidores e agentes de programação estão em [CLAUDE.md](../../CLAUDE.md).

## Aspetos legais {#legal}

O repositório contém apenas o código e a documentação do próprio projeto. É
necessária uma cópia própria de cada jogo. Executáveis, recursos e código C
gerado (`games/*/gen/`) dos jogos nunca são incluídos no repositório; as
capturas de ecrã mostram os jogos em execução.
