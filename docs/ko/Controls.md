<!-- translated from docs/Controls.md at 924783b -->

# 조작

> **2026-12-19 기준 번역입니다.** 이 페이지는 최신이 아닐 수 있습니다. 가장 정확한 최신 정보는 [영어 페이지](../Controls.md)를 참고하세요. <!-- i18n-notice -->

## 키보드(독립 실행형 앱) {#keyboard-standalone-app}

키보드 하나로 2인 플레이. 각 플레이어의 키는 컨트롤러처럼 동작합니다: 8개의 버튼 키는
패드의 페이스 버튼과 숄더 버튼이므로 게임의 패드 배치(아래 표, 또는 런처에서 직접 만든
배치)대로 눌리며, 모든 게임에서 해당 게임의 버튼을 쓸 수 있습니다.

| 키 | 플레이어 1 | 플레이어 2 |
|---|---|---|
| 이동 | W A S D | 방향키 |
| 버튼, 윗줄(패드 X Y R1 L1) | U I O P | 숫자 키패드 7 8 9 − |
| 버튼, 아랫줄(패드 A B R2 L2) | J K L ; | 숫자 키패드 4 5 6 + |
| 스타트 / 코인 | 1 / 5 | 2 / 6 |

KOF에서는 위에 A C (A+B) (A+C), 아래에 B D (C+D) (B+D)가 오고, SSF4에서는 위에
LP MP HP, 아래에 LK MK HK가 옵니다. 런처의 게임 페이지에서 키를 바꿀 수 있으며
(조작, 키보드 탭: 키를 클릭한 다음 새 키를 누름), `X2_KEYS`로 저장됩니다
([디버깅](Debugging.md#switches) 참고).

| 키 | |
|---|---|
| F2 / F1 | 테스트 / 서비스 |
| F5 / F7 | 상태 저장 / 불러오기(슬롯 하나; [세이브 스테이트](Save-States.md) 참고) |
| F9 | 캡처: 다음 프레임의 모든 드로우를 로그로 기록 |
| F10 | FPS 오버레이 |
| F11 / F12 / Esc | 전체 화면 / 스크린샷 / 종료 |

## 패드 {#pads}

- **플레이어.** 패드는 플레이어 1-2에 대응합니다.
- **Select / Back** (`X2_PAD`가 다른 역할을 지정하지 않은 경우. [기판과 아케이드 인코더](#cabinets-and-arcade-encoders) 참고):
  - 누르기: 코인.
  - 2 s 길게 누르기: 테스트 메뉴(각 게임은 자체 버튼으로 항목을 확정합니다: KOF Maximum Impact Regulation A는 하위 페이지에서 C. 게임 페이지 참고).
  - Start와 함께(독립 실행형 앱): 종료.
- **L3 / R3**는 프런트엔드 단축키용으로 비워 둡니다.
- **터치.** 패드가 없는 터치스크린에서는 게임의 버튼이 있는 화면 패드가 나타나며,
  펀치가 위, 킥이 아래입니다: KOF는 위 A C, 아래 B D(약·강펀치 위, 약·강킥 아래),
  SSF4는 위 LP MP HP, 아래 LK MK HK, BlazBlue는 위 A B C, 아래 D, Samurai Shodown
  EoD는 위 A B C, 아래 R. 가로 방향에서는 화면 위에 겹쳐 놓이고, 세로로 들면 화면이
  위로 이동하고 스틱과 버튼이 그 아래에 놓입니다.
  Neo Geo 배치는 A B C D를 한 줄로 놓습니다. 사용자 지정 배치는 8개 버튼(4개씩 두 줄)
  각각에 버튼이나 조합을 지정합니다(런처의 게임 설정, RetroArch core의 옵션, 또는
  `X2_TOUCH_BUTTONS`). COIN과 START는 아래쪽 가운데에 있습니다.

### 기본 배치 {#default-layouts}

각 게임은 (콘솔판이 있는 경우) 콘솔판의 패드 배치로 시작하므로, PS3나 Xbox 360에서와
같은 방식으로 플레이할 수 있습니다.

| 게임 | 배치 |
|---|---|
| KOF XII / XIII / XIII Climax / '98 UM / '98 UM FE / 2002 UM / Maximum Impact RA | KOF XII / XIII의 Xbox 360 및 PS3 패드 배치로, 모든 KOF에서 같습니다: A(약펀치)는 Square / X, C(강펀치)는 Triangle / Y, B(약킥)는 Cross / A, D(강킥)는 Circle / B. L1 = A+C, L2 = B+D, R1 = A+B(회피), R2 = C+D(날리기 공격). |
| SSF4 AE | LP MP HP는 Y X R1, LK MK HK는 B A R2. L1 = 펀치 3개 동시, L2 = 킥 3개 동시. |
| BlazBlue CS / CT, Chaos Breaker | BlazBlue CS의 PS3 패드 배치: A는 Square / X, B는 Triangle / Y, C는 Circle / B, D는 Cross / A. R1 = B+C(잡기), R2 = A+B(배리어), L1 = A+B+C, L2 = A+B+C+D. |
| Persona 4 Arena | 이 게임의 PS3 / Xbox 360 패드 배치: A(약공격)는 Square / X, B(강공격)는 Cross / A, C(약 페르소나)는 Triangle / Y, D(강 페르소나)는 Circle / B. 숄더는 BlazBlue와 같습니다. |
| Samurai Shodown EoD | BlazBlue와 같되 D 대신 R: A B C는 Square Triangle Circle, R은 Cross. R1 = B+C, R2 = A+B, L1 = A+B+C, L2 = A+B+C+R. |
| Gouketsuji Ichizoku Matsuri | KOF와 같되 A B C D 대신 LP LK HP HK: LP는 Square / X, HP는 Triangle / Y, LK는 Cross / A, HK는 Circle / B. L1 = LP+HP, L2 = LK+HK, R1 = LP+LK, R2 = HP+HK. |

### `X2_PAD` {#x2_pad}

`X2_PAD=<pad button>=<cabinet buttons>,...`로 배치를 바꿉니다. 환경 변수나 게임 폴더의
`x2.env`에 넣습니다. Android에서는 앱의 설정 화면(홈 화면에서 열기)이 아래의 프리셋을
대신 써 줍니다.
- **패드 버튼:** `south east west north l1 r1 l2 r2 l3 r3`, 그리고 `back start misc p1-p4`. 배치를 알 수 없는 컨트롤러는 `b0`-`b31`([기판과 아케이드 인코더](#cabinets-and-arcade-encoders) 참고).
- **기판 버튼:**

| 값 | 의미 |
|---|---|
| `a`-`f` | KOF의 A-D, 그리고 패널의 예비 버튼 두 개에 있는 E F(SHOT3과 SHOT6; KOF 2002 UM: SHOT5, SHOT6) |
| `1`-`6` | 기판 SHOT1-6 |
| `t` / `v` | 테스트 / 서비스 |
| `k` / `s` | 코인(길게 누르면 테스트 메뉴) / 스타트 |
| `-` | 없음 |

여러 값을 함께 쓰면 버튼 하나로 여러 버튼을 동시에 누릅니다(`r2=123`). KOF에서 `e`와
`f`는 패널의 예비 버튼 두 개를 보내므로, 패드에 여섯 개를 모두 두고 싶은 사람은 예를
들어 기본값인 A+C와 A+B 대신 L1에 E, R1에 F를 둘 수 있습니다:

```
X2_PAD=west=a,south=b,north=c,east=d,l1=e,l2=bd,r1=f,r2=cd
```

줄이 L1 Y X R1 / L2 B A R2인 8버튼 스틱:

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

`X2_PAD2`는 플레이어 2(두 번째 컨트롤러와 키보드의 플레이어 2 키)에게 같은 문법으로
별도의 배치를 줍니다. 없으면 플레이어 2는 `X2_PAD`를 사용합니다.

**런처의 설정 → 컨트롤러**에서 모든 게임의 조작을 한 번에 설정합니다: 각 플레이어의
컨트롤러(연결된 것 중 하나를 이름으로, 또는 키보드: `X2_PLAYER1` / `X2_PLAYER2`), 버튼
이름, 배치(게임 기본값을 쓰는 컨트롤러, 또는 아케이드 스틱: 한 줄 4버튼, 3 + 3,
4 + 4, LB / LT 먼저인 4 + 4), 게임 종류별 버튼(KOF 및 기타, 스트리트 파이터 IV,
BlazBlue 및 기타; 플레이어 2는 플레이어 1과 같거나 별도), 그리고 두 플레이어의 키보드
키를 각 플레이어의 색으로 키보드 위에 표시합니다. 게임 페이지에서 *이 게임에 맞게
설정*을 켜지 않는 한 모든 게임이 이 설정을 따르며, 켜면 이 설정에서 출발합니다.
설정 → 컨트롤러에는 그런 게임이 나열되고, 다시 이 설정을 따르게 할 수 있습니다.
런처는 결과를 각 게임의 `x2.env`에 (컨트롤러 설정에서 왔다고 표시해서) 쓰므로, ES-DE,
RetroArch, 단독으로 실행한 `x2-player`도 같은 설정을 받습니다.

런처의 게임 페이지에서는 입력 없이 배치를 편집할 수 있습니다: 프리셋을 고르거나,
그려진 컨트롤러의 버튼을 클릭해 동작을 선택하거나, 동작 옆의 지정을 누른 다음 그
동작에 쓸 컨트롤러 버튼을 누르세요. 그림은 사용하는 컨트롤러의 버튼 이름(Xbox 또는
PlayStation; 컨트롤러의 버튼을 한 번 누르면 감지되며, 직접 고를 수도 있음)을 쓰고,
누르고 있는 버튼에 불이 들어옵니다. 아케이드 스틱은 *사용하는 컨트롤러*에서 배치를
고르세요(한 줄 4버튼, 3 + 3, 4 + 4, 또는 각 줄 앞에 LB / LT가 오는 4 + 4). 그러면
그림이 스틱을 보여 주고, *이 게임의 배치 사용*이 스틱의 줄에 게임 버튼을 배치합니다
(위의 8버튼 줄, 그리고 다른 배치에도 같은 방식). 4버튼 스틱은 왼쪽부터 A B X Y를
보내는 것으로 그려집니다. 전체 배치는 `X2_PAD` 한 줄로 저장됩니다.

RetroArch에서는 FBNeo와 똑같이 리맵이 그 위에 적용됩니다.

### 기판과 아케이드 인코더 {#cabinets-and-arcade-encoders}

기판이나 인코더(Zero Delay, Xin-Mo, 게임패드 모드의 Brook 또는 I-PAC 보드)에 연결한 자작 스틱도
프로젝트를 포크할 필요가 없습니다.

- **코인과 스타트도 다른 버튼과 같습니다.** `k`는 코인(2초 길게 누르면 테스트 메뉴), `s`는
  스타트이므로, 패널의 COIN과 START 버튼은 배선한 자리 어디에 있어도 됩니다: `X2_PAD=b8=k,b9=s`.
  줄에서 다른 역할을 지정하지 않는 한 Back / Select와 Start는 코인과 스타트로 남습니다
  (`back=-`로 Back을 비울 수 있습니다).
- **테스트와 서비스**(`t`, `v`)도 운영자 패널용으로 어느 버튼에나 둘 수 있습니다.
- **SDL에 매핑이 없는 인코더**도 동작합니다. 플레이어가 단순한 조이스틱으로 열어, 햇(없으면 첫 두
  축)을 스틱으로 쓰고, 버튼을 인코더의 번호대로 `b0`, `b1`, ...로 부릅니다. 열 때 로그에
  표시됩니다("no gamepad mapping: raw, 12 buttons as b0-b11"). 런처의 *지정*도 이 버튼을
  읽습니다. 지정을 누른 다음 패널 버튼을 누르세요.
- **버튼 번호 찾기**: `X2_PADLOG=1`이면 누를 때마다 버튼 이름과 게임에 보내는 내용이 로그에 남습니다.
- **인코더 두 개, 플레이어 두 명:** `X2_PLAYER1` / `X2_PLAYER2`로 각각을 이름으로 고릅니다
  (설정 → 컨트롤러에서 목록으로 고를 수 있습니다). `X2_PAD2`로 플레이어 2에게 따로 배치를 줍니다.

`b0`-`b7`에 버튼 여덟 개, `b8`에 COIN, `b9`에 START가 있는 패널로 A C를 B D 위에 두고 KOF XIII를
하는 경우:

```
X2_PAD=b0=a,b1=c,b4=b,b5=d,b8=k,b9=s
```

RetroArch core에서도 Select와 Start는 같은 방식으로 `back`과 `start`를 따릅니다. 패드의 추가
버튼에도 이름이 있습니다: `back`, `start`, `misc`(Share / 마이크), 뒷면 패들 `p1`-`p4`.

## 기판 버튼 번호 {#cabinet-button-numbers}

| 게임 | SHOT1 | SHOT2 | SHOT3 | SHOT4 | SHOT5 | SHOT6 |
|---|---|---|---|---|---|---|
| KOF XII / XIII / Climax / '98 UM / '98 UM FE | A | C | — | B | D | — |
| KOF 2002 UM | A | B | C | D | — | — |
| SSF4 AE | LP | MP | HP | LK | MK | HK |
| BlazBlue CS / CT, Chaos Breaker, Persona 4 Arena | A | B | C | D | — | — |
| Samurai Shodown EoD | A | B | C | R | — | — |
| Gouketsuji Ichizoku Matsuri | LP | HP | — | LK | HK | — |

## 스크립트 입력(`X2_INPUT`) {#scripted-input-x2_input}

`X2_INPUT="600:c,606:-,700:s"`는 지정한 프레임에 키를 누릅니다:

| 키 | 의미 |
|---|---|
| `c` | 코인 |
| `s` | 스타트 |
| `u d l r` | 스틱 |
| `a b x y 5 6` | 기판 SHOT1-6 |
| `t` / `v` | 테스트 / 서비스 |
| `p` | F9 캡처 |
| `-` | 모두 떼기 |

대문자(`C S U D L R A B X Y`)는 플레이어 2를 조작합니다. 두 프런트엔드 모두에서
동작하며, 자동 테스트가 캐릭터 선택과 대전까지 가는 방법입니다.
