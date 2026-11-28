# GitHub 이전 및 복원 검증 기록

기준일: 2026-11-28 (Asia/Seoul). 대상: UE 5.8.4 / REAL OR FAKE.

## 원본 보존

- 변경 전 전체 백업: 데스크탑 프로젝트 폴더와 나란한 `RealOrFake_Backups/BeforeGitHub_20261128/Project`.
- 백업 상위 `manifest.csv`에는 1,797개 파일의 원본/사본 SHA-256, 크기, 상대 경로가 있다. 총 **5,063,305,462 bytes (4.72 GiB)**, 해시 불일치 **0**.
- `.git`, Saved의 Backups/자동 저장/검증 자료, Binaries, Intermediate, DerivedDataCache, .vs, Blender .blend1까지 포함한다. 파일을 삭제하지 않았다.
- 복구 시 에디터를 종료하고 현재 작업도 별도로 보존한 후 필요한 파일만 백업에서 복사한다. 이전 .git 전체를 최신 원격에 덮어쓰거나 백업의 인증 설정을 업로드하지 않는다.

## 업로드 범위와 제외

- 기존 추적 파일 718개: C++ 74개, Config 5개, Content 561개, ArtSource의 원본/라이선스, Docs 10개, Scripts 등.
- Content의 맵 외부 액터/오브젝트 및 맵 Backups를 포함한다. UI는 C++ UMG와 머티리얼/Blueprint로 구성되어 있으며 모두 보존한다.
- 제외: Binaries, Intermediate, DerivedDataCache, Saved, .vs, .sln/.slnx, Blender 자동 백업, Python 캐시, 로컬 인증/개인 설정. 제외 파일도 원본 및 별도 전체 백업에 남아 있다.
- 로컬 프로젝트 Plugins 폴더 없음. .uproject의 플러그인 7개는 엔진 설치에 의존한다. ModelContextProtocol 및 AllToolsets는 NoRedist 표시가 있어 엔진 바이너리/소스를 저장소에 복사하지 않았다. 동일 UE 설치가 노트북의 필수 조건이다.

## 실제 수정

- .gitignore/.gitattributes 보완, README/AGENTS/개발 현황/MCP 설치 문서와 검사 스크립트 추가.
- Config/DefaultEngine.ini의 AndroidFileServer를 비활성화하고 `SecurityToken=` 빈 값을 명시했다. Win64 게임 기능은 그대로다. 토큰 줄을 삭제하면 UE가 다시 생성하므로 빈 값을 유지한다. Android 개발은 별도 요청 시 로컬 인증 설정과 함께 진행한다.
- Blender의 이미지 참조 1개를 `//ThirdParty/suits01/clothes/toigo_female_suit/MHSuitsFem-diff.png` 상대 경로로 변환. 같은 텍스처이며 모델/의상/재질 디자인 변경 없음. .blend1은 덮어쓰지 않았다.
- 기존 첫 로컬 커밋은 원격 연결 전에 정리했고 원래 인증값은 제거했다. 그러나 검사 실행 중 UE가 새 Android 개발 토큰을 자동 생성하여 최초 게시 커밋 `efecc79`에 들어간 것을 후속 검사에서 발견했다. 이 값은 이번 작업에서 새로 생성됐고 Android 앱 빌드/배포에 사용하지 않았다. 후속 커밋에서 파일 서버 비활성화/빈 토큰 처리 및 재커밋 차단 훅을 추가했다.
- 사용자의 force push 금지에 따라 이미 게시된 이력은 덮어쓰지 않는다. 따라서 최초 비공개 커밋에는 **배포되지 않은 이전 자동 생성값이 남는다**. 이를 Git 이력에서 물리적으로 제거하려면 별도의 이력 정리 승인이 필요하다. 모든 과거 커밋이 완전히 무인증값이라고 주장하지 않는다. 원래 Git 이력은 전체 로컬 백업에도 보존된다.

## 경로/보안 검사

- 코드/설정/제작 스크립트의 외부 절대 경로 및 인증 패턴 검사.
- Blender를 실제 background 모드로 열어 외부 이미지/라이브러리 의존성을 조회했다. 텍스처 1개 외 라이브러리 참조는 없으며 상대 경로 수정 후 재검사한다.
- Unreal을 통해 File Media Source의 실제 FilePath=`./Movies/case_001.mp4`, validate=true를 확인했다. 바이너리에 남은 파일 URL 태그 문자열과 실제 재생 경로를 구분했다.
- 일부 Epic 템플릿 애니메이션/텍스처에는 원 제작자의 FBX/TGA 등 재임포트 경로가 남아 있다. 이미 임포트된 .uasset의 실행에는 이 원본 경로가 필요하지 않으며 임의로 템플릿 바이너리를 수정하지 않았다. 재임포트 원본은 이 프로젝트에 없는 공급자 제작 자료다.
- 로컬 MCP 세션 ID가 있는 Saved/ROFMcp.ps1 및 사용자 Codex/Blender 인증 설정은 업로드하지 않는다. 공유 문서에는 인증값을 넣지 않는다.
- 자동 패턴 검사가 모든 종류의 개인정보 부재를 증명하는 것은 아니다. 기존 게임 콘텐츠는 사용자 요청대로 비공개 저장소에만 보존한다.

## 용량/비용 사전 확인

- 최종 추적 파일 **728개**, 실제 프로젝트 자료 약 **372.9 MB (355.6 MiB)**. Windows Clone의 텍스트 줄바꿈 변환으로 디스크 크기는 수백 KB 차이 날 수 있다.
- LFS 추적 파일 **587개**, 중복 제거 객체 **586개**, **361,077,447 bytes (344.35 MiB / 0.336 GiB)**. 가장 큰 단일 파일은 MH_ROF_OfficeWoman.uasset 약 109.44 MiB.
- 초기 LFS 업로드는 저장량 약 0.336 GiB, 원격 검증 Clone과 노트북 첫 Clone 합계 다운로드 약 0.673 GiB 예상. 일반 Git 팩과 전송 프로토콜 오버헤드는 별도이다.
- 계정 Billing에서 GitHub Free, LFS 저장/다운로드 **0 GB used / 10 GB included**를 직접 확인했다. Budgets에서 Git LFS **$0.00 / $0.00**, Usage blocked(유료 초과 사용 차단)도 확인했다. 예산/결제 설정 변경 없음.
- 이번 초기 업로드/복원/노트북 최초 Clone의 예상 추가 비용 **$0**. 새 LFS 버전이 누적되므로 이후 작업량은 별도 관리한다.
- 출처: https://docs.github.com/en/billing/concepts/product-billing/git-lfs 및 본인 GitHub Billing 화면(2026-11-28 확인).

## 검증 진행

- 원본 백업 해시 대조: 통과.
- 원본 프로젝트의 주요 맵/Blueprint/Case/UI/Quinn 10개 및 영상 소스: 읽기 전용 로드 성공, 감사 JSON 오류 0.
- 제한된 실행 환경의 첫 Unreal 실행은 DDC 쓰기 권한 부족으로 실패하여 사용자 엔진 환경에서 재실행했다. 감사 JSON은 오류 0이지만 commandlet 전체는 기존 `GameFeatureData`의 PrimaryAssetTypesToScan 항목 누락 오류 2건으로 종료 코드 1이었다. 이 업로드 작업에서 게임 설정을 바꾸지 않았으며 전체 무오류 실행으로 간주하지 않는다.
- 아직 노트북 자체에서 PIE/영상/음향/GPU 검증을 수행한 것은 아니다.

## 최종 검증

- 저장소 https://github.com/marumaruaa/RealOrFake 의 웹 화면에서 **Private**, main 및 최초 커밋 `efecc79`를 직접 확인. GitHub Desktop의 push complete 확인.
- 로컬 복제 경로: 프로젝트와 나란한 `RealOrFake_RestoreValidation/LocalClone_20261128`. Git 객체 하드링크 없이 복제, LFS fsck 통과, 587개 LFS 파일 SHA-256 불일치 0.
- 이 사본에서 Binaries/Intermediate 없이 RealOrFakeEditor Win64 Development 신규 빌드: **Succeeded**, 89.74초. 엔진 5.8.4 / MSVC 14.50.35717 / Windows SDK 10.0.26100.0.
- 복제 사본의 주요 에셋 10개 로드 및 영상 상대 경로 검사 통과. GameFeatureData 관련 기존 엔진 초기화 오류는 동일하게 재현되어 commandlet 종료 코드 1. PIE/패키징 성공으로 해석하지 않는다.
- 복제 사본에서 Blender 텍스처가 사본 내부 상대 경로로 존재함을 확인. 외부 라이브러리 의존성 없음.
- **GitHub 직접 Clone** 경로: `RealOrFake_RestoreValidation/GitHubClone_20261128`. 인증된 HTTPS Clone 성공, LFS fsck 통과, 587개 실제 LFS 파일 SHA-256 불일치 0, 초기 커밋의 726개 파일 복원/작업 트리 깨끗함 확인. 후속 보안 훅/문서 커밋은 일반 fast-forward Pull로 반영한다.
- 최초 원격 Clone에서 일반 Git pack **3,780,358 bytes**, LFS 고유 객체 **361,077,447 bytes**. 합계 약 **364.9 MB (348.0 MiB)**이며 전송 프로토콜 오버헤드 및 후속 소규모 문서 커밋은 별도다.
- 토큰 차단 훅: 격리된 임시 Git index에 넣은 가짜 토큰은 거부, 빈 토큰 설정은 허용. LFS 훅 유지. 최종 설정으로 Unreal 재실행 후 DefaultEngine.ini SHA-256 불변 확인.
- 원본과 비교한 기존 Source/Content 파일은 모두 동일. 기존 ArtSource에서는 Blender 상대 경로 수정 1개, Config에서는 Android 개발 서버/토큰 설정만 변경. 기존 문서·엔진 버전·맵·Blueprint·게임 C++는 유지.

## 남은 작업

1. 노트북에 동일 엔진/VS/Blender/MCP 설치, Clone 후 Initialize-Git.ps1 실행, 실제 PIE 및 영상/음향 확인.
2. GameFeatureData Asset Manager 등록 오류의 필요성/원인을 별도 작업에서 검토. 이번 업로드에서는 게임 설정을 임의 변경하지 않았다.
3. 최초 비공개 커밋에 남은 미사용 자동 생성 Android 토큰 문자열을 이력에서도 완전히 없애려면 사용자와 별도로 이력 정리 방식을 합의해야 한다. 현재는 서버 비활성화/빈 토큰/재커밋 차단으로 재사용을 방지했고 강제 Push는 하지 않았다.
4. GitHub는 원본의 단일 사본을 대신하지 않는다. 별도 전체 백업은 보관하고, 노트북에서도 필요시 별도 백업한다. 이 검증 폴더들은 개발용 주 작업 폴더가 아니다.
