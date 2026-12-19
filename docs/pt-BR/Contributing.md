<!-- translated from docs/Contributing.md at 4f5b983 -->

# Contribuindo

> **Tradução de 2026-12-18.** Esta página pode estar desatualizada: a [página em inglês](../Contributing.md) é a referência mais precisa e atual. <!-- i18n-notice -->

Obrigado por querer melhorar o typex2-recomp. Se você mudou algo para si mesmo
(um layout de botões, uma correção para o seu aparelho, uma tradução, um jogo
novo), envie aqui como pull request.

## Por que enviar aqui em vez de manter um fork {#why-send-it-upstream-instead-of-keeping-a-fork}

- **Os jogadores recebem.** A maioria das pessoas joga pelo launcher oficial,
  pelo app Android e pelo core do RetroArch, todos compilados a partir deste
  repositório. Uma mudança que vive só num fork chega só a quem compila esse
  fork.
- **Você para de manter sozinho.** O `main` anda rápido (muitas vezes vários
  commits por dia). Um fork fica para trás em poucos dias e precisa de rebase
  na mão. Depois de integrada, sua mudança continua funcionando em cada
  refatoração seguinte.
- **É testada em hardware real.** As mudanças são conferidas no Mac e no tablet
  Android do mantenedor, com o player standalone e o RetroArch, nos jogos que
  elas podem afetar.
- **Você recebe o crédito.** Seus commits mantêm seu nome no histórico, e as
  notas da versão agradecem o que você adicionou.

## O que é bem-vindo {#whats-welcome}

Tudo o que ajude os jogadores, por exemplo:

- correções de bugs, e correções para um aparelho ou sistema que o mantenedor
  não tem;
- controles: um layout de stick ou controle, o mapa de botões de um jogo, as
  teclas padrão;
- um jogo que ainda não roda ([Portando um jogo](Porting-a-Game.md));
- trabalho de desempenho, com medições;
- traduções do launcher (`launcher/src/i18n/locales/`) ou da documentação
  (`docs/<lang>/`), e correções de ambos;
- documentação: qualquer coisa que você teve de descobrir e a documentação não
  dizia.

**Para mudanças maiores, pergunte antes** numa
[issue](https://github.com/PabloVSouza/typex2-recomp/issues) ou no
[Discord](https://discord.gg/bEQYMsEe9A). O que você precisa pode já existir como
configuração (layouts de botões, por exemplo, são configuráveis por jogo com
`X2_PAD`, `X2_KEYS` e a página Controles do launcher: [Controles](Controls.md)),
ou pode haver um jeito de fazer que sirva para todos os jogos e plataformas. Uma
conversa curta antes evita reescrever depois.

## Como {#how}

1. Faça um fork e crie uma branch a partir de um `main` atualizado.
2. Compile e rode: [Compilando a partir do código-fonte](Building.md). Os jogos
   são seus; nada deles entra no repositório.
3. Teste o que você mudou, e diga no pull request o que testou e onde (jogo,
   plataforma, player standalone ou RetroArch).
4. Abra o pull request quando estiver pronto: funcionando, testado e seguindo as
   regras abaixo. Trabalho inacabado fica numa issue ou no Discord até estar
   pronto.

Trabalho feito com ajuda de IA tudo bem. O [`CLAUDE.md`](../../CLAUDE.md)
(também `AGENTS.md`) tem as regras de trabalho do projeto e foi escrito para que
agentes de programação também possam segui-las.

## As poucas regras rígidas {#the-few-hard-rules}

Elas vêm do [`CLAUDE.md`](../../CLAUDE.md); um pull request que quebre uma não é
integrado.

- **Nada com direitos autorais dos jogos**, nunca: nada de executáveis, assets,
  dumps, código gerado (`games/*/gen/`) ou chaves de descriptografia. Capturas
  de tela de um jogo rodando podem ir na documentação.
- **Fique nas linguagens do projeto**: C para o runtime, Rust para o
  recompilador, as ferramentas dele e o back end do launcher, TypeScript para o
  front end do launcher, shell para scripts. Pergunte antes de trazer outra
  linguagem, scripts incluídos.
- **Os três renderizadores continuam iguais.** Um recurso ou correção de
  renderização vai para Metal, Vulkan e OpenGL / GLES juntos, no mesmo pull
  request.
- **Dependências novas precisam ser compatíveis com a GPL** e ganham uma linha
  no [`THIRD-PARTY.md`](../../THIRD-PARTY.md).
- **Estilo:** `.clang-format` só nas linhas que você adiciona ou muda
  (`tools/lint.sh fix`); não reformate código que você não tocou. No launcher,
  `npm run check` precisa passar.
- **Documentação e changelog:** uma mudança que os jogadores vão notar ganha uma
  linha na seção do topo do [`CHANGELOG.md`](../../CHANGELOG.md) e uma
  atualização nas páginas de `docs/` que ela afeta. A página em inglês basta: as
  traduções podem vir depois.

## Licença {#license}

O projeto é GPL-3.0-or-later ([`LICENSE`](../../LICENSE)). Ao enviar um pull
request, você concorda que sua contribuição seja publicada sob a mesma licença.
Não há acordo de contribuição para assinar.
