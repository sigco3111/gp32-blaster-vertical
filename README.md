# GP32 Blaster — GP32 Vertical Shooting Game

> 2000년대 초반 휴대용 게임기 **GP32**(게임파크/삼성전자)용으로 작성한 수직 스크롤 슈팅 게임입니다.
> 본 저장소는 비영리 개인 프로젝트로, **본인이 직접 작성한 소스 코드와 게임 리소스만** 포함합니다.

## 스크린샷

게임 리소스는 `win32/GPMM/escthis/` 폴더에 들어 있습니다. (BMP 이미지, SEF 사운드, PAL 팔레트)

- 타이틀: `win32/GPMM/escthis/title.bmp`
- 인트로 시퀀스: `win32/GPMM/escthis/intro01.bmp` ~ `intro18.bmp`
- 스테이지 1~5 배경·플레이어·총알·BGM: `win32/GPMM/escthis/st1*.bmp` ~ `st5*.*`

## 게임 컨셉

`escthis`(이스케이프 히스)는 "탈출/도주"를 모티프로 한 수직 스크롤 슈팅입니다.

- 5개 스테이지로 구성
- 타이틀 → 인트로 시퀀스 → 스테이지 1~5 → 엔딩(엔드롤러 + 엔딩 일러스트)
- 스테이지별 배경·플레이어 비행기·총알 패턴·넘버 HUD·BGM 모두 별도 자산 보유
- 보스전(스테이지 4~5): `staffroll.bmp` 직전 다단계 전투 추정

## 폴더 구성

| 경로 | 설명 |
|---|---|
| `src/` | GP32 타겟용 게임 본체 C 소스 |
| `win32/` | Visual C++ 6 호스트 빌드용 동일 소스 사본 + Win32 리소스(`template.dsw`, `template.dsp`) |
| `win32/GPMM/escthis/` | 게임 리소스 원본 (BMP, SEF, PAL) |
| `win32/resources/` | Win32 호스트 빌드용 아이콘/스킨 |
| `mak/` | ADS(ARM Developer Suite)용 make 스크립트 |
| `makefile`, `makefile.txt` | 프로젝트 빌드 makefile과 설명 |
| `make_*.bat` | 빌드·정리·실행 배치 스크립트 |
| `__*.lnk` | GP32 툴체인 단축아이콘 (제거 가능, 동작에는 무관) |
| `obj/` | 빌드 산출물 보관 디렉터리 |

## 코드 모듈

게임 본체(`src/`):

| 모듈 | 역할 |
|---|---|
| `GameBase.c` / `GameBase.h` | 게임 공통 헬퍼 (메모리, 사운드 큐 등) |
| `GameDefines.h` | 공용 상수/매크로 |
| `GameIntro.c` | 인트로 시퀀스 처리 |
| `GameStage.c` | 스테이지 진행·적 처리 |
| `GameObj.c` | 게임 오브젝트(적·총알·아이템) |
| `GameEnding.c` | 엔딩 일러스트 시퀀스 |
| `GameEndr.c` | 엔드롤러 |
| `gpMain.c` | GP32 진입점·메인 루프 |
| `gpDisplay.c` | 프레임버퍼 출력, BMP 디코딩 |
| `gpInput.c` | GP32 버튼 입력 |
| `gpPCM.c` | PCM 사운드 출력 |
| `gpDib.c` | DIB(장치 독립 비트맵) 헬퍼 |
| `gpOSD.c` | OSD(숫자/HUD) 표시 |
| `gpSysTimer.c` | 시스템 타이머 |
| `resource.h` | Win32 리소스 ID |

## 빌드 방법

### GP32 타겟 빌드

본 저장소에는 GP32 SDK/툴체인이 **포함되어 있지 않습니다**. 빌드하려면 다음이 별도로 필요합니다.

1. **GP32 SDK**(게임파크 배포본) — 비공개 SDK이므로 별도 확보
2. **ADS (ARM Developer Suite)** — ARM이 유료로 배포한 컴파일러 (별도 라이선스)
3. **GPMM / FxeMaker / GP32 PC-Link** — 게임파크 배포 툴체인

빌드 순서:

```bash
# 1. 의존 환경 변수 설정 (툴체인 설치 경로에 맞춰 조정)
export ADS_PATH=/path/to/ads

# 2. 프로젝트 빌드
make -f makefile clean
make -f makefile all

# 3. .fxe / .elf / .gxb 생성 후 GP32 PC-Link로 전송
```

또는 Windows 호스트에서:

```bat
make_all.bat
make_rungxb.bat
```

### Win32 호스트 빌드 (참고용)

`win32/template.dsw`를 Visual C++ 6에서 열어 PC에서 동일 코드를 컴파일·디버깅할 수 있습니다. 단, GP32 하드웨어 의존 부분(`gpInput`, `gpPCM`, `gpSysTimer`)은 PC에서 동작하지 않습니다.

## 조작 (GP32)

GP32 본체 버튼 기준 추정:

- 방향패드 — 비행기 이동
- A 버튼 — 발사
- B 버튼 — 폭탄/특수
- START — 일시정지

## 라이선스

- 본 저장소의 **소스 코드와 게임 리소스**는 MIT 라이선스로 공개합니다. (`LICENSE` 참고)
- 단, 다음은 본 저장소에 포함되어 있지 않으며, 각 소유자의 라이선스가 별도로 적용됩니다:
  - **GP32 SDK** — 게임파크/삼성전자 소유
  - **ADS (ARM Developer Suite)** — ARM 소유
  - **GPMM, FxeMaker, GP32 PC-Link 등 툴체인** — 게임파크 소유

상용 플랫폼/툴체인에 대한 권리를 주장하지 않으며, 본 프로젝트는 비영리 개인 학습·아카이브 목적입니다.

## 빌드 산출물 / 환경 파일 안내

다음 항목은 **버전 관리에서 제외**되어 있습니다 (`.gitignore` 참조):

- Visual C++ 6 환경: `*.opt`, `*.plg`, `*.ncb`, `*.positions`
- 빌드 산출물: `Debug/`, `Release/`, `*.obj`, `*.exe`, `*.pdb`, `*.idb`, `*.pch`, `*.sbr`, `*.bsc`
- GP32 산출물: `*.fxe`, `*.elf`, `*.gxb`
- macOS 메타데이터: `.DS_Store`
- 작업 환경 단축아이콘: `*.lnk`

## 원본 출처

이 저장소는 다음 경로의 사본에서 `ads.zip`(ARM Developer Suite)을 제외한 공개본입니다.

```text
~/work/backup/01-public/GP32/일단피해 소스/
```