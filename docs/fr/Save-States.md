<!-- translated from docs/Save-States.md at 94cebc6 -->

# Sauvegardes d'état

> **Traduction à la date du 2026-12-17.** Cette page n'est peut-être pas à jour : la [page en anglais](../Save-States.md) est la référence la plus exacte et la plus récente. <!-- i18n-notice -->

Sauvegardez le jeu à n'importe quel moment d'un combat et revenez à ce
moment, pour vous entraîner ou rejouer une manche. Cela fonctionne dans
l'application autonome (F5 sauvegarde, F7 charge) et dans RetroArch (ses
Save State et Load State).

## À quoi s'attendre {#what-to-expect}

- **Chargez là où vous avez sauvegardé.** Un état se charge sur l'écran où il
  a été sauvegardé : le même combat, le même menu. Chargé ailleurs, il est
  refusé, avec un message qui l'indique. Dans un combat, la manche, les
  barres de vie et le chrono reviennent tous en arrière.
- **Jusqu'à la fermeture du jeu.** Les états ne se chargent que dans la
  session du jeu qui les a sauvegardés. Un état d'une session précédente est
  refusé.
- **Pas pendant les vidéos.** Un état ne peut être ni sauvegardé ni chargé
  pendant la lecture d'une vidéo.
- **Volumineux.** Un état contient toute la mémoire du jeu : environ 55 MB
  pour KOF '98 UM, 200 MB pour KOF XII, et 400-550 MB pour KOF XIII, SSF4 et
  BlazBlue. Sauvegarder ou charger prend une fraction de seconde.
- **RetroArch écrit le fichier après la sauvegarde.** Avec « Savestate
  Compression » activé (Settings → Saving, le réglage par défaut), un état de
  350 MB met environ 20 s à s'écrire sur une tablette Android de milieu de
  gamme, et Load State ne fait rien tant qu'il n'est pas écrit. Désactiver la
  compression rend le fichier plus gros mais plus rapide à écrire.
- **Pas de rembobinage ni de run-ahead.** Ils ont besoin d'un état à chaque
  frame, ce que cette taille ne permet pas, donc le core les refuse.

## Pourquoi ces limites {#why-these-limits}

Un jeu recompilé tourne en code natif. Quand un état est sauvegardé, chacun
des threads du jeu est au milieu d'une chaîne d'appels de fonctions. Cette
chaîne vit sur la pile de l'ordinateur lui-même, où elle ne peut pas être
sauvegardée. Un état ne peut donc être chargé que lorsque chaque thread se
trouve dans la même chaîne d'appels qu'au moment de la sauvegarde : le même
écran. Les graphismes, les sons et les autres objets du jeu sont conservés
par le runtime en dehors de la mémoire du jeu, et un état s'appuie sur ceux
de la session qui l'a sauvegardé.

## Comment ça marche {#how-it-works}

Pour les développeurs : `runtime/src/savestate.c` explique la méthode dans
son commentaire d'en-tête, et [Débogage](Debugging.md#switches) liste
`X2_STATE_AT` et `X2_STATE_PATH` pour les tests scriptés.
