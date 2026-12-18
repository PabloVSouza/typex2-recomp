<!-- translated from docs/Policy.md at 94cebc6 -->

# Projektrichtlinie: keine Piraterie

> **Übersetzung vom Stand 2026-12-17.** Diese Seite ist möglicherweise nicht aktuell: Die [englische Seite](../Policy.md) ist die genaueste und aktuellste Quelle. <!-- i18n-notice -->

typex2-recomp gibt es, damit Menschen Arcade-Spiele, die sie besitzen, auf den Geräten spielen können,
die sie haben. Diese Seite legt die Regeln fest, denen das Projekt folgt, und was es
von allen erwartet, die darauf aufbauen. Der Code steht unter der
[GPL-3.0-or-later](../../LICENSE); diese Richtlinie ändert die Lizenz nicht. Sie
beschreibt, wie das Projekt selbst handelt und wie es mit seinem Namen und Logo umgeht,
die die Lizenz nicht abdeckt.

## Was das Projekt tut und was nicht {#what-the-project-does-and-doesnt-do}

- **Bringen Sie Ihre eigenen Spiele mit.** Das Projekt enthält keinen Spielcode, keine Assets, ROMs,
  BIOS-Dateien oder rekompilierten Spielcode und wird es nie tun. Jedes Spiel wird
  auf dem eigenen Computer des Spielers aus seiner eigenen Kopie rekompiliert.
- **Keine Hilfe beim Beschaffen von Spielen.** In Issues, Diskussionen und auf dem Discord-Server
  werden keine Spieldateien, Dumps oder Download-Seiten geteilt, angefragt oder verlinkt. Solche
  Beiträge werden entfernt, und Fehlerberichte zu Kopien, die nicht dem Spieler selbst gehören,
  werden nicht unterstützt.
- **Entschlüsselungsschlüssel.** Die Daten von Persona 4 Arena sind mit einem Schlüssel verschlüsselt,
  der in Dumps des Spiels meist fehlt. Der Launcher lädt ihn aus der öffentlichen Quelle von OpenParrot
  und schreibt ihn in den eigenen Spielordner des Spielers, für dessen eigene
  Kopie. Das Projekt speichert nie Schlüssel; [Entschlüsselungsschlüssel](Launcher.md#decryption-keys)
  hat die Details.

## Den Code verwenden {#using-the-code}

Die GPL erlaubt allen, den Code zu verwenden, zu studieren, zu ändern und weiterzugeben. Wenn Sie
ihn verbreiten, verändert oder nicht, verlangt die GPL:

- den vollständigen Quellcode des gesamten ausgelieferten Programms, unter GPL-3.0-or-later.
  Ein geschlossener Launcher, Client oder eine App, die diesen Code enthält, linkt oder mitliefert,
  muss ebenfalls ihren Quellcode veröffentlichen;
- dass die Lizenz- und Copyright-Hinweise erhalten bleiben und Ihre Änderungen gekennzeichnet sind.

## Name und Logo {#the-name-and-logo}

Die Lizenz gewährt keine Rechte an den Namen des Projekts (**typex2-recomp**,
**Type X Recomp**, **Type X2** als Name dieses Projekts) oder an seinem Logo, wie es
Abschnitt 7(e) der GPL-3.0 erlaubt. Das Projekt bittet um Folgendes:

- **Sachliche Verweise sind willkommen:** „basiert auf typex2-recomp“, „verwendet die
  typex2-recomp-Runtime“, ein Link zum Projekt.
- **Veränderte Versionen, die Sie verbreiten,** verwenden einen eigenen Namen und ein eigenes Logo und
  geben sich nicht als offiziell oder vom Projekt unterstützt aus.
- **Niemals zusammen mit Spieldateien.** Die Namen und das Logo dürfen nicht von
  Produkten, Diensten oder Plattformen verwendet werden (oder zu deren Bewerbung), die Spieldateien, ROMs,
  BIOS-Dateien oder Entschlüsselungsschlüssel für Spiele verbreiten, herunterladen oder verlinken, die ihre
  Nutzer nicht besitzen.

## Plattformen, die Spiele verbreiten {#platforms-that-distribute-games}

Das Projekt arbeitet nicht mit Plattformen zusammen, die Spiele herausgeben, befürwortet oder unterstützt sie nicht,
was auch immer sie für die Zukunft planen, und hilft ihnen nicht, seinen Code
einzubinden. Probleme mit einem Build, der von einer solchen Plattform stammt, werden
nicht unterstützt.

## Einen Verstoß melden {#reporting-a-violation}

Eröffnen Sie ein [Issue](https://github.com/PabloVSouza/typex2-recomp/issues) oder schreiben Sie
auf dem [Discord-Server](https://discord.gg/bEQYMsEe9A), wenn der Code des Projekts
ohne seinen Quellcode ausgeliefert wird oder sein Name oder Logo entgegen dieser
Richtlinie verwendet wird. Der Maintainer bittet zunächst die Verantwortlichen, sich daran zu halten; tun sie
es nicht, verschickt das Projekt Takedown-Notices für die Kopien seines Codes,
die entgegen der Lizenz verbreitet werden.
