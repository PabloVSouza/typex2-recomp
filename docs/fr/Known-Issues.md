<!-- translated from docs/Known-Issues.md at 6de485e -->

# Problèmes connus

> **Traduction à la date du 2026-12-19.** Cette page n'est peut-être pas à jour : la [page en anglais](../Known-Issues.md) est la référence la plus exacte et la plus récente. <!-- i18n-notice -->

Ce qui ne fonctionne pas encore, ou fonctionne avec une réserve, dans la
version actuelle. La page de chaque jeu donne les détails ; les problèmes
corrigés quittent cette liste. Vous avez trouvé quelque chose qui n'y figure
pas ? Signalez-le dans les
[issues GitHub](https://github.com/PabloVSouza/typex2-recomp/issues) ou sur
[Discord](https://discord.gg/bEQYMsEe9A).

## Partout {#everywhere}

- **Linux et Windows :** jouer sur ces systèmes est à peine testé : le
  développement se fait sur un Mac. Sous Windows, un joueur a signalé que
  BlazBlue: Calamity Trigger fonctionne
  ([#6](https://github.com/PabloVSouza/typex2-recomp/issues/6)) ; les autres
  jeux, et Linux, ne sont pas testés. Les retours sont les bienvenus, que ça
  marche ou non.
- **Les sauvegardes d'état** ne se chargent que sur l'écran où elles ont été
  faites, et seulement jusqu'à la fermeture du jeu ; aucune pendant les
  vidéos. Pas de rembobinage ni de run-ahead
  ([détails](Save-States.md)).
- **RetroArch, changement de jeu :** un jeu fermé laisse 1-3 MB derrière lui
  jusqu'à ce que RetroArch quitte.

## Jeux {#games}

- **BlazBlue: Calamity Trigger :** sur les appareils Android plus lents, le
  début du combat marque une pause de 0,3-0,6 s pendant que le jeu le charge,
  surtout à cause du travail du jeu lui-même
  ([détails](Game-BlazBlue-CT.md#known-issues)).
- **BlazBlue: Continuum Shift :** des pauses de chargement allant jusqu'à
  environ 230 ms sur les appareils Android plus lents, hors des combats
  ([détails](Game-BlazBlue-CS.md#known-issues)).
- **The King of Fighters: Maximum Impact Regulation A :** sur Android, un
  combat démarre après un chargement d'environ 1 s, et chaque membre suivant
  de l'équipe après 0,3-0,5 s (le chargement du jeu lui-même). Rarement,
  l'effet blanc de garde est dessiné un instant comme une forme noire ;
  observé par un joueur sous Windows avec Vulkan et OpenGL, pas encore
  reproduit
  ([#12](https://github.com/PabloVSouza/typex2-recomp/issues/12),
  [détails](Game-KOF-MI-Regulation-A.md#known-issues)).
- **Samurai Shodown: Edge of Destiny** (en cours) : Android le fait tourner
  dans son mode SD (640×480) pour tenir 60 fps ; en HD (`X2_HD=1`), les
  combats ralentissent pendant les grandes animations, sauf si
  `X2_SCENE_SCALE=0.75` réduit la résolution 3D. Les vidéos clignotaient sur
  Android avant une correction du moteur de rendu ; plus observé depuis. En
  mode arcade, le son des dialogues de la cinématique après le deuxième
  niveau se coupe jusqu'au début du combat
  ([#12](https://github.com/PabloVSouza/typex2-recomp/issues/12), pas encore
  reproduit)
  ([détails](Game-Samurai-Shodown-EoD.md#known-issues)).
- **Super Street Fighter IV Arcade Edition :** sur les appareils Android plus
  lents, certains niveaux perdent encore des frames en combat : 1-7 en retard
  sur 120 sur la tablette de test. Elles viennent de frames occasionnelles de
  20-30 ms ; le thread du jeu tourne en moyenne à 12-13,5 ms, et le GPU à
  10-12,5 ms. Avec OpenGL (appareils sans Vulkan 1.3), quelques niveaux
  tournent à 50-55 fps. En testant le nouveau compilateur de shaders Vulkan, une exécution scriptée du mode attract sur la tablette de test s'est figée pendant un chargement et une autre a ralenti ; d'autres exécutions du même build se sont bien passées. La cause est à l'étude (ce n'est peut-être pas le compilateur) : si cela vous arrive, un rapport aide. Pas de jeu en réseau (link) ; la piste audio anglaise
  de la vidéo d'introduction n'est pas dans les fichiers du jeu
  ([détails](Game-SSF4-AE.md#known-issues)).
- **RetroArch sur Android, deux boutons à la fois** (le Focus Attack et les
  chopes de SSF4) : réglez *Settings → Input → Input Block Timeout* à 2 ms,
  sinon le second bouton arrive avec une frame ou deux de retard
  ([détails](Android-and-RetroArch.md#the-retroarch-core)).
