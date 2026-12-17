# 몽환전사 바리스 한글화 빌드

![몽환전사 바리스 한글판 타이틀](images/title.PNG)

PC 엔진 CD-ROM²용 **몽환전사 바리스** 일본어 원본에서 한글판 **v1.0.2**를 만드는 프로젝트입니다. 오프닝, 보스 대화, 중간 이벤트, 엔딩에 한글 자막을 표시하고 타이틀과 크레딧을 한글로 바꿉니다. 원본 전투 진행과 음성·음악은 유지합니다.

**한글화** 로솔 · 자외선

[v1.0.2](doc/korean-source-structure-map.md#좌우-경계의-표시-보정) 배경 CG 스크롤 버그 수정

[v1.0.1](doc/korean-source-structure-map.md#보스방-자동-스크롤-종료) 내부 스테이지 8·11·13 무한 낙하 버그 수정

## 빌드하기

Windows 64비트 환경에서 Python 3.11 이상을 사용합니다. 현재 번역에 필요한 글꼴은 포함되어 있어 빌드할 때 BIOS를 준비할 필요가 없습니다.

1. 소유한 일본어 원본 디스크 이미지를 [img](img/README.md)에 준비합니다. 단일 IMG와 CUE, 분할 BIN과 CUE, CloneCD의 CCD·IMG·SUB를 지원합니다.
2. 저장소 최상위 폴더에서 PowerShell을 열고 아래 명령을 실행합니다. 빌더가 `img` 바로 아래와 모든 하위 폴더를 검색합니다. 유효한 원본이 여러 세트이면 `--original`로 사용할 CUE 또는 CCD를 지정하세요.

```powershell
python -m pip install Pillow==12.3.0
python tools/build.py
```

빌더가 디스크 크기와 29개 트랙의 인덱스 배치, [일본어판 Track 02의 SHA-256](img/README.md)을 검사합니다. 원본 자료를 추출하고 한글 자막과 그래픽을 Track 02에 삽입한 뒤 차분 패치로 완성된 BIN을 복원할 수 있는지 확인합니다.

## 실행과 결과 확인

[outputs](outputs/README.md)에 생성된 `Valis-Korean-v1.0.2.bin`과 `Valis-Korean-v1.0.2.cue`를 같은 폴더에 두고 에뮬레이터에서 CUE를 엽니다. `Valis-Korean-v1.0.2.xdelta`는 빌드에 사용한 원본 전체 디스크에 적용하는 차분 파일입니다.

원본 디스크 이미지, 추출물, 완성된 게임 이미지는 저장소에 포함하지 않습니다.

## 편집과 분석 자료

| 경로 | 내용 |
|---|---|
| [Import](Import/README.md) | 한글 SRT 16개와 자막 464개, 크레딧 CSV, 그래픽, 글꼴, ASM·INC 소스 |
| [tools](tools/README.md) | 원본 추출, 자막·그래픽 검사, 어셈블 및 통합 빌드 |
| [export](export/README.md) | 원본에서 자동 생성되는 ISO·BIN·BAT·PNG 목록 |
| [doc](doc/README.md) | 원본 디스크 구조, 화면 전환, CDDA 동기화와 한글 패치 설계 |

## 라이선스

이 프로젝트에서 직접 작성한 빌드 도구와 패치 코드에는 [MIT 라이선스](LICENSE)를 적용합니다. 원작 프로그램과 그래픽·음성 등 게임 자산, 번역문, 외부 글꼴과 도구는 이 허가 범위에서 제외됩니다.

- [갈무리 기반 글꼴](Import/font/LICENSE.txt)
- [WLA-DX](tools/wla_dx_v10.7/LICENSE-WLA-DX.txt)
- [xdelta](tools/xdelta/LICENSE-xdelta.txt)
