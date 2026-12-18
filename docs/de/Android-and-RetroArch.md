<!-- translated from docs/Android-and-RetroArch.md at 94cebc6 -->

# Android und RetroArch

> **Übersetzung vom Stand 2026-12-17.** Diese Seite ist möglicherweise nicht aktuell: Die [englische Seite](../Android-and-RetroArch.md) ist die genaueste und aktuellste Quelle. <!-- i18n-notice -->

## Bauen {#building}

Die Runtime braucht das NDK; die App (der mit Tauri gebaute Launcher) braucht außerdem
das SDK, ein JDK und das Rust-Target `aarch64-linux-android`.

```sh
git clone -b release-3.4.20 --depth 1 https://github.com/libsdl-org/SDL.git third_party/SDL
git clone -b n7.1.1 --depth 1 https://git.ffmpeg.org/ffmpeg.git third_party/ffmpeg   # movies (optional)
tools/android/build_ffmpeg.sh third_party/ffmpeg third_party/ffmpeg-android
cmake -S . -B build-android -G Ninja -DCMAKE_TOOLCHAIN_FILE=$ANDROID_NDK/build/cmake/android.toolchain.cmake \
      -DANDROID_ABI=arm64-v8a -DANDROID_PLATFORM=android-33
cmake --build build-android --target x2app packs typex2_libretro
# the app: its game side comes from build-android/app (X2_APP_NATIVE to use another folder)
cd launcher && ANDROID_HOME=... NDK_HOME=$ANDROID_NDK npx tauri android build --apk --target aarch64 [--debug]
```

- **Targets.**
  - `x2app`: die Spielseite der App, ohne Spiele: `libmain.so`, `libSDL3.so`
    und die Java-Activity von SDL, in `build-android/app`.
  - `packs`: ein Spielpaket pro Spiel, `build-android/packs/x2-<size>-<entry>.so`.
  - `typex2_libretro`: der Core. Nennen Sie es ausdrücklich: Das Standard-Target baut es
    nicht neu. Der Build behält außerdem eine ungestrippte `typex2_libretro_android.so.sym`
    für den Profiler.
- **Das Android-Projekt** ist `launcher/src-tauri/gen/android`. Tauri schreibt
  seine `app/build.gradle.kts` bei jedem Build neu, deshalb stehen die eigenen Gradle-Einstellungen der App
  in der `build.gradle.kts` im Hauptverzeichnis.
- **Debug-Builds** sind `com.typex2.recomp.dev` und werden neben der Release-App
  installiert. Release-Builds werden signiert, wenn `X2_KEYSTORE` und `X2_KEYSTORE_PASSWORD`
  gesetzt sind (CI).

## Spiele auf dem Gerät {#games-on-the-device}

- **Ordner.** Jedes Spiel liegt in einem eigenen Ordner namens `<Game>.x2`, zum
  Beispiel `ROMs/arcade/The King of Fighters XIII.x2/game.exe`.
- **`x2.env`.** Eine Datei im Spielordner enthält Zeilen `KEY=VALUE`. Diese setzen
  `X2_*`-Schalter, etwa eine Pad-Belegung oder `X2_FPS=1`. Die App schreibt sie aus den
  Einstellungen jedes Spiels.
- **Logs** gehen an logcat mit dem Tag `x2`.

## Die App {#the-app}

**Type X2** (`com.typex2.recomp`) ist der Launcher, gebaut für Android. Er
enthält keinen Spielcode: Der Code jedes Spiels kommt als **Spielpaket**, gebaut auf einem
Computer.

<table>
  <tr>
    <td><img src="../images/android-library.jpg" width="400" alt="Die Bibliothek der Android-App"></td>
    <td><img src="../images/android-game.jpg" width="400" alt="Die Seite eines Spiels in der Android-App"></td>
  </tr>
  <tr>
    <td><img src="../images/android-settings.jpg" width="400" alt="Anzeigeeinstellungen: FPS-Zähler, Render-Skalierung, Touch-Pad und Touch-Tasten"></td>
    <td><img src="../images/android-controls.jpg" width="400" alt="Steuerungseinstellungen: eine Belegungsvoreinstellung und die Zuweisung jeder Taste"></td>
  </tr>
</table>

1. **Installieren Sie die App** von der Releases-Seite (`typex2-android.apk`). Erlauben Sie
   beim ersten Start „Zugriff auf alle Dateien“: Die App liest den ROMs-Ordner und
   schreibt die `x2.env` jedes Spiels. Wenn Sie von einer Type-X2-App älter als 0.2.0 kommen, deinstallieren Sie
   diese zuerst: Die neue App ist mit dem Release-Schlüssel signiert, und Android
   installiert sie nicht über die alte (Spielstände und Einstellungen liegen in den Spielordnern).
2. **Erstellen Sie die Pakete** auf einem Computer: im Launcher Export → **Spielpakete
   für die Android-App**, mit den Spielen, die Sie besitzen.
3. **Senden Sie sie:** Export → Letzte Exporte → **An Gerät senden**, mit angeschlossenem
   Gerät (USB-Debugging an). Oder kopieren Sie die Dateien `x2-*.so` selbst nach
   `TypeX2/packs` im internen Speicher des Geräts.
4. **Öffnen Sie die App.** Sie installiert die Pakete, findet die Spiele im ROMs-Ordner
   von ES-DE (`ROMs/arcade` oder die eigene ROM-Verzeichnis-Einstellung von ES-DE) und listet
   sie auf. Spiele, die sie noch nicht spielen kann, werden ebenfalls aufgeführt, als *Noch nicht unterstützt*.

- **Die Seite eines Spiels:** Spielen, der FPS-Zähler, die Render-Skalierung, das Touch-Pad
  auf dem Bildschirm (automatisch, immer, nie), die Pad-Belegung und zusätzliche `X2_*`-Schalter.
  Die Einstellungen kommen in die `x2.env` des Spiels.
- **Aus ES-DE** startet ein Spiel sofort, mit denselben Einstellungen: ES-DE
  startet die Spiel-Activity der App (`es_find_rules.xml`).
- **Wie ein Spiel läuft:** in einem eigenen Prozess, in der Activity von SDL. `libmain`
  erkennt das Spiel an seiner ausführbaren Datei und lädt sein Paket aus dem privaten Speicher
  der App, dem einzigen Ort neben der APK, aus dem Android Code lädt.
- **Ein Spiel aktualisieren** nach einer Korrektur der Runtime heißt, ein neues Paket zu senden, nicht
  die App neu zu installieren.

## Der RetroArch-Core {#the-retroarch-core}

1. Kopieren Sie `typex2_libretro_android.so` nach `RetroArch/downloads/` im gemeinsamen
   Speicher, oder lassen Sie es den Launcher tun: Export → Letzte Exporte → **An Gerät
   senden**, mit angeschlossenem Gerät (USB-Debugging an).
2. In RetroArch: *Load Core → Install or Restore a Core*, dann die Datei wählen.
   Android lädt Cores nur aus dem eigenen Datenordner von RetroArch.

Einstellungen und Grenzen:
- **Einstellungen** stehen in *Quick Menu → Core Options*, mit dem, was die App auf
  der Seite eines Spiels anbietet: Renderer, Render-Skalierung, FPS-Zähler, Tastenbelegung (die
  Standardbelegung des Spiels oder der 8-Tasten-Stick), Touch-Pad auf dem Bildschirm, Touch-Tasten
  (das Layout dieses Projekts, Neo Geo oder eigenes, Taste für Taste) und Log-Detail.
  Jedes Spiel behält seine eigenen: Der Core speichert jede Änderung in
  `<saves>/typex2/<game>.opt` und lädt sie beim Start des Spiels (die Standardwerte
  für ein nie geändertes Spiel), RetroArchs „Save Game
  Options“ ist also nicht nötig. Der Core liest die Einstellungen der App nicht: In `x2.env` gelten nur
  noch Debugging-Schalter. Renderer, Render-Skalierung und Log-Detail wirken
  ab dem nächsten Start; der Rest sofort. Erfordert RetroArch 1.15 oder neuer
  (ältere Versionen haben eine Einstellung für alle Spiele).
- **Touch-Pad.** Der Core zeichnet dasselbe Touch-Pad wie die App, bis an die
  Bildschirmränder. Schalten Sie das eigene Overlay von RetroArch aus (*Settings → On-Screen Display →
  On-Screen Overlay*), um es zu nutzen. Auf *Automatisch* erscheint es, sobald der Bildschirm
  berührt wird, und verschwindet, wenn eine Controller-Taste gedrückt wird.
- **Video.** Core und App rendern mit Vulkan 1.3 (die meisten Geräte ab
  2022, mit Android 13 oder neuer). RetroArch wechselt selbst zu seinem Treiber `vulkan`,
  solange „Allow driver switching“ (Settings → Drivers)
  eingeschaltet ist, die Voreinstellung. Ältere Geräte verwenden stattdessen OpenGL ES: Die App wechselt
  selbst, wenn Vulkan 1.3 fehlt; in RetroArch setzen Sie den Videotreiber auf
  `gl` und die Core-Option Renderer auf OpenGL. Beide Renderer zeichnen
  dasselbe; OpenGL ES ist auf derselben GPU meist langsamer.
- **Takt.** Die Frame-Schleife von RetroArch taktet das Spiel, daher funktionieren Pause, Vorspulen
  und Zeitlupe.
- **Save States** funktionieren innerhalb eines Laufs des Spiels, auf dem Bildschirm, auf dem sie
  gespeichert wurden ([Save States](Save-States.md)). Kein Rewind und kein Run-Ahead. Reset (Quick
  Menu → Restart) startet das Spiel neu, mit Vulkan und mit OpenGL.
- **Spiele wechseln.** Schließen Sie ein Spiel (Quick Menu → Close Content) und laden Sie
  ein anderes, ohne Neustart. Ein geschlossenes Spiel gibt fast seinen ganzen Speicher zurück;
  1-3 MB bleiben, bis RetroArch beendet wird. Aus ES-DE gestartet, beendet sich RetroArch,
  wenn das Spiel geschlossen wird (wie mit Settings → User Interface →
  „Quit on Close Content“).
- **Latenz.** Ein Frame in Bearbeitung: Das Spiel berechnet Frame N+1, während
  RetroArch Frame N zeigt, wie beim Treiber des Automaten. `X2_PIPELINE=0` läuft im
  Gleichschritt (ein Frame weniger Latenz, Einbrüche, wenn die Arbeit eines Frames 16,7 ms übersteigt).
- **Remaps.** Die Remaps von RetroArch funktionieren wie bei FinalBurn Neo: Kopieren Sie
  `remaps/FinalBurn Neo/FinalBurn Neo.rmp` nach `remaps/Type X2/Type X2.rmp`
  (mit `input_libretro_device_p1/p2 = "1"`), um eine Belegung zu teilen. Tastenbelegungen
  pro Spiel: [Steuerung](Controls.md).
- **Zwei Tasten gleichzeitig** (Focus Attack, Würfe, AB / CD in KOF). Android gibt einer
  App ein Controller-Event nach dem anderen, und mit RetroArchs Standardwert 0 für
  *Settings → Input → Input Block Timeout* erreicht eine im selben Augenblick gedrückte zweite Taste
  den Core ein oder zwei Frames später: SSF4 sieht MP und
  MK dann als zwei getrennte Tastendrücke. Setzen Sie den Wert auf 2 ms (`input_block_timeout = "2"` in
  `retroarch.cfg`). Die eigenständige App liest beide auch ohne das zusammen.

## ES-DE {#es-de}

1. Kopieren Sie den Block `<system>` aus `tools/es-de/android/es_systems.xml` nach
   `ES-DE/custom_systems/es_systems.xml`.
2. Kopieren Sie `es_find_rules.xml` nach `ES-DE/custom_systems/`.
3. Setzen Sie bei jedem Type-X2-Spiel „Alternative emulator“.

Der Block ersetzt das eingebaute Arcade-System. Er behält die Befehle für MAME / FBNeo
und fügt „Type X2 recomp (Standalone)“ und „Type X2 (RetroArch)“ hinzu.
MAME bleibt der Standard, deshalb ist Schritt 3 nötig.

## Performance-Arbeit auf Tile-basierten GPUs (Mali) {#performance-work-on-tile-based-gpus-mali}

Jede Änderung wurde auf dem Test-Tablet gemessen, einem Samsung Galaxy Tab A11
(8 GB / 128 GB, Mali-G57 MC2; siehe [Testgeräte](Hardware.md#test-devices)),
mit `X2_AB`, das
beide Varianten in derselben Sitzung ausführt, weil die Spiele zufällige Stages wählen.

| Änderung | Wirkung |
|---|---|
| Ein Frame in Bearbeitung (Core) | Größter Gewinn: verspätete Frames in schweren Szenen gingen von 37-59 pro 60 auf 7-9 zurück. |
| Alpha-Test nur in den Shader-Varianten, die ihn brauchen | Erhält Early-Z: SSF4-Kämpfe 15,0 → 11,6 ms GPU pro Frame. |
| fp16-Pixel-Shader | 2,5-4 % in Kämpfen, ~10 % in leichten Szenen. |
| RGB565 für opakes DXT1 ohne S3TC | Halbe Upload-Größe und halber Speicher. |
| `SetThreadPriority` beachten | Gast-Threads mit HIGHEST / TIME_CRITICAL laufen auf den großen Kernen. |
| Verzögerte Textur-Uploads jenseits eines Budgets pro Frame | Weniger Ladepausen. |
| BGRA8 ungetauscht hochgeladen, beim Sampeln umsortiert; `UpdateTexture` direkt aus der Quelle | Schlimmste Pause von BlazBlue ~430 → ~230 ms. |
| Natives für heiße Routinen (zlib, Sprite-RLE, Füllroutinen) | Kürzere Ladezeiten. |
| ThinLTO für generierten Code (`X2_GEN_LTO`, an für Android) | Gast-Funktionen werden über die generierten Dateien hinweg geinlinet. Spiel-Thread von Climax auf schweren Stages: 15,3-17,5 → 10,8-13,2 ms pro Frame; SSF4 etwa 1,5 ms weniger. |
| Cache pro Aufrufstelle für indirekte Aufrufe (`X2_ICALL`); Importe vor der Code-Tabelle verteilt | Entfernt die Suche in der 27-MB-Tabelle aus virtuellen Aufrufen und aus etwa einer Million Import-Aufrufen pro Sekunde (Climax): `x2_lookup` 4,2 % des Spiel-Threads → weg. |

### Messen {#measuring}

| Schalter | Zeigt |
|---|---|
| `X2_PACELOG=1` | Alle 2 s: Intervalle von retro_run, den langsamsten Gast-Frame („guest work max“), das langsamste Replay. |
| `X2_PROF=1` `X2_PROF_OUT=<file>` | Ein Sampling-Profil pro Sekunde und Thread. Die Offsets gegen die `.sym`-Datei symbolisieren. |
| `X2_PROF_SLOW=<ms>` | Mit `X2_PROF`: was der Spiel-Thread in jedem Frame tat, der langsamer als `<ms>` war. |
| `X2_GPUTIME=1` / `=2` | GPU-Zeit pro Frame / pro Pass. |
| `X2_CSPROF=1` | Lock-Konflikte. |

Messen Sie nur, während das Tablet wach und entsperrt ist: Gesperrt oder im Ruhezustand
drosselt es. Prüfen Sie das mit `dumpsys window | grep isKeyguardShowing`.
