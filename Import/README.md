# 바리스 한글판 편집 원본

`Import`에는 한글판 빌드에 사용하는 편집 소스와 설정이 들어 있습니다.

| 폴더 | 내용 |
| --- | --- |
| [asm](asm/) | `valis.asm`이 오프닝, 이벤트, 22트랙, 엔딩, 보스, 전투를 담당하는 INC 6개를 불러옵니다. `subtitle-positions.json`은 자막 좌표 설정입니다. |
| [strings](strings/) | `srt/Track N.srt`는 빌드에 사용하는 한글 자막 16개입니다. `Track NJ.srt`는 원문 대조용입니다. `Credits_Kor.csv`에는 18트랙 제목과 23트랙 엔딩 크레딧이 들어 있습니다. |
| [GFX](GFX/) | `00-riot-logo.png`, 크레딧 PNG 6장, 한글 타이틀 PNG 1장이 들어 있습니다. |
| [font](font/README.md) | 자막과 크레딧에 쓰는 11×11 한글·ASCII 및 12×12 전각 문자·기호의 HEX 파일과 사용 안내입니다. |
| [json](json/) | `release-sources.json`은 한글 SRT의 자막별 번호·시각·문구 해시와 PNG별 파일 해시를 기록합니다. `scene-bats.json`은 원본 IMG에서 장면별 배경 타일 배치표(BAT)를 추출하는 설정입니다. |

## 수정할 파일

- 자막 문구·줄바꿈·표시 시각은 [한글 SRT](strings/srt/)에서 수정합니다. UTF-8 인코딩과 자막 번호·순서를 유지하고 각 자막을 한두 줄로 작성합니다. 표시 구간이 서로 겹치거나 종료 시각이 해당 오디오 트랙의 길이를 초과하면 빌드가 중단됩니다.
- 이벤트 자막 출력 좌표는 [subtitle-positions.json](asm/subtitle-positions.json)에서 수정합니다. 기본 첫 줄은 `Y=200`이며 `X=null`이면 각 줄을 가운데에 배치합니다. Track 23의 엔딩곡 구간에는 15픽셀 줄 간격이 적용됩니다. 19·26트랙은 Y가 200과 216으로 고정됩니다. 24·25트랙은 한 줄에 최대 16셀을 사용합니다. [트랙별 좌표 제약](../doc/korean-subtitle-timing.md#화면-좌표와-글꼴)을 확인하세요. [보스 대화](../doc/korean-boss-dialogue.md)는 별도 패킷으로 배치합니다.
- [23트랙 자막](strings/srt/Track%2023.srt)의 25·26번은 이동 CG의 마스크로, 28·29번은 정지 CG의 타일로 다시 합성합니다. 일반 자막은 인접한 문장이 VRAM 주소를 공유할 수 있으므로 전환 순간의 글자도 확인하세요. 유코의 이동 단계마다 [ending.inc](asm/ending.inc)의 타일과 표시 목록을 사용합니다. SRT를 바꾼 뒤에는 [글자의 외곽선과 하단 배경](../doc/korean-event-synchronization.md#track-23-재생-검증)을 함께 확인하세요. [표시 목록 전환 순서](../doc/korean-event-synchronization.md#26번-자막의-표시-목록-전환)를 참고하세요.
- 제목과 엔딩 크레딧 문구는 [Credits_Kor.csv](strings/Credits_Kor.csv)의 `korean` 열에서 수정합니다. 엔딩 84행과 87행 앞의 기본 대기는 각각 10틱입니다. [대기값을 변경할 때](../doc/korean-graphics.md#제목과-엔딩-크레딧)만 헤더에 `delay_before`를 추가합니다. 이때 제목을 포함한 90개 데이터 행에도 열을 추가하고 기본 간격을 쓸 행은 새 열을 비워 둡니다.
- 오프닝 7장은 292×242 흑백 PNG 형식을 유지하고, 타이틀 PNG는 648×405 크기와 기존 팔레트·투명도를 유지합니다. 수정한 SRT·PNG는 기존 파일명으로 저장합니다. 편집할 때 기준 입력 목록은 그대로 둡니다.
- 게임 코드와 패치의 배치를 조정할 때는 [valis.asm](asm/valis.asm)과 해당 INC를 수정합니다. 패치 섹션의 위치와 길이는 빌더가 조립 결과와 대조합니다.

## 다시 빌드하기

원본 디스크를 준비한 뒤 프로젝트 루트에서 실행합니다. `--original`로 분할 BIN의 CUE 또는 CloneCD의 CCD를 지정할 수 있습니다. 기본 출력 위치는 `outputs/`입니다. 아래처럼 `--output`으로 새 폴더를 지정하면 기존 결과를 보존할 수 있습니다.

```powershell
python tools/build.py --original img/Valis.cue --output outputs/Valis-Korean-Edit01
```

출력 폴더에 `Valis-Korean-v1.0.1.bin`, `Valis-Korean-v1.0.1.cue`, `Valis-Korean-v1.0.1.xdelta`가 생성됩니다. [산출물 안내](../outputs/README.md)에서 실행 및 차분 적용 방법을 확인하세요. 빌드 환경과 트랙별 편집 제약은 [빌드 가이드](../tools/README.md)를 참고하세요.
