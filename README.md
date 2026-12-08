# Techlab4_Week01_Team3 — 벽돌깨기 (DirectX 11)

> 크래프톤 정글 게임테크랩 4기 · 1주차 (2026-08-31 ~ 2026-09-03) · 3팀
> 원본 저장소 `bigeaglesman/techlab4_week01_team3`를 커밋 이력째 복사(하드 포크)한 저장소입니다.

## 개요

엔진 없이 Win32와 Direct3D 11로 처음부터 만든 벽돌깨기 게임입니다.
화면은 상태 기계로 나누고, 렌더러·입력·오디오·텍스트·파티클을 직접 구현했습니다.

## 팀

`Seokwon Park`(박석원), `youngho`, `조혁`, `mooyung`, `bigeaglesman`

## 주요 기능

- 상태 기계: 메인 메뉴 → 플레이 → 게임 오버 / 크레딧
- 벽돌 맵, 공, 바(플레이어), 목숨, 보스
- 플레이어마다 공 색을 달리해 누구의 공인지 구분하고 승자를 가림
- 텍스처 매핑, 폰트 텍스트, 파티클, 배경·타이틀 렌더링
- 효과음과 BGM

## 내가 맡은 부분

- **입력**: `FInput` — `WndProc` 메시지로 키보드·마우스 상태를 프레임 단위로 추적
- **플레이어**: `Player` 클래스와 조작, 상수 버퍼 구조 변경
- **렌더링**: 텍스처 매핑, 배경·타이틀 렌더링, 벽돌 체력에 따른 텍스처 변경
- **게임 규칙**: 목숨, 승자 결정, 공 색으로 소유자 구분, 타이틀 메뉴 선택
- **오디오·파티클**: 오디오 시스템, 효과음·BGM, 파티클 시스템
- **정리**: 텍스처 소유권을 `PlayState`에서 `GameManager`로 이동, 텍스처·샘플러 해제 누락(메모리 누수) 수정, 빌드 후 DLL 복사

## 구조

```mermaid
stateDiagram-v2
    [*] --> MainMenuState
    MainMenuState --> PlayState: 게임 시작
    MainMenuState --> CreditState: 크레딧
    CreditState --> MainMenuState
    PlayState --> GameOverState: 목숨 소진 / 승패 결정
    GameOverState --> MainMenuState
```

```mermaid
flowchart LR
    Main["WinMain / FGame"] --> GM[GameManager]
    GM --> State["IGameState<br/>Menu · Play · GameOver · Credit"]
    State --> Obj["UPrimitive<br/>UBall · UBrick · Bar · Player"]
    GM --> R["URenderer (D3D11)"]
    GM --> In[FInput]
    GM --> Au[AudioSystem]
    GM --> Tx["FontManager / FTextRenderer"]
    GM --> Pt[ParticleSystem]
```

## 빌드 및 실행

1. Visual Studio 2022에서 `techlab4.sln`을 엽니다.
2. `x64` 구성으로 빌드하고 실행합니다.

## 저장소 이력

다음: [Week02](https://github.com/Seokwon-Park/Techlab4_Week02_Team10) — 2주차부터는 엔진을 새로 만듭니다.

---

## 협업 규칙 (당시 팀 규약)


<img width="512" height="384" alt="20260831_173430_1024" src="https://github.com/user-attachments/assets/178345ef-8ae4-41c1-9b50-71e40a4c6b9d" />


### 1. 브랜치 구조 및 역할

### main
- 실제 최종 빌드 및 배포가 이루어지는 프로덕션 브랜치입니다.
- 직접적인 커밋은 금지하며, development 브랜치에서 충분한 검증을 마친 후 병합(Merge)합니다.
- 항상 즉시 빌드 및 실행이 가능한 안정적인 상태를 유지합니다.

### development
- 모든 개발 및 수정 사항이 통합되는 중심 브랜치입니다.
- 작업 브랜치(feat, fix 등)는 이 브랜치에서 분기하고, 작업 완료 후 PR을 통해 이 브랜치로 병합합니다.
### 작업 브랜치 (feat, fix, refactor, chore)
- 단위 작업(기능 추가, 버그 수정 등)을 위해 일시적으로 생성하는 브랜치입니다.
- development 브랜치로부터 생성되며, 작업 완료 및 PR 병합 후 삭제합니다.

### 2. 브랜치 명명 규칙 (Branch Naming Convention)
- 작업 브랜치는 생성 전 반드시 GitHub 이슈를 먼저 등록한 뒤, 해당 이슈 번호를 포함하여 명명합니다.
- 네이밍 형식: <타입>/#<이슈번호>-<간략한작업내용>
- 브랜치 예시:
  - 기능 개발: feat/#12-login-ui
  - 버그 수정: fix/#23-network-disconnect
  - 코드 개선: refactor/#30-player-controller
  - 환경 설정: chore/#5-project-setup
### 3. Git 커밋 컨벤션 (Conventional Commits 기반)
- 커밋 메시지는 제목, 본문, 바닥글 (Footer) 형태로 작성하며, 본문과 바닥글은 선택 사항입니다.
```
<타입>[적용 범위(선택)]: <제목>

[본문(선택)]

[바닥글(선택)]
```
- Feat: 새로운 기능 추가
- Fix: 버그 수정
- Refactor: 프로덕션 코드 리팩터링 (기능 변화 없음)
- Style: 코드 포맷팅, 세미콜론 누락 등 (비즈니스 로직 변화 없음)
- Docs: 문서 수정 (README, 주석 등)
- Test: 테스트 코드 추가 또는 수정
- Chore: 빌드 설정, 패키지 매니저 관리 등 기타 변경사항

### 작성 규칙
- 제목은 50자 이내의 명령조(동사 원형)로 작성합니다.
- 제목 끝에 마침표(.)를 찍지 않습니다.
- 본문에는 '무엇을', '왜' 변경했는지를 상세히 작성합니다.

### 4. 풀 리퀘스트(Pull Request) 템플릿
- ~~저장소의 .github/PULL_REQUEST_TEMPLATE.md 파일로 저장하여 사용합니다.~~
```
### 📌 개요
- 작업 목적 및 변경 사항을 간략히 요약합니다.

### 🔗 관련 이슈
- Closes #이슈번호

### 🛠 주요 변경 사항
- 주요 로직 변경점 1
- 주요 로직 변경점 2

### 📸 스크린샷 / 실행 결과 (선택)
- UI 변경 또는 기능 동작을 확인할 수 있는 이미지/GIF

### 🧪 테스트 방법
- [ ] 테스트 케이스 1 통과 여부
- [ ] 테스트 케이스 2 통과 여부

### 💬 리뷰어에게
- 특별히 확인을 요청하는 부분이나 고려해야 할 사항을 기재합니다.
```
### 5. 이슈(Issue) 템플릿
- ~~용도에 맞게 분리하여 .github/ISSUE_TEMPLATE/ 디렉터리 내에 생성합니다.~~
1. 기능 제안 (.github/ISSUE_TEMPLATE/feature_request.md)
```
---
name: Feature Request
about: 새로운 기능 제안
title: '[FEAT] '
labels: enhancement
---

### 🚀 기능 설명
- 제안하려는 기능에 대해 명확하고 간결하게 설명합니다.

### 🎯 목표 및 필요성
- 이 기능이 왜 필요한지와 기대 효과를 작성합니다.

### 📋 세부 작업 항목 (To-Do)
- [ ] 구현 작업 1
- [ ] 구현 작업 2
- [ ] 테스트 작성

### 💡 대안 및 기타 고려사항
- 고려했던 다른 대안이나 추가 참고 자료를 작성합니다.
```
2. 버그 리포트 (.github/ISSUE_TEMPLATE/bug_report.md)

```
---
name: Bug Report
about: 버그 제보
title: '[FIX] '
labels: bug
---

### 🐛 버그 설명
- 발생한 버그에 대해 간략히 설명합니다.

### 🔁 재현 단계
1. '...' 페이지로 이동
2. '....' 버튼 클릭
3. '....' 에러 발생 확인

### 🖥 예상 동작 vs 실제 동작
- **예상 동작**: 정상 동작 설명
- **실제 동작**: 실제 발생한 오류 상태 설명

### 📋 환경 정보
- OS: 
- 브라우저/플랫폼 버전: 
- 관련 로그/스크린샷:
```
