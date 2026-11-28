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
