; 발리스 한글판 v1.0.0  ·  HuC6280 공통 정의와 조립 순서
; 섹션 이름 M번호_오프셋_길이에서 뒤 두 값은 모듈 시작부터 센 16진수 바이트 단위다.
; tools/patch.py의 assemble_sections가 모듈 시작 섹터와 오프셋으로 삽입 위치를 계산한다.
; .org는 오프셋의 하위 13비트다. CPU 주소를 구할 때는 실행 시점의 MPR과 RAM 복사 위치를 확인한다.
; 섹션 밖으로 이어지는 상대 분기는 <(목적지-다음 명령 위치)로 표기했다. 복사본은 RAM 기준이다.

.memorymap
defaultslot 0
slotsize $2010
slot 0 $0000
.endme
.rombankmap
bankstotal 128
banksize $2010
banks 128
.endro

; 충돌과 이동 한계에는 BXR과 독립된 맵 좌표를 쓴다.
.define MapXLo $3A57
.define MapXHi $3A58

; 쓰기 가능한 CD RAM에서 실행한다. A와 Y는 외곽선 및 글자 평면의 주소를 가리킨다.
; SAT 진입 시 A는 길이, X와 Y는 레코드 포인터의 하위와 상위 바이트다.
.define sharedTileTransfer $BF18
.define sharedInkTransfer1 $BF1F
.define sharedInkTransfer2 $BF26
.define sharedSatTransfer $BF3B
; 타일 입력은 A가 주소 하위, Y가 상위다. 첫 TIA로 64바이트를 보내고 뒤쪽 32바이트를 두 번 더 쓴다.
; 아래 코드가 RAM에서 TIA의 피연산자를 직접 고친다. 명령 길이를 바꾸면 위 네 주소도 다시 계산한다.
.macro EmitSharedSubtitleOutput
SharedOutputStart\@:
  sta sharedTileTransfer+1.w
  sty sharedTileTransfer+2.w
  clc
  adc #32
  sta sharedInkTransfer1+1.w
  sta sharedInkTransfer2+1.w
  tya
  adc #0
  sta sharedInkTransfer1+2.w
  sta sharedInkTransfer2+2.w

SharedTileOp\@:
  tia $FFFF,$0002,64

SharedInkOp1\@:
  tia $FFFF,$0002,32

SharedInkOp2\@:
  tia $FFFF,$0002,32
  rts

; SAT 전송은 A가 0이면 생략한다. 길이의 하위 바이트만 갱신하므로 한 번에 255바이트까지 지정한다.
  ; $BF2E에서 SAT 전송을 시작한다.
  cmp #0
  beq +
  sta sharedSatTransfer+5.w
  stx sharedSatTransfer+1.w
  sty sharedSatTransfer+2.w

SharedSatOp\@:
  tia $FFFF,$0002,1
+:
  rts
  ; 각 호출부가 $BF00에 놓는 코드와 RAM에서 수정할 TIA 위치를 대조한다.
  .assert SharedTileOp\@ - SharedOutputStart\@ == sharedTileTransfer - $BF00
  .assert SharedInkOp1\@ - SharedOutputStart\@ == sharedInkTransfer1 - $BF00
  .assert SharedInkOp2\@ - SharedOutputStart\@ == sharedInkTransfer2 - $BF00
  .assert SharedSatOp\@ - SharedOutputStart\@ == sharedSatTransfer - $BF00
.endm

 ; CD 재생 위치는 하위와 상위 바이트 배열로 나눈다.
.macro SectorLookup
  .rept \1 index digit
    .db <(digit*\2)
  .endr
  .rept \1 index digit
    .db >(digit*\2)
  .endr
.endm


.macro BcdTens
    .rept 10 index digit
        .db digit*10
    .endr
    .dsb 6,$FF
.endm

; BCD를 변환하고 초당 75섹터 기준으로 필드 사이의 위치를 고정소수점으로 보간한다.
; Track 19·20·21·26·27은 이 280바이트 구조를 공유한다.
; 초와 분을 CD 섹터로 환산한다. 각 표에는 하위 바이트가 먼저 모이고 상위 바이트가 뒤따른다.
; 응답 사이의 경과 필드 표도 같은 방식이다. 표 길이를 바꾸면 뒤의 CD 작업 영역까지 이동한다.
.macro EventClockData
    BcdTens
    SectorLookup 60,75
    SectorLookup 4,4500
    .dsb 4,0   ; phase stamp, phase field, valid, fraction
    .rept 16 index age
        .db <(age*321+128)
    .endr
    .rept 16 index age
        .db >(age*321+128)
    .endr
    .dw 0      ; sampled position
    .db 0,1    ; fresh flag, poll wait
    .dsb 6,0   ; poll distance, quarter, CD frames, budget, hold seconds
    .dsb 10,0  ; hold fields and bus state
    .db $DD,10
    .dsb 8,0   ; command parameters
    .dsb 10,0  ; subchannel Q response
    .dsb 8,0   ; saved parameters
    .dsb $34,0 ; saved CD workspace
.endm


; 연속된 타일 16개를 만든다. 팔레트 번호는 한 바이트에 4비트씩 두 개를 담는다.
.macro BatPair args tile, colors
    .dw tile + ((colors & $0F) << 12)
    .dw tile + 1 + ((colors & $F0) << 8)
.endm
.macro BatRow16 args first,p0,p1,p2,p3,p4,p5,p6,p7
    BatPair first,p0
    BatPair first+2,p1
    BatPair first+4,p2
    BatPair first+6,p3
    BatPair first+8,p4
    BatPair first+10,p5
    BatPair first+12,p6
    BatPair first+14,p7
.endm

; $5648에 3바이트만 복사한다. STA의 피연산자 $0002는 대상에 남긴다.
.macro RestoreRowPrefix
    lda ($04)
    .db $8D ; STA absolute
.endm

; 조립 뒤 자막 및 그래픽 도구가 예약 영역을 채운다. 번역과 그림의 편집 원본은 Import에 있다.
.include "opening.inc"
.include "events.inc"
.include "track22.inc"
.include "ending.inc"
.include "boss.inc"
.include "combat.inc"
