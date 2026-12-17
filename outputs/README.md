# 한글판 출력 폴더

[빌드 가이드](../tools/README.md) · [통합판 해시와 검산 방법](../doc/korean-localization-design.md#v102-결과-확인)

## 기본 산출물

저장소 최상위 폴더에서 `python tools/build.py`를 실행하면 다음 세 파일을 `outputs/` 바로 아래에 만듭니다.

| 파일 | 용도 |
|---|---|
| `Valis-Korean-v1.0.2.bin` | Track 02에 한글 패치를 적용하고 원본 오디오를 유지한 전체 디스크 이미지 |
| `Valis-Korean-v1.0.2.cue` | 위 BIN의 파일명과 트랙·인덱스 배치 |
| `Valis-Korean-v1.0.2.xdelta` | 빌드에 사용한 원본 전체 이미지에서 한글판 BIN을 복원하는 차분 패치 |

게임을 실행하려면 BIN과 CUE를 같은 폴더에 두고 CUE를 엽니다. 이미 BIN이 있으면 XDELTA를 다시 적용할 필요가 없습니다.

기본 경로로 다시 빌드하면 검증 후 같은 이름의 세 파일을 교체합니다. 기존 결과를 보관하려면 `--output`으로 아직 없는 별도 폴더를 지정하세요. 다른 파일과 하위 폴더는 갱신하지 않습니다. 파일이 사용 중이면 이미지 마운트를 해제하고 다시 빌드하세요.

## XDELTA 적용과 확인

XDELTA의 원본은 빌드에 사용한 **전체 RAW 디스크**입니다. 분할 BIN은 프리갭을 포함해 CUE 순서대로 이어 붙인 단일 파일을 사용합니다. Track 02만 추출한 ISO에는 적용할 수 없습니다. Track 02가 같아도 오디오가 다른 원본에서 만든 패치는 동일한 결과를 보장하지 않습니다.

다음은 저장소 최상위 폴더에서 별도 파일로 복원하는 예입니다. `img/Original.img`를 실제 원본 경로로 바꾸세요. 32비트 환경에서는 `tools/xdelta/xdelta3.exe`를 사용합니다.

```powershell
tools/xdelta/xdelta3-x64.exe -d -D -s "img/Original.img" "outputs/Valis-Korean-v1.0.2.xdelta" "outputs/Restored.bin"
Get-FileHash -Algorithm SHA256 outputs/Restored.bin, outputs/Valis-Korean-v1.0.2.bin
```

두 해시가 같으면 복원된 BIN이 빌드 결과와 일치합니다. XDELTA에는 CUE가 포함되지 않습니다. 복원한 파일로 실행할 때는 별도 폴더에서 BIN 이름을 CUE에 적힌 `Valis-Korean-v1.0.2.bin`으로 맞추세요.
