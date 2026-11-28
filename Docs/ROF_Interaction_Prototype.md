# REAL OR FAKE — 컴퓨터 상호작용 프로토타입

## 실행

1. `/Game/RealOrFake/Maps/L_Office_Prototype`을 열고 Play를 실행합니다.
2. 책상 위 `ROF_ComputerTerminal` Cube를 카메라 중앙으로 바라봅니다.
3. 카메라에서 단말기의 충돌 표면까지 250cm 이내이면 `E - 컴퓨터 사용`이 표시됩니다.
4. E로 업무 화면을 엽니다. ESC, E 또는 EXIT로 닫습니다.

프로젝트 기본 시작 맵은 변경하지 않았습니다. 이 맵에만 `BP_ROFOfficeGameMode`를 지정했습니다.

## 구조

- `IROFInteractable`: 문, 서류 등에도 구현 가능한 상호작용 인터페이스.
- `UROFInteractionComponent`: 카메라 전방 Visibility Line Trace, 거리·가림·사용 가능 여부 확인. E 입력 시 다시 검사.
- `AROFPlayerController`: 입력, UI 수명, 이동/시점 잠금, 커서와 포커스 복원 관리.
- `AROFComputerTerminal`: 교체 가능한 `TerminalMesh`와 BlockAll 충돌. 인스턴스 Transform은 에디터에서 수정 가능.
- `UROFPromptWidget`: 조준점과 한국어 상호작용 안내.
- `UROFWorkWidget`: C++에서 구성하는 UMG 위젯. 별도 Widget Blueprint 에셋은 생성하지 않았습니다.
- `AROFOfficeGameMode`: 기존 `BP_FirstPersonCharacter`를 참조하며 전용 컨트롤러를 사용.

전용 Blueprint는 `Content/RealOrFake/Blueprints`의 `BP_ROFComputerTerminal`, `BP_ROFPlayerController`, `BP_ROFOfficeGameMode`입니다. 원본 템플릿 Blueprint는 변경하지 않았습니다.

## 후속 연결 지점

- `OnVerdictRequested(EROFVerdict)`: REAL / AI / MANIPULATED 버튼 이벤트. 정답 계산이나 영상 재생은 구현하지 않았습니다.
- `OnExitRequested`: 종료 요청. 컨트롤러가 처리합니다.
- `WorkWidgetClass`: 전용 컨트롤러에서 사용할 업무 위젯 클래스.
- `Interaction.InteractionDistance`: 기본 250cm. 전용 컨트롤러 Blueprint에서 조정 가능.
- `TerminalMesh`: 단말기 Blueprint에서 메시 교체 가능. 새 메시에도 Visibility 차단 충돌이 필요합니다.
- 기존 장식용 모니터 Housing/Screen 두 액터만 전용 맵에서 새 단말기로 교체했고 스탠드·책상은 유지했습니다.

`CloseWork`는 중복 호출에 안전하며, 자신이 설정한 이동/시점 입력 잠금만 해제합니다. 단말기 소멸, Pawn 해제, EndPlay에서도 정리합니다.

## 2026-11-05 실제 검증

- UE 5.8.4 Development Editor 전체 C++ 빌드 성공.
- 전용 Blueprint 3개를 MCP로 컴파일. 경고를 오류로 처리한 호출 성공.
- PIE에서 실제 E 입력으로 화면 열기, 한국어 안내 및 모든 버튼 표시 확인.
- 마우스로 세 판정 버튼을 각각 클릭. 이벤트 요청 값 Real → AI → Manipulated 및 요청 횟수 1 → 2 → 3 확인.
- UI가 열린 동안 W 반복 입력과 마우스 드래그 후 캐릭터 위치·회전 불변 확인.
- ESC 종료 후 `bWorkOpen=false`, `bShowMouseCursor=false`, `WorkWidget=None` 확인.
- 종료 후 W 입력으로 Y -100 → -91.464 이동, 마우스 입력으로 Yaw 90 → 55.35 변화 확인.
- 재진입, EXIT 종료, E 토글 종료 확인. 대상을 보지 않을 때 E로 열리지 않음 확인.
- 단말기를 약 3.8m 거리에서 바라볼 때 안내 없음, E 입력 후에도 화면 닫힘, FocusedActor=None 확인.

근거리·원거리 PIE 테스트에는 임시 시작 Transform을 사용했습니다. 맵의 PlayerStart는 변경하지 않았습니다.
Windows 자동화는 키 길게 누르기를 지원하지 않으므로 짧은 키 입력을 반복하여 이동을 검증했습니다.
패키징된 실행 파일, 장시간 플레이, 게임패드, 다중 해상도, 벽 너머 상호작용의 별도 실제 테스트는 수행하지 않았습니다.

## 해결한 개발 중 오류

- C++ 지역 변수 `Character`, `Slot`이 엔진 멤버를 가려 발생한 C4458 오류: 변수명 변경 후 빌드 성공.
- MCP에서 비노출 `controlRotation` 속성 조회 불가: 지원되는 캐릭터 Transform 조회와 실제 화면 회전으로 검증.
- MCP 속성 스키마 생성 시 Delegate 형식 경고가 출력되지만, 실제 버튼 클릭 및 delegate 요청 값은 정상입니다.
