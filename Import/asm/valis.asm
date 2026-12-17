; Valis Korean v1.0.2 | HuC6280 definitions and module assembly order
; M<decimal module>_<hex byte offset>_<hex byte count> identifies a fixed payload range.
; tools/patch.py::assemble_sections adds the offset to the module's Track 02 sector * 2048.
; .org is the offset within an 8 KiB page. Resolve CPU addresses through the live MPRs and RAM copies.
; For external branches, <(target - next PC) encodes the displacement at the execution address.

; WLA uses $2010-byte link banks. Only named sections are copied, with .org checked modulo $2000.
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

; Collision and movement limits use logical map X, independent of the queued BXR value.
.define MapXLo $3A57
.define MapXHi $3A58

; The shared uploader executes in writable CD RAM. A/Y point to the coverage and ink planes.
; At the SAT entry, A holds the byte count and X/Y hold the source pointer, low byte first.
.define sharedTileTransfer $BF18
.define sharedInkTransfer1 $BF1F
.define sharedInkTransfer2 $BF26
.define sharedSatTransfer $BF3B
; $BF00 takes source low/high in A/Y. Send 64 bytes, then repeat the 32 ink bytes for planes 2 and 3.
; The routine rewrites its own TIA operands. Keep the four addresses above in sync with the code.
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

; Skip an empty SAT upload. Only the low length byte is patched, so the maximum is 255 bytes.
  ; Enter at $BF2E to upload SAT records directly.
  cmp #0
  beq +
  sta sharedSatTransfer+5.w
  stx sharedSatTransfer+1.w
  sty sharedSatTransfer+2.w

SharedSatOp\@:
  tia $FFFF,$0002,1
+:
  rts
  ; Check each expansion against the TIA opcodes in the relocated $BF00 image.
  .assert SharedTileOp\@ - SharedOutputStart\@ == sharedTileTransfer - $BF00
  .assert SharedInkOp1\@ - SharedOutputStart\@ == sharedInkTransfer1 - $BF00
  .assert SharedInkOp2\@ - SharedOutputStart\@ == sharedInkTransfer2 - $BF00
  .assert SharedSatOp\@ - SharedOutputStart\@ == sharedSatTransfer - $BF00
.endm

 ; Emit all low bytes before all high bytes so one index selects both halves of a sector count.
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

; Tracks 19, 20, 21, 26 and 27 share the same 280-byte clock layout.
; BcdTens converts a high nibble to tens. Entries A-F map to $FF.
; Convert seconds and minutes to 75 Hz CD sectors using split low/high tables.
; Interpolate by field age in 1/256 sectors (321 per field, rounded by 128). CD workspace follows.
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


; BatRow16 emits consecutive tile IDs. Each palette byte selects the even tile first (low nibble).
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

; Restore only three bytes at $5648. The existing STA operand ($0002) remains in RAM.
.macro RestoreRowPrefix
    lda ($04)
    .db $8D ; STA absolute
.endm

; After linking, the asset builders fill reserved ranges from Import. Gaps retain original disc data.
.include "opening.inc"
.include "events.inc"
.include "track22.inc"
.include "ending.inc"
.include "boss.inc"
.include "combat.inc"
