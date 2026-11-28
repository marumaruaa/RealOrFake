# REAL OR FAKE 작업 지침

## 작업 시작

- README.md, Docs/DEVELOPMENT_STATUS.md, 관련 Docs/ROF_*.md를 먼저 읽는다. 날짜가 다른 기록은 최신 후속 기록을 우선한다.
- git status, 현재 브랜치, 원격 상태를 확인한다. 사용자 변경을 덮어쓰지 않는다.
- 다른 PC에서 시작할 때 에디터/Blender를 닫고 깨끗한 작업 트리에서 git pull --ff-only, git lfs pull을 실행한다. 변경이 있거나 분기되면 자동 reset/rebase하지 않는다.
- Unreal Engine **5.8.4**, Blender **5.2.3 LTS** 기준. 엔진/플러그인을 임의로 업그레이드하지 않는다.

## 보존할 게임 의도

- 사무실 1인칭 → CCTV 영상 업무/판정 → 균열 포탈 → 던전 3인칭 → 사무실 복귀 흐름을 유지한다.
- UI는 주로 Source/RealOrFake/Office의 C++ UMG이다. Blueprint UI가 없다는 이유로 누락으로 판단하지 않는다.
- 현재 플레이어 외형은 Quinn이다. 미완성 OfficeWomanLite로 임의 교체하지 않는다.
- MH_ROF_OfficeWoman 원본을 보존하고 MetaHuman 조립을 자동 재시도하지 않는다. 메모리 부족으로 중단한 작업이다.
- 기능·디자인·맵·에셋·기획은 요청 범위에서만 변경한다. 원본 템플릿, 기존 문서, 백업을 임의 삭제하지 않는다.
- Scripts/create_fracture_test.py는 최초 생성용이다. 이미 존재하는 맵에 재실행하지 않는다.

## 파일/검증

- Source, Config, Content 전체(외부 액터/오브젝트 포함), ArtSource, Docs, Scripts, .uproject를 보존한다.
- .uasset/.umap/.blend 및 대형 리소스는 LFS로 관리한다. Content/__ExternalActors__, Content/__ExternalObjects__는 필수 데이터이다.
- 에셋 수정 전 별도 백업을 만들고 에디터에서 저장/종료한 후 커밋한다. .uasset/.umap/.blend 충돌을 텍스트 병합하거나 한쪽으로 무조건 덮어쓰지 않는다.
- 절대 사용자 경로를 새로 넣지 않는다. 영상은 Content/Movies 및 ./Movies/... 경로, Blender는 // 상대 경로를 사용한다.
- GitHub는 Private 유지. 인증 토큰, .env, 로컬 Codex/Blender 설정, Saved 로그·캐시는 커밋하지 않는다. 과거 커밋도 검사한다.
- Clone 후 Scripts/Initialize-Git.ps1로 LFS 및 토큰 차단 훅을 설치한다. AndroidFileServer는 현재 Win64 작업에서 비활성화하고 SecurityToken은 빈 값 유지. 줄을 삭제하면 UE가 토큰을 다시 생성하므로 삭제하지 않는다. Android 지원은 별도 요청/로컬 인증 설정 후 진행한다.
- LFS 추가 과금 예산을 늘리거나 유료 서비스를 활성화하지 않는다. force push 및 기존 원격 이력 재작성 금지.
- C++ 변경 검증: Scripts/Build-Editor.ps1 -EngineRoot <UE5.8.4 경로>. 복원 검사: Scripts/audit_unreal_restore.py와 audit_blender_paths.py(README 참고).
- 빌드/파일 해시/에셋 로드 성공을 PIE 또는 패키징 성공으로 표현하지 않는다. 수행한 검증과 미검증 항목을 구분한다.
- 종료 전 Docs/DEVELOPMENT_STATUS.md에 변경 의도, 파일, 검증, 남은 작업을 갱신한다. 커밋·Push 후 원격 HEAD 일치 확인.
