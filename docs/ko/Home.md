<!-- translated from docs/Home.md at 94cebc6 -->

# typex2-recomp 문서

> **2026-12-17 기준 번역입니다.** 이 페이지는 최신이 아닐 수 있습니다. 가장 정확한 최신 정보는 [영어 페이지](../Home.md)를 참고하세요. <!-- i18n-notice -->

typex2-recomp는 32비트 x86 Windows XP 프로그램인 Taito Type X2 아케이드 게임을
macOS와 Android용 네이티브 프로그램으로 바꿉니다. 에뮬레이션이 아니라 정적
재컴파일입니다.
- `x2recomp`가 게임의 `game.exe`를 미리 한 번 C로 변환합니다.
- C 런타임이 게임이 Windows에 기대하는 것을 제공합니다: 메모리, 스레드,
  Win32, Direct3D 9, D3DX, DirectSound, DirectShow, 그리고 아케이드 I/O 보드.

그런 다음 각 게임은 두 가지 방식 중 하나로 실행됩니다.
- 독립 실행형 앱(SDL3; Android에서는 ES-DE가 실행);
- 지원하는 모든 게임을 담은 RetroArch core.

### TeknoParrot과의 비교 {#compared-with-teknoparrot}

| | TeknoParrot / OpenParrot | typex2-recomp |
|---|---|---|
| 방식 | Windows에서 원래 `game.exe`를 실행하고, 그 주변의 기판 하드웨어(I/O 보드, 동글, NESiCAxLive 서비스)를 에뮬레이션 | `game.exe`를 한 번 네이티브 코드로 변환하고, Windows, Direct3D 9, 사운드, 기판 하드웨어를 다시 구현 |
| 실행 환경 | Windows PC(x86) | Android(ARM), macOS(Apple Silicon); Windows와 Linux 빌드도 있음 |
| 그래픽 | PC 자체의 Direct3D | 자체 Direct3D 9를 거쳐 Vulkan, Metal 또는 OpenGL |
| 프런트엔드 | 자체 런처 | 자체 런처와 앱, RetroArch, ES-DE |
| 게임 | 여러 아케이드 PC에 걸쳐 수백 개 | 여기서 포팅한 게임([게임 현황](Game-Status.md)); 게임마다 별도 작업이 필요 |
| 게임 파일 | 직접 만든 덤프 | 직접 만든 덤프; TeknoParrot 형식 덤프도 동작 |

TeknoParrot이 기판의 일부를 대신할 무언가를 필요로 하는 곳에서는 이 프로젝트도
마찬가지이며, 게임 자체의 코드를 바탕으로 작성했습니다: JVS와 "FAST I/O" 보드,
NESiCA 카드 리더, NESiCAxLive 클라이언트([아키텍처](Architecture.md)).

## 페이지 {#pages}

| 페이지 | 다루는 내용 |
|---|---|
| [게임 현황](Game-Status.md) | 모든 Type X / X+ 및 Type X2 게임의 현황과 다음 후보 |
| [알려진 문제](Known-Issues.md) | 현재 버전에서 아직 동작하지 않는 것 |
| [런처](Launcher.md) | 데스크톱 앱: 플레이, Android / RetroArch용 내보내기, 다운로드되는 빌드 도구 |
| [하드웨어](Hardware.md) | Type X와 Type X2 보드, 그리고 런타임이 이를 대신하는 방법 |
| [소스에서 빌드하기](Building.md) | 데스크톱 빌드, 도구, 기여, 릴리스 |
| [아키텍처](Architecture.md) | 리컴파일러와 런타임 내부 구조 |
| [게임 포팅하기](Porting-a-Game.md) | 새 게임을 구동하는 단계 |
| [조작](Controls.md) | 키보드, 패드, `X2_PAD` / `X2_INPUT`, 각 게임의 배치 |
| [세이브 스테이트](Save-States.md) | 대전의 한순간을 저장하고 불러오기, 그리고 그 한계 |
| [Android와 RetroArch](Android-and-RetroArch.md) | 빌드, 설치, ES-DE, 성능 작업 |
| [디버깅](Debugging.md) | 과거 버그를 찾아낸 방법과 디버깅 스위치 |
| [진행 기록](Progress-Log.md) | 마일스톤별 변경 사항 |
| [제안: 기기에서 빌드하기](On-Device-Builds.md) | 열린 질문: 게임을 스스로 재컴파일하는 독립형 Android 앱 |

게임 페이지:
- [KOF XII](Game-KOF-XII.md)
- [KOF XIII](Game-KOF-XIII.md)
- [KOF XIII Climax](Game-KOF-XIII-Climax.md)
- [SSF4 AE](Game-SSF4-AE.md)
- [BlazBlue CS](Game-BlazBlue-CS.md)
- [BlazBlue CT](Game-BlazBlue-CT.md)
- [KOF '98 UM](Game-KOF-98-UM.md)
- [KOF MI Regulation A](Game-KOF-MI-Regulation-A.md)
- [Samurai Shodown EoD](Game-Samurai-Shodown-EoD.md)
- [Gouketsuji Ichizoku Matsuri](Game-Gouketsuji-Matsuri.md)
- [KOF 2002 UM](Game-KOF-2002-UM.md)

## 빠른 시작 {#quick-start}

플레이어: 저장소의 [README](../../README.md)(다운로드, 시작하기)를 먼저 보고,
그다음 [Android와 RetroArch](Android-and-RetroArch.md)와 [조작](Controls.md)을
보세요. 개발자: [소스에서 빌드하기](Building.md), 그리고
[디버깅](Debugging.md#switches)에 있는 `X2_*` 스위치 전체 목록. 기여자와 코딩
에이전트를 위한 규칙은 [CLAUDE.md](../../CLAUDE.md)에 있습니다.

## 법적 고지 {#legal}

저장소에는 프로젝트 자체의 코드와 문서만 들어 있습니다. 각 게임은 직접 소유한
사본이 필요합니다. 게임 실행 파일, 에셋, 생성된 C 코드(`games/*/gen/`)는 절대
커밋하지 않습니다. 스크린샷은 게임이 실행되는 모습을 보여 줍니다.
