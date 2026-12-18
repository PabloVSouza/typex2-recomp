<!-- translated from docs/Policy.md at 94cebc6 -->

# Politique du projet : pas de piratage

> **Traduction à la date du 2026-12-17.** Cette page n'est peut-être pas à jour : la [page en anglais](../Policy.md) est la référence la plus exacte et la plus récente. <!-- i18n-notice -->

typex2-recomp existe pour que chacun puisse jouer aux jeux d'arcade qu'il
possède sur les appareils qu'il a. Cette page expose les règles que suit le
projet et ce qu'il demande à quiconque s'appuie sur lui. Le code est sous
licence [GPL-3.0-or-later](../../LICENSE) ; cette politique ne modifie pas
cette licence. Elle dit comment le projet lui-même agit, et comment il traite
son nom et son logo, que la licence ne couvre pas.

## Ce que le projet fait et ne fait pas {#what-the-project-does-and-doesnt-do}

- **Apportez vos propres jeux.** Le projet ne contient aucun code de jeu,
  aucune ressource, aucune ROM, aucun fichier BIOS ni code de jeu recompilé,
  et n'en contiendra jamais. Chaque jeu est recompilé sur l'ordinateur du
  joueur à partir de sa propre copie.
- **Aucune aide pour obtenir des jeux.** Les issues, les discussions et le
  serveur Discord ne partagent pas, ne demandent pas et ne donnent pas de
  liens vers des fichiers de jeux, des dumps ou des sites de téléchargement.
  Ces messages sont supprimés, et les rapports de bugs venant de copies qui
  n'appartiennent pas au joueur ne sont pas pris en charge.
- **Clés de déchiffrement.** Les données de Persona 4 Arena sont chiffrées
  avec une clé qui manque généralement aux dumps du jeu. Le launcher la
  récupère depuis la source publique d'OpenParrot et l'écrit dans le dossier
  du jeu du joueur, pour sa propre copie. Le projet ne stocke jamais de
  clés ; [Clés de déchiffrement](Launcher.md#decryption-keys) donne les
  détails.

## Utiliser le code {#using-the-code}

La GPL permet à chacun d'utiliser, d'étudier, de modifier et de partager le
code. Quand vous le distribuez, modifié ou non, la GPL exige :

- les sources complètes de tout le programme que vous distribuez, sous
  GPL-3.0-or-later. Un launcher, un client ou une app fermés qui incluent,
  lient ou embarquent ce code doivent eux aussi publier leurs sources ;
- la conservation des mentions de licence et de copyright, et l'indication
  des modifications que vous avez faites.

## Le nom et le logo {#the-name-and-logo}

La licence ne donne aucun droit sur les noms du projet (**typex2-recomp**,
**Type X Recomp**, **Type X2**, en tant que nom de ce projet) ni sur son
logo, comme le permet la section 7(e) de la GPL-3.0. Le projet demande :

- **Les références factuelles sont bienvenues :** « basé sur typex2-recomp »,
  « utilise le runtime typex2-recomp », un lien vers le projet.
- **Les versions modifiées que vous distribuez** utilisent un nom et un logo
  à elles, et ne se présentent pas comme officielles ou approuvées par le
  projet.
- **Jamais avec des fichiers de jeux.** Les noms et le logo ne peuvent pas
  être utilisés par, ni pour promouvoir, un produit, un service ou une
  plateforme qui distribue, télécharge ou donne des liens vers des fichiers
  de jeux, des ROM, des fichiers BIOS ou des clés de déchiffrement de jeux
  que ses utilisateurs ne possèdent pas.

## Les plateformes qui distribuent des jeux {#platforms-that-distribute-games}

Le projet ne coopère pas avec les plateformes qui distribuent des jeux, ne
les approuve pas et ne les soutient pas, quels que soient leurs projets pour
l'avenir, et ne les aide pas à intégrer son code. Les problèmes avec une
version obtenue sur une telle plateforme ne sont pas pris en charge.

## Signaler une violation {#reporting-a-violation}

Ouvrez une [issue](https://github.com/PabloVSouza/typex2-recomp/issues) ou
écrivez sur le [serveur Discord](https://discord.gg/bEQYMsEe9A) quand le code
du projet est distribué sans ses sources, ou que son nom ou son logo est
utilisé contrairement à cette politique. Le mainteneur demande d'abord aux
responsables de s'y conformer ; s'ils ne le font pas, le projet envoie des
demandes de retrait pour les copies de son code distribuées en violation de
la licence.
