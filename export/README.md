# 바리스 일본어 원본 추출물

`export`에는 일본어 원본 디스크의 Track 02에서 추출한 데이터와 그 데이터로 재현한 화면 PNG가 생성됩니다. ISO·BIN·BAT·PNG는 저장소에 포함하지 않으므로, 원본 디스크를 준비해 로컬에서 생성합니다.

## 추출하기

프로젝트 루트에서 실행합니다. 원본 추출만 할 때는 BIOS가 필요 없습니다. [빌더와 같은 방식](../img/README.md)으로 `img`와 모든 하위 폴더에서 유효한 원본을 찾습니다. 여러 세트가 있으면 `--original`로 IMG, 분할 BIN의 CUE 또는 CloneCD의 CCD를 지정합니다.

```powershell
python tools/extract.py
```

추출기는 디스크 배치와 [원본 Track 02의 SHA-256](../img/README.md)을 확인합니다. `export`에 같은 파일이 있으면 추출 결과와 대조해 재사용하며, 내용이 다르면 중단합니다. 전체 빌드도 같은 추출 단계를 수행합니다. 자막·크레딧·그래픽을 편집할 파일은 [Import 안내](../Import/README.md)에서 확인할 수 있습니다.

## 생성되는 파일

| 저장 경로 | 개수 | 내용 |
| --- | ---: | --- |
| `valis-jp-original-track02-data.iso` | 1 | 원본 Track 02의 Mode 1 섹터에서 2,048바이트 사용자 데이터만 이어 붙인 ISO |
| `BIN/trackNN-original-program.bin` | 10 | Track 18–27 이벤트의 원본 프로그램과 데이터 영역 |
| `BIN/trackNN-boss-caption-original-region.bin` | 6 | 한글판이 보스 자막을 삽입할 위치에서 추출한 일본어 원본 바이트. 원본에는 대사 자막이 없습니다. |
| `BIN/stage-gameplay-sector-*-original-program.bin` | 8 | 전투 스테이지 원본 프로그램. 이름의 숫자는 Track 02 기준 시작 섹터 |
| `BIN/track23-first-wide-original-tiles.bin` | 1 | Track 23 첫 와이드 CG의 압축을 푼 원본 타일 |
| `BIN/track23-ending-credits-original-sjis.bin` | 1 | Track 23 원본 엔딩 크레딧의 Shift-JIS 데이터 |
| `BIN/title-screen-original-tiles.bin`, `BIN/title-screen-original-palette.bin` | 2 | 원본 타이틀의 타일과 팔레트 |
| `BAT/scene-bat-initial-bank-templates/*.bat` | 45 | 이벤트 장면의 초기 배경 타일 배치표 |
| `BAT/scene-bat-palette-flow-templates/*.bat` | 7 | 이벤트 장면의 팔레트 전환에 사용하는 배경 타일 배치표 |
| `BAT/opening-and-title/*.bat` | 8 | RIOT 로고, 오프닝 크레딧 카드 6장, 타이틀 화면의 배경 타일 배치표 |
| `GFX/opening-credits/opening-credits-NN-original.png` | 6 | 원본 타일과 BAT를 사용해 그린 오프닝 크레딧 화면 |
| `GFX/valis-jp-original-title-screen.png` | 1 | 원본 타일·팔레트·BAT를 사용해 그린 타이틀 화면 |

BAT는 PC Engine 화면의 배경 타일 번호와 팔레트 번호를 담은 데이터입니다. 장면별 BAT는 [scene-bats.json](../Import/json/scene-bats.json)에 정의된 위치에서 가져옵니다.

## 임시 작업 파일

전체 추출 결과로 `export`에 ISO 1개, BIN 28개, BAT 60개, PNG 7개가 남습니다. 단독 추출과 전체 빌드는 실행할 때마다 `temp` 아래에 별도의 임시 폴더를 만들고 종료 시 정리합니다.

다음 중간 파일을 보관하려면 단독 추출 시 `python tools/extract.py --output temp/extract-02`처럼 아직 없는 폴더를 지정하세요. 이 옵션을 사용해도 위 표의 추출물은 `export`에 저장됩니다.

| 지정한 폴더 안의 파일 | 용도 |
|---|---|
| `track02-sector-framing.bin` | RAW 섹터의 헤더와 사용자 데이터 뒤의 검사 영역 보존 |
| `resources/opening-staff-roll/first-card-patterns.bin` | 원본 ISO에서 읽은 첫 번째 오프닝 타일 페이지 |
| `resources/opening-staff-roll/second-card-patterns.bin` | 원본 ISO에서 압축을 푼 두 번째 오프닝 타일 페이지 |
| `extraction.json` | 원본 트랙 범위와 추출 파일별 SHA-256 기록 |
