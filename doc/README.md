# 바리스 한글판 문서

한글판 v1.0.2는 일본어 원본의 전투 진행을 유지하며 오프닝, 보스 대화, 중간 이벤트, 엔딩을 한글로 표시합니다. 처음 빌드할 때는 [빌드 구조와 준비 파일](korean-localization-design.md)을 먼저 확인하세요.

## 통합판 확인 순서

1. [원본 판별 조건](original-cd-image-analysis.md)에서 디스크 배치와 일본어판 Track 02의 해시를 확인합니다. [빌드 절차](korean-localization-design.md#원본에서-빌드하기)에 따라 원본과 편집 소스로 BIN·CUE와 XDELTA 차분 패치를 만듭니다.
2. [통합판 검산](korean-localization-design.md#v102-결과-확인)에서 출력한 Track 02와 전체 BIN을 대조합니다. 일반 진행용 통합판은 전투가 포함되며 오디오 트랙은 원본을 유지합니다.
3. 편집한 내용에 따라 [스테이지 진입과 좌우 이동](korean-source-structure-map.md#스테이지-진입과-좌우-판정), [8·11·13번 보스방 낙하와 착지](original-scene-flow.md#보스방-낙하와-착지-확인), [보스 대화 48개](korean-boss-dialogue.md#최종판의-패킷-배치), [이벤트 자막 416개](korean-event-synchronization.md#최종판에서-읽은-시간표)를 확인합니다.
4. [Track 23 재생 검증](korean-event-synchronization.md#track-23-재생-검증)에서 원본 CG 대조 방법과 일반 자막의 VRAM 주소 공유 집계 기준을 확인합니다. 엔딩에서는 [유코의 이동](korean-event-synchronization.md#26번-자막의-표시-목록-전환), [엔딩곡의 두 줄 배치](korean-subtitle-timing.md#엔딩-대사와-노래의-경계), [마지막 두 크레딧 묶음](korean-graphics.md#제목과-엔딩-크레딧)을 구분해 확인합니다.

## 수치 대조 기준

- [조립 섹션 674개](korean-source-structure-map.md#v102-섹션-구성)는 WLA-DX의 삽입 단위입니다. [변경 섹터 305개](korean-localization-design.md#통합판의-변경-범위)는 일본어판과 완성된 한글판을 비교한 결과입니다.
- [자막 464개](korean-subtitle-timing.md#편집할-파일-찾기)는 한글 SRT의 번호를 기준으로 셉니다. 한 자막에 두 줄이 있어도 한 개입니다. 23트랙의 CG 합성 자막 4개를 포함하며 크레딧 CSV의 90행은 별도로 셉니다.
- 원본 분석 본문의 CPU 주소는 해당 프로그램과 뱅크가 적재된 시점에만 유효합니다. 코드 위치를 찾을 때는 [모듈 번호와 섹터](korean-source-structure-map.md#모듈별-시작-섹터)를 먼저 확인하세요.

## 한글판 제작과 편집

| 작업 | 문서 |
|---|---|
| 원본 디스크에서 한글판을 만들고 결과 확인 | [한글판 빌드 구조](korean-localization-design.md) |
| 대사, 줄바꿈, 자막 시각과 위치 변경 | [자막과 CDDA 동기화](korean-subtitle-timing.md) · [24트랙 X와 25트랙 줄 간격](korean-subtitle-timing.md#24트랙과-25트랙의-좌표-설정) |
| 로고, 타이틀, 크레딧과 CG 합성 자막 편집 | [그래픽과 크레딧](korean-graphics.md) |
| HuC6280 코드 수정과 삽입 범위 확인 | [ASM 모듈과 패치 위치](korean-source-structure-map.md) |

## 한글판 실행 구조와 원본 대조

- [이벤트별 CDDA 조회와 CG 전송](korean-event-synchronization.md) — 18~27트랙의 시간표 배치와 실제 비교값, SAT 슬롯, BAT 전송, 래스터 대기, 장면별 복귀 경로
- [보스 대화의 적재와 자막 패킷](korean-boss-dialogue.md) — 10~15트랙의 적재 시점, 필드 계산, 레코드와 글자 압축, HUD 복구
- [원본 문자열과 글꼴 호출](original-text-font.md) — 제목·크레딧·음원 선택의 문자열 107개를 읽는 코드와 시스템 카드 글꼴
- [23트랙 유코 이동과 헬멧 전환](korean-event-synchronization.md#유코의-이동과-헬멧-전환) — 스프라이트 목록 전환, 상단 표시 시점, 원본과의 대조 방법

## 일본어 원본 분석

아래 문서는 한글판을 수정할 때 대조할 원본 명령과 데이터 구조를 수록합니다. 각 문서 첫머리의 세부 목차에서 해당 표와 실행 경로로 이동할 수 있습니다. 섹터 번호는 별도 표기가 없으면 Track 02의 INDEX 01 기준입니다.

| 분석 본문 | 주요 항목 |
|---|---|
| [디스크·로더·메모리](original-disc-loader-memory.md) | [상주 로더](original-disc-loader-memory.md#chapter-02), [작업 할당](original-disc-loader-memory.md#chapter-25), [압축 데이터의 마지막 읽기](original-disc-loader-memory.md#chapter-51), [RAM·VRAM·SAT 수명](original-disc-loader-memory.md#chapter-67) |
| [장면 제어와 전환 타이밍](original-scene-timing.md) | [장면 선택](original-scene-timing.md#chapter-15), [LZSS 복귀](original-scene-timing.md#chapter-29), [18트랙 21구간](original-scene-timing.md#chapter-100), [24트랙 표시 경계](original-scene-timing.md#chapter-107) |
| [그래픽과 VDC 출력](original-graphics-video.md) | [배경 맵](original-graphics-video.md#chapter-13), [팔레트 페이드](original-graphics-video.md#chapter-26), [BAT 작성](original-graphics-video.md#chapter-62), [SATB 전송](original-graphics-video.md#chapter-64) |
| [음향·CDDA·ADPCM](original-audio.md) | [BIOS 재생 호출](original-audio.md#chapter-04), [ADPCM](original-audio.md#chapter-11), [PSG 효과음](original-audio.md#chapter-34), [보스 음성](original-audio.md#chapter-35) |
| [게임플레이와 전투](original-gameplay-combat.md) | [지형·충돌](original-gameplay-combat.md#chapter-17), [입력 처리](original-gameplay-combat.md#chapter-32), [스테이지별 작업](original-gameplay-combat.md#chapter-36), [보스 대화 자원](original-gameplay-combat.md#chapter-69) |

## 주소와 진행 순서 찾아보기

- [원본 CD 이미지와 부팅](original-cd-image-analysis.md)에서는 디스크와 데이터 트랙의 섹터 번호를 변환하고 부팅 프로그램의 위치를 찾는 방법을 설명합니다.
- [장면 전환과 전투 처리](original-scene-flow.md)에서는 이벤트 순서, 화면 갱신, 보스 대화 선택과 스테이지 스크롤을 설명합니다.

## 작업 폴더 안내

[원본 이미지 해시](../img/README.md) · [빌드 명령](../tools/README.md) · [편집 소스](../Import/README.md) · [글꼴](../Import/font/README.md) · [원본 추출물](../export/README.md) · [빌드 결과](../outputs/README.md)

저장소에는 원본 디스크, 시스템 카드 BIOS와 추출한 게임 데이터가 포함되지 않습니다. 문서의 명령은 저장소 최상위 폴더에서 실행합니다.
