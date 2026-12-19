<!-- translated from docs/Contributing.md at 4f5b983 -->

# Mitwirken

> **Übersetzung vom Stand 2026-12-18.** Diese Seite ist möglicherweise nicht aktuell: Die [englische Seite](../Contributing.md) ist die genaueste und aktuellste Quelle. <!-- i18n-notice -->

Danke, dass Sie typex2-recomp verbessern möchten. Wenn Sie etwas für sich selbst
geändert haben (eine Tastenbelegung, eine Korrektur für Ihr Gerät, eine
Übersetzung, ein neues Spiel), schicken Sie es bitte hierher als Pull Request.

## Warum hierher schicken statt einen Fork zu pflegen {#why-send-it-upstream-instead-of-keeping-a-fork}

- **Die Spieler bekommen es.** Die meisten spielen über den offiziellen
  Launcher, die Android-App und den RetroArch-Core, die alle aus diesem
  Repository gebaut werden. Eine Änderung, die nur in einem Fork lebt, erreicht
  nur die, die diesen Fork bauen.
- **Sie pflegen es nicht mehr allein.** `main` bewegt sich schnell (oft mehrere
  Commits am Tag). Ein Fork fällt innerhalb von Tagen zurück und muss von Hand
  rebased werden. Einmal gemergt, funktioniert Ihre Änderung durch jedes spätere
  Refactoring weiter.
- **Es wird auf echter Hardware getestet.** Änderungen werden auf dem Mac und dem
  Android-Tablet des Maintainers geprüft, mit dem Standalone-Player und
  RetroArch, in den Spielen, die sie betreffen können.
- **Sie werden genannt.** Ihre Commits behalten Ihren Namen in der Historie, und
  die Release Notes danken Ihnen für das, was Sie beigetragen haben.

## Was willkommen ist {#whats-welcome}

Alles, was den Spielern hilft, zum Beispiel:

- Fehlerkorrekturen, und Korrekturen für ein Gerät oder System, das der
  Maintainer nicht hat;
- Steuerung: eine Stick- oder Gamepad-Belegung, die Tastenzuordnung eines
  Spiels, Tastatur-Standards;
- ein Spiel, das noch nicht läuft ([Ein Spiel portieren](Porting-a-Game.md));
- Performance-Arbeit, mit Messungen;
- Übersetzungen des Launchers (`launcher/src/i18n/locales/`) oder der
  Dokumentation (`docs/<lang>/`), und Korrekturen an beiden;
- Dokumentation: alles, was Sie selbst herausfinden mussten, weil die Doku es
  nicht sagte.

**Bei größeren Änderungen fragen Sie zuerst** in einem
[Issue](https://github.com/PabloVSouza/typex2-recomp/issues) oder auf
[Discord](https://discord.gg/bEQYMsEe9A). Was Sie brauchen, gibt es vielleicht
schon als Einstellung (Tastenbelegungen etwa lassen sich pro Spiel über
`X2_PAD`, `X2_KEYS` und die Controller-Seite des Launchers einstellen:
[Steuerung](Controls.md)), oder es gibt einen Weg, der für alle Spiele und
Plattformen passt. Ein kurzes Gespräch vorher erspart Ihnen später ein
Neuschreiben.

## Wie {#how}

1. Forken, dann einen Branch von einem aktuellen `main` anlegen.
2. Bauen und ausführen: [Aus dem Quellcode bauen](Building.md). Die Spiele
   gehören Ihnen; nichts davon kommt ins Repository.
3. Testen Sie, was Sie geändert haben, und schreiben Sie in den Pull Request,
   was Sie wo getestet haben (Spiel, Plattform, Standalone-Player oder
   RetroArch).
4. Öffnen Sie den Pull Request, wenn er fertig ist: funktionierend, getestet und
   nach den Regeln unten. Unfertige Arbeit gehört in ein Issue oder auf Discord,
   bis sie bereit ist.

KI-gestützte Arbeit ist in Ordnung. [`CLAUDE.md`](../../CLAUDE.md) (auch
`AGENTS.md`) enthält die Arbeitsregeln des Projekts und ist so geschrieben, dass
auch Coding-Agenten ihnen folgen können.

## Die wenigen festen Regeln {#the-few-hard-rules}

Sie stammen aus [`CLAUDE.md`](../../CLAUDE.md); ein Pull Request, der eine davon
verletzt, wird nicht gemergt.

- **Nichts urheberrechtlich Geschütztes aus den Spielen**, niemals: keine
  Programmdateien, Assets, Dumps, kein generierter Code (`games/*/gen/`) und
  keine Entschlüsselungsschlüssel. Screenshots eines laufenden Spiels sind in
  der Dokumentation erlaubt.
- **Bleiben Sie bei den Sprachen des Projekts**: C für die Runtime, Rust für
  den Recompiler, seine Werkzeuge und das Back-End des Launchers, TypeScript für
  das Front-End des Launchers, Shell für Skripte. Fragen Sie, bevor Sie eine
  weitere Sprache einführen, auch für Skripte.
- **Die drei Renderer bleiben gleich.** Ein Rendering-Feature oder eine
  Korrektur geht zusammen in Metal, Vulkan und OpenGL / GLES, im selben Pull
  Request.
- **Neue Abhängigkeiten müssen GPL-kompatibel sein** und bekommen eine Zeile in
  [`THIRD-PARTY.md`](../../THIRD-PARTY.md).
- **Stil:** `.clang-format` nur auf den Zeilen, die Sie hinzufügen oder ändern
  (`tools/lint.sh fix`); formatieren Sie keinen Code um, den Sie nicht angefasst
  haben. Im Launcher muss `npm run check` durchlaufen.
- **Doku und Changelog:** Eine Änderung, die Spieler bemerken, bekommt eine
  Zeile im obersten Abschnitt von [`CHANGELOG.md`](../../CHANGELOG.md) und eine
  Aktualisierung der betroffenen Seiten in `docs/`. Die englische Seite genügt:
  Übersetzungen können folgen.

## Lizenz {#license}

Das Projekt steht unter GPL-3.0-or-later ([`LICENSE`](../../LICENSE)). Mit dem
Einreichen eines Pull Requests stimmen Sie zu, dass Ihr Beitrag unter derselben
Lizenz veröffentlicht wird. Es gibt keine Beitragsvereinbarung zu unterschreiben.
