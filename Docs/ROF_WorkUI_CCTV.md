# CCTV 업무 UI 변경 및 검증

2026-11-05 / Unreal Engine 5.8.4

## 변경 범위

- `Source/RealOrFake/Office/ROFWorkWidget.cpp`의 화면 생성 코드만 수정.
- 독립 UMG Button / Border / TextBlock으로 어두운 하단 컨트롤 바 구성.
- 얇은 테두리, 상단 하이라이트, 하단 그림자, Hover 색상, Pressed 색상과 3px 텍스트 이동 적용.
- PLAY / PAUSE / STOP / 1x는 비활성 UI 자리표시자. 재생 이벤트나 속도 변경 기능 없음.
- 비활성 안내 문구와 한국어 툴팁 제공.
- REAL / AI / MANIPULATED / EXIT의 기존 OnClicked 연결과 키 처리 유지.
- Anchors 및 ScaleBox(ScaleToFit, DownOnly)로 작은 화면에서는 컨트롤 바 전체를 비례 축소.
- Content / Config / Source 파일의 작업 전후 SHA256 비교 결과, 위 cpp 외 변경이나 삭제 없음.

## 실제 수행한 검증

- RealOrFakeEditor Win64 Development C++ 빌드: Succeeded.
- BP_ROFComputerTerminal, BP_ROFPlayerController, BP_ROFOfficeGameMode: MCP compile_blueprint(warnings_as_errors=true) 모두 성공.
- L_Office_Prototype에서 PIE 시작 후 E키로 업무 화면 표시.
- 마우스 커서 활성 상태 및 REAL Hover 시 밝아지는 모습 확인.
- REAL / AI / MANIPULATED 클릭 후 selectionCount 1 / 2 / 3 및 해당 enum 값 확인.
- Slate 스냅샷에서 영상 제어 버튼 4개 disabled 확인. PLAY 클릭 시 판정 이벤트 카운트 변화 없음.
- UI 중 W 입력과 마우스 드래그 후 캐릭터 위치(-200,-100) 및 yaw 90 유지.
- ESC 종료 후 bWorkOpen=false, workWidget=None, bShowMouseCursor=false. W 입력으로 y=-91.46 이동 확인.
- E 재진입 후 EXIT 종료. 동일한 종료 상태 확인.
- EXIT 종료 후 W 및 마우스 드래그로 위치(-191.53,-90.41), yaw 7.05 변화 확인.
- 일반 창(1432x1012) 및 최대화 창(2560x1400)에서 UI와 모든 버튼이 잘리지 않는 모습 확인. 수치는 에디터 전체 창 크기이며 게임 해상도와 다름.
- PIE 종료, 에디터 창 크기 복원. 맵 저장 작업은 수행하지 않음.

## 검증 한계

- 클릭 이벤트는 검증했으나, 마우스를 누른 채 유지하는 순간의 Pressed 화면은 별도 캡처하지 않음. Pressed 스타일은 C++ 빌드로 확인.
- 모든 해상도, 초소형 창, 패키징 빌드 및 게임패드는 미검증.
- 영상 재생 및 배속 선택은 후속 개발 대상.

## 도구 복구 기록

- 초기 축약 toolset 이름 호출은 실패했으며 list_toolsets의 정식 이름으로 재호출하여 해결.
- Python 실행 별칭을 사용할 수 없어 파일 변경이 실행되지 않았고, apply_patch로 변경 적용.
- 에디터 재시작 중 일시적인 MCP HTTP 연결 오류는 서버 기동 후 재호출하여 정상 복구.
