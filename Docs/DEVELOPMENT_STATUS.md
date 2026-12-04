# 개발 진행 상황

갱신: 2026-11-28. 이 문서는 다른 PC와 새 Codex 채팅의 시작점이다. 상세 원본 Docs/ROF_*.md는 유지한다.

## 현재 게임

- 사무실 `/Game/RealOrFake/Maps/L_Office_Prototype`: 1인칭, E키 컴퓨터 상호작용, CCTV 업무 UI, 진입/퇴장 카메라 보간.
- 실제 영상 `Content/Movies/case_001.mp4`: PLAY/PAUSE/STOP, 탐색 및 지원 배속, REAL/AI 판정. UI는 C++ UMG 중심이다.
- 판정에 따른 포탈 생성과 `/Game/RealOrFake/Maps/L_Fracture_Test` 이동, 던전의 Quinn 3인칭 및 사무실 복귀.
- 2층 던전 블록아웃: 중앙 홀, 좌측 미로, 우측 전투실, 계단, 보스룸 및 마커. 전투 AI/보스 게임플레이 완성 상태가 아니다.
- 시작 맵 설정은 기존 FirstPerson 템플릿이며 프로토타입 사무실은 직접 열어 테스트한다.

## 캐릭터 작업

- 2026-11-24: CC0 suits01 의상 자료, Blender 의상 연구 장면, 자체 사원증 OBJ/MTL 저장 완료.
- 바디/얼굴, 긴 포니테일, 구두, 피팅/스키닝, LOD, 리타기팅 및 게임 적용은 미완료. Quinn을 유지한다.
- MetaHuman MH_ROF_OfficeWoman은 보존한다. 조립은 RAM 부족으로 중단했으며 자동 재시도하지 않는다.
- 자세한 기준: ROF_OfficeWomanLite.md, ROF_MetaHuman_Progress.md.

## 기존 검증과 남은 작업

- 2026-11-15 기록: 사무실 컴퓨터/실제 영상/판정 → 포탈 진입 → 던전 Quinn → 사무실 복귀 → 컴퓨터 재진입/EXIT 및 입력 잠금 해제 확인.
- 던전 경로 48개 중 46개 성공 기록. 보조 계단 하행, 전체 경계/낙하, 벽 근접 카메라와 좁은 복도, 장거리 이동 품질은 추가 검증 필요.
- 영상 오디오 청취 품질, 다양한 코덱/플랫폼, 모든 분기 및 최종 패키징은 미검증.
- 초기 문서의 미완료 항목 중 후속 기록으로 완료된 항목은 날짜를 비교한다. 예: ROF_MediaPrototype의 초기 Unset 기록보다 ROF_CharacterCamera의 11월 15일 실제 판정 검증이 최신이다.

## 2026-11-28 GitHub/PC 이동 준비

- 전체 원본 백업 및 해시 검증, Git LFS 및 Unreal ignore 보완.
- Android 파일 서버를 비활성화하고 공유 설정의 토큰을 빈 값으로 고정했다. 재생성 토큰이 최초 비공개 커밋에 들어간 경위와 후속 조치는 GITHUB_MIGRATION.md에 기록했다. 게임 소스·맵·Blueprint는 변경하지 않는다.
- Blender 텍스처 경로 한 개를 동일 파일을 가리키는 상대 경로로 변환. 모델/재질 디자인 변경 없음.
- README, AGENTS, MCP 설치 및 마이그레이션 기록, 빌드/읽기 전용 복원 점검 스크립트 추가.
- GitHub/복원 최종 검증 상태는 GITHUB_MIGRATION.md 참조. 노트북 실제 설치·GPU/영상 재생·PIE는 노트북에서 별도 확인해야 한다.
- 읽기 전용 Unreal 검사에서 주요 에셋은 모두 로드됐지만, 엔진 시작 시 GameFeatureData의 Asset Manager 등록 누락 오류가 기록됐다. 기존 설정 문제로 별도 검토가 필요하며 이번 동기화 작업에서는 수정하지 않았다.

## 다음 작업 시작 순서

1. 깨끗한 작업 트리에서 Pull/LFS 다운로드, 엔진 5.8.4와 필수 플러그인 확인.
2. Editor 빌드 및 사무실 PIE 회귀 검사. 기존 기능 수정이 필요하다고 추측해 임의 수정하지 않는다.
3. 캐릭터 개발을 요청받았다면 OfficeWomanLite 문서의 미완료 제작 단계부터 진행한다.
4. 작업 종료 시 변경 이유/검증/남은 작업을 이 문서에 추가하고 Commit/Push한다.

## 2026-12-01 노트북 — 던전 1층 근접 전투

- 시작 시 main 5b9ffb9, git pull --ff-only 최신 및 git lfs pull 완료. UE 5.8.4 에디터 모듈 빌드 성공. 로컬 Unreal MCP HTTP 초기화 성공.
- 변경 파일은 Office의 ROFCombatCharacter, ROFFractureMonster, ROFCombatHUD(각 .h/.cpp 신규), ROFThirdPersonCharacter, ROFFractureGameMode(각 .h/.cpp 수정), L_Fracture_Test.umap 및 이 문서. 맵 원본 백업은 Saved/L_Fracture_Test_PreCombat_20261201135430.umap.
- 기존 Quinn, 카메라, 이동, 점프와 ABP_Unarmed를 재사용. 좌클릭은 카메라 수평 방향으로 전방 구체 스윕, Shift는 달리기. 공격력/거리/쿨타임은 전투 캐릭터 기본값에서 조정 가능. 전투실 A에 Manny 기반 경비 1기 생성. NavMesh와 시야를 사용해 추격. 양쪽 체력 100, 피해 25/10, 피격 시 체력 막대 점멸. 처치 시 COMBAT COMPLETE, 플레이어 사망 시 2초 후 던전 재시작.
- 던전 맵에 1층 NavMeshBoundsVolume 추가, 저장 전 전투실 A 경로 확인. 프로젝트 전용 Blueprint 5개 컴파일. 기존 에디터 로그에도 있었던 AutomationTest Condition failed 및 GameFeatureData 설정 오류는 남아 있음.
- 자동 PIE에서 E 단말기 진입, CCTV 재생/일시정지/일반 퇴장, CASE 001 AI 제출 및 강제 퇴장, 포탈 생성, E 던전 진입, Quinn BP와 전투 HUD 생성 확인. 전투실 내 380cm 거리에서 몬스터가 추격해 플레이어 체력 100→90. 좌클릭 4회로 적 체력 75→50→25→처치. 복귀 포탈 상호작용 호출 후 사무실 1인칭 캐릭터 확인. 별도 PIE에서 W+Shift 이동, 속도 700→450 복원, 점프 상승, 체력 0 및 재시작 후 100 확인.
- 자동 검사는 플레이어를 단말기/포탈/전투실 근처로 재배치하고 엔진 입력 및 UI 함수를 사용했다. 전체 동선 수동 플레이, 화면에서 애니메이션/피격 효과/승리 문구의 가독성, 패키징은 미검증. 로컬 결과는 Saved/rof_route_results.txt 및 Saved/Logs/CombatPIE.log. 사용자 플레이 확인까지 커밋/푸시 보류.

## 2026-12-01 — 던전 전투 애니메이션과 입력

- 시작 시 main a2fa169, 로컬 작업 트리는 깨끗했다. Quinn과 Manny는 PIE에서 모두 SK_Mannequin을 사용했다.
- Office의 ROFCombatCharacter.h/.cpp, ROFThirdPersonCharacter.h/.cpp, ROFFractureMonster.cpp 수정. Content/RealOrFake/Combat에 MM_Attack_01~03, MM_ChargedAttack, AS_ShoulderRoll, SW_Swing, SW_Impact 추가. 원본 애니메이션과 맵은 보존했다. ArtSource/Combat에 효과음 원본 WAV 2개를 보관했다.
- 원본 공격은 전신 루트 모션이 있지만 PIE에서 공격 중 두 발의 앞뒤 좌표가 캡슐 중심 근처로 모였다. 전투용 복제본에서 IK 발 목표를 실제 발 궤적에 맞춰 굽고 DisableLegIK 곡선을 적용했다. 몽타주 루트 모션을 CharacterMovement로 소비하며 준비 중 조준 방향으로 회전한다. 이동·점프 입력은 동작이 끝나면 복원된다.
- 좌클릭 3단은 오른손, 왼손, 오른발을 사용한다. FROFStrike에 클립, 접촉 뼈, 접촉·입력·연결 시점 및 재생 속도를 둔다. 몽타주 재생 위치와 소켓 스윕을 함께 사용해 1회 피해를 적용한다. 1·2타의 클립 시간 0.32초부터 각각 0.78/0.76초까지 다음 입력 하나를 저장한다. 회피는 왼쪽 Alt 및 WASD, 무입력은 캐릭터 후방. 구르기는 기존 Dash의 웅크림을 바탕으로 회전·높이·225cm 루트 트랙을 제작한 임시 클립이다. 무적은 클립 시간 0.14~0.46초다.
- 경비는 차지 클립으로 예고하고 클립 시간 1.04초부터 접촉을 검사한다. 피격은 기존 소총용 경량 피격 클립을 임시 재사용한다. 사망은 기존 전방 사망 클립. 타격 정지 45ms, 카메라 피치 반동 최대 0.65도, 순간 조명, 자체 합성 효과음 적용.
- UE 5.8.4 Development Editor 빌드, 게임 BP 5개 및 ABP_Unarmed 컴파일. 자동 PIE에서 정지 공격 약 151~154cm, 발 들림/착지/골반 이동, 달리기 대신 W 이동 중 콤보 1→2→3, WASD 네 방향 및 무입력 회피 약 210~215cm, 무적 구간 피해 무시를 확인했다. 실제 던전 벽 앞에서 공격/회피 모두 약 71cm에 정지. 경비를 향해 구른 뒤 중심 간 최소 거리 68.9cm, 시작한 쪽에 남았다. 경비 준비 중 플레이어 HP 100, 명중 후 90. 3단 명중 뒤 경비 HP 25, 별도 4회 명중으로 처치. 플레이어 HP 0 및 재시작 HP 100 확인.
- CCTV 재생/일시정지, CASE 001 AI 제출/강제 퇴장, E 포탈 이동, 처치 후 사무실 1인칭 복귀 확인. 테스트는 근접 배치를 위해 PIE 캐릭터를 재배치하고 복귀 포탈 함수를 호출했다. Saved/rof_polish_results.txt와 Saved/Logs/CombatPolishFinal.log에 측정 결과가 있다. Saved/Screenshots/WindowsEditor/ScreenShot00002~00006.png에서 보폭, 착지 전 자세, 구르기와 명중/종료 화면을 확인했다. 직접 연속 수동 플레이 및 청감·주관적 조작감, 패키징은 미검증. 커밋/푸시 보류.

## 2026-12-01 — 몬스터 락온 및 전투 카메라

- 시작 시 main afbd436, 작업 트리 깨끗함. ROFLockOn.cpp 신규, ROFThirdPersonCharacter.h/.cpp, ROFCombatCharacter.h, ROFFractureMonster.cpp, ROFCombatHUD.cpp 및 이 문서 수정. Content/Config 변경 없음.
- 던전 Quinn에서 휠 클릭으로 전방 15m 안의 보이는 대상 중 화면 중앙에 가장 가까운 대상을 선택한다. 가슴 다이아몬드와 선택 대상 HP를 표시한다. 락온 중 마우스 좌우 움직임은 현재 대상의 화면 위치를 기준으로 옆 대상을 찾는다. 수동 해제, 사망, 19m 초과, 약 0.65초 연속 차폐 시 해제한다. 차폐 검사는 0.12초 간격이다. 새 보스는 전투 캐릭터의 bLockOnTarget 기본값으로 참여할 수 있다.
- 대상 기준 이동과 준비 상태 회전을 분리했다. 기존 ABP_Unarmed/BS_Idle_Walk_Run의 방향/속도 축 및 8방향 클립을 사용한다. 각 공격 입력에서 방향을 잡고 타격 중에는 루트 모션에 맡긴다. 락온 중 구르기 후 준비 상태에서 다시 적을 바라본다. 거리별 스프링암 보간, 어깨 오프셋, 카메라 각속도 상한 및 기존 카메라 충돌 스윕을 이용한다.
- UE 5.8.4 Development Editor 빌드 성공. 게임 BP 5개와 ABP_Unarmed 컴파일. 자동 PIE에서 전투실 A 경비 단일 획득/토글, W/S/A/D Blend Space 방향 약 0/180/-94/+94도, 구르기 약 212cm 및 재정렬, 첫 공격 150.6cm 전진(오른발 Z 7.6~21.2, 골반 Z 85.8~96.6), 3단 명중 후 경비 HP 25, 처치 및 자동 해제를 확인했다.
- 실제 벽에서 카메라와 회피 캡슐 정지, 전투실 기둥 표면 X=2150에서 카메라 X=2165, 거리 변화 시 목표 암 길이 약 381→409cm. 차폐 유예 후 해제, 범위 이탈 해제 확인. 별도 PIE에만 경비 두 마리를 소환해 중앙→오른쪽→중앙→왼쪽 전환, 대상 제거 후 자유 회전과 암 길이 약 320cm 복원을 확인했다.
- 기존 사무실 E 입력, CCTV 재생/일시정지, CASE 001 AI 제출, 강제 퇴장, 포탈 진입 및 복귀 포탈 함수 호출 후 BP_FirstPersonCharacter 복원 확인. 자동 검사에서 캐릭터 위치를 재배치했고 방향 측정 중에는 경비를 정지시켰다. 자동 입력 검사는 휠 클릭을 한 프레임만 주입하도록 보정 후 통과했다. 에디터 백그라운드 제한 설정은 검증 후 원복했다.
- Saved/rof_lock_results.txt, Saved/Logs/LockOnFinal.log, Saved/Screenshots/WindowsEditor/ScreenShot00013.png 및 ScreenShot00014.png에 결과가 있다. 단일 및 다중 대상 실제 PIE 캡처에서 구도와 표식을 확인했다. 장시간 수동 플레이, 패키징 및 성능 프로파일링 미실시. 커밋/푸시 보류.

## 2026-12-01 — 자유 시점 복원, Quinn 구르기 및 1층 다수전

- 직전 작업의 락온 입력, 표식, 대상 선택 및 카메라 분기를 제거했다. 던전 이동 및 공격 방향은 자유 시점 기준이다.
- ROFCombatCharacter는 CMU 127_23에서 Quinn으로 리타겟한 AS_QuinnGroundRoll을 사용한다. 루트 모션과 캡슐 이동을 일치시키고 정면 충돌 후 남은 전진량을 차단한다. 원본 사용 조건은 ArtSource/Combat/GroundRoll_Credits.md에 기록했다. 기존 공격, 피격, 사망 애셋은 유지했다.
- ROFFractureGameMode와 ROFFractureMonster는 동쪽 전투실 A, B, 중앙 공간에 경비병을 두 마리씩 생성한다. 구역별 감지, 시야 상실 후 귀환, 접근 방향 분산, 회피 및 동시 공격 1마리 제한을 적용했다. ROFCombatHUD는 구역 및 층 전체의 잔여 수를 표시한다. RealOrFake.Build.cs에 NavigationSystem을 추가했다.
- UE 5.8.4 에디터 빌드 및 프로젝트 BP와 ABP_Unarmed 컴파일 완료. 전체 에디터 PIE에서 CCTV·판정·포탈, 6마리 생성, 방별 두 몬스터의 감지·교대 공격·귀환, 3단 콤보 75 피해, 마지막 처치 시 완료, 플레이어 사망 초기화, 사무실 복귀 후 재진입을 확인했다. 반복 검사를 위해 위치 변경과 일부 직접 피해를 사용했다.
- 정지·이동 구르기 전진량은 약 368/377cm. 벽과 몬스터 정면 충돌 후 통과하지 않았다. 세 방향에서 구르기의 여섯 자세를 캡처해 육안 확인했다. 경사면 접지, 장시간 수동 플레이 및 패키징은 미검증이다. 기존 에디터 시작 오류 Condition failed 및 GameFeatureData가 남는다. 새 애셋 생성 commandlet에서 InterchangeAssetImportData 의존성 경고가 있었으며 최종 PIE 로드와 재생은 성공했다.
- 로컬 확인 자료는 Saved/rof_six_final.txt, Saved/Logs/SixGuardsFinal.log, Saved/QuinnRollFinal.png에 있다.

## 2026-12-01 — B1 포탈 도착실 S-01 창고

- L_Fracture_Test 남서쪽 12×12m 도착 방을 관리용 적치실로 마감했다. PlayerStart 위치와 복귀 포탈은 보존하고 시작 방향을 동쪽 복도 문 쪽 37도로 조정했다. 기존 통로의 방 안쪽에 155cm 미닫이문을 설치했다. 다른 방, 복도, 계단, 전투 및 사무실 로직은 수정하지 않았다.
- 회색 벽, 녹색 하부 도장, 에폭시 바닥, 줄눈, 조명, 선반·상자·수납함, 팔레트, 캐비닛, 청소도구, 배전함·배관, 환기구, CCTV 외형, 소화기, 출구/관리 표지와 스위치 외형을 배치했다. 포탈 쪽 보조등은 Unreal MCP SceneTools로 배치했다.
- 변경 파일: Content/RealOrFake/Maps/L_Fracture_Test.umap, Source/RealOrFake/Office/ROFStorageDoor.h 및 .cpp, Content/RealOrFake/Dungeon/Storage의 M_ServiceFinish, MI_SR_* 12종 및 T_ServiceFinish, ArtSource/Storage/T_ServiceFinish.tga, 본 문서. 맵 원본 백업은 Saved/Backups/ArrivalStorage에 있다.
- UE 5.8.4 Development Editor 빌드 성공. 실제 PIE에서 사무실 CCTV 판정 및 포탈 입력 이후 원래 스폰 위치 도착, 이동 키로 문 접근, 닫힌 문에서 정지, E 입력 후 복도 진출을 확인했다. 사무실 검사에서 단말기와 포탈 앞으로 시험 캐릭터를 재배치했고, 창고 안에서는 이동 입력을 사용했다. 근거는 Saved/StorageWalk.txt 및 Saved/Storage_*.png. 에디터 시작 시 기존 GameFeatureData 및 Condition failed 로그가 남는다.
- 배치는 현재 맵에서 사용하는 인게임 버전이다. 소품은 엔진 기본 메시를 조립한 경량 대체 모델이며 CCTV·스위치·소화기는 장식이다. 문은 열린 상태를 유지한다. 패키징 및 노트북 프레임 시간 측정은 미실시.
- 복도에서 창고로 다시 걸어 들어와 복귀 포탈 정면에서 E 입력 후 BP_FirstPersonCharacter_C 복원을 확인했다. 포탈 옆면을 겨냥한 첫 시도에서는 상호작용이 잡히지 않았다.

## 2026-12-01 — S-01 동쪽 지하 관리 복도

- L_Fracture_Test의 창고 문 바깥부터 첫 측면 개구부 직전(X -2400~-200cm)까지 약 22m를 마감했다. 기존 벽과 바닥 충돌을 유지하고 창고의 MI_SR 재질을 재사용했다. 창고 내부, 후속 공간, 스폰·포탈·전투 액터는 편집하지 않았다.
- 방진 에폭시와 황색 유도선, 녹색 하부 도장, 걸레받이, 소방배관·덕트·케이블 트레이, 백색 등기구와 경량 벽부 소품을 배치했다. 기존 복도 조명 두 개를 조정했고 비상 안내등은 Unreal MCP로 배치했다. 전기실·기계실 문과 CCTV·소화기는 장식이다.
- 변경: Content/RealOrFake/Maps/L_Fracture_Test.umap, Content/RealOrFake/Dungeon/CorridorSigns/의 공용 인쇄 재질과 표지 6종(텍스처·인스턴스), ArtSource/Corridor/의 원본 PNG 6개, 본 문서. 이전 창고 맵의 로컬 백업 SHA-256은 커밋 25cab88의 LFS 원본과 일치한다.
- 최종 PIE에서 사무실 포탈 진입, 닫힌 창고 문에 정지, E로 개방, 복도 끝까지 보행, 약 378cm 전진 구르기 및 북쪽 벽에서의 구르기 정지를 확인했다. NavMesh는 문 바깥에서 끝 지점까지 약 19.23m의 완전한 경로를 반환했다. 첫 검증 스크립트의 NavigationSystem 클래스 호출을 현재 월드의 인스턴스 호출로 수정해 재검증했다. 사무실 단말기·포탈 접근에는 테스트 위치 재배치를 사용했다.
- 검증 기록은 Saved/CorridorWalk.txt, 실제 캡처는 Saved/Corridor_Start.png, Corridor_Middle.png, Corridor_End.png. 패키징·프레임 시간 프로파일링·복도에서의 실제 다수전은 미실시. 복싱장 표지는 다음 진행 방향만 안내한다.

## 2026-12-01 — 던전 Quinn 1인칭·3인칭 비교

- ROFThirdPersonCharacter.h/.cpp에서 던전 기본 시점을 1인칭으로 설정하고 V 전환을 추가했다. 같은 Quinn, 메시, 몽타주, 체력과 충돌 캡슐을 사용한다. 로컬 1인칭에서는 목 위를 숨기고 시선을 깊이 내리면 눈 위치가 조금 앞으로 이동해 다리와 발을 볼 수 있다. 캡슐 눈높이와 카메라 채널 구체 스윕을 사용하며, 1인칭은 머리 회전이나 타격 카메라 흔들림을 따라가지 않는다. 3인칭은 기존 스프링암을 사용한다. 사무실 및 Content 변경 없음.
- UE 5.8.4 Development Editor 빌드 성공. 게임 BP 5개와 ABP_Unarmed 컴파일 후 실제 PIE에서 CCTV 판정·포탈 진입, 기본 1인칭, V 전환, 목 가시성 복원, 동일 위치·체력 보존, 공격 중 전환 시 동일 몽타주 유지, 양 시점의 달리기·점프·구르기 및 3단 콤보를 확인했다. 별도 PIE에서 활성 경비병과 각 시점에서 피격 10 및 반격 25 피해를 확인했다. 구르기 약 3.67m, 1인칭 카메라 롤 샘플 0도, 복도 벽 정면 접근 시 카메라 중심 여유 약 20cm였다.
- 1인칭 E로 창고 문을 열고 복도에 진출했다. 플레이어 사망 후 1인칭·체력 100·경비병 6마리로 재시작했다. 복귀 포탈 E 입력 및 기존 사무실 1인칭 복원 확인. 사무실과 전투 시험에서 위치 재배치를 사용했고, 콤보 측정 대상은 AI를 일시 중지했으며, 별도 반격 시험에서는 AI를 활성화했다. 주먹 근접 캡처는 실제 PIE에서 몽타주 시간을 고정했다.
- Saved/DualView.txt, Saved/Logs/DualViewFinal.log, Saved/Dual_*.png에 결과가 있다. 패키징, 장시간 수동 멀미 평가 및 모든 지형·자세의 클리핑은 미검증이다.

## 2026-12-01 — B1 중앙 상가 공용 홀

- L_Fracture_Test 중앙 홀의 기존 기둥·중앙 경사 구조물·개구부를 보존했다. 벽면에 소온 옷집, 종이산책, 살림결, 모바일 소품, 오후상점과 임대 공실을 배치했다. 상점마다 번호, 한글 간판, 유리/금속 프레임, 조명과 상품 진열을 적용했고 공실은 셔터를 내렸다. 중앙 구조물은 같은 위치에서 양면 상가 표지로 사용한다. 기둥에 평면도와 층 안내, 주변에 벤치와 휴지통을 배치했다.
- 변경 파일은 Content/RealOrFake/Maps/L_Fracture_Test.umap, Content/RealOrFake/Dungeon/RetailHall의 에셋 23개(그래픽 10종과 인스턴스 10종, 유리 및 바닥 재질, 의류 메시), ArtSource/RetailHall의 원본 PNG 10개, 본 문서. 기존 창고·복도 재질을 참조했다. 시작 전 원본 맵 백업은 Saved/Backups/RetailHall에 있다.
- 최종 UE 5.8.4 PIE에서 던전 시작 방의 실제 E 입력, 복도 보행, 남측 입구 통과, V 전환, 중앙과 양쪽 통로의 NavMesh 완전 경로, 약 364cm 구르기를 확인했다. 중앙 경비 두 마리가 교전했고 경비 HP 75 및 플레이어 HP 90을 확인했다. 복귀 시험은 포탈 앞으로 재배치 후 E를 눌러 사무실 1인칭 복원을 확인했다. 근거는 Saved/RetailPIE.txt와 Saved/Retail_*.png.
- 점포는 전시용 입면이며 판매·점포 출입은 구현 범위 밖이다. 상품과 가구는 경량 외형을 사용한다. 패키징 및 노트북 프레임 시간 프로파일링은 미실시. 창고·복도·2층·전투실 및 게임플레이 소스 변경 없음.

## 2026-12-01 — 사무실 영상검증지원실 인테리어

- 기존 L_Office_Prototype의 약 8×6m 업무실과 동쪽 진입 복도를 그대로 사용했다. PlayerStart (700,0,100), 주 단말기 (-200,120,115), 기존 마우스·부팅 위젯·카메라 앵커 및 포탈 생성 좌표는 유지했다. 남쪽에 직원석 두 곳, 기존 게시판·서류장 쪽에 정수기, 북서쪽에 복합기, 주 책상 옆에 보조 분석 화면·지침서·사원증·헤드셋 등을 배치했다. 외곽 보행 중 발견한 복합기 옆 통로를 넓힌 뒤 14개 지점을 다시 걸었다.
- 영상검증지원실은 교체 가능한 임시 명칭이다. 정보보안, 업무 절차, 출입, 직원 공지, 달력, 사원증 및 신호 화면 그래픽을 제작했다. 기존 벽과 문틀을 재마감하고 카펫, 흡음 천장, 블라인드 장식창, 책상 유리 칸막이, LED, 환기구를 추가했다. 주 책상 포인트 조명은 로컬 Unreal MCP SceneTools로 배치했다. Blender MCP 연결이 없어 머그컵·좌판·키캡 메시를 Unreal Geometry Script로 제작했다. 새 기능 또는 외부 에셋 없음.
- 변경 파일은 Content/RealOrFake/Maps/L_Office_Prototype.umap, Content/RealOrFake/OfficeAnalysis 에셋 30개, ArtSource/OfficeAnalysis 원본 PNG 10개, 이 문서다. 시작 전 사무실 맵은 Saved/Backups/OfficeAnalysis에 보관했다. L_Fracture_Test 사전·사후 SHA-256은 482332B7F848AB79FF182477DFD9C44EB9CBF6CC126A3314F6C8F84FFA362938로 동일하다.
- 실제 PIE에서 사무실 보행, 주 단말기 E, 착석, CCTV 재생·일시정지·1.5배속·36.867초 영상의 16.590초 탐색, REAL 정답, 일반 퇴장, AI 오답 및 강제 퇴장·포탈 생성, 포탈 E 진입, 던전 V 전환 및 중앙 상가 장식 447개 로드, 사무실 1인칭 복귀를 확인했다. 업무 버튼 동작은 위젯 콜백으로 실행했고, 복귀 시험에서 던전 포탈 앞까지는 시험용 위치 이동을 사용했다. 외곽 통로 조정 후 보행·업무·오답 포탈을 재검사했다.
- Saved/OfficeVerification.txt와 Saved/Office_*.png가 로컬 검증 자료다. 캡처를 통해 주 모니터와 업무 UI, 직원석 및 시네마틱 구도를 확인했다. 보조 모니터·CCTV 카메라·출입 패널·정수기 등은 장식이다. 장시간 성능 측정, 패키징, 시네마틱 전 프레임 검사는 미실시다.

## 2026-12-01 — 중앙 상가 연결 공용 주 계단

- 창고 문에서 +X로 복도를 따라간 뒤 좌측(-Y) 옆 통로로 들어가 아래참에서 돌아 오르는 DNG_Main_Step_0~24를 확인했다. 계단 중심 X=1200, Y=-3600~-2400cm. 폭 400cm, 20cm 단높이와 48cm 디딤폭, 총 높이 500cm를 유지했다. 작업 전 창고·상가 포함 맵을 Saved/Backups/PublicStair에 별도 백업했다.
- 기존 디딤단에는 회색 화강석과 논슬립 코, 벽에는 스테인리스 손잡이와 경사진 녹색 보호판을 적용했다. 한쪽 가드 벽은 렌더링을 숨기고 계단 측판과 세로 난간으로 마감했다. 원래 가드 충돌도 보존했다. 계단참·인접 통로에 기존 상가 바닥재, LED, 위층/층별 안내, 복싱 회원 모집 및 종이산책 광고, CCTV·소화기·환기구·스위치 외형을 배치했다. 상단 보조등은 Unreal MCP SceneTools로 생성했다.
- 변경: Content/RealOrFake/Maps/L_Fracture_Test.umap, Content/RealOrFake/Dungeon/PublicStair/의 에셋 12개(인쇄 텍스처·인스턴스 각 4, 화강석 텍스처·재질, 금속 재질, 경사 벽면 보호판 메시), ArtSource/PublicStair/ PNG 5개, 이 문서. 사무실과 기존 상가·창고·복도 콘텐츠, 게임 코드는 이번 변경 범위 밖이다.
- 실제 PIE에서 창고 E 문 열기 → 복도 직진 → 좌측 통로 → 주 계단 상하행을 이동 키로 확인했다. 캡슐 중심 높이는 하단 약 98, 상단 약 598cm. 중간에서 열린 쪽 난간에 계속 걸어도 X 약 1047cm에서 정지했다. V 시점 전환 및 양방향 구도를 확인했다. Saved/StairPIE.txt, Saved/Stair_Lower.png, Stair_Middle.png, Stair_Upper.png, Stair_Poster.png, Stair_Passage.png에 기록했다. 소품은 장식이며 패키징과 성능 측정, 모든 점프·구르기 조합은 미검증이다.
- 최종 시험은 계단 하행 후 창고까지 다시 걸어간 뒤 복귀 포탈 E 입력으로 사무실 BP_FirstPersonCharacter_C 복원까지 통과했다.

## 2026-12-01 · 계단 위층 동측 체육·학원 상가

- 공용 계단 상단에서 북쪽으로 이어지는 동측 회랑(X 1000~1400cm, 바닥 Z 500cm)을 조사해 Y -2338~384cm 구간에만 마감을 배치했다. 창고·관리 복도·판매점·계단·보스 구역 및 게임 코드는 수정하지 않았다.
- 기존 테라조, 쇼윈도 유리, 금속, 에나멜과 사무실 도장을 재사용했다. 공실 셔터, 바른결 PT, 한빛 태권도, 정각 복싱클럽 외관과 안내도, 천장 표지, 벤치, 환기·소방 설비를 추가했다. 복싱장 입구 조명은 Unreal MCP로 배치했다. 복싱장 유리문은 고정 외관이며 유리 뒤는 접수대 깊이까지만 표현했다.
- 변경 파일은 Content/RealOrFake/Maps/L_Fracture_Test.umap, Content/RealOrFake/Dungeon/UpperArcade/ 텍스처 10개 및 대응 MI 10개, ArtSource/UpperArcade/ 그래픽 원본 10개와 이 문서이다. 간판·운영시간·회원 모집과 안내도는 교체 가능하다. Athlete.jpg는 가상의 성인 복서 생성 이미지이다.
- 실제 PIE 이동 입력으로 창고 E 출입문 → 관리 복도 → 공용 계단 → 위층 4개 점포 → 복싱장 유리문을 확인했다. V 전환, 위층 구르기 약 357cm, 공격 상태 진입, 기존 몬스터 6마리, 문 앞 캡슐 X 1275.9cm 정지를 기록했다. Saved/UpperPIE.txt 및 Upper_Landing.png, Upper_Corridor.png, Upper_Boxing.png 참조. 기존 유일한 Dungeon_F1_NavBounds의 상단은 Z 350cm로 위층 바닥 Z 500cm가 범위 밖이다. 위층 AI 경로 질의는 실패했으며 NavMesh를 확장하지 않았다. 실제 적 피해·콤보 전체, 패키징, 프레임 시간은 이번 시험 범위에서 확인하지 않았다.

## 2026-12-01 · 북쪽 2층 메인 홀 복싱장

- 북쪽 홀의 28×28m 외곽, 기둥 6개, 천장 Z 1500, 기존 남쪽 입구를 보존했다. 기존 상가 입면과 별개로 회랑 끝에서 남쪽 문틀을 통해 체육관에 들어간다. 기존 홀 조명을 중성 백색 계열로 변경하고 Unreal MCP로 링 전용 조명을 배치했다.
- 링에는 사방 네 줄 로프, 패드, 캔버스, 남쪽 진입 계단과 로프 충돌을 배치했다. 샌드백 및 매트, 덤벨, 반사 금속 거울 패널, 접수대, 사물함, 수건 선반과 벤치는 기존 재질과 인스턴스 메시를 공유한다. 뒤집힌 의자와 떨어진 글러브, 서류, 락커 메모, 출석 기록은 장식으로 두었다.
- 변경 파일: Content/RealOrFake/Maps/L_Fracture_Test.umap, Content/RealOrFake/Dungeon/BoxingHall/{Register,MI_Register}.uasset, ArtSource/BoxingHall/Register.png, Docs/DEVELOPMENT_STATUS.md. 원본 맵은 Saved/Backups/GymHall에 보관했다.
- 실제 PIE 보행 검사는 동측 상가 복도에 테스트 캐릭터를 초기 배치한 뒤 기존 남쪽 개구부를 통과했다. 링 계단에서 캡슐 중심 Z 598→654→685cm, 하행 및 링 양옆·후면 순환을 확인했다. 접수대 접근과 V 시점 전환을 확인했다. 링 주위 우회 경로와 남쪽 계단을 통한 캔버스 경로가 모두 유효하고 완전한 NavMesh 경로를 반환했다. 상가 복도 전체 AI 경로는 확장하지 않았다. 증빙: Saved/GymPIE.txt, Gym_Entrance.png, Gym_Ring.png, Gym_Desk.png. 사진 확인 후 샌드백 지지대를 벽까지 연장했으며 최종 브래킷은 별도 촬영하지 않았다. 사무실 왕복, 실제 AI 전투 및 패키징 성능은 미검증이다.

## 2026-12-01 · 사건 재현 시뮬레이션의 2층 상가

- 북쪽 28×28m 홀만 정각 복싱클럽으로 유지했다. 동측 기존 PT·태권도·복싱장 쇼윈도 위치에 다온 통신, 분홍찬장, 나란 구두의 소형 대면 판매점을 배치했다. 공실 셔터와 기존 CCTV·비상구·벤치·소화기는 재사용했다. 안내도와 회랑 표지는 실제 북쪽 홀로 연결한다.
- 서쪽 중앙 순환로의 6m 폭 공간은 갈피 서점, 북서쪽 8×6m 막다른 방은 다방 오후로 꾸몄다. 기존 구조를 따라 열린 유리문, 카운터, 책장/잡지, 커피머신/작업대, 종이 메뉴·가격 안내 및 좌석을 배치했다. 안내와 광고는 가상 점포로 구성했고 신간 안내와 판촉 기간은 2014년 11월에 맞췄다. 점포 운영·NPC·단서 상호작용은 구현하지 않았다.
- 위층 회랑과 서쪽 구역에 바닥, 벽, 난간, 천장 및 조명을 적용하고 2층 전용 내비게이션 볼륨을 추가했다. 실제 PIE에서 동측 세 점포에 들어갔다 나온 후 북쪽 홀, 서측 서점과 카페까지 이동 입력으로 도달했다. 사전 배치한 시작점은 동측 회랑이며 캡슐 높이 약 598cm를 유지했다. V 시점 전환과 회랑에서 전자점·서점·카페·링까지 완전한 NavMesh 경로를 확인했다. Saved/MixedPIE.txt와 Saved/Mixed_*.png 참조. 최종 사진 촬영은 지정 관찰 위치에서 실시했다. NPC 실보행, 영업시간·문 동작, 패키징, 사무실 왕복 및 전체 카메라 각도는 미검증이다.
- 변경 파일: Content/RealOrFake/Maps/L_Fracture_Test.umap, ArtSource/MixedArcade/ PNG 12개, Content/RealOrFake/Dungeon/MixedArcade/ 텍스처 12개 및 머티리얼 인스턴스 12개, 이 문서. 사무실 맵의 기존 작업 트리 변경은 이번 작업 이전부터 있었다. 백업: Saved/Backups/Mixed2014/L_Fracture_Test.umap.

## 2026-12-02 · 사건 재현 현장 면담·물건 조사·탐정 수첩

- 작업 시작 시 main과 원격 HEAD는 9e20c86, 작업 트리는 깨끗했다. 기존 ROFPlayerController의 E 시선 트레이스와 ROFInteractable, 한국어 프롬프트를 재사용했다. 사무실·던전 맵 패키지와 기존 Blueprint, 전투 코드 및 입력 매핑 에셋은 변경하지 않았다. 레벨 이름과 사건 JSON의 배치 데이터를 기준으로 플레이 때 현장 액터가 생성된다.
- 202 다온 통신 이태호, 203 분홍찬장 윤소라, 204 나란 구두 한도진, 205 갈피 서점 문서영, 206 다방 오후 직원 김은재·착석 손님 정민석/배유진, 정각 복싱클럽 오경수를 배치했다. MakeHuman CC0 인체·일상복을 가공해 얼굴·몸을 분리하고 복장/체형을 역할별로 지정했다. 호흡·시선 이동과 대화 상대를 향한 회전은 절차식 대기 동작이다. 손님 두 명은 앉아 있고 나머지는 점포에서 대기한다. 순찰·립싱크는 미구현이다.
- 조사물 10개 중 전시 휴대전화와 진열 메모는 일반 조사물, 나머지 8개는 물적 증거다. 17개 임시 질문 및 답변, 재질문과 확인 상태, 물증 또는 다른 인물의 증언을 요구하는 후속 질문을 지원한다. 사건별 ID로 증언·증거를 중복 방지하고 수집 시점의 장소·날짜·시간·인물·상세 내용을 보관한다. Tab 수첩은 사무실과 현장 양쪽에서 열 수 있다. 게임 인스턴스 내 맵 왕복 상태를 유지한다. 앱 종료 후 디스크 저장이나 사건 결말 판정은 구현하지 않았다.
- 변경 파일은 Source/RealOrFake/Investigation/ROFInvestigation.{h,cpp}, Office/ROFPlayerController.{h,cpp}, RealOrFake.Build.cs, Config/DefaultGame.ini, Content/Investigation/Boxing2014.json, Content/Investigation/Witnesses/, ArtSource/CaseWitnesses/, Docs/ROF_Investigation.md와 이 기록이다. 라이선스·재임포트 원본·시간대 확장 방법은 ROF_Investigation.md에 정리했다.
- UE 5.8.4 Win64 Development Editor 빌드 성공. 첫 DLL 링크는 프로젝트를 연 에디터가 파일을 점유하여 실패했고 정상 종료 후 재빌드했다. 지역 변수명 경고를 오류로 처리한 컴파일도 이름을 정정하고 통과했다. 기존 프로젝트 Blueprint 5개에 컴파일을 실행했다.
- 실제 자동 PIE에서 점포별 관찰 지점에 플레이어를 초기 배치해 NPC 8명과 조사물 10개를 모두 E로 상호작용했다. 첫 질문은 키보드로 선택했다. 접수증 조사 전후의 후속 질문 잠금/해제, 타 NPC의 증언을 요구하는 카페 질문, 중복 재조사, 물증·증언 수첩, Esc/Tab 닫기, UI 중 이동·회피·V 차단, 종료 후 공격, 두 시점에서의 대화가 통과했다. 이전 검증 코드가 맵 전환 직후 이전 World에 키 해제를 보내던 문제는 새 World를 취득하도록 수정했다.
- 실제 복귀 포탈로 사무실 이동 → 사무실 수첩 → 기존 CCTV 영상 재생/일시정지/AI 판정 → 생성된 포탈로 현장 재진입 후 접수증과 질문·증언이 유지됐다. 별도 PIE에서 경비 6마리, 실제 맨손 명중(100→75), 구르기 상태를 확인했다. 8명의 대기 위치·고개 변화를 표본 측정했고 다온 직원이 실제 플레이어 방향으로 회전했다. Saved/CaseFinalChecks.txt, CaseObjectChecks.txt, CaseIdleChecks.txt, CaseCombatChecks.txt와 Case_*.png, Witness_*.png에 기록했다.
- 직접 수동 플레이 전 구간, 배포 패키징 및 노트북 장시간 성능은 미검증이다. 다른 사건·시간대의 실제 콘텐츠 검증은 후속 작업이다. 커밋/푸시는 수행하지 않았다.

## 2026-12-03 — 사무실 사건 분석 보드

- 사무실 중층 복도에 E 키로 여는 사건 분석 보드를 배치했다. 현장에서 수집한 물증 카드와 진술 카드를 한 장씩 골라 대조하면 결과가 사건 수첩에 남는다.
- Boxing2014.json에 카페 주문, 휴대전화 수리, 복싱클럽 출입에 대한 임시 추론 세 건과 각 인물의 후속 질문을 추가했다. 추론 ID를 기존 질문 해금 조건으로 사용한다. 데이터 작성 방법은 ROF_Investigation.md에 기록했다.
- 변경 범위는 L_Office_Prototype, OfficeAnalysis/Board의 보드 에셋과 ArtSource/AnalysisBoard 원본, Investigation 모듈의 ROFAnalysisBoard·ROFFieldAnalysis·ROFInvestigation, Office/ROFPlayerController 및 사건 JSON이다.
- UE 5.8.4 에디터 빌드 성공. 실제 PIE에서 현장 물증 3건과 진술 3건 확보, 복귀 포탈, 보드 E 상호작용, 오조합 거절, 세 추론 등록, 재연결, Esc 닫기, Tab 수첩, 사무실 CCTV 재생·판정, 생성된 포탈 재진입, 카페 직원 후속 답변 획득을 확인했다.
- 검증은 상호작용 지점 근처로 플레이어를 이동시킨 뒤 진행했다. 카드와 질문은 위젯 핸들러로 선택했다. 전체 경로 수동 보행, 실물 마우스 클릭, 통신점·복싱클럽 후속 답변 및 기존 전투 전체 회귀는 별도로 검증하지 않았다. 세 추론은 확정 시나리오 작성 시 교체할 테스트 데이터다.

## 2026-12-03 — 수사 UI 및 자료 열람 경험

- 기존 미커밋 분석 보드와 사건 데이터를 보존하고 C++ Slate/UMG 표시 계층을 개선했다. NPC 대화는 하단 자막과 반투명 그라데이션, 수첩은 종이 질감과 물증·진술·추론 탭, 분석 보드는 코르크 바탕·압정·테이프·선택 카드 사이의 붉은 실로 표현한다. 현장 UI에는 짧은 열기·닫기 전환과 직접 제작한 클릭·종이·실 효과음을 적용했다.
- 10개 물건은 기존 설명·장소·시각을 그대로 읽어온다. 감열지 영수증, 접수증, 신문 지면, 회원·출입 대장, 메모 등으로 표시하고 확대와 원래 크기를 전환한다. 사무실 단말기는 기존 영상 판정 흐름을 사용하며 실제 수집한 물증·진술 목록을 옆에 표시한다.
- 변경 영역은 Investigation/ROFInvestigation, ROFFieldAnalysis, Office/ROFWorkWidget, ROFTerminalPresentationWidgets, ROFPromptWidget, Source/RealOrFake/UI, Config/DefaultGame.ini다. Content/Slate/CaseFonts에 5개 공식 폰트와 원문 OFL·출처, CaseSurfaces에 직접 만든 타일 질감을 보관한다. 효과음은 ArtSource/CaseAudio와 Content/RealOrFake/CaseAudio에 있다. 나눔손글씨 펜에 없는 가운뎃점 등은 Pretendard로 대체한다.
- UE 5.8.4 Development Editor 빌드 통과. 1366×768 실제 PIE에서 8명·조사물 10개 존재 및 10개 조사 화면 열기, 현장 물증·증언 수집, 사무실 복귀, 오조합 처리·세 추론 기록·중복 방지, 수첩, CCTV 재생·판정, 포탈 재진입 및 카페 후속 답변을 확인했다. Windows 마우스 입력으로 대화 질문, 문서 확대, 물증·진술 카드, 연결 버튼, 수첩 탭, CCTV 재생을 조작했다. Windows 키 이벤트로 Esc와 키보드 포커스 선택을 확인했다. 별도 PIE에서 V 왕복, 몬스터 6마리, 맨손 피격 100→75 및 Alt 구르기를 확인했다.
- 실제 플레이 화면 전후 비교는 Saved/UIReview/UI_Before_After.png, 각 조사물 캡처는 Saved/UIReview/After/o_*.png, 검증 기록은 PIE.txt·Exhibits.txt·Combat.txt에 보관한다. 이전 화면은 작업 전 보관한 기존 PIE 캡처다. 실제 열린 위젯을 프로젝트 DPI 곡선으로 1366×768·1920×1080·2560×1440에 각각 렌더해 비교했다(Saved/UIReview/DPI_Comparison.png). 고해상도 모니터에서의 수동 플레이, 패키징, 장시간 성능, 스피커 청음은 미검증이다.
- 검증 중 이전에도 존재하던 GameFeatureData 설정 메시지 로그 창이 게임 창을 가려 마우스 입력을 받았다. 해당 에디터 창을 닫고 실제 게임 위젯에 입력이 도달하는 것을 재검증했다. 스크롤·DPI에 따라 실 위치가 어긋난 문제는 같은 Slate 컨테이너에서 카드 배치를 구해 해결했다.

## 2026-12-03 — S-01 창고에 겹친 사무실 인스턴스 제거

- 에디터 로그(CaseUXFinal.log)에서 22:01:10~11 KST에 Actor Factory가 L_Office_Prototype 월드 에셋으로 LevelInstance를 생성하고 22:01:15에 L_Fracture_Test를 저장한 기록을 확인했다. 구체적인 입력 주체는 로그로 판별할 수 없다. Git HEAD 43da2db의 맵 LFS 원본과 대조했을 때 새로 배치된 편집용 액터는 LevelInstance_1 한 개였다. 액터 라벨은 L_Office_Prototype, 위치는 (-2750,-2410,220), 회전은 0, 배율은 1이다.
- Saved/StorageAudit/Before.umap으로 백업하고 상가 맵에서 해당 참조 한 개만 제거했다. 저장 후 재로딩한 편집용 액터 1,798개 모두 Git 기준 목록에 있다. 창고 액터 216개를 보존했다. 전체 상가에 다른 Level Instance/Packed Level Actor는 없었고 인스턴스별 월드 변환까지 펼친 정적 메시 2,430건에서 같은 메시와 변환의 완전 중복은 0건이었다. 사무실 원본 파일의 작업 전후 SHA-256은 동일하다.
- 실제 PIE에서 사무실 CCTV 재생·AI 판정 후 생성된 포탈에 E로 진입했다. 창고 도착 위치 (-3000,-3100,98), 닫힌 문 충돌, E로 개방 후 복도 통과를 확인했다. 던전 PIE 월드의 사무실 단말기와 Level Instance는 0개였다. 동일 카메라 전후 비교와 실제 PIE 캡처·검증 기록은 Saved/StorageAudit에 보관했다.

## 2026-12-04 — 사건 현장 재제작 기준 맵
- 기존 미커밋 맵 원본은 Saved/Reset_20261204/L_Fracture_Test.before.umap으로 백업했다. 상가 맵의 기존 편집 대상 액터 1,798개 중 435개를 보존하고 1,363개를 제거했다. S-01 임시 차단 벽 한 개를 더해 총 436개다. 창고 전용 216개와 복도 전용 192개를 유지했다. 공유 바닥·천장·복도 벽의 연장부는 X=-200에서 잘랐다. 위층 내비게이션을 제거하고 1층 내비게이션 범위를 줄여 재생성했다.
- 몬스터와 수사 대상이 런타임에 스폰되므로 상가 월드 설정에 SuspendFieldPopulation 태그를 적용했다. ROFFractureGameMode와 ROFInvestigation에서 이 태그를 확인하며 ROFCombatHUD는 적이 없는 경우 잔여 경비 수 표시를 생략한다. 사건 JSON, 캐릭터, 사무실 맵과 분석 보드는 이번 작업에서 수정하지 않았다. 훗날 태그를 해제하기 전에 기존 경비 좌표와 사건 배치 좌표를 새 레벨에 맞춰야 한다.
- UE 5.8.4 에디터 빌드 통과. 실제 PIE에서 사무실 CCTV 판정→포탈→기존 창고 스폰, 닫힌 문 충돌, E 개방, 복도 보행, 끝 차단 벽 충돌을 확인했다. 현장 NPC·조사물 및 경비 0, 창고 문 1, 복귀 포탈 1. 저장 후 맵을 다시 열어 보존 대상과 실제 액터 이름을 대조했다. 검사 기록, 액터 명단 및 캡처는 Saved/Reset_20261204에 있다.

## 2026-12-04 — 미제사건 특별수사국 2035 사무실 1차 블록아웃

- 기존 L_Office_Prototype.umap에서 24×20m, 실내 높이 3.5m로 재구성했다. 남쪽 메인 사무실 24×10m, 공용 복도 24×3m, 북쪽 기록실·증거 분석실·포탈실은 각 8×7m다. 입구에서 북쪽을 바라볼 때 왼쪽이 기록실·업무석, 오른쪽이 포탈실이다. 북쪽 세 방은 복도에서 각각 출입한다. 외부 레벨이 없는 남쪽 정문은 닫힌 양개문 블록으로 마감했다.
- 서쪽 업무석에는 기존 단말기, 의자, 책상 및 단말기 소속 시네마틱 앵커를 함께 이전했다. 증거 분석실은 기존 사건 분석 보드를 사용한다. 북동쪽 포탈 위치 및 방향은 단말기 인스턴스의 PortalOffset과 PortalRotation으로 설정한다. 기존 게임 로직과 원본 에셋을 유지했다.
- 변경 파일은 Content/RealOrFake/Maps/L_Office_Prototype.umap, ArtSource/BureauBlockout의 기관·방 표식 PNG 4개, Content/RealOrFake/BureauBlockout의 텍스처·머티리얼 인스턴스 8개 및 이 문서다. 기존 사무실 백업은 Saved/Bureau2035/Office.before.umap이다. L_Fracture_Test 파일 해시는 작업 전후 동일하다.
- UE 5.8.4 실제 PIE에서 메인 스폰, 도보로 세 방 진입, 다섯 공간의 바닥·천장 및 외벽·칸막이 충돌 질의, 기존 분석 보드 E, 업무석 착석·CCTV 재생 및 판정, 정상 기상 후 이동 복구, 강제 퇴장·포탈 생성, S-01 도착 및 사무실 복귀를 확인했다. 탑뷰는 에디터에서 천장만 잠시 숨겨 촬영했다. 캡처 및 테스트 기록은 Saved/Bureau2035에 있다. 신규 NPC·UI·사건 기능과 패키징은 이번 작업 범위에 포함하지 않았다.

## 2026-12-04 — 서쪽 업무석과 주 기관 간판

- 업무석 상판을 180×80cm, 상면 높이를 75cm로 맞췄다. 전용 월넛 무늬와 무광 검정 금속 다리를 적용하고 기존 모니터, 스탠드, 키보드, 마우스, 본체를 활용했다. 마우스 연출 기준점을 실제 마우스와 함께 옮겼다.
- 이전 사무실 마감 작업에서 좌판·등받이 원본 컴포넌트의 가시성을 끄고 별도 외형을 배치했다. 블록아웃 이후 숨겨진 원본만 남았다. 원본을 다시 표시하고 기존 좌판 메시, 등받이, 팔걸이, 중심 기둥, 5발 받침대와 바퀴로 구성했다.
- 기관 간판만 4096×1024 무광 인쇄물로 교체했다. Pretendard SemiBold·Medium으로 한글·영문을 래스터화하고 방패·돋보기 도안을 제작했다. 변경 대상은 사무실 맵, ArtSource/BureauBlockout의 Bureau.png와 T_DeskWalnut.png, Content/RealOrFake/BureauBlockout의 Bureau·MI_Bureau 및 Workstation의 전용 재질 4개와 목재 텍스처 1개다.
- UE 5.8.4 실제 PIE에서 업무석과 간판을 전후 같은 시점으로 촬영했다. E 상호작용, 좌석 카메라 기준점까지 1.7cm 이내 접근, 업무 UI, 정상 기상 및 탐색 복귀, CCTV 재생·일시정지·AI 판정, 포탈실 지정 위치(-800,715,110) 포탈 생성을 확인했다. 기존 1인칭 착석 연출은 캐릭터 본체를 숨기므로 전신 착석 자세는 시각 검증할 수 없다. 사건 현장 맵의 SHA-256은 작업 전후 동일하다. 백업·PIE 캡처·검사 기록은 Saved/WorkstationRefit에 보관했다.

## 2026-12-04 — 사무실 안내판과 양방향 출입문

- 사무실 업무석 키보드의 중심을 모니터에 맞추고 착석한 수사관의 오른쪽에 무광 검정 패드와 마우스를 배치했다. 마우스 시네마틱 기준점도 함께 이동했다.
- 기관, 업무 구역, 기록실, 증거 분석실, 포탈실의 안내판은 160×40×2cm, 중심 높이 269cm로 통일했다. 기존 방패·돋보기 표장과 Pretendard를 사용하며 한글·영문 명칭만 표시한다.
- 기존 유효 개구부를 활용해 업무 구역에 180×220cm 유리 양개문, 기록실에 100×220cm 철문, 증거 분석실에 100×220cm 세로 유리창이 있는 월넛 문, 포탈실에 180×234cm 양개 슬라이딩 문을 설치했다. 단문 옆 고정 패널과 상부 문틀로 기존 개구부를 마감했다.
- 사무실 전용 AROFOfficeDoor는 기존 IROFInteractable과 시야 추적·E 입력을 사용한다. 양면 조작, 250cm 거리, 0.8초 개폐, 경첩 회전 및 좌우 슬라이딩, 이동 중 입력 차단과 닫힘 경로의 폰 감지·재개방을 지원한다. 경첩·슬라이딩 기구음은 이 작업에서 생성했다. 남쪽 외부 정문과 S-01 창고 문의 구현은 기존 상태를 유지한다.
- 변경 파일은 사무실 맵, ROFOfficeDoor.h/.cpp, ArtSource/BureauBlockout의 안내판 PNG 5개와 효과음 WAV 2개, Content/RealOrFake/BureauBlockout의 텍스처·재질 인스턴스 5쌍 및 효과음 2개, 이 문서다. 백업과 실제 PIE 결과물은 Saved/OfficeAccess_20261204에 있다.
- UE 5.8.4 에디터 빌드 성공. 실제 PIE에서 네 문 모두 양면 E 개폐, 입력 연타, 닫힌 문 충돌, 열린 문 보행 통과 및 닫힘 중 캐릭터가 들어올 때 재개방을 검사했다. 업무석 E 착석·정상 기상, CCTV 재생·판정, 포탈실 출입, S-01 도착과 사무실 복귀, 기존 분석 보드 열기·닫기를 확인했다. 화면은 실제 PIE에서 촬영했으며 효과음 청취와 패키지 빌드는 별도 검증하지 않았다.
