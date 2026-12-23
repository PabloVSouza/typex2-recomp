<!-- translated from docs/Game-Chaos-Breaker.md at 733af81 -->

# Chaos Breaker

> **2026-12-23 時点の翻訳です。** このページは最新ではない可能性があります。最も正確で最新の情報は[英語版のページ](../Game-Chaos-Breaker.md)を参照してください。 <!-- i18n-notice -->

![typex2-recomp で動作する Chaos Breaker](../images/chaosbreaker.jpg)

| | |
|---|---|
| ボード | Type X (タイトー、2004。このビルド: バージョン 2.02A、2004/12/07) |
| `games/` id | `chaosbreaker` |
| 状況 | macOS と Android アプリで **プレイ可能**: アトラクトモード、コイン / スタート、How to Play、キャラクターとオーダーの選択、対戦、テストメニュー。テスト用タブレットで対戦が 60 fps で動きます (1 フレームあたり約 2.5 ms のゲーム処理)。RetroArch はまだ未テストです。 |
| 実行ファイル | `game.exe` (一部のダンプに含まれる `dinput8.dll` と `Detoured.dll` は無視されます) |
| テスト済みの SHA-256 | `2bd0d01ebb77d3145e42df401dc10952ac5ffc389f9a97574d3a7301471f3b8f` (`game.exe`)。[テスト済みの実行ファイル](Game-Status.md#tested-executables)を参照 |
| 解像度 | 640×480 |

## 操作 {#controls}

ボタンは A B C D (弱・中・強攻撃、ブロウ) の 4 つで、筐体の SHOT1-4 に順に並んでいます:
BlazBlue と同じパネルなので、パッドには BlazBlue の配置が割り当てられ、`X2_PAD` はボタン番号
1-4 を使います。ヘルパー攻撃は A+B と B+C、アイテムは C+D です。テストメニューはテスト
スイッチ (F2、または Select の長押し) で開きます。[操作](Controls.md)。

## 必要だったもの {#what-it-needed}

ごくわずかです: タイトー自社エンジンの最初のゲームで、ここにある中で最も古いものです。

- **Direct3D 8**。KOF Maximum Impact Regulation A と同じく、D3D8 のインターフェイスが D3D9 の
  ものの上で動きます。
- **COM2 の JVS**: 他の Type X のゲームと同じ、SEGA タイプの I/O ボード。
- **2 つの Win32 呼び出し:** `SystemParametersInfoA` (デスクトップの作業領域) と `SearchPathA`
  (自身のファイルの検索)。
- **音楽のための DirectMusic。** BGM は 38 個の MIDI ファイル (`sound/midi`) で、DirectMusic の
  パフォーマンス、ローダー、セグメントを通して再生されます。Windows は再配布できない GS の
  サウンドセット (`gm.dls`) でそれを合成します。`hle/dmusic.c` は TinySoundFont と、ゲームの
  ビルドに埋め込んだ無償の General MIDI SoundFont である GeneralUser GS (32 MB) で再生するので、
  楽器の音は筐体に近いものの同じではありません。ゲームは曲を変えるたびに DirectMusic を
  作り直し、マスターボリュームを設定してフェードさせます。これを追加するまで、ゲームには
  音楽がまったくありませんでした。
