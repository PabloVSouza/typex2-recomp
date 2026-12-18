<!-- translated from docs/Game-Status.md at 94cebc6 -->

# ゲームの状況

> **2026-12-17 時点の翻訳です。** このページは最新ではない可能性があります。最も正確で最新の情報は[英語版のページ](../Game-Status.md)を参照してください。 <!-- i18n-notice -->

NESiCAxLive タイトルを含む、タイトーの Type X、Type X+、Type X2 ボードで保存されている
全ゲームの進捗です。各ゲームには状況があります: プレイ可能、予定、または未着手。

この一覧には、現在 PC ハードウェアで動くことが知られているゲームだけを載せています。
参照元は [TeknoParrot の互換性リスト](https://teknoparrot.com/en/Compatibility)
(2026 年 11 月時点) と、そこに記載された各ゲームのボードです。発売年は Wikipedia の
[Taito Type X](https://en.wikipedia.org/wiki/Taito_Type_X) の記事によります。
元のハードウェアにしか存在しないゲームは除いています。ここに載るべきゲームをご存じなら、
issue を開いてください。

## 状況のレベル {#status-levels}

| レベル | 意味 |
|---|---|
| **Playable** (プレイ可能) | アトラクトモード、コイン / スタート、キャラクター選択、試合全体が 60 fps で動き、既知の障害はありません。 |
| **Playable, issues** (プレイ可能、問題あり) | 最初から最後まで遊べますが、ゲームのページに挙げた問題 (処理落ち、欠けている機能) があります。 |
| **Boots** (起動) | アトラクトモードかメニューまで進みますが、ゲームプレイは不完全か壊れています。 |
| **Planned** (予定) | 次の移植先に選ばれています。必要な要素はそのページで調査済みです。 |
| Not started (未着手) | まだ開発していません。 |

プラットフォーム:
- **macOS**: スタンドアロンの SDL3 実行ファイル (`build/x2-<id>`)。
- **Android アプリ**: ゲームパックを動かす Type X2 アプリ (`com.typex2.recomp`、Android 版のランチャー)。ES-DE からも起動できます。
- **RetroArch**: `typex2_libretro` コア。

結果は 2 台の [テスト端末](Hardware.md#test-devices) によるものです: macOS は
Apple M3 Pro 搭載の Mac、Android は Samsung Galaxy Tab A11 (8 GB / 128 GB、
Mali-G57 MC2) です。

## 対応ゲーム {#supported-games}

| ゲーム | ボード | 年 | `games/` id | macOS | Android アプリ | RetroArch (Android) | ページ |
|---|---|---|---|---|---|---|---|
| The King of Fighters XII | Type X2 | 2009 | `kof12` | プレイ可能 | プレイ可能 | プレイ可能 | [KOF XII](Game-KOF-XII.md) |
| The King of Fighters XIII | Type X2 | 2010 | `kof13` | プレイ可能 | プレイ可能 | プレイ可能 | [KOF XIII](Game-KOF-XIII.md) |
| The King of Fighters XIII Climax | Type X2 | 2012 | `kof13cl` | プレイ可能 | プレイ可能 | プレイ可能 | [KOF XIII Climax](Game-KOF-XIII-Climax.md) |
| Super Street Fighter IV Arcade Edition | Type X2 | 2010 | `ssf4ae` | プレイ可能 | プレイ可能 | プレイ可能 | [SSF4 AE](Game-SSF4-AE.md) |
| BlazBlue: Continuum Shift | Type X2 | 2009 | `bbcs` | プレイ可能 | プレイ可能 | プレイ可能 | [BlazBlue CS](Game-BlazBlue-CS.md) |
| BlazBlue: Calamity Trigger | Type X2 | 2008 | `bbct` | プレイ可能 | プレイ可能 | プレイ可能、問題あり | [BlazBlue CT](Game-BlazBlue-CT.md) |
| The King of Fighters '98 Ultimate Match | Type X | 2008 | `kof98um` | プレイ可能 | プレイ可能 | プレイ可能 | [KOF '98 UM](Game-KOF-98-UM.md) |
| The King of Fighters: Maximum Impact Regulation A | Type X2 | 2007 | `kofmira` | プレイ可能 | プレイ可能 | 対戦が 60 fps (スクリプト実行) | [KOF MI Regulation A](Game-KOF-MI-Regulation-A.md) |
| Samurai Shodown: Edge of Destiny | Type X2 | 2008 | `sse` | アーケードが動作 (スクリプト実行: 勝ち、負け、コンティニュー) | 対戦が動作、60 fps (SD モード) | 対戦が 60 fps (スクリプト実行) | [Samurai Shodown EoD](Game-Samurai-Shodown-EoD.md) |
| Gouketsuji Ichizoku Matsuri Senzo Kuyou | Type X2 (NESiCAxLive) | 2012 | `goketsuji` | プレイ可能 | プレイ可能 | 未テスト | [Gouketsuji Matsuri](Game-Gouketsuji-Matsuri.md) |
| The King of Fighters 2002 Unlimited Match | Type X2 (NESiCAxLive) | 2011 | `kof2002um` | プレイ可能 | プレイ可能 | 未テスト | [KOF 2002 UM](Game-KOF-2002-UM.md) |
| The King of Fighters '98 Ultimate Match Final Edition | Type X2 (NESiCAxLive) | 2011 | `kof98umfe` | プレイ可能 | プレイ可能 | 未テスト | [KOF '98 UM FE](Game-KOF-98-UM-FE.md) |
| Chaos Breaker | Type X | 2004 | `chaosbreaker` | プレイ可能 | プレイ可能 | 未テスト | [Chaos Breaker](Game-Chaos-Breaker.md) |
| Persona 4 The Ultimate in Mayonaka Arena | Type X2 (NESiCAxLive) | 2012 | `p4u` | プレイ可能 | プレイ可能 | 未テスト | [Persona 4 Arena](Game-Persona-4-Arena.md) |

対応ゲームはすべて、同じ RetroArch コアと同じ Android アプリに入っています。どちらも
ゲームをその実行ファイル (`game.exe`、KOF '98 UM では `launcher.exe`) から判別します。

## Type X2 のラインナップ {#type-x2-library}

| ゲーム | 年 | 状況 |
|---|---|---|
| Battle Fantasia | 2007 | 未着手 |
| **BlazBlue: Calamity Trigger** | 2008 | **プレイ可能、問題あり** |
| **BlazBlue: Continuum Shift** | 2009 | **プレイ可能** |
| Chase H.Q. 2 | 2007 | 未着手 |
| Cyber Diver | 2009 | 未着手 |
| D1GP Arcade | 2007 | 未着手 |
| Darius Burst: Another Chronicle | 2010 | 未着手 |
| Elevator Action Death Parade | 2009 | 未着手 |
| Gaia Attack 4 | 2010 | 未着手 |
| Gouketsuji Ichizoku: Senzo Kuyou | 2009 | 未着手 |
| Haunted Museum | 2009 | 未着手 |
| Haunted Museum II | 2010 | 未着手 |
| **The King of Fighters: Maximum Impact Regulation A** | 2007 | **プレイ可能** |
| **The King of Fighters XII** | 2009 | **プレイ可能** |
| **The King of Fighters XIII** | 2010 | **プレイ可能** |
| **The King of Fighters XIII Climax** | 2012 | **プレイ可能** |
| Music Gun Gun! 2 | 2011 | 未着手 |
| Samurai Shodown: Edge of Destiny (Samurai Spirits Sen) | 2008 | 対戦が動作 (macOS、Android) |
| Senko no Ronde Duo - Dis-United Order | 2009 | 未着手 |
| Sonic Blast Heroes | 2011 | 未着手 |
| Street Fighter IV | 2008 | 未着手 |
| Super Street Fighter IV Arcade Edition (Ver.1.0) | 2010 | 未着手 |
| **Super Street Fighter IV Arcade Edition (Export)** | 2010 | **プレイ可能、問題あり** |
| Super Street Fighter IV Arcade Edition Ver.2012 | 2011 | 未着手 |
| Wacky Races | 2009 | 未着手 |

## NESiCAxLive のラインナップ {#nesicaxlive-library}

NESiCAxLive は、タイトーの Type X2 筐体向けダウンロードサービスでした (2010 年から)。
これらのビルドは、上のディスク / HDD 版とは別のローダーが必要になることがあります。

| ゲーム | 年 | 状況 |
|---|---|---|
| 3D Cosplay Mahjong | — | 未着手 |
| Akai Katana Shin | 2012 | 未着手 |
| Aquapazza: Aquaplus Dream Match | 2011 | 未着手 |
| Arcana Heart 2 | 2012 | 未着手 |
| Arcana Heart 3 Love Max Six Stars!!!!!! | 2014 | 未着手 |
| BlazBlue: Central Fiction | 2015 | 未着手 |
| BlazBlue: Chrono Phantasma | 2012 | 未着手 |
| BlazBlue: Continuum Shift II | 2010 | 未着手 |
| Chaos Breaker | 2012 | 未着手 |
| Chaos Code: New Sign of Catastrophe | 2013 | 未着手 |
| Crimzon Clover | 2013 | 未着手 |
| Daemon Bride - Additional Gain | 2011 | 未着手 |
| Dark Awake: The King Has No Name | 2012 | 未着手 |
| Do Not Fall: Run For Your Drink | 2013 | 未着手 |
| Dragon Dance | 2011 | 未着手 |
| Elevator Action | 2014 | 未着手 |
| EN-Eins Perfektewelt | 2012 | 未着手 |
| Exception | 2011 | 未着手 |
| **Gouketsuji Ichizoku Matsuri Senzo Kuyou** | 2012 | **プレイ可能** |
| Homura | 2012 | 未着手 |
| Hyper Street Fighter II: The Anniversary Edition | 2014 | 未着手 |
| Ikaruga | 2013 | 未着手 |
| **The King of Fighters '98 Ultimate Match Final Edition** | 2011 | **プレイ可能** |
| **The King of Fighters 2002 Unlimited Match** | 2011 | **プレイ可能** |
| The King of Fighters XIII Climax | 2013 | 未着手 |
| Magical Beat | 2012 | 未着手 |
| Nitroplus Blasterz: Heroines Infinite Duel | 2015 | 未着手 |
| **Persona 4: The Ultimate in Mayonaka Arena** | 2012 | **プレイ可能** |
| Persona 4: The Ultimax Ultra Suplex Hold | 2013 | 未着手 |
| Psychic Force 2012 | 2012 | 未着手 |
| Puzzle Bobble | 2012 | 未着手 |
| Raiden III | 2012 | 未着手 |
| Raiden IV | 2012 | 未着手 |
| Rastan Saga | — | 未着手 |
| Senko no Ronde Duo - Dis-United Order | 2011 | 未着手 |
| Skullgirls 2nd Encore | 2015 | 未着手 |
| Space Invaders | 2012 | 未着手 |
| Spica Adventure | 2011 | 未着手 |
| Strania -The Stella Machina- | 2011 | 未着手 |
| Street Fighter III 3rd Strike: Fight for the Future | 2014 | 未着手 |
| Street Fighter Zero 3 | 2014 | 未着手 |
| Suggoi! Arcana Heart 2 | 2012 | 未着手 |
| The Rumble Fish 2 | 2012 | 未着手 |
| Tottemo E Mahjong | 2013 | 未着手 |
| Trouble Witches AC | 2012 | 未着手 |
| Ultra Street Fighter IV | 2014 | 未着手 |
| Vampire Savior: The Lord of Vampire | 2014 | 未着手 |

## Type X / Type X+ のラインナップ {#type-x--type-x-library}

Type X は、より古いハードウェア上で同じ系統の OS (32 ビット x86 の Windows XP Embedded)
を動かします: AGP の Radeon 9600 クラスの GPU と Intel 865G チップセットです。
リコンパイラはそのまま使えるはずです。ランタイムには、より古い DirectX インターフェイス
(Direct3D 8、DirectDraw) とボードの I/O 設定が必要になる場合があります。Type X+ は、
より強力なグラフィックカードを積んだ Type X です。

| ゲーム | ボード | 年 | 状況 |
|---|---|---|---|
| Battle Gear 4 | Type X+ | 2005 | 未着手 |
| Battle Gear 4 Tuned | Type X+ | 2006 | 未着手 |
| **Chaos Breaker** | Type X | 2004 | **プレイ可能** |
| Giga Wing Generations | Type X | 2004 | 未着手 |
| K-On! After School Rhythm Selection | Type X | 2013 | 未着手 |
| **The King of Fighters '98 Ultimate Match** | Type X | 2008 | **プレイ可能** |
| The King of Fighters: Sky Stage | Type X | 2010 | 未着手 |
| New Super Mario Bros. Wii Coin World | Type X | — | 未着手 |
| Raiden III | Type X | 2005 | 未着手 |
| Raiden IV | Type X | 2007 | 未着手 |
| Shikigami no Shiro III | Type X | 2006 | 未着手 |
| Spica Adventure | Type X | 2005 | 未着手 |
| Taisen Hot Gimmick 5: Mirai Eigou | Type X | 2006 | 未着手 |
| Tetris The Grand Master 3: Terror Instinct | Type X | 2005 | 未着手 |
| Trouble Witches AC | Type X | 2009 | 未着手 |
| Valve Limit R | Type X | 2006 | 未着手 |

## 次に移植しやすいもの {#easiest-next-ports}

すでに動いているタイトルと同じ作りのゲームを先にするべきです:
- Street Fighter IV と SSF4 AE Ver.1.0 / Ver.2012 は SSF4 AE とエンジンが共通です。
- BlazBlue: Continuum Shift II は Continuum Shift とエンジンが共通です。
- NESiCAxLive 版の KOF XIII Climax は Climax とエンジンが共通です。
