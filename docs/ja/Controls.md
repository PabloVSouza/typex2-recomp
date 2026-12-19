<!-- translated from docs/Controls.md at 924783b -->

# 操作

> **2026-12-19 時点の翻訳です。** このページは最新ではない可能性があります。最も正確で最新の情報は[英語版のページ](../Controls.md)を参照してください。 <!-- i18n-notice -->

## キーボード (スタンドアロンアプリ) {#keyboard-standalone-app}

1 台のキーボードで 2 人が遊べます。各プレイヤーのキーはコントローラーとして働きます:
8 つのボタンキーはパッドのフェイスボタンとショルダーボタンにあたり、ゲームのパッド配置
(下記、またはランチャーで設定した独自の配置) どおりのボタンを押すので、どのゲームでも
すべてのボタンが使えます。

| キー | プレイヤー 1 | プレイヤー 2 |
|---|---|---|
| 移動 | W A S D | 矢印キー |
| ボタン、上段 (パッドの X Y R1 L1) | U I O P | テンキー 7 8 9 − |
| ボタン、下段 (パッドの A B R2 L2) | J K L ; | テンキー 4 5 6 + |
| スタート / コイン | 1 / 5 | 2 / 6 |

KOF では上段が A C (A+B) (A+C)、下段が B D (C+D) (B+D) になり、SSF4 では上段が LP MP HP、
下段が LK MK HK になります。キーはランチャーのゲームのページで変更できます (操作設定の
キーボードタブ: キーをクリックして新しいキーを押す)。設定は `X2_KEYS` として保存されます
([デバッグ](Debugging.md#switches) を参照)。

| キー | |
|---|---|
| F2 / F1 | テスト / サービス |
| F5 / F7 | セーブステート / ロードステート (スロットは 1 つ。[セーブステート](Save-States.md) を参照) |
| F9 | キャプチャ: 次のフレームの描画をすべてログに記録 |
| F10 | FPS 表示 |
| F11 / F12 / Esc | フルスクリーン / スクリーンショット / 終了 |

## パッド {#pads}

- **プレイヤー。** パッドはプレイヤー 1-2 に割り当てられます。
- **Select / Back** (`X2_PAD` で別の役割を割り当てていない場合。[筐体とアーケード用エンコーダー](#cabinets-and-arcade-encoders) を参照):
  - 押す: コイン。
  - 2 s 長押し: テストメニュー (各ゲームは項目の決定に独自のボタンを使います: KOF Maximum Impact Regulation A ではサブページで C。各ゲームのページを参照)。
  - Start と同時 (スタンドアロンアプリ): 終了。
- **L3 / R3** はフロントエンドのホットキー用に空けてあります。
- **タッチ。** パッドのないタッチスクリーンでは、ゲームのボタンを並べた画面上のパッドが
  表示されます。パンチが上、キックが下です: KOF は上に A C、下に B D (弱・強パンチの下に
  弱・強キック)、SSF4 は上に LP MP HP、下に LK MK HK、BlazBlue は上に A B C、下に D、
  Samurai Shodown EoD は上に A B C、下に R。横向きでは映像の上に重なり、縦向きに持つと
  映像が上に移動し、スティックとボタンはその下に並びます。
  ネオジオ配置は A B C D を横一列に並べます。カスタム配置では 8 つのボタン (4 つずつ 2 段)
  それぞれにボタンかその組み合わせを割り当てます (ランチャーのゲーム設定、RetroArch コアの
  オプション、または `X2_TOUCH_BUTTONS`)。COIN と START は下段の中央にあります。

### 標準の配置 {#default-layouts}

各ゲームは (家庭用版がある場合) その家庭用版のパッド配置で始まるので、PS3 や Xbox 360 と
同じ感覚で遊べます。

| ゲーム | 配置 |
|---|---|
| KOF XII / XIII / XIII Climax / '98 UM / '98 UM FE / 2002 UM / Maximum Impact RA | KOF XII / XIII の Xbox 360 と PS3 のパッド配置で、すべての KOF で共通です: A (弱パンチ) を Square / X、C (強パンチ) を Triangle / Y、B (弱キック) を Cross / A、D (強キック) を Circle / B に。L1 = A+C、L2 = B+D、R1 = A+B (回避)、R2 = C+D (ふっとばし攻撃)。 |
| SSF4 AE | LP MP HP を Y X R1、LK MK HK を B A R2 に。L1 = パンチ 3 つ同時、L2 = キック 3 つ同時。 |
| BlazBlue CS / CT、Chaos Breaker | BlazBlue CS の PS3 のパッド配置: A を Square / X、B を Triangle / Y、C を Circle / B、D を Cross / A に。R1 = B+C (投げ)、R2 = A+B (バリア)、L1 = A+B+C、L2 = A+B+C+D。 |
| Persona 4 Arena | 同作の PS3 / Xbox 360 のパッド配置: A (弱攻撃) を Square / X、B (強攻撃) を Cross / A、C (弱ペルソナ) を Triangle / Y、D (強ペルソナ) を Circle / B に。ショルダーは BlazBlue と同じ。 |
| Samurai Shodown EoD | BlazBlue と同じで、D の代わりに R: A B C を Square Triangle Circle、R を Cross に。R1 = B+C、R2 = A+B、L1 = A+B+C、L2 = A+B+C+R。 |
| Gouketsuji Ichizoku Matsuri | KOF と同じで、A B C D の代わりに LP LK HP HK: LP を Square / X、HP を Triangle / Y、LK を Cross / A、HK を Circle / B に。L1 = LP+HP、L2 = LK+HK、R1 = LP+LK、R2 = HP+HK。 |

### `X2_PAD` {#x2_pad}

`X2_PAD=<pad button>=<cabinet buttons>,...` で配置を変更します。環境変数として指定するか、
ゲームフォルダの `x2.env` に書きます。Android では、アプリの設定画面 (ホーム画面から開きます)
が下記のプリセットを書き込んでくれます。
- **パッドのボタン:** `south east west north l1 r1 l2 r2 l3 r3`、さらに `back start misc p1-p4`。配置が不明なコントローラーでは `b0`-`b31` ([筐体とアーケード用エンコーダー](#cabinets-and-arcade-encoders) を参照)。
- **筐体のボタン:**

| 値 | 意味 |
|---|---|
| `a`-`f` | KOF の A-D と、パネルの予備ボタン 2 つにある E F (SHOT3 と SHOT6。KOF 2002 UM では SHOT5、SHOT6) |
| `1`-`6` | 筐体の SHOT1-6 |
| `t` / `v` | テスト / サービス |
| `k` / `s` | コイン (長押しでテストメニュー) / スタート |
| `-` | なし |

複数の値を並べると、1 つのボタンで複数を同時に押せます (`r2=123`)。KOF では、`e` と `f` が
パネルの予備ボタン 2 つを送ります。パッドに 6 つすべてを置きたい人向けで、例えば標準の
A+C と A+B の代わりに L1 に E、R1 に F を置くと:

```
X2_PAD=west=a,south=b,north=c,east=d,l1=e,l2=bd,r1=f,r2=cd
```

段が L1 Y X R1 / L2 B A R2 になっている 8 ボタンスティック:

```
# SSF4 AE
X2_PAD=l1=123,west=1,north=2,r1=3,l2=456,south=4,east=5,r2=6
# BlazBlue CS / CT, Chaos Breaker, Persona 4 Arena, Samurai Shodown EoD (R in place of D)
X2_PAD=l1=1,west=2,north=3,r1=123,l2=4,south=23,east=12,r2=1234
# KOF (A C over B D)
X2_PAD=l1=a,west=c,north=cd,r1=bcd,l2=b,south=d,east=ab,r2=abc
# Gouketsuji Ichizoku Matsuri (punches over kicks; north HP+HK, east LP+LK, R1 LK+HP+HK, R2 LP+LK+HP)
X2_PAD=l1=1,west=2,north=25,r1=245,l2=4,south=5,east=14,r2=124
```

`X2_PAD2` は、プレイヤー 2 (2 台目のコントローラーと、キーボードのプレイヤー 2 のキー) に
同じ書式で専用の配置を与えます。指定がなければプレイヤー 2 も `X2_PAD` を使います。

**ランチャーの 設定 → コントローラー** では、すべてのゲームの操作を一度に設定します:
各プレイヤーのコントローラー (接続中のものを名前で、またはキーボード: `X2_PLAYER1` /
`X2_PLAYER2`)、そのボタン名、配置 (ゲームの標準を使うコントローラー、またはアーケード
スティック: 4ボタン横一列、3 + 3、4 + 4、LB / LT が先頭の 4 + 4)、ゲームの種類ごとのボタン
(KOF ほか、ストリートファイターIV、BlazBlue ほか。プレイヤー 2 はプレイヤー 1 と同じか専用)、
そして両プレイヤーのキーボードのキーです。キーは各プレイヤーの色でキーボードの図に表示
されます。ゲームのページで *このゲーム用にカスタマイズ* がオンでない限り、すべてのゲームが
この設定に従います。オンにするとこの設定から始まります。設定 → コントローラーにはそうした
ゲームの一覧があり、再びこの設定に従わせることもできます。ランチャーは結果を各ゲームの
`x2.env` に (コントローラー設定由来であることを示して) 書き込むので、ES-DE、RetroArch、
単独で起動した `x2-player` にも反映されます。

ランチャーのゲームのページでは、入力せずに配置を編集できます: プリセットを選ぶ、図の
コントローラーのボタンをクリックして割り当てる操作を選ぶ、または操作の横の「割り当て」を
押してからそのためのコントローラーのボタンを押します。図はお使いのコントローラーのボタン名
(Xbox か PlayStation。そのコントローラーのボタンを一度押すと検出され、手動でも選べます) を使い、
押しているボタンを光らせます。アーケードスティックの場合は *使用するコントローラー* で
その配置 (4ボタン横一列、3 + 3、4 + 4、または各段の先頭が LB / LT の 4 + 4) を選んでください:
図がスティックの表示になり、*このゲームの配置を使う* でゲームのボタンがその段に並びます
(上の 8 ボタンの行と、他の配置でも同じ考え方)。4 ボタンスティックは、左から右へ
A B X Y を送るものとして描かれます。配置全体は 1 行の `X2_PAD` として保存されます。

RetroArch では、FBNeo とまったく同じように、リマップがその上に適用されます。

### 筐体とアーケード用エンコーダー {#cabinets-and-arcade-encoders}

筐体や、エンコーダー (Zero Delay、Xin-Mo、ゲームパッドモードの Brook や I-PAC の基板) に配線した
自作スティックでも、プロジェクトをフォークする必要はありません:

- **コインとスタートもほかのボタンと同じです。** `k` はコイン (2 秒長押しでテストメニュー)、`s` は
  スタートなので、パネルの COIN と START のボタンは配線どおりの場所に置けます: `X2_PAD=b8=k,b9=s`。
  行で別の役割を割り当てない限り、Back / Select と Start はコインとスタートのままです
  (`back=-` で Back を空けられます)。
- **テストとサービス** (`t`、`v`) も、オペレーター用パネルのためにどのボタンにも置けます。
- **SDL にマッピングのないエンコーダー**も使えます: プレイヤーは単純なジョイスティックとして開き、
  ハット (なければ最初の 2 軸) をスティックとして扱い、ボタンをエンコーダーの番号どおりに `b0`、`b1`、
  ... と呼びます。開いたときにログに出ます ("no gamepad mapping: raw, 12 buttons as b0-b11")。
  ランチャーの *割り当て* もこれを読めます: 割り当てを押してから、パネルのボタンを押します。
- **ボタンの番号を調べる**には `X2_PADLOG=1`: 押すたびに、ボタンの名前とゲームに送る内容がログに出ます。
- **エンコーダー 2 台で 2 人プレイ:** `X2_PLAYER1` / `X2_PLAYER2` でそれぞれを名前で選びます
  (設定 → コントローラーで一覧から選べます)。`X2_PAD2` でプレイヤー 2 に専用の配置を付けられます。

`b0`-`b7` に 8 ボタン、`b8` に COIN、`b9` に START があるパネルで、A C を B D の上に置いて
KOF XIII を遊ぶ場合:

```
X2_PAD=b0=a,b1=c,b4=b,b5=d,b8=k,b9=s
```

RetroArch の core でも、Select と Start は同じように `back` と `start` に従います。パッドの追加
ボタンにも名前があります: `back`、`start`、`misc` (Share / マイク)、背面パドルの `p1`-`p4`。

## 筐体のボタン番号 {#cabinet-button-numbers}

| ゲーム | SHOT1 | SHOT2 | SHOT3 | SHOT4 | SHOT5 | SHOT6 |
|---|---|---|---|---|---|---|
| KOF XII / XIII / Climax / '98 UM / '98 UM FE | A | C | — | B | D | — |
| KOF 2002 UM | A | B | C | D | — | — |
| SSF4 AE | LP | MP | HP | LK | MK | HK |
| BlazBlue CS / CT、Chaos Breaker、Persona 4 Arena | A | B | C | D | — | — |
| Samurai Shodown EoD | A | B | C | R | — | — |
| Gouketsuji Ichizoku Matsuri | LP | HP | — | LK | HK | — |

## スクリプト入力 (`X2_INPUT`) {#scripted-input-x2_input}

`X2_INPUT="600:c,606:-,700:s"` は指定したフレームでキーを押します:

| キー | 意味 |
|---|---|
| `c` | コイン |
| `s` | スタート |
| `u d l r` | スティック |
| `a b x y 5 6` | 筐体の SHOT1-6 |
| `t` / `v` | テスト / サービス |
| `p` | F9 キャプチャ |
| `-` | すべて離す |

大文字 (`C S U D L R A B X Y`) はプレイヤー 2 を操作します。どちらのフロントエンドでも
動き、自動テストがキャラクター選択や対戦にたどり着くのに使っています。
