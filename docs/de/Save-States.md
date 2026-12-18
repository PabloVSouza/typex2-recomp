<!-- translated from docs/Save-States.md at 94cebc6 -->

# Save States

> **Übersetzung vom Stand 2026-12-17.** Diese Seite ist möglicherweise nicht aktuell: Die [englische Seite](../Save-States.md) ist die genaueste und aktuellste Quelle. <!-- i18n-notice -->

Speichern Sie das Spiel in jedem Moment eines Kampfes und kehren Sie zu diesem Moment zurück, zum
Üben oder um eine Runde zu wiederholen. Das funktioniert in der eigenständigen App (F5 speichert, F7
lädt) und in RetroArch (dessen Save State und Load State).

## Was Sie erwarten können {#what-to-expect}

- **Laden, wo Sie gespeichert haben.** Ein State lädt auf dem Bildschirm, auf dem er gespeichert wurde: im
  selben Kampf, im selben Menü. Anderswo geladen wird er abgelehnt, mit einer
  Meldung, die das sagt. Innerhalb eines Kampfes gehen Runde, Lebensbalken und
  Timer zurück.
- **Bis das Spiel geschlossen wird.** States laden nur in dem Lauf des Spiels, der
  sie gespeichert hat. Ein State aus einem früheren Lauf wird abgelehnt.
- **Nicht während Videos.** Ein State kann nicht gespeichert oder geladen werden, während ein Video
  läuft.
- **Groß.** Ein State enthält den gesamten Speicher des Spiels: etwa 55 MB für
  KOF '98 UM, 200 MB für KOF XII und 400-550 MB für KOF XIII, SSF4 und
  BlazBlue. Speichern oder Laden dauert einen Bruchteil einer Sekunde.
- **RetroArch schreibt die Datei nach dem Speichern.** Mit eingeschalteter „Savestate Compression“
  (Settings → Saving, die Voreinstellung) braucht ein State von 350 MB etwa 20 s, um
  auf einem Android-Tablet der Mittelklasse geschrieben zu werden, und Load State tut nichts, bis er
  geschrieben ist. Ohne Kompression wird die Datei größer, aber schneller
  geschrieben.
- **Kein Rewind und kein Run-Ahead.** Sie brauchen einen State pro Frame, was diese Größe
  nicht erlaubt, daher lehnt der Core sie ab.

## Warum diese Grenzen {#why-these-limits}

Ein rekompiliertes Spiel läuft als nativer Code. Wenn ein State gespeichert wird, steckt jeder
Thread des Spiels mitten in einer Kette von Funktionsaufrufen. Diese Kette
liegt auf dem eigenen Stack des Computers, wo sie nicht gespeichert werden kann. Ein State kann also
nur geladen werden, wenn jeder Thread in derselben Aufrufkette steckt wie beim
Speichern: auf demselben Bildschirm. Grafik, Sounds und andere Objekte des Spiels verwaltet
die Runtime außerhalb des Speichers des Spiels, und ein State stützt sich auf die des
Laufs, der ihn gespeichert hat.

## Wie es funktioniert {#how-it-works}

Für Entwickler: `runtime/src/savestate.c` erklärt die Methode in seinem Kopfkommentar,
und [Debugging](Debugging.md#switches) listet `X2_STATE_AT` und
`X2_STATE_PATH` für geskriptete Tests.
