# 한글판 빌드 구조

[문서 목차](README.md) · [원본 CD 이미지](original-cd-image-analysis.md)

한글판은 원본 Track 02의 프로그램과 그래픽을 수정합니다. 보스 대화와 이벤트의 트랙 번호는 음성 재생과 자막 선택에 쓰입니다. 해당 오디오 트랙의 음원은 원본 그대로 유지합니다.

## 준비 파일

- Windows 64비트에서 Python 3.11 이상과 Pillow 12.3.0, [WLA-DX](../tools/wla_dx_v10.7/)의 Windows용 조립기와 링커를 사용합니다.
- 일본어 원본은 CUE와 연결된 단일 IMG·BIN 또는 분할 BIN을 준비합니다. CloneCD는 이름이 같은 CCD·IMG·SUB 세 파일을 사용합니다. [디스크 판별 조건](original-cd-image-analysis.md)을 확인하세요.
- [편집 소스](../Import/README.md)에는 ASM·INC, 한글 SRT 16개, PNG 8장, 크레딧 CSV, 글꼴과 설정이 들어 있습니다.

### 빌드용 글꼴

전체 빌드와 자막·그래픽 검사는 [HEX 글꼴](../Import/font/README.md)을 사용합니다. 현재 번역은 [갈무리에서 변환한 글꼴](../Import/font/README.md)을 사용하므로 빌드에 BIOS가 필요 없습니다. 빌더는 시스템 카드의 내용을 수정하지 않습니다. 에뮬레이터에서 CD를 재생할 때 필요한 시스템 카드 설정은 빌드와 별개입니다. [글꼴 처리기](../tools/caption_font.py)는 한글 11,172자와 ASCII 95자를 각각 11행으로, 추가 문자 28자를 각각 12행으로 읽습니다.

이벤트 자막에서 ASCII 기호와 영문은 전각 키를 먼저 찾고 없으면 입력 문자 자체의 HEX를 찾습니다. 두 키에 모두 없고 `--bios`를 지정했을 때만 시스템 카드에서 해당 글자를 찾습니다. 별도 지정이 없으면 누락된 글자를 알리고 빌드를 중단합니다. HEX에 없는 문자가 있으면 `--bios`로 System Card 3.0 파일을 지정해 지원되는 글자를 보충할 수 있습니다. 지정한 경우에만 SHA-256 `e11527b3b96ce112a037138988ca72fd117a6b0779c2480d9e03eaebece3d9ce`를 확인합니다.

## 원본에서 빌드하기

빌더는 `img` 바로 아래부터 깊이 제한 없이 모든 하위 폴더의 CUE·CCD를 검사합니다. 같은 미디어 파일을 같은 순서로 참조하는 유효한 후보는 한 세트로 셉니다. 유효한 원본이 여러 세트이면 `--original`로 하나를 지정하세요. 아래 명령은 기본 산출물을 보존하기 위해 새 출력 폴더를 지정합니다.

```powershell
python -m pip install Pillow==12.3.0
python tools/build.py --output outputs/Valis-Korean-Edit01
```

생성된 `Valis-Korean-v1.0.2.bin`과 `Valis-Korean-v1.0.2.cue`를 같은 폴더에 두고 CUE를 엽니다. 함께 생성되는 `Valis-Korean-v1.0.2.xdelta`는 원본 전체에서 BIN을 복원하는 패치입니다. 출력 폴더를 생략하면 [outputs](../outputs/README.md) 바로 아래에 세 파일을 저장하며 재빌드 시 같은 이름의 세 파일을 교체합니다.

## 처리 순서

1. [extract.py](../tools/extract.py)가 디스크 배치와 Track 02를 확인하고 [원본 자료](../export/README.md)를 추출합니다. 기존 추출 파일과 바이트가 다르면 중단합니다. 화면 PNG는 크기와 픽셀을 비교합니다.
2. 추출한 ISO와 프로그램, 그래픽, 섹터 부가 데이터로 원본 Track 02를 재구성해 해시를 대조합니다.
3. [patch.py](../tools/patch.py)가 [ASM 섹션](korean-source-structure-map.md)을 조립하고 원본에 삽입합니다. 이 단계의 예약 공간에는 아직 자막과 그래픽을 채워야 합니다.
4. [build.py](../tools/build.py)가 [그래픽과 크레딧](korean-graphics.md), [자막](korean-subtitle-timing.md)을 넣고 변경된 Mode 1 섹터의 EDC·ECC를 계산합니다.
5. 원본의 Track 02 앞뒤를 복사하고 패치한 트랙을 사이에 넣어 하나의 BIN과 CUE를 만듭니다.
6. Python의 비트 수에 맞는 `tools/xdelta/xdelta3-x64.exe` 또는 `tools/xdelta/xdelta3.exe`로 원본 전체와 한글판 BIN 사이의 차분을 생성합니다. 분할 원본은 CUE 순서대로 이어 붙여 사용합니다. 차분을 적용해 복원한 이미지의 크기와 SHA-256이 새 BIN과 일치하면 세 파일을 출력하고 임시 폴더를 정리합니다.

단독 추출은 `python tools/extract.py`로 실행합니다. 매번 `temp` 아래에 새 작업 폴더를 만들고 종료 시 지우므로 같은 명령을 반복할 수 있습니다. `export`의 원본 자료는 남습니다. 섹터 부가 데이터(`track02-sector-framing.bin`), 오프닝 타일 두 묶음과 추출 명세(`extraction.json`)를 보존하려면 `--output temp/extract-02`처럼 아직 없는 폴더를 지정합니다. 단독 추출에서는 ASM을 조립하지 않습니다. 전체 빌드의 `--output`은 완성된 BIN·CUE·XDELTA를 둘 폴더입니다. 기본 `outputs` 외의 경로를 지정할 때는 아직 존재하지 않는 폴더를 사용하세요.

### 단계별 검증과 출력 교체

`build.release_input_digest`는 조립한 RAW 트랙으로 SHA-256 계산을 시작합니다. 이어 파일명순으로 SRT·PNG·크레딧 CSV 각각의 SHA-256을 32바이트씩 넣고 HEX 글꼴과 좌표 JSON의 해시를 순서대로 넣습니다. 기준값은 `77ec2c36da4b1bb6a4fb1aa9cb9be189a01edb195bf0ba85878be71724ceb5e4`입니다. 주석만 고쳐 조립 결과와 입력 파일이 같으면 기준값도 같습니다.

`patch.publish_release`는 출력 폴더 안에 임시 디렉터리를 만들고 세 파일을 복사해 검산합니다. 기존 파일을 임시 이름으로 보관한 뒤 BIN, XDELTA, CUE 순서로 설치합니다. 교체 도중 오류가 나면 새로 설치한 파일을 제거하고 기존 파일을 복원합니다. BIN이 가상 드라이브에 연결돼 잠긴 경우 마운트를 해제한 뒤 다시 빌드하세요.

## 통합판의 변경 범위

기준 일본어 IMG와 통합판을 2,352바이트씩 대조하면 Track 02의 12,954개 섹터 중 305개가 다릅니다. 섹터 헤더와 EDC·ECC를 포함한 RAW 기준입니다. 사용자 데이터만 비교하면 294,981바이트가 달라집니다. 빌드 로그의 `Generated assets in 100 data sectors`는 조립 직후와 편집 자료 삽입 직후를 비교한 수치입니다. 두 집계는 비교 대상이 달라 서로 더하지 않습니다. Track 02 앞뒤의 오디오 데이터는 기준 원본과 일치합니다.

| 구간 | 트랙 또는 모듈 순서 | 각 구간에서 바뀐 섹터 수 |
|---|---|---|
| 오프닝 | 18 · 24 | 22 · 23 |
| 중간 이벤트 | 25 · 19 · 20 · 21 · 26 · 27 · 22 | 23 · 22 · 18 · 18 · 15 · 15 · 27 |
| 엔딩 | 23 | 43 |
| 전투 프로그램 | 100 · 101 · 102 · 103 · 104 · 105 · 106 · 107 | 7 · 8 · 8 · 8 · 8 · 4 · 5 · 8 |
| 보스 자막 | 10 · 11 · 12 · 13 · 14 · 15 | 2 · 3 · 3 · 2 · 1 · 2 |
| 그 밖의 영역 | Track 02 상대 섹터 3~5, 7~8, 282~285, 2946 | 총 10 |

이벤트와 전투 프로그램은 [모듈별 시작 섹터](korean-source-structure-map.md#모듈별-시작-섹터)부터 128섹터씩, 보스 자막은 [대화별 할당 영역](korean-boss-dialogue.md#최종판의-패킷-배치)을 비교했습니다. 자막·글꼴·그림을 편집하면 변경 섹터 수와 결과 해시가 달라질 수 있습니다.

## v1.0.2 결과 확인

| 비교 대상 | SHA-256 |
|---|---|
| 패치한 Track 02의 RAW 섹터 전체 | `d4d87942569afe7ec834ae17aaa97b16414f23109d59bdcb6ef54ef4a70f1609` |
| 기준 원본으로 생성한 전체 BIN | `be5578abecaa1ab24dfe1c223d721e7904d04a79520a41699fe92da4f12b4377` |

```powershell
Get-FileHash -Algorithm SHA256 outputs/Valis-Korean-v1.0.2.bin
```

위 값은 [기준 일본어 IMG](original-cd-image-analysis.md)에서 일반 진행용 통합판을 생성한 결과입니다. 전체 BIN은 547,199,856바이트입니다. 첫 섹터를 0으로 셀 때 Track 02의 범위는 섹터 번호 3,590~16,543입니다. 섹터마다 헤더와 오류 정정 데이터를 포함해 2,352바이트씩 읽습니다.

```powershell
python -c "import hashlib,sys; f=open(sys.argv[1],'rb'); f.seek(3590*2352); print(hashlib.sha256(f.read((16544-3590)*2352)).hexdigest())" outputs/Valis-Korean-v1.0.2.bin
```

위 표는 [좌우 경계의 표시 보정](korean-source-structure-map.md#좌우-경계의-표시-보정)과 [보스방 자동 스크롤 보정](korean-source-structure-map.md#보스방-자동-스크롤-종료)을 포함한 통합판의 실측값입니다.

빌더는 원본 Track 02를 추출할 때와 BIN에 넣기 직전에 검사합니다. 조립 결과와 편집 입력이 [v1.0.2 기준값](../tools/patch.py)의 `RELEASE_INPUT_SHA256`과 일치하면 패치한 Track 02의 SHA-256을 검사합니다. 원본 전체와 패치한 Track 02가 모두 기준값과 일치하면 전체 BIN도 위 표와 대조합니다.

오디오 영역이 다른 덤프는 원본 Track 02와 트랙 배치가 같아도 전체 BIN의 해시가 달라질 수 있습니다. 이 경우에도 생성한 BIN을 다시 읽어 기록 중 계산한 해시와 비교합니다. 번역이나 코드를 수정한 경우에도 이 검사는 실행됩니다.
# 빌드 안전 검사와 검증 기록

ASM 섹션 목록이 빠지면 원본 바이트가 해당 위치에 남을 수 있어, 빌더는 674개 섹션의 이름 해시와 링크 결과를 검사합니다. 의도적으로 섹션 구성을 바꿀 때는 목록을 검토하고 `SECTION_NAMES_SHA256`를 갱신합니다.

산출물 교체는 출력 폴더의 잠금과 복구 기록을 사용합니다. 중단된 교체는 다음 게시 때 복구합니다. 추출 파일은 임시 파일을 완성한 뒤 연결하며, 같은 파일 시스템의 하드 링크가 필요합니다. CUE의 ISRC는 트랙 배치 계산에서 제외합니다.

섹션 누락, ISRC, 추출 실패, 게시 실패와 중단 복구에 대한 회귀 검사 5개를 통과했습니다. 원본에서 재빌드한 BIN·CUE·XDELTA의 SHA-256은 기존 v1.0.2 산출물과 모두 일치했습니다. 검사는 `python -B -m unittest discover -s tests -v`로 실행합니다.
