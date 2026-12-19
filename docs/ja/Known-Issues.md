<!-- translated from docs/Known-Issues.md at 6de485e -->

# 既知の問題

> **2026-12-19 時点の翻訳です。** このページは最新ではない可能性があります。最も正確で最新の情報は[英語版のページ](../Known-Issues.md)を参照してください。 <!-- i18n-notice -->

現在のバージョンでまだ動かないもの、または条件付きで動くものです。詳細は各ゲームの
ページにあります。修正された問題はこの一覧から外れます。ここにない問題を見つけたら、
[GitHub issues](https://github.com/PabloVSouza/typex2-recomp/issues) か
[Discord](https://discord.gg/bEQYMsEe9A) で報告してください。

## 全般 {#everywhere}

- **Linux と Windows:** これらでのゲームのプレイはほとんどテストされていません。
  開発は Mac で行っています。Windows では、BlazBlue: Calamity Trigger が動作したという
  プレイヤーの報告があります
  ([#6](https://github.com/PabloVSouza/typex2-recomp/issues/6))。他のゲームと Linux は
  未テストです。動作した場合もしなかった場合も、報告を歓迎します。
- **セーブステート** は保存したのと同じ画面でしか、またゲームを閉じるまでしか読み込めません。
  ムービー中は使えません。巻き戻しや run-ahead はありません
  ([詳細](Save-States.md))。
- **RetroArch でのゲーム切り替え:** 閉じたゲームが RetroArch の終了まで 1-3 MB を
  残します。

## ゲーム {#games}

- **BlazBlue: Calamity Trigger:** 低速な Android 端末では、ゲームが対戦を読み込む間、
  対戦開始時に 0.3-0.6 s 止まります。ほとんどはゲーム自身の処理です
  ([詳細](Game-BlazBlue-CT.md#known-issues))。
- **BlazBlue: Continuum Shift:** 低速な Android 端末で、対戦以外の場面で最大約 230 ms の
  読み込みによる停止があります
  ([詳細](Game-BlazBlue-CS.md#known-issues))。
- **The King of Fighters: Maximum Impact Regulation A:** Android では、対戦は約 1 s の
  読み込みの後に始まり、次のチームメンバーごとに 0.3-0.5 s かかります (ゲーム自身の
  読み込み)。まれに、白いガードエフェクトが一瞬黒い形で描かれます。Windows の Vulkan と
  OpenGL でプレイヤーが確認したもので、まだ再現できていません
  ([#12](https://github.com/PabloVSouza/typex2-recomp/issues/12)、
  [詳細](Game-KOF-MI-Regulation-A.md#known-issues))。
- **Samurai Shodown: Edge of Destiny** (作業中): Android では 60 fps を保つため
  SD モード (640×480) で動かしています。HD (`X2_HD=1`) では、大きなアニメーションの間に
  対戦のフレームレートが落ちます。`X2_SCENE_SCALE=0.75` で 3D の解像度を下げれば
  落ちません。Android ではレンダラーの修正前にムービーがちらついていましたが、
  それ以降は見られていません。アーケードモードでは、2 ステージ目の後のカットシーンの
  会話音声が対戦開始まで途切れます
  ([#12](https://github.com/PabloVSouza/typex2-recomp/issues/12)、まだ
  再現できていません)
  ([詳細](Game-Samurai-Shodown-EoD.md#known-issues))。
- **Super Street Fighter IV Arcade Edition:** 低速な Android 端末では、一部の
  ステージでまだ対戦中にフレーム落ちがあります: テスト用タブレットで 120 フレーム中
  1-7 フレームが遅れます。これはときどき発生する 20-30 ms のフレームによるもので、
  ゲームスレッドは平均 12-13.5 ms、GPU は 10-12.5 ms です。OpenGL (Vulkan 1.3 のない
  端末) では、いくつかのステージが 50-55 fps になります。新しい Vulkan シェーダーコンパイラーのテスト中、テスト用タブレットでのスクリプトによるアトラクトモードの実行が 1 回ロード中に固まり、別の 1 回は遅くなりました。同じビルドのほかの実行は問題ありませんでした。原因は調査中です (コンパイラーが原因とは限りません)。発生した場合は報告をいただけると助かります。通信対戦はありません。
  オープニングムービーの英語音声トラックはゲームのファイルに含まれていません
  ([詳細](Game-SSF4-AE.md#known-issues))。
- **Android の RetroArch で 2 ボタン同時押し** (SSF4 のセービングアタックと
  投げ): *Settings → Input → Input Block Timeout* を 2 ms にしてください。そうしないと
  2 つ目のボタンが 1-2 フレーム遅れて届きます
  ([詳細](Android-and-RetroArch.md#the-retroarch-core))。
