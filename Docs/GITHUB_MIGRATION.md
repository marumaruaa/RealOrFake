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
- Config/DefaultEngine.ini의 AndroidFileServer SecurityToken 한 줄 제거. 원본은 로컬 백업과 기존 Saved 사용자 설정으로 보존하며 공유하지 않는다. Android 개발 시 인증 토큰은 해당 PC에서 별도 설정한다.
- Blender의 이미지 참조 1개를 `//ThirdParty/suits01/clothes/toigo_female_suit/MHSuitsFem-diff.png` 상대 경로로 변환. 같은 텍스처이며 모델/의상/재질 디자인 변경 없음. .blend1은 덮어쓰지 않았다.
- 기존 첫 커밋은 아직 원격이 없는 상태였다. 토큰을 과거 이력에도 남기지 않기 위해 업로드 전 로컬 최초 커밋을 정리한다. 이전 Git 이력은 전체 백업에 보존된다. force push는 사용하지 않는다.

## 경로/보안 검사

- 코드/설정/제작 스크립트의 외부 절대 경로 및 인증 패턴 검사.
- Blender를 실제 background 모드로 열어 외부 이미지/라이브러리 의존성을 조회했다. 텍스처 1개 외 라이브러리 참조는 없으며 상대 경로 수정 후 재검사한다.
- Unreal을 통해 File Media Source의 실제 FilePath=`./Movies/case_001.mp4`, validate=true를 확인했다. 바이너리에 남은 파일 URL 태그 문자열과 실제 재생 경로를 구분했다.
- 일부 Epic 템플릿 애니메이션/텍스처에는 원 제작자의 FBX/TGA 등 재임포트 경로가 남아 있다. 이미 임포트된 .uasset의 실행에는 이 원본 경로가 필요하지 않으며 임의로 템플릿 바이너리를 수정하지 않았다. 재임포트 원본은 이 프로젝트에 없는 공급자 제작 자료다.
- 로컬 MCP 세션 ID가 있는 Saved/ROFMcp.ps1 및 사용자 Codex/Blender 인증 설정은 업로드하지 않는다. 공유 문서에는 인증값을 넣지 않는다.
- 자동 패턴 검사가 모든 종류의 개인정보 부재를 증명하는 것은 아니다. 기존 게임 콘텐츠는 사용자 요청대로 비공개 저장소에만 보존한다.

## 용량/비용 사전 확인

- 문서 마감 전 추적 자료 약 **372.9 MB (355.6 MiB)**.
- LFS 추적 파일 **587개**, 중복 제거 객체 **586개**, **361,077,447 bytes (344.35 MiB / 0.336 GiB)**. 가장 큰 단일 파일은 MH_ROF_OfficeWoman.uasset 약 109.44 MiB.
- 초기 LFS 업로드는 저장량 약 0.336 GiB, 원격 검증 Clone과 노트북 첫 Clone 합계 다운로드 약 0.673 GiB 예상. 일반 Git 팩과 전송 프로토콜 오버헤드는 별도이다.
- 계정 Billing에서 GitHub Free, LFS 저장/다운로드 **0 GB used / 10 GB included**를 직접 확인했다. Budgets에서 Git LFS **$0.00 / $0.00**, Usage blocked(유료 초과 사용 차단)도 확인했다. 예산/결제 설정 변경 없음.
- 이번 초기 업로드/복원/노트북 최초 Clone의 예상 추가 비용 **$0**. 새 LFS 버전이 누적되므로 이후 작업량은 별도 관리한다.
- 출처: https://docs.github.com/en/billing/concepts/product-billing/git-lfs 및 본인 GitHub Billing 화면(2026-11-28 확인).

## 검증 진행

- 원본 백업 해시 대조: 통과.
- 원본 프로젝트의 주요 맵/Blueprint/Case/UI/Quinn 10개 및 영상 소스: 읽기 전용 로드 성공, 감사 JSON 오류 0.
- 제한된 실행 환경의 첫 Unreal 실행은 DDC 쓰기 권한 부족으로 실패하여 사용자 엔진 환경에서 재실행했다. 에셋 검사는 성공했으나 commandlet 전체 종료 코드와 엔진 경고는 별도 확인 대상이다.
- 원격 게시, 복제 해시 및 신규 빌드 결과는 아래 최종 검증 항목에 추가한다. 아직 노트북 자체에서 PIE/영상/음향/GPU 검증을 수행한 것은 아니다.
