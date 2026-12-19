<!-- translated from docs/Contributing.md at 4f5b983 -->

# Contribuir

> **Tradução de 2026-12-18.** Esta página pode estar desatualizada: a [página em inglês](../Contributing.md) é a referência mais exata e atual. <!-- i18n-notice -->

Obrigado por quereres melhorar o typex2-recomp. Se alteraste algo para ti (uma
disposição de botões, uma correção para o teu dispositivo, uma tradução, um jogo
novo), envia-o para aqui como pull request.

## Porquê enviá-lo para aqui em vez de manter um fork {#why-send-it-upstream-instead-of-keeping-a-fork}

- **Os jogadores recebem-no.** A maioria das pessoas joga através do launcher
  oficial, da app Android e do core do RetroArch, todos compilados a partir
  deste repositório. Uma alteração que vive apenas num fork chega apenas a quem
  compila esse fork.
- **Deixas de a manter sozinho.** O `main` avança depressa (muitas vezes vários
  commits por dia). Um fork fica para trás em poucos dias e tem de ser
  rebaseado à mão. Depois de integrada, a tua alteração continua a funcionar em
  cada refatoração seguinte.
- **É testada em hardware real.** As alterações são verificadas no Mac e no
  tablet Android do mantenedor, com o reprodutor autónomo e o RetroArch, nos
  jogos que possam afetar.
- **Recebes o crédito.** Os teus commits mantêm o teu nome no histórico, e as
  notas da versão agradecem o que acrescentaste.

## O que é bem-vindo {#whats-welcome}

Tudo o que ajude os jogadores, por exemplo:

- correções de erros, e correções para um dispositivo ou sistema que o
  mantenedor não tem;
- controlos: uma disposição para stick ou comando, o mapa de botões de um jogo,
  as teclas predefinidas;
- um jogo que ainda não corre ([Portar um jogo](Porting-a-Game.md));
- trabalho de desempenho, com medições;
- traduções do launcher (`launcher/src/i18n/locales/`) ou da documentação
  (`docs/<lang>/`), e correções de ambos;
- documentação: qualquer coisa que tiveste de descobrir e que a documentação
  não dizia.

**Para alterações maiores, pergunta primeiro** numa
[issue](https://github.com/PabloVSouza/typex2-recomp/issues) ou no
[Discord](https://discord.gg/bEQYMsEe9A). O que precisas pode já existir como
definição (as disposições de botões, por exemplo, configuram-se por jogo com
`X2_PAD`, `X2_KEYS` e a página Comandos do launcher: [Controlos](Controls.md)),
ou pode haver uma forma de o fazer que sirva para todos os jogos e plataformas.
Uma conversa curta primeiro poupa-te uma reescrita depois.

## Como {#how}

1. Faz um fork e cria um ramo a partir de um `main` atualizado.
2. Compila e executa: [Compilar a partir do código-fonte](Building.md). Os
   jogos são teus; nada deles entra no repositório.
3. Testa o que alteraste, e indica no pull request o que testaste e onde (jogo,
   plataforma, reprodutor autónomo ou RetroArch).
4. Abre o pull request quando estiver terminado: a funcionar, testado e a
   cumprir as regras abaixo. Trabalho por terminar fica numa issue ou no Discord
   até estar pronto.

Trabalho feito com ajuda de IA é aceite. O [`CLAUDE.md`](../../CLAUDE.md)
(também `AGENTS.md`) contém as regras de trabalho do projeto e está escrito para
que os agentes de programação também as possam seguir.

## As poucas regras rígidas {#the-few-hard-rules}

Vêm do [`CLAUDE.md`](../../CLAUDE.md); um pull request que quebre uma não é
integrado.

- **Nada com direitos de autor dos jogos**, nunca: nem executáveis, recursos,
  dumps, código gerado (`games/*/gen/`) nem chaves de desencriptação. Capturas de
  ecrã de um jogo a correr podem ir na documentação.
- **Mantenha-se nas linguagens do projeto**: C para o runtime, Rust para o
  recompilador, as suas ferramentas e o back end do launcher, TypeScript para o
  front end do launcher, shell para scripts. Pergunte antes de trazer outra
  linguagem, scripts incluídos.
- **Os três renderizadores mantêm-se iguais.** Uma funcionalidade ou correção de
  renderização vai para Metal, Vulkan e OpenGL / GLES em conjunto, no mesmo
  pull request.
- **Dependências novas têm de ser compatíveis com a GPL** e ganham uma linha no
  [`THIRD-PARTY.md`](../../THIRD-PARTY.md).
- **Estilo:** `.clang-format` apenas nas linhas que acrescentas ou alteras
  (`tools/lint.sh fix`); não reformates código em que não mexeste. No launcher,
  `npm run check` tem de passar.
- **Documentação e changelog:** uma alteração que os jogadores vão notar ganha
  uma linha na secção do topo do [`CHANGELOG.md`](../../CHANGELOG.md) e uma
  atualização das páginas de `docs/` que afeta. A página em inglês basta: as
  traduções podem vir depois.

## Licença {#license}

O projeto é GPL-3.0-or-later ([`LICENSE`](../../LICENSE)). Ao enviares um pull
request, aceitas que a tua contribuição seja publicada sob a mesma licença. Não
há nenhum acordo de contribuição para assinar.
