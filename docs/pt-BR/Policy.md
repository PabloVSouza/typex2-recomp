<!-- translated from docs/Policy.md at 94cebc6 -->

# Política do projeto: sem pirataria

> **Tradução de 2026-12-17.** Esta página pode estar desatualizada: a [página em inglês](../Policy.md) é a referência mais precisa e atual. <!-- i18n-notice -->

O typex2-recomp existe para que as pessoas possam jogar os jogos de fliperama
que possuem nos dispositivos que têm. Esta página descreve as regras que o
projeto segue e o que ele pede a quem construir algo a partir dele. O código é
licenciado sob a [GPL-3.0-or-later](../../LICENSE); esta política não muda essa
licença. Ela diz como o próprio projeto age, e como ele trata o seu nome e o seu
logo, que a licença não cobre.

## O que o projeto faz e não faz {#what-the-project-does-and-doesnt-do}

- **Traga seus próprios jogos.** O projeto não contém código de jogos, assets,
  ROMs, arquivos de BIOS ou código de jogos recompilado, e nunca vai conter.
  Cada jogo é recompilado no próprio computador do jogador a partir da própria
  cópia do jogador.
- **Nenhuma ajuda para conseguir jogos.** Issues, discussões e o servidor do
  Discord não compartilham, pedem nem linkam arquivos de jogos, dumps ou sites
  de download. Esse tipo de post é removido, e relatos de bugs de cópias que não
  são do próprio jogador não recebem suporte.
- **Chaves de descriptografia.** Os dados de Persona 4 Arena são criptografados
  com uma chave que os dumps do jogo geralmente não têm. O launcher a busca na
  fonte pública do OpenParrot e a grava na própria pasta do jogo do jogador,
  para a própria cópia do jogador. O projeto nunca armazena chaves;
  [Chaves de descriptografia](Launcher.md#decryption-keys) tem os detalhes.

## Usando o código {#using-the-code}

A GPL permite que qualquer pessoa use, estude, altere e compartilhe o código.
Quando você o distribui, alterado ou não, a GPL exige:

- o código-fonte completo de todo o programa que você distribui, sob a
  GPL-3.0-or-later. Um launcher, cliente ou app fechado que inclua, vincule ou
  empacote este código também precisa publicar o próprio código-fonte;
- os avisos de licença e de copyright mantidos, e as alterações que você fez
  indicadas.

## O nome e o logo {#the-name-and-logo}

A licença não dá nenhum direito sobre os nomes do projeto (**typex2-recomp**,
**Type X Recomp**, **Type X2**, como nome deste projeto) nem sobre o seu logo,
como permite a seção 7(e) da GPL-3.0. O projeto pede:

- **Referências factuais são bem-vindas:** "baseado no typex2-recomp", "usa o
  runtime do typex2-recomp", um link para o projeto.
- **Versões modificadas que você distribui** usam um nome e um logo próprios, e
  não se apresentam como oficiais ou endossadas pelo projeto.
- **Nunca junto com arquivos de jogos.** Os nomes e o logo não podem ser usados
  por, nem para promover, nenhum produto, serviço ou plataforma que distribua,
  baixe ou linke arquivos de jogos, ROMs, arquivos de BIOS ou chaves de
  descriptografia de jogos que os seus usuários não possuem.

## Plataformas que distribuem jogos {#platforms-that-distribute-games}

O projeto não coopera com, não endossa e não dá suporte a plataformas que
distribuem jogos, sejam quais forem os seus planos para o futuro, e não as ajuda
a integrar o seu código. Problemas com um build obtido de uma plataforma assim
não recebem suporte.

## Denunciando uma violação {#reporting-a-violation}

Abra uma [issue](https://github.com/PabloVSouza/typex2-recomp/issues) ou escreva
no [servidor do Discord](https://discord.gg/bEQYMsEe9A) quando o código do
projeto for distribuído sem o seu código-fonte, ou quando o seu nome ou logo for
usado contra esta política. O mantenedor primeiro pede aos responsáveis que
cumpram as regras; se não cumprirem, o projeto envia notificações de remoção
(takedown) para as cópias do seu código distribuídas em desacordo com a licença.
