<!-- translated from docs/Known-Issues.md at 6de485e -->

# Problemas conhecidos

> **Tradução de 2026-12-19.** Esta página pode estar desatualizada: a [página em inglês](../Known-Issues.md) é a referência mais precisa e atual. <!-- i18n-notice -->

O que ainda não funciona, ou funciona com alguma ressalva, na versão atual. A
página de cada jogo tem os detalhes; problemas corrigidos saem desta lista.
Encontrou algo que não está aqui? Relate nas
[issues do GitHub](https://github.com/PabloVSouza/typex2-recomp/issues) ou no
[Discord](https://discord.gg/bEQYMsEe9A).

## Em todo lugar {#everywhere}

- **Linux e Windows:** jogar nesses sistemas quase não foi testado: o
  desenvolvimento acontece em um Mac. No Windows, há o relato de um jogador de
  que BlazBlue: Calamity Trigger funciona
  ([#6](https://github.com/PabloVSouza/typex2-recomp/issues/6)); os outros
  jogos, e o Linux, não foram testados. Relatos são bem-vindos, funcionando ou não.
- **Save states** carregam apenas na tela em que foram salvos, e só até o
  jogo ser fechado; nenhum durante os vídeos. Sem rewind nem run-ahead
  ([detalhes](Save-States.md)).
- **RetroArch, trocando de jogo:** um jogo fechado deixa 1-3 MB para trás até
  o RetroArch ser encerrado.

## Jogos {#games}

- **BlazBlue: Calamity Trigger:** em dispositivos Android mais lentos, o início
  da luta pausa por 0,3-0,6 s enquanto o jogo a carrega, principalmente por
  trabalho do próprio jogo
  ([detalhes](Game-BlazBlue-CT.md#known-issues)).
- **BlazBlue: Continuum Shift:** pausas de carregamento de até cerca de 230 ms
  em dispositivos Android mais lentos, fora das lutas
  ([detalhes](Game-BlazBlue-CS.md#known-issues)).
- **The King of Fighters: Maximum Impact Regulation A:** no Android, uma luta
  começa após um carregamento de ~1 s, e cada próximo membro da equipe após
  0,3-0,5 s (o carregamento do próprio jogo). Raramente, o efeito branco de
  defesa é desenhado como uma forma preta por um instante; visto por um jogador
  no Windows com Vulkan e OpenGL, ainda não reproduzido
  ([#12](https://github.com/PabloVSouza/typex2-recomp/issues/12),
  [detalhes](Game-KOF-MI-Regulation-A.md#known-issues)).
- **Samurai Shodown: Edge of Destiny** (em andamento): o Android o roda no
  modo SD (640×480) para manter 60 fps; em HD (`X2_HD=1`) as lutas caem
  durante as animações grandes, a menos que `X2_SCENE_SCALE=0.75` reduza a
  resolução 3D. Os vídeos piscavam no Android antes de uma correção no
  renderizador; isso não foi mais visto. No modo arcade, o som dos diálogos
  da cutscene depois da segunda fase some até a luta começar
  ([#12](https://github.com/PabloVSouza/typex2-recomp/issues/12), ainda não
  reproduzido)
  ([detalhes](Game-Samurai-Shodown-EoD.md#known-issues)).
- **Super Street Fighter IV Arcade Edition:** em dispositivos Android mais
  lentos, algumas fases ainda perdem frames nas lutas: 1-7 atrasados a cada 120
  no tablet de teste. Eles vêm de frames ocasionais de 20-30 ms; a thread do
  jogo tem média de 12-13,5 ms, e a GPU de 10-12,5 ms. Com OpenGL (dispositivos
  sem Vulkan 1.3) algumas fases rodam a 50-55 fps. Testando o novo compilador de shaders do Vulkan, uma execução automática do modo attract no tablet de testes travou durante um carregamento e outra ficou lenta; outras execuções da mesma build foram normais. A causa está sendo investigada (pode não ser o compilador): se acontecer com você, um relato ajuda. Sem jogo em rede (link); a
  faixa de áudio em inglês do vídeo de abertura não está nos arquivos do jogo
  ([detalhes](Game-SSF4-AE.md#known-issues)).
- **RetroArch no Android, dois botões ao mesmo tempo** (Focus Attack e
  arremessos do SSF4): defina *Settings → Input → Input Block Timeout* como 2 ms,
  ou o segundo botão chega um ou dois frames atrasado
  ([detalhes](Android-and-RetroArch.md#the-retroarch-core)).
