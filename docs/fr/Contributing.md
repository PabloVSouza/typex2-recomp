<!-- translated from docs/Contributing.md at 4f5b983 -->

# Contribuer

> **Traduction à la date du 2026-12-18.** Cette page n'est peut-être pas à jour : la [page en anglais](../Contributing.md) est la référence la plus exacte et la plus récente. <!-- i18n-notice -->

Merci de vouloir améliorer typex2-recomp. Si vous avez modifié quelque chose
pour vous-même (une disposition de boutons, un correctif pour votre appareil,
une traduction, un nouveau jeu), envoyez-le ici sous forme de pull request.

## Pourquoi l'envoyer ici plutôt que de garder un fork {#why-send-it-upstream-instead-of-keeping-a-fork}

- **Les joueurs en profitent.** La plupart des gens jouent avec le launcher
  officiel, l'application Android et le core RetroArch, tous compilés depuis ce
  dépôt. Une modification qui ne vit que dans un fork n'atteint que ceux qui
  compilent ce fork.
- **Vous ne la maintenez plus seul.** `main` avance vite (souvent plusieurs
  commits par jour). Un fork prend du retard en quelques jours et doit être
  rebasé à la main. Une fois fusionnée, votre modification continue de
  fonctionner à travers chaque refactorisation suivante.
- **Elle est testée sur du vrai matériel.** Les modifications sont vérifiées sur
  le Mac et la tablette Android du mainteneur, avec le lecteur autonome et
  RetroArch, dans les jeux qu'elles peuvent toucher.
- **Vous êtes crédité.** Vos commits gardent votre nom dans l'historique, et les
  notes de version vous remercient pour ce que vous avez ajouté.

## Ce qui est bienvenu {#whats-welcome}

Tout ce qui aide les joueurs, par exemple :

- des corrections de bugs, et des correctifs pour un appareil ou un système que
  le mainteneur n'a pas ;
- les commandes : une disposition pour stick ou manette, la table de boutons
  d'un jeu, les touches par défaut ;
- un jeu qui ne tourne pas encore ([Porter un jeu](Porting-a-Game.md)) ;
- du travail de performance, avec des mesures ;
- des traductions du launcher (`launcher/src/i18n/locales/`) ou de la
  documentation (`docs/<lang>/`), et des corrections de l'une ou l'autre ;
- de la documentation : tout ce que vous avez dû découvrir et que la
  documentation ne disait pas.

**Pour les changements importants, demandez d'abord** dans une
[issue](https://github.com/PabloVSouza/typex2-recomp/issues) ou sur
[Discord](https://discord.gg/bEQYMsEe9A). Ce dont vous avez besoin existe
peut-être déjà sous forme de réglage (les dispositions de boutons, par exemple,
se configurent par jeu avec `X2_PAD`, `X2_KEYS` et la page Manettes du launcher :
[Commandes](Controls.md)), ou il existe peut-être une façon de le faire qui
convient à tous les jeux et toutes les plateformes. Une courte discussion
d'abord vous évite de tout réécrire ensuite.

## Comment {#how}

1. Forkez, puis créez une branche à partir d'un `main` à jour.
2. Compilez et lancez : [Compiler depuis les sources](Building.md). Les jeux
   sont les vôtres ; rien d'eux n'entre dans le dépôt.
3. Testez ce que vous avez modifié, et indiquez dans la pull request ce que
   vous avez testé et où (jeu, plateforme, lecteur autonome ou RetroArch).
4. Ouvrez la pull request quand elle est terminée : fonctionnelle, testée et
   conforme aux règles ci-dessous. Le travail inachevé a sa place dans une
   issue ou sur Discord jusqu'à ce qu'il soit prêt.

Le travail assisté par IA est accepté. [`CLAUDE.md`](../../CLAUDE.md) (aussi
`AGENTS.md`) contient les règles de travail du projet et est écrit pour que les
agents de programmation puissent aussi les suivre.

## Les quelques règles strictes {#the-few-hard-rules}

Elles viennent de [`CLAUDE.md`](../../CLAUDE.md) ; une pull request qui en
enfreint une n'est pas fusionnée.

- **Rien de protégé par le droit d'auteur venant des jeux**, jamais : ni
  exécutables, ressources, dumps, code généré (`games/*/gen/`) ni clés de
  déchiffrement. Les captures d'écran d'un jeu en cours sont acceptées dans la
  documentation.
- **Restez dans les langages du projet** : C pour le runtime, Rust pour le
  recompilateur, ses outils et le back end du launcher, TypeScript pour le front
  end du launcher, shell pour les scripts. Demandez avant d'apporter un autre
  langage, scripts compris.
- **Les trois moteurs de rendu restent égaux.** Une fonction ou un correctif de
  rendu va dans Metal, Vulkan et OpenGL / GLES ensemble, dans la même pull
  request.
- **Les nouvelles dépendances doivent être compatibles GPL** et obtiennent une
  ligne dans [`THIRD-PARTY.md`](../../THIRD-PARTY.md).
- **Style :** `.clang-format` uniquement sur les lignes que vous ajoutez ou
  modifiez (`tools/lint.sh fix`) ; ne reformatez pas le code que vous n'avez pas
  touché. Dans le launcher, `npm run check` doit passer.
- **Documentation et changelog :** une modification que les joueurs remarqueront
  reçoit une ligne dans la section du haut de [`CHANGELOG.md`](../../CHANGELOG.md)
  et une mise à jour des pages de `docs/` concernées. La page anglaise suffit :
  les traductions peuvent suivre.

## Licence {#license}

Le projet est sous GPL-3.0-or-later ([`LICENSE`](../../LICENSE)). En envoyant
une pull request, vous acceptez que votre contribution soit publiée sous la même
licence. Il n'y a aucun accord de contribution à signer.
