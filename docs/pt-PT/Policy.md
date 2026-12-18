<!-- translated from docs/Policy.md at 94cebc6 -->

# Política do projeto: sem pirataria

> **Tradução de 2026-12-17.** Esta página pode estar desatualizada: a [página em inglês](../Policy.md) é a referência mais exata e atual. <!-- i18n-notice -->

O typex2-recomp existe para que as pessoas possam jogar os jogos arcade que
possuem nos dispositivos que têm. Esta página define as regras que o projeto
segue e o que pede a quem quer que construa algo sobre ele. O código está
licenciado sob a [GPL-3.0-or-later](../../LICENSE); esta política não altera
essa licença. Indica como o próprio projeto atua e como trata o seu nome e o
seu logótipo, que a licença não abrange.

## O que o projeto faz e não faz {#what-the-project-does-and-doesnt-do}

- **Traga os seus próprios jogos.** O projeto não contém código de jogos,
  recursos, ROMs, ficheiros de BIOS nem código de jogos recompilado, e nunca
  conterá. Cada jogo é recompilado no computador do próprio jogador, a partir
  da cópia do próprio jogador.
- **Nenhuma ajuda para obter jogos.** As issues, as discussões e o servidor
  de Discord não partilham, pedem nem apontam para ficheiros de jogos, dumps
  ou sites de transferência. Essas publicações são removidas, e os relatórios
  de erros de cópias que não sejam do próprio jogador não têm suporte.
- **Chaves de desencriptação.** Os dados do Persona 4 Arena estão encriptados
  com uma chave que os dumps do jogo normalmente não têm. O launcher obtém-na
  da fonte pública do OpenParrot e escreve-a na pasta do jogo do próprio
  jogador, para a cópia do próprio jogador. O projeto nunca armazena chaves;
  [Chaves de desencriptação](Launcher.md#decryption-keys) tem os pormenores.

## Utilizar o código {#using-the-code}

A GPL permite a qualquer pessoa utilizar, estudar, alterar e partilhar o
código. Quando o distribui, alterado ou não, a GPL exige:

- o código-fonte completo de todo o programa que distribui, sob a
  GPL-3.0-or-later. Um launcher, cliente ou app fechado que inclua, ligue ou
  empacote este código tem também de publicar o seu próprio código-fonte;
- que os avisos de licença e de direitos de autor sejam mantidos e que as
  alterações feitas sejam assinaladas.

## O nome e o logótipo {#the-name-and-logo}

A licença não concede direitos sobre os nomes do projeto (**typex2-recomp**,
**Type X Recomp**, **Type X2**, enquanto nome deste projeto) nem sobre o seu
logótipo, como a secção 7(e) da GPL-3.0 permite. O projeto pede:

- **Referências factuais são bem-vindas:** "baseado no typex2-recomp", "usa o
  runtime do typex2-recomp", uma ligação para o projeto.
- **As versões modificadas que distribuir** usam um nome e um logótipo
  próprios, e não se apresentam como oficiais nem como aprovadas pelo projeto.
- **Nunca em conjunto com ficheiros de jogos.** Os nomes e o logótipo não
  podem ser usados por, nem para promover, qualquer produto, serviço ou
  plataforma que distribua, transfira ou aponte para ficheiros de jogos,
  ROMs, ficheiros de BIOS ou chaves de desencriptação de jogos que os seus
  utilizadores não possuam.

## Plataformas que distribuem jogos {#platforms-that-distribute-games}

O projeto não coopera com, não aprova nem apoia plataformas que distribuam
jogos, sejam quais forem os seus planos para o futuro, e não as ajuda a
integrar o seu código. Problemas com uma build obtida numa dessas plataformas
não têm suporte.

## Denunciar uma violação {#reporting-a-violation}

Abra uma [issue](https://github.com/PabloVSouza/typex2-recomp/issues) ou
escreva no [servidor de Discord](https://discord.gg/bEQYMsEe9A) quando o
código do projeto for distribuído sem o seu código-fonte, ou quando o seu nome
ou logótipo for usado contra esta política. O responsável pelo projeto começa
por pedir aos responsáveis que cumpram; se não o fizerem, o projeto envia
pedidos de remoção para as cópias do seu código distribuídas contra a licença.
