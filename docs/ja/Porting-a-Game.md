<!-- translated from docs/Porting-a-Game.md at 4f5b983 -->

# ゲームの移植

> **2026-12-18 時点の翻訳です。** このページは最新ではない可能性があります。最も正確で最新の情報は[英語版のページ](../Porting-a-Game.md)を参照してください。 <!-- i18n-notice -->

対応している 6 本のゲームの移植に必要だったことを、順を追って説明します。
[プロジェクトのルール](../../CLAUDE.md) を忘れないでください: プロジェクトの言語 (C、Rust、TypeScript、シェル) だけを使う、著作物は git に入れない、
そしてゲームのフォルダには決して書き込まないこと。

## 1. リコンパイル {#1-recompile}

```sh
cmake --build build --target x2recomp
build/recompiler/x2recomp "<game dir>/game.exe" games/<id>/gen
```

- **`report.txt` を確認します。** 未対応の命令が列挙されています。`outsb` /
  `insd` / `aas` はコードとして誤読されたデータによるもので、害はありません。
- **`x2recomp` の出力を `head` にパイプしないでください。** SIGPIPE で途中で止まり、
  `funcs.h` と `table.c` の内容が食い違ってしまいます。

## 2. ビルド {#2-build}

1. `runtime/CMakeLists.txt` の `if(game STREQUAL ...)` の連なりに、ゲームのラベルを追加します。
2. configure してビルドします:

```sh
cmake -S . -B build && cmake --build build --target x2-<id>
```

## 3. ヘッドレスで実行し、インポートを埋める {#3-run-headless-and-fill-in-imports}

```sh
cd "<game dir>"
SDL_AUDIO_DRIVER=dummy X2_NOPRESENT=1 X2_SHOT=300,600 X2_SHOT_PATH=$TMPDIR/s.png \
    /path/to/build/x2-<id> . -vv
```

- **足りないインポート。** `-vv` で一覧が出ます（"unimplemented import DLL!Name"）。
  そのどれかが最初に呼ばれた時点でゲームは止まり、呼び出し元が表示されます。対応する
  `runtime/src/hle/*.c` のテーブルに実装してください。
- **新しい DLL バージョン。** DLL の新しいバージョン（`d3dx9_31.dll` など）は、`hle_modules[]`
  （`loader.c`）と `fake_modules[]`（`hle/k32_misc.c`）のエイリアスにします。
- **ゲームのコードを追います。** プロトコルを推測する前に、ゲームが何をしているかを読みます。
  `game.exe` の逆アセンブリと生成された C を並べて見れば、ほとんどの疑問は解決します。

## 4. 入力 {#4-inputs}

- **ボタン配置を調べます。** ゲームのテストメニューで INPUT TEST を開きます。
  `X2_INPUT=900:t,910:-,...` でテストスイッチとボタンをスクリプト操作できます。
- **I/O ボードが一向に立ち上がらない場合**は、ゲームがそれをどう開いているかを見ます。BlazBlue
  CT は JVS の前に I/O ボードのコントローラーと通信し、その I/O スレッドは毎フレーム自分自身をサスペンドします。
- パネルが KOF 型でない場合は、`padmap.c` に**デフォルトのパッド配置を追加**します。
  8 ボタンスティック用の `X2_PAD` の行もドキュメントに書きます。

## 5. Android {#5-android}

1. ゲームを `X2_GAMES` に追加し、core をビルドします:
   `cmake --build build-android --target typex2_libretro`。単に
   `cmake --build build-android` を実行しただけでは core は再ビルド**されません**。
2. ゲームを `ROMs/arcade/<Game>.x2/` にコピーします。
3. `X2_PACELOG` と `X2_PROF` で計測します。
   [Android と RetroArch](Android-and-RetroArch.md) を参照してください。

## 6. リグレッションチェックとドキュメント {#6-regression-check-and-docs}

- **リコンパイラの変更。** リコンパイラを変更したら、すべてのゲームの `gen/` を再生成します。
- **他のゲームを確認します。** 少なくともアトラクトモードは確認します。出力が変わらないはずの変更では、
  決定的な画面（タイトル、キャラクター選択）のスクリーンショットがピクセル単位で一致することを確かめます。
- **ドキュメントを更新します:**
  - そのゲームのページと [ゲームの状況](Game-Status.md)。
  - README のゲーム表、新しいスイッチについては [デバッグ](Debugging.md#switches)。
  - `CLAUDE.md`（ゲーム表）。
- **コミットして push します。**
