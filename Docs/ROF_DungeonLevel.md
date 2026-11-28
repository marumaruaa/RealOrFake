# 2층 던전 블록아웃 작업 기록

대상: /Game/RealOrFake/Maps/L_Fracture_Test
날짜: 2026-11-07
상태: 맵 저장 완료, 주요 동선 PIE 검증 완료, 보조 계단 하행 및 포탈 왕복 검증 미완료.

## 백업과 변경 범위

- 에디터 백업: /Game/RealOrFake/Maps/Backups/L_Fracture_Test_PreDungeon_20261107
- 원본 파일 백업: Saved/Backups/Dungeon_20261107/L_Fracture_Test.umap
- 원본 SHA256: EC46D1F9F9BA29A08CFDBA77ED0C87C19309102E1D737EE1B48CF6446E34E1FB
- 비교 기준: Saved/Backups/Dungeon_20261107/Baseline.json
- 최종 비교에서 기존 Source/Content/Config 파일 중 변경된 파일은 대상 L_Fracture_Test.umap 하나다. 사무실, C++/Blueprint, 영상, 템플릿 및 설정은 변경하지 않았다.
- 새 전용 머티리얼 인스턴스 4개와 문서/검사용 Saved 파일을 추가했다.

복원이 필요하면 Unreal Editor를 종료하고 원본 파일 백업을 Content/RealOrFake/Maps/L_Fracture_Test.umap에 복사한 뒤 에디터를 다시 연다. 현재 던전 맵을 먼저 별도로 보관해야 한다. 이번 작업에서 복원은 실행하지 않았다.

## 공간 구조

전체 외곽 안전 바닥/경계는 약 80×80m. 실제 보행 공간은 방과 복도로 분절되어 있다. 단위는 Unreal cm, +Y 방향이 도면의 북쪽이다.

1층:
- 남서쪽 도착 구역: 약 12×12m. PlayerStart (-3000,-3100,100), 기존 복귀 포탈 (-3300,-3300,115). 원래 액터를 보존하고 위치만 이동했다.
- 중앙 홀: 약 20×20m, 높은 천장과 기둥, 기울어진 중앙 구조물. 상층 회랑에서 내려다볼 수 있다.
- 서쪽: T자 분기, 작은 방과 단서 공간, 순환 복도. 보조 계단 주변의 우회 공간은 PIE 확인 후 확장했다.
- 동쪽: 약 20×14m 및 20×16m 전투실, 연결 복도와 주변 기둥.
- 일반 실내 천장 높이는 약 4.5m. 일부는 상층 바닥이 천장을 겸한다.

2층:
- 바닥 높이 +500cm. 중앙 홀 주변 약 4m 폭 회랑과 난간.
- 서쪽 미로, 순환 통로, 막다른 단서 공간. 회랑과 미로 사이 서쪽 연결부를 추가했다.
- 북쪽 보스룸: X -1400~1400, Y 1000~3800, 바닥 Z 500. 약 28×28m, 높이 약 10m. 중앙 전투 공간은 비워두고 기둥/균열 소품은 외곽에 배치했다.
- 주 입구는 (0,1000,500) 부근의 큰 문틀 형태다.

계단:
- 주 계단: X 중심 1200, Y -3600~-2400.
- 보조 계단: X 중심 -2400, Y -400~800.
- 각각 폭 400cm, 25개 단, 단높이 20cm, 디딤판 48cm, 총 상승 500cm.
- 주 계단은 실제 캐릭터 보행으로 상층 도달을 확인했다. 보조 계단 하행은 미검증이다.

도면: DungeonLayoutFinal.svg. 초기 DungeonLayout.svg보다 최종 도면을 우선 참조한다. 도면은 개념 배치이며 실제 충돌 지오메트리를 대신하지 않는다.

## 에셋과 액터

- 엔진 /Engine/BasicShapes/Cube를 바닥·벽·계단·난간·기둥·천장·문틀에 사용했다. 원본 메시는 수정하지 않았다.
- /Game/LevelPrototyping/Materials/M_FlatCol을 부모로 MI_DungeonStone, MI_DungeonFloor, MI_DungeonMetal, MI_DungeonRust를 /Game/RealOrFake/Dungeon/Materials에 생성했다. 색/거칠기 기반 블록아웃 재질이며 사실적인 석재 텍스처는 아니다.
- 기존 M_PortalGlow를 균열 소품과 경로 표시 띠에 재사용했다.
- 35개 PointLight, 약한 ExponentialHeightFog, 던전 전용 PostProcessVolume을 배치했다. 노출 보정 -1.4, 비네트 0.25. 사무실에는 적용되지 않는다.
- 액터는 Dungeon 하위 F1/F2/Stairs/Boss/Lighting/Markers 등 폴더로 분류했다.
- 기존 WorldSettings, PlayerStart_0, ROFPortal_0 및 게임 연결 액터는 보존했다. 기존 단순 아레나 지오메트리/조명은 백업 후 새 구조로 교체했다.
- ArrivalPoint, ArrivalCameraAnchor, BossSpawnPoint, BossPlayerEntry, BossCameraAnchor 및 전투/단서 마커 5개를 TargetPoint로 추가했다. 시네마틱이나 몬스터는 생성하지 않았다.
- 공간 왜곡은 기울어진 구조물과 공중 균열 블록으로 표현했다. 새 Niagara 먼지나 동적 왜곡 효과는 추가하지 않았다.

## 실제 검증

Saved/rof_dungeon_walk.py는 PIE의 실제 캐릭터에 AddMovementInput을 전달한다. 경유 지점 사이에서 캐릭터를 순간이동시키지 않으며 CharacterMovement의 충돌/계단 처리를 사용한다. 테스트 재시작 준비 때의 위치 초기화는 별개다. 이는 손으로 모든 구간을 플레이한 테스트가 아니라 엔진 보행 입력을 이용한 자동 PIE 경로 검사다.

최종 Saved/DungeonWalkResults.json에는 48개 중 46개 경유 지점 성공이 기록되어 있다:
- 정상 맵 로드 및 3인칭 캐릭터 생성: 확인.
- 도착 → 중앙 홀 → 좌측 순환 미로 → 중앙 홀 복귀: 통과.
- 우측 전투실 2개 및 연결 복도: 통과.
- 주 계단 상승: 통과. 캐릭터 중심 Z 약 598cm로 2층 도달.
- 2층 회랑 → 보스룸 입장/중앙/복귀: 통과.
- 서쪽 연결부 → 2층 미로 순환 → 회랑 방향 복귀: 통과.
- 보조 계단 상단 경유 및 하행: 완료 기록 없음.
- 통과한 구간에서 바닥 아래 낙하 없음. 전체 경계의 점프/낙하 악용 가능성을 전수 검증한 것은 아님.
- MCP trace_world로 도착 구역 벽(90cm 지점), 도착 바닥(200cm 아래), 보스룸 바닥(200cm 아래) 충돌 확인.
- 저장 도구 save_assets 성공. 이후 로컬 에디터 로그에 Map Check 0 Error / 0 Warning 기록이 있으나 전체 플레이 성공을 의미하지는 않는다.

최종 검사 중 캐릭터 참조가 없어져 `ROFThirdPersonCharacter: Internal Error - ObjectInstance is null!`로 종료되었다. 이 오류만으로 맵 충돌 결함이라고 단정할 수 없으며, 보조 계단에서 실패했다고 표시하지도 않는다. 남은 두 지점은 재검사가 필요하다.

리디자인 후 사무실 포탈 → 던전 실제 도착, 복귀 포탈 → 사무실, 컴퓨터/영상/CASE 001 회귀 테스트는 미완료다. 기존 코드와 사무실 파일이 동일하다는 사실로 실제 회귀 테스트를 대체하지 않았다.

## 도구 오류 및 남은 작업

- 포탈 속성 조회 시 존재하지 않는 officeMap/fractureMap 이름으로 조회하여 오류가 났다. 실제 C++ 속성은 Destination이다. 이 호출은 조회였고 게임 데이터 변경은 없었다.
- MCP write_file은 SVG 확장자를 지원하지 않아 도면은 로컬 파일 편집으로 작성했다.
- 최초 검사 스크립트의 unreal.is_valid 호출은 해당 Python 환경에 없어 제거한 뒤 재실행했다.
- 마지막 MCP 읽기 호출은 사용량 한도로 자동 승인 검토가 완료되지 않아 실행되지 않았다. 이후 현재 세션에서 Unreal MCP 도구가 제공되지 않아 에디터 의존 검증을 진행하지 못했다. 다른 경로로 승인 검토를 우회하지 않았다.

MCP 복구 후 우선 작업:
1. 보조 계단 상단에서 실제 보행으로 하행하고 1층 미로/중앙 홀로 복귀 확인.
2. 사무실 CASE 001 포탈 진입, 새 PlayerStart 도착, 복귀 장치 E 입력 및 사무실 1인칭 복원 확인.
3. 컴퓨터 시네마틱/MP4/판정 회귀 검사.
4. 모든 숨은 방, 난간 점프, 외곽 경계 및 다양한 카메라 각도 확인.
5. NavMesh 생성과 실제 AI 추적, 전투 밸런스, 성능/조명 최적화, 석재 디테일 및 먼지 VFX는 후속 단계.

## 향후 배치 추천

- 중앙 일반 몬스터 2~4마리: Encounter_Central (-350,-600,0) 주변. 중앙 구조물과 네 기둥 주변에 회피 공간 확보.
- 전투실 A: Encounter_RightA (2600,-1000,0), 일반 적 그룹.
- 전투실 B: Encounter_Elite (2600,1000,0), 엘리트 1마리 및 보조 적.
- 보스: BossSpawnPoint (0,3100,500), 플레이어는 BossPlayerEntry (0,1200,500).
- 단서: Clue_LeftHidden (-3200,1100,0), Clue_UpperHidden (-3100,3300,500). 실제 배치 전 해당 방의 개별 접근/카메라 검사 필요.
