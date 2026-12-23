<!-- translated from docs/Game-KOF-XIII-Climax.md at 733af81 -->

# The King of Fighters XIII Climax

> **Traduction à la date du 2026-12-23.** Cette page n'est peut-être pas à jour : la [page en anglais](../Game-KOF-XIII-Climax.md) est la référence la plus exacte et la plus récente. <!-- i18n-notice -->

![The King of Fighters XIII Climax, en fonctionnement dans typex2-recomp](../images/kof13cl.jpg)

| | |
|---|---|
| Carte | Type X2 (2012, SNK Playmore) |
| id `games/` | `kof13cl` |
| État | **Jouable** sur macOS, dans l'app Android et dans RetroArch sur Android |
| Exécutable | `game.exe` (données dans `media.kof`, clés dans `TypeXmulti/`) |
| SHA-256 testé | `410566560f6cd9ceb1c8cb6e6e5d57a0e26c785694c6884e69ca9be51e98fbb5` (`game.exe`) ; voir [exécutables testés](Game-Status.md#tested-executables) |
| Résolutions | 640×480 (l'image 16:9 entre des bandes) |

## Commandes {#controls}

Même panneau que [KOF XII](Game-KOF-XII.md).

## Ce qu'il a fallu {#what-it-needed}

- **Les flags d'un appel à l'autre.** Les fonctions mathématiques x87 de la
  CRT MSVC, comme `sin`, renvoient des résultats dans EFLAGS que l'appelant
  teste. Le recompilateur garde les flags dans des variables locales C, donc
  `sin()` renvoyait n'importe quoi. Cela cassait la texture de brûlure et
  faisait clignoter des éléments des niveaux. `Lifter::analyze_flag_exports`
  fait maintenant sortir les flags de ces fonctions.
- **Du 16:9 dans du 4:3.** Climax compose une scène 1280×720 dans un
  backbuffer 640×480. Le backbuffer est rendu à 2× (`X2_BB_SCALE`) et les
  deux front ends recadrent la bande 16:9, donc l'écran reçoit une vraie
  image 1280×720.
- **Natives.** `inflate_fast` de zlib, plus une boucle de remplissage
  d'octets non optimisée qui dominait le chargement sur Android.
- **Optimisation à l'édition des liens.** Le jeu a été compilé sans
  optimisation : ses chemins critiques appellent des accesseurs d'une ligne,
  et chaque appel sauvegardait puis rechargeait tous les registres. ThinLTO
  les intègre (inline) d'un fichier généré à l'autre. Sur la Galaxy Tab A11,
  les niveaux lourds sont passés de 16,5-18 ms par frame (environ 50 fps) à
  11-13 ms, donc chaque niveau testé tient 60.
- **Outil d'archive.** `tools/kofarc` liste et extrait `media.kof`, en
  déchiffrant les entrées TXAC avec la clé de `TypeXmulti/txac`.

## Problèmes connus {#known-issues}

Aucun en cours.
