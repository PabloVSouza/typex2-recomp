<!-- translated from docs/Known-Issues.md at 6de485e -->

# 알려진 문제

> **2026-12-19 기준 번역입니다.** 이 페이지는 최신이 아닐 수 있습니다. 가장 정확한 최신 정보는 [영어 페이지](../Known-Issues.md)를 참고하세요. <!-- i18n-notice -->

현재 버전에서 아직 동작하지 않거나, 조건부로 동작하는 것들입니다. 자세한 내용은 각
게임의 페이지에 있으며, 고쳐진 문제는 이 목록에서 빠집니다. 여기에 없는 문제를
발견하셨나요? [GitHub issues](https://github.com/PabloVSouza/typex2-recomp/issues)나
[Discord](https://discord.gg/bEQYMsEe9A)에 알려 주세요.

## 공통 {#everywhere}

- **Linux와 Windows:** 이 플랫폼에서 게임을 플레이하는 것은 거의 테스트되지
  않았습니다. 개발은 Mac에서 이루어집니다. Windows에서는 BlazBlue: Calamity
  Trigger가 동작한다는 플레이어의 보고가 있습니다
  ([#6](https://github.com/PabloVSouza/typex2-recomp/issues/6)). 다른 게임과
  Linux는 테스트되지 않았습니다. 동작하든 안 하든 보고를 환영합니다.
- **세이브 스테이트**는 저장한 화면에서만, 그리고 게임을 닫기 전까지만 불러올 수
  있습니다. 무비 재생 중에는 불가능합니다. 되감기(rewind)나 run-ahead는 없습니다
  ([자세히](Save-States.md)).
- **RetroArch에서 게임 전환:** 닫은 게임이 RetroArch를 종료할 때까지 1-3 MB를
  남깁니다.

## 게임 {#games}

- **BlazBlue: Calamity Trigger:** 느린 Android 기기에서는 게임이 대전을 불러오는
  동안 대전 시작이 0.3-0.6 s 멈춥니다. 대부분 게임 자체의 작업입니다
  ([자세히](Game-BlazBlue-CT.md#known-issues)).
- **BlazBlue: Continuum Shift:** 느린 Android 기기에서 대전 밖에서 최대 약 230 ms의
  로딩 멈춤이 있습니다
  ([자세히](Game-BlazBlue-CS.md#known-issues)).
- **The King of Fighters: Maximum Impact Regulation A:** Android에서 대전은 약 1 s
  로딩 후에 시작되고, 다음 팀원은 각각 0.3-0.5 s 후에 나옵니다(게임 자체의 로딩).
  드물게 흰색 가드 이펙트가 잠깐 검은 도형으로 그려집니다. Windows에서 Vulkan과
  OpenGL로 플레이한 사용자가 목격했으며, 아직 재현되지 않았습니다
  ([#12](https://github.com/PabloVSouza/typex2-recomp/issues/12),
  [자세히](Game-KOF-MI-Regulation-A.md#known-issues)).
- **Samurai Shodown: Edge of Destiny**(진행 중): Android에서는 60 fps를 유지하기 위해
  SD 모드(640×480)로 실행합니다. HD(`X2_HD=1`)에서는 큰 애니메이션 동안 대전 프레임이
  떨어지며, `X2_SCENE_SCALE=0.75`로 3D 해상도를 낮추면 괜찮아집니다. Android에서
  렌더러 수정 전에는 무비가 깜박였지만, 그 이후로는 보이지 않습니다. 아케이드 모드에서
  두 번째 스테이지 이후 컷신의 대사 소리가 대전이 시작될 때까지 끊깁니다
  ([#12](https://github.com/PabloVSouza/typex2-recomp/issues/12), 아직 재현되지 않음)
  ([자세히](Game-Samurai-Shodown-EoD.md#known-issues)).
- **Super Street Fighter IV Arcade Edition:** 느린 Android 기기에서는 일부 스테이지가
  여전히 대전 중 프레임을 놓칩니다: 테스트 태블릿에서 120프레임당 1-7프레임이
  늦습니다. 이는 가끔 발생하는 20-30 ms 프레임 때문입니다. 게임 스레드는 평균
  12-13.5 ms, GPU는 10-12.5 ms입니다. OpenGL(Vulkan 1.3이 없는 기기)에서는 몇몇
  스테이지가 50-55 fps로 동작합니다. 새 Vulkan 셰이더 컴파일러를 테스트하는 동안, 테스트 태블릿에서 스크립트로 돌린 어트랙트 모드 실행 한 번은 로딩 중에 멈췄고 다른 한 번은 느려졌습니다. 같은 빌드의 다른 실행은 정상이었습니다. 원인은 조사 중입니다(컴파일러 문제가 아닐 수도 있습니다). 같은 일이 생기면 제보해 주시면 도움이 됩니다. 링크 플레이는 없습니다. 오프닝 무비의 영어 음성
  트랙은 게임 파일에 들어 있지 않습니다
  ([자세히](Game-SSF4-AE.md#known-issues)).
- **Android의 RetroArch에서 두 버튼 동시 입력**(SSF4의 세이빙 어택과 잡기):
  *Settings → Input → Input Block Timeout*을 2 ms로 설정하세요. 그렇지 않으면 두 번째
  버튼이 1-2프레임 늦게 들어옵니다
  ([자세히](Android-and-RetroArch.md#the-retroarch-core)).
