<!-- translated from docs/Known-Issues.md at 6de485e -->

# Bekannte Probleme

> **Übersetzung vom Stand 2026-12-19.** Diese Seite ist möglicherweise nicht aktuell: Die [englische Seite](../Known-Issues.md) ist die genaueste und aktuellste Quelle. <!-- i18n-notice -->

Was in der aktuellen Version noch nicht oder nur mit Einschränkungen funktioniert. Die Seite
jedes Spiels hat die Details; behobene Probleme verschwinden von dieser Liste. Sie haben etwas gefunden,
das hier fehlt? Melden Sie es in den
[GitHub-Issues](https://github.com/PabloVSouza/typex2-recomp/issues) oder auf
[Discord](https://discord.gg/bEQYMsEe9A).

## Überall {#everywhere}

- **Linux und Windows:** Spielen ist dort kaum getestet, denn die Entwicklung
  findet auf einem Mac statt. Unter Windows gibt es für BlazBlue: Calamity Trigger den Bericht
  eines Spielers, dass es funktioniert
  ([#6](https://github.com/PabloVSouza/typex2-recomp/issues/6)); die anderen
  Spiele und Linux sind ungetestet. Berichte sind willkommen, ob es läuft oder nicht.
- **Save States** laden nur auf dem Bildschirm, auf dem sie gespeichert wurden, und nur, bis
  das Spiel geschlossen wird; während Videos gar nicht. Kein Rewind und kein Run-Ahead
  ([Details](Save-States.md)).
- **RetroArch, Spielwechsel:** Ein geschlossenes Spiel lässt 1-3 MB zurück, bis
  RetroArch beendet wird.

## Spiele {#games}

- **BlazBlue: Calamity Trigger:** Auf langsameren Android-Geräten stockt der Kampfbeginn
  für 0,3-0,6 s, während das Spiel ihn lädt, überwiegend durch die Arbeit des Spiels selbst
  ([Details](Game-BlazBlue-CT.md#known-issues)).
- **BlazBlue: Continuum Shift:** Ladepausen von bis zu etwa 230 ms auf
  langsameren Android-Geräten, außerhalb der Kämpfe
  ([Details](Game-BlazBlue-CS.md#known-issues)).
- **The King of Fighters: Maximum Impact Regulation A:** Unter Android beginnt ein Kampf
  nach einer Ladezeit von ~1 s, und jedes nächste Teammitglied nach 0,3-0,5 s (das
  Laden des Spiels selbst). Selten wird der weiße Guard-Effekt kurz als schwarze
  Form gezeichnet; von einem Spieler unter Windows mit Vulkan und OpenGL gesehen,
  noch nicht reproduziert
  ([#12](https://github.com/PabloVSouza/typex2-recomp/issues/12),
  [Details](Game-KOF-MI-Regulation-A.md#known-issues)).
- **Samurai Shodown: Edge of Destiny** (in Arbeit): Android führt es in
  seinem SD-Modus (640×480) aus, um 60 fps zu halten; in HD (`X2_HD=1`) brechen Kämpfe
  während der großen Animationen ein, außer `X2_SCENE_SCALE=0.75` senkt die 3D-Auflösung.
  Videos flackerten unter Android
  vor einer Korrektur im Renderer; seitdem nicht mehr gesehen. Im Arcade-Modus setzt der Dialogton
  der Zwischensequenz nach der zweiten Stage aus, bis der Kampf beginnt
  ([#12](https://github.com/PabloVSouza/typex2-recomp/issues/12), noch nicht
  reproduziert)
  ([Details](Game-Samurai-Shodown-EoD.md#known-issues)).
- **Super Street Fighter IV Arcade Edition:** Auf langsameren Android-Geräten verlieren einige
  Stages in Kämpfen noch Frames: 1-7 verspätete von 120 auf dem Test-Tablet.
  Sie stammen von gelegentlichen Frames mit 20-30 ms; der Spiel-Thread braucht im Schnitt
  12-13,5 ms und die GPU 10-12,5 ms. Mit OpenGL (Geräte ohne
  Vulkan 1.3) laufen einige Stages mit 50-55 fps. Beim Testen des neuen Vulkan-Shader-Compilers fror ein skriptgesteuerter Attract-Mode-Lauf auf dem Test-Tablet während eines Ladevorgangs ein, ein anderer wurde langsamer; andere Läufe desselben Builds liefen normal. Die Ursache wird untersucht (es muss nicht der Compiler sein): Wenn es bei Ihnen auftritt, hilft ein Bericht. Kein Link-Play; die englische Tonspur
  des Eröffnungsvideos ist nicht in den Dateien des Spiels
  ([Details](Game-SSF4-AE.md#known-issues)).
- **RetroArch unter Android, zwei Tasten gleichzeitig** (Focus Attack und Würfe in SSF4):
  Setzen Sie *Settings → Input → Input Block Timeout* auf 2 ms, sonst kommt die
  zweite Taste ein oder zwei Frames zu spät an
  ([Details](Android-and-RetroArch.md#the-retroarch-core)).
