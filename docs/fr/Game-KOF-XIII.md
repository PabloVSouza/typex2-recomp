<!-- translated from docs/Game-KOF-XIII.md at 733af81 -->

# The King of Fighters XIII

> **Traduction à la date du 2026-12-23.** Cette page n'est peut-être pas à jour : la [page en anglais](../Game-KOF-XIII.md) est la référence la plus exacte et la plus récente. <!-- i18n-notice -->

![The King of Fighters XIII, en fonctionnement dans typex2-recomp](../images/kof13.jpg)

| | |
|---|---|
| Carte | Type X2 (2010, SNK Playmore) |
| id `games/` | `kof13` |
| État | **Jouable** sur macOS, dans l'app Android et dans RetroArch sur Android |
| Exécutable | `game.exe` (dossiers de données décompressés : `bg/`, `fighter/`, `ui/`, ...) |
| SHA-256 testé | `48bd1c15976c65cdf059d0fe409af616ac5b443c855e8bf8c84382638ffe6007` (`game.exe`) ; voir [exécutables testés](Game-Status.md#tested-executables) |
| Résolutions | 1280×768 |

## Commandes {#controls}

Même panneau que [KOF XII](Game-KOF-XII.md) : A B C D sur SHOT1, SHOT4,
SHOT2 et SHOT5 de la borne (vérifié dans l'écran de choix de l'ordre de
XIII).

## Ce qu'il a fallu {#what-it-needed}

- `inflate_fast` de zlib en natif, partagé avec XII et Climax.
- Le texte GDI, rendu avec CoreText sur macOS et stb_truetype sur Android.
  Le backend stb_truetype trouve une police CJK, pour le texte japonais.
- L'anglais par défaut : le recompilateur modifie la valeur d'usine des
  réglages de l'exploitant (`0x43faf0`) du japonais vers l'anglais. Une
  langue choisie dans le menu de test (SYSTEM SETTINGS → LANGUAGE) est
  enregistrée et l'emporte toujours ; une copie qui a déjà enregistré le
  japonais le garde jusqu'à ce qu'on le change à cet endroit.

## Problèmes connus {#known-issues}

- Aucun connu.
