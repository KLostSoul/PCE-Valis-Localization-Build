; Valis Korean v1.0.2 | Combat entry, logical map X and display edge correction
; Modules 100-107 occupy fixed ranges. Check each expansion when changing a shared macro.

; Restore MPR6 from the stack. Increment $4114:$4113 only when $4115 is nonzero.
.macro EnterStage
    pla
    tam #$40
    lda $4115
    beq +
    inc $4113
    bne +
    inc $4114
+:
    jmp $425D
.endm
; Redirect the original five-byte entry sequence without moving the following instruction.
.macro JumpToStageEntry
    jmp $4100
    nop
    nop
.endm

; Collision and both limits read MapXLo/Hi. The displayed scroll position may already be clamped.
; LDA preserves the low-byte ADC carry for the caller's high-byte addition.
.macro ReadCollisionMapX
    lda MapXLo
    adc.b $48
    lda MapXHi
.endm

; Move the map by target minus logical X ($4F:$4E). Assign the remaining motion to $2802:$2801.
; Both targets ($0080 right, $07FF left) share the subtraction to leave room for the edge check.
.macro ReadLimitMapX
    ; At the right limit, reject $49:$48 >= $8C00 using the high byte alone.
    lda.b $49
    cmp #$8C
    bcc +
    rts
+:
    lda #$80
    ldy #$00
    ; Both paths enter at $6EE1 with target low/high in A/Y. PLA preserves the carry set by SEC.
    pha
    lda MapXHi
    and #$07
    sta.b $4F
    sec
    pla
    sbc MapXLo
    sta.b $4E
    tya
    sbc.b $4F
    sta.b $4F
    sec
    lda.b $48
    sbc.b $4E
    sta $2801
    lda.b $49
    sbc.b $4F
    sta $2802
    lda.b $4E
    sta.b $48
    lda.b $4F
    sta.b $49
    jmp $6FCA
.endm

; $5362 commits the previous BXR buffer. Prepare the next display X at $5376.
; Shift bit 7 of the 9.7 fixed-point low byte into carry. Leave $3A40/$3A41 and map X intact.
.macro QueueDisplayX
    lda $3A40
    sta $3E4F
    asl a
    lda $3A41
    jmp $6F93
.endm

.macro LeftLimitAndEdge
    lda #$FF
    ldy #$07
    jmp $6EE1
    ; QueueDisplayX enters at $6F93. ROL forms (X >> 7) & $FF from the saved carry and high byte.
    ; Probe only one pixel before ($FF) or after ($01) a 256-pixel boundary.
    sta $3E50
    rol a
    cmp #$FF
    beq +
    cmp #$01
    bne ++
+:
    ; Start with column $3A53 >> 4. For the left edge use the preceding column. $4A43 masks X to four bits.
    lda $3A53
    lsr a
    lsr a
    lsr a
    lsr a
    tax
    lda $3E50
    and #$01
    beq +
    dex
+:
    sec
    lda $3A55
    sbc #$07
    lsr a
    lsr a
    lsr a
    lsr a
    tay
    jmp $6F0F
++:
    rts
.endm

; $4A43 restores MPR6 but uses $49. Preserve the interrupted code's scratch byte across the lookup.
.macro ClampMissingPage
    lda.b $49
    pha
    jsr $4A43
    plx
    stx.b $49
    cmp #$00
    bne +
    ; At $6F0F, a nonzero adjacent map ID leaves scrolling untouched. For a missing page,
    ; round the queued X down on the right or up on the left. Never write the clamp back to map X.
    stz $3E4F
    lda $3E50
    and #$01
    beq +
    inc $3E50
+:
    rts
.endm

; Internal stages 8, 11 and 13 (M104, M106 and M107) replace $BA7C-$BA82.
; Logical X starts at $07FF even when the displayed X at $3A40/$3A41 is aligned to $0000.
; Keep the ASL carry for the native ROL A at $BA83. At in-tile X = $0F the original
; stores at $BA8E/$BA91 clear auto-scroll ($2827/$2828), allowing boss entry to complete.
.macro ReadAutoScrollStopMapX
    lda MapXLo
    asl a
    lda MapXHi
.endm

; See doc/korean-source-structure-map.md for module ranges and edge checks.

; ===== Module 100 / sector 11522 =====

.bank 87 slot 0
.org $0100
.section "M100_000100_0013" force
M100_00100_StageEntry:
    EnterStage
.ends

.bank 87 slot 0
.org $01F0
.section "M100_0001F0_0005" force
M100_001F0_StageEntryJump:
    JumpToStageEntry
.ends

.bank 87 slot 0
.org $02F7
.section "M100_0002F7_0003" force
M100_002F7:
    jsr $BCB3
.ends

.bank 87 slot 0
.org $0950
.section "M100_000950_0008" force
M100_00950_CollisionMapX:
    ReadCollisionMapX
.ends

.bank 87 slot 0
.org $1376
.section "M100_001376_000D" force
    QueueDisplayX
.ends

.bank 88 slot 0
.org $0ED6
.section "M100_002ED6_0039" force
M100_02ED6_RightLimitMapX:
    ReadLimitMapX
.ends

.bank 88 slot 0
.org $0F0F
.section "M100_002F0F_001B" force
    ClampMissingPage
.ends

.bank 88 slot 0
.org $0F8C
.section "M100_002F8C_0032" force
M100_02F8C_LeftLimitMapX:
    LeftLimitAndEdge
.ends

.bank 89 slot 0
.org $1803
.section "M100_007803_0003" force
M100_07803:
    jsr $BBF7
.ends

.bank 89 slot 0
.org $184E
.section "M100_00784E_0003" force
M100_0784E:
    jsr $BC73
.ends

.bank 89 slot 0
.org $1912
.section "M100_007912_0003" force
M100_07912:
    jsr $BC73
.ends

.bank 89 slot 0
.org $1BF7
.section "M100_007BF7_02F4" force
M100_07BF7_BossEvent:
    php
    phx
    cmp #$09
    bne M100_07C6E
    ldx $2300
    cpx #$01
    bne M100_07C6E
    ldx $BFCA
    bne M100_07C6E
    inc $BFCA
    pha
    phy
    ldx #$07
M100_07C10:
    lda.b $F8,x
    pha
    dex
    bpl M100_07C10
    tma #$40
    pha
    lda #$76
    tam #$40
    lda #$02
    sta.b $F8
    stz.b $F9
    stz.b $FA
    lda #$C0
    sta.b $FB
    stz.b $FC
    lda #$32
    sta.b $FD
    lda #$94
    sta.b $FE
    lda #$01
    sta.b $FF
    jsr $E009
    cmp #$00
    bne M100_07C60
    lda $C000
    cmp #$54
    bne M100_07C60
    lda $C001
    cmp #$31
    bne M100_07C60
    lda $C002
    cmp #$30
    bne M100_07C60
    lda $C003
    cmp #$4B
    bne M100_07C60
    jsr $CDBA
    inc $BFCB
M100_07C60:
    pla
    tam #$40
    clx
M100_07C64:
    pla
    sta.b $F8,x
    inx
    cpx #$08
    bcc M100_07C64
    ply
    pla
M100_07C6E:
    plx
    plp
    jmp $B91A
    jsr $E012
    php
    pha
    cmp #$00
    bne M100_07C9A
    lda $2315
    cmp #$09
    bne M100_07C9A
    lda $BFCB
    beq M100_07C9A
    stz $4113
    stz $4114
    stz $BFCC
    stz $BFCD
    stz $BFCF
    inc $4115
M100_07C9A:
    pla
    plp
    rts
    pha
    lda $4115
    beq M100_07CA9
    inc $BFD1
    stz $4115
M100_07CA9:
    stz $BFCA
    stz $BFCB
    pla
    jmp $5409
    php
    pha
    lda $BFD1
    beq M100_07CBF
    stz $BFD1
    bra M100_07CF3
M100_07CBF:
    lda $4115
    ora $BFD0
    ora $BFD2
    beq M100_07CF3
    phx
    phy
    lda.b $40
    pha
    lda.b $41
    pha
    lda.b $42
    pha
    lda.b $43
    pha
    tma #$40
    pha
    lda #$76
    tam #$40
    jsr $BCF8
    pla
    tam #$40
    pla
    sta.b $43
    pla
    sta.b $42
    pla
    sta.b $41
    pla
    sta.b $40
    ply
    plx
M100_07CF3:
    pla
    plp
    jmp $52D0
    lda $4115
    bne M100_07D00
    jmp $BD74
M100_07D00:
    ldx $BFCC
    lda $C005,x
    cmp #$FF
    beq M100_07D74
    lda $4113
    cmp $C006,x
    lda $4114
    sbc $C007,x
    bcc M100_07D27
    txa
    clc
    adc #$0A
    tax
    stx $BFCC
    stz $BFCD
    stz $BFCF
    rts
M100_07D27:
    lda $BFCD
    bne M100_07D45
    lda $C008,x
    sta $BFC8
    lda $C009,x
    sta $BFC9
    lda $C00A,x
    clc
    adc $C00C,x
    sta $BFCE
    inc $BFCD
M100_07D45:
    lda $BFCF
    cmp $BFCE
    beq M100_07D5B
    jsr $BDE7
    lda $BFCF
    cmp $BFCE
    beq M100_07D5B
    jmp $BDE7
M100_07D5B:
    ldx $BFCC
    lda $4113
    cmp $C004,x
    lda $4114
    sbc $C005,x
    bcs M100_07D6D
    rts
M100_07D6D:
    jsr $BF43
    jmp $BE3B
    rts
M100_07D74:
    lda $BFD2
    beq M100_07D7F
    stz $BFD2
    jsr $BF53
M100_07D7F:
    ldx $BFD0
    beq M100_07D97
    jsr $BF58
    jsr $BD9B
    ldx $BFD0
    beq M100_07D97
    jsr $BD9B
    ldx $BFD0
    bne M100_07D9A
M100_07D97:
    stz $4115
M100_07D9A:
    rts
    dex
    stx $BFCF
    stx $BFD0
    cpx #$15
    bcs M100_07DB0
    php
    sei
    jsr $BE1E
    jsr $BF18
    plp
    rts
M100_07DB0:
    php
    sei
    jsr $BE1E
    lda #$7D
    tam #$40
    cpx #$2A
    bne M100_07DC6
    tia $DE00,$0002,$0080
    bra M100_07DCD
M100_07DC6:
    tia $DF80,$0002,$0080
M100_07DCD:
    lda #$76
    tam #$40
    plp
    rts
    php
    sei
    ldx #$DF
    stx $0402
    ldx #$01
    stx $0403
    sta $0404
    sty $0405
    plp
    rts
    lda $BFC8
    sta.b $40
    lda $BFC9
    sta.b $41
    jsr $BF63
    lda.b $40
    sta $BFC8
    lda.b $41
    sta $BFC9
    jsr $BE10
    inc $BFCF
    lda $BFCF
    cmp $BFD0
    bcc M100_07E0F
    sta $BFD0
M100_07E0F:
    rts
    php
    sei
    jsr $BE1E
    lda #$C0
    ldy #$CD
    jsr $BF00
    plp
    rts
    jsr $5165
    lda $BFCF
    asl
    tax
    st0 #$00
    lda $BF66,x
    sta.w $0002
    lda $BF67,x
    sta.w $0003
    st0 #$02
    lda #$02
    sta.b $F7
    rts
    ldx $BFCC
    lda $C00A,x
    sta $BFD3
    lda $C00B,x
    sta.b $40
    stz.b $41
    lda #$E7
    ldy $C00C,x
    beq M100_07E54
    lda #$E7
M100_07E54:
    sta $BFD6
    lda #$34
    sta.b $43
    clx
    cly
    lda $BE71
    cmp #$34
    beq M100_07E69
    lda #$34
    jsr $BFAC
M100_07E69:
    cpx $BFCE
    bne M100_07E6F
    rts
M100_07E6F:
    lda $3400,y
    iny
    ora $3400,y
    bne M100_07ED5
    dey
    lda $BFD6
    sta $3400,y
    iny
    iny
    lda.b $40
    sta $3400,y
    iny
    lda.b $41
    sta $3400,y
    iny
    lda $BF94,x
    sta $3400,y
    iny
    lda #$01
    cpx #$14
    bcc M100_07E9C
    lda #$03
M100_07E9C:
    sta $3400,y
    iny
    lda #$8D
    sta $3400,y
    iny
    cla
    sta $3400,y
    inx
    lda.b $40
    clc
    adc #$10
    sta.b $40
    bcc M100_07EB6
    inc.b $41
M100_07EB6:
    dec $BFD3
    bne M100_07ED2
    phx
    ldx $BFCC
    lda $C00C,x
    sta $BFD3
    lda $C00D,x
    sta.b $40
    stz.b $41
    lda #$F7
    sta $BFD6
    plx
M100_07ED2:
    iny
    bra M100_07EDA
M100_07ED5:
    tya
    clc
    adc #$07
    tay
M100_07EDA:
    bne M100_07E69
    inc.b $43
    lda.b $43
    cmp #$36
    beq M100_07EEA
    jsr $BFAC
    jmp $BE69
M100_07EEA:
    rts
.ends

.bank 89 slot 0
.org $1F00
.section "M100_007F00_00D9" force
; The boss uploader patches the tile source and its two ink copies at runtime. Each cell advances by $40 source bytes.
M100_07F00_BossTransfer:
    sta $BF19
    sty $BF1A
    clc
    adc #$20
    sta $BF20
    sta $BF27
    tya
    adc #$00
    sta $BF21
    sta $BF28
    tia $FFFF,$0002,$0040
    tia $FFFF,$0002,$0020
    tia $FFFF,$0002,$0020
    rts
    cmp #$00
    beq M100_07F42
    sta $BF40
    stx $BF3C
    sty $BF3D
    tia $FFFF,$0002,$0001
M100_07F42:
    rts
    lda $BFD2
    bne M100_07F52
    inc $BFD2
    lda #$FF
    ldy #$01
    jmp $BDD3
M100_07F52:
    rts
    cla
    cly
    jmp $BDD3
    stz $CDC0
    tii $CDC0,$CDC1,$003F
    rts
    jmp $CDBD
; VDC word addresses and their corresponding sprite pattern numbers.
.define BossPatternAddr00 $2680
.define BossPatternAddr01 $2780
.define BossPatternAddr02 $2880
.define BossPatternAddr03 $28C0
.define BossPatternAddr04 $2980
.define BossPatternAddr05 $29C0
.define BossPatternAddr06 $2A80
.define BossPatternAddr07 $2AC0
.define BossPatternAddr08 $2B80
.define BossPatternAddr09 $2BC0
.define BossPatternAddr10 $2C40
.define BossPatternAddr11 $2C80
.define BossPatternAddr12 $2D40
.define BossPatternAddr13 $2D80
.define BossPatternAddr14 $2DC0
.define BossPatternAddr15 $2E40
.define BossPatternAddr16 $2E80
.define BossPatternAddr17 $2F40
.define BossPatternAddr18 $2F80
.define BossPatternAddr19 $2FC0
.define BossPatternAddr20 $7F80
.define BossPatternAddr21 $7F00
.define BossPatternAddr22 $7FC0
BossVramWords:
    .dw BossPatternAddr00, BossPatternAddr01, BossPatternAddr02, BossPatternAddr03
    .dw BossPatternAddr04, BossPatternAddr05, BossPatternAddr06, BossPatternAddr07
    .dw BossPatternAddr08, BossPatternAddr09, BossPatternAddr10, BossPatternAddr11
    .dw BossPatternAddr12, BossPatternAddr13, BossPatternAddr14, BossPatternAddr15
    .dw BossPatternAddr16, BossPatternAddr17, BossPatternAddr18, BossPatternAddr19
    .dw BossPatternAddr20, BossPatternAddr21, BossPatternAddr22
BossPatternNumbers:
    .db BossPatternAddr00 >> 5 & $FF, BossPatternAddr01 >> 5 & $FF, BossPatternAddr02 >> 5 & $FF, BossPatternAddr03 >> 5 & $FF
    .db BossPatternAddr04 >> 5 & $FF, BossPatternAddr05 >> 5 & $FF, BossPatternAddr06 >> 5 & $FF, BossPatternAddr07 >> 5 & $FF
    .db BossPatternAddr08 >> 5 & $FF, BossPatternAddr09 >> 5 & $FF, BossPatternAddr10 >> 5 & $FF, BossPatternAddr11 >> 5 & $FF
    .db BossPatternAddr12 >> 5 & $FF, BossPatternAddr13 >> 5 & $FF, BossPatternAddr14 >> 5 & $FF, BossPatternAddr15 >> 5 & $FF
    .db BossPatternAddr16 >> 5 & $FF, BossPatternAddr17 >> 5 & $FF, BossPatternAddr18 >> 5 & $FF, BossPatternAddr19 >> 5 & $FF
    .db BossPatternAddr20 >> 5 & $FF, BossPatternAddr21 >> 5 & $FF, BossPatternAddr22 >> 5 & $FF
    .db $00
    sta $BE71
    sta $BE75
    sta $BE7E
    sta $BE85
    sta $BE8B
    sta $BE92
    sta $BE9E
    sta $BEA4
    sta $BEA9
    rts
    .db $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00
    .db $00
.ends

.bank 90 slot 0
.org $0C06
.section "M100_008C06_0003" force
M100_08C06:
    jsr $BC9D
.ends

.bank 91 slot 0
.org $1359
.section "M100_02D359_000A" force
M100_2D359:
    .db $00, $00, $00, $08, $FF, $FF, $19, $00, $00, $00
.ends

; ===== Module 101 / sector 11650 =====

.bank 92 slot 0
.org $0100
.section "M101_000100_0013" force
M101_00100_StageEntry:
    EnterStage
.ends

.bank 92 slot 0
.org $01F0
.section "M101_0001F0_0005" force
M101_001F0_StageEntryJump:
    JumpToStageEntry
.ends

.bank 92 slot 0
.org $02F7
.section "M101_0002F7_0003" force
M101_002F7:
    jsr $BC47
.ends

.bank 92 slot 0
.org $0950
.section "M101_000950_0008" force
M101_00950_CollisionMapX:
    ReadCollisionMapX
.ends

.bank 92 slot 0
.org $1376
.section "M101_001376_000D" force
    QueueDisplayX
.ends

.bank 93 slot 0
.org $0ED6
.section "M101_002ED6_0039" force
M101_02ED6_RightLimitMapX:
    ReadLimitMapX
.ends

.bank 93 slot 0
.org $0F0F
.section "M101_002F0F_001B" force
    ClampMissingPage
.ends

.bank 93 slot 0
.org $0F8C
.section "M101_002F8C_0032" force
M101_02F8C_LeftLimitMapX:
    LeftLimitAndEdge
.ends

.bank 94 slot 0
.org $1803
.section "M101_007803_0003" force
M101_07803:
    jsr $BBF7
.ends

.bank 94 slot 0
.org $184E
.section "M101_00784E_0003" force
M101_0784E:
    jsr $BC1D
.ends

.bank 94 slot 0
.org $1912
.section "M101_007912_0003" force
M101_07912:
    jsr $BC1D
.ends

.bank 94 slot 0
.org $1BF7
.section "M101_007BF7_02BD" force
M101_07BF7_BossEvent:
    php
    phx
    cmp #$0A
    bne M101_07C18
    ldx $2300
    cpx #$03
    bne M101_07C18
    ldx $BF74
    bne M101_07C18
    pha
    tma #$10
    pha
    lda #$6D
    tam #$10
    jsr $8200
    pla
    tam #$10
    pla
M101_07C18:
    plx
    plp
    jmp $B91A
    jsr $E012
    php
    pha
    cmp #$00
    bne M101_07C44
    lda $2315
    cmp #$0A
    bne M101_07C44
    lda $BF75
    beq M101_07C44
    stz $4113
    stz $4114
    stz $BF76
    stz $BF77
    stz $BF79
    inc $4115
M101_07C44:
    pla
    plp
    rts
    php
    pha
    lda $4115
    ora $BF7A
    ora $BF7C
    beq M101_07C7D
    phx
    phy
    lda.b $40
    pha
    lda.b $41
    pha
    lda.b $42
    pha
    lda.b $43
    pha
    tma #$40
    pha
    lda #$6F
    tam #$40
    jsr $BC82
    pla
    tam #$40
    pla
    sta.b $43
    pla
    sta.b $42
    pla
    sta.b $41
    pla
    sta.b $40
    ply
    plx
M101_07C7D:
    pla
    plp
    jmp $52D0
    lda $4115
    bne M101_07C8A
    jmp $BD22
M101_07C8A:
    lda $2315
    cmp #$07
    bne M101_07C95
    stz $4115
    rts
M101_07C95:
    ldx $BF76
    lda $C082,x
    cmp #$FF
    bne M101_07CA2
    jmp $BD22
M101_07CA2:
    lda $4113
    cmp $C083,x
    lda $4114
    sbc $C084,x
    bcc M101_07CBF
    txa
    clc
    adc #$0A
    tax
    stx $BF76
    stz $BF77
    stz $BF79
    rts
M101_07CBF:
    lda $BF77
    bne M101_07CF3
    lda $C081,x
    sec
    sbc $4113
    tay
    lda $C082,x
    sbc $4114
    bcc M101_07CDA
    bne M101_07D1A
    cpy #$0C
    bcs M101_07D1A
M101_07CDA:
    lda $C085,x
    sta $BF72
    lda $C086,x
    sta $BF73
    lda $C087,x
    clc
    adc $C089,x
    sta $BF78
    inc $BF77
M101_07CF3:
    lda $BF79
    cmp $BF78
    beq M101_07D09
    jsr $BDA1
    lda $BF79
    cmp $BF78
    beq M101_07D09
    jmp $BDA1
M101_07D09:
    ldx $BF76
    lda $4113
    cmp $C081,x
    lda $4114
    sbc $C082,x
    bcs M101_07D1B
M101_07D1A:
    rts
M101_07D1B:
    jsr $BF43
    jmp $BDF8
    rts
    lda $BF7C
    beq M101_07D2D
    stz $BF7C
    jsr $BF56
M101_07D2D:
    ldx $BF7A
    beq M101_07D3A
    jsr $BD41
    ldx $BF7A
    bne M101_07D40
M101_07D3A:
    stz $4115
    jmp $BF5F
M101_07D40:
    rts
    dex
    stx $BF79
    stx $BF7A
    php
    sei
    jsr $BDDB
    ldx $BF79
    lda $C068,x
    pha
    txa
    asl
    tax
    lda $C036,x
    sta $BD67
    lda $C037,x
    sta $BD68
    pla
    tam #$40
    tia $FFFF,$0002,$0080
    lda #$6F
    tam #$40
    plp
    rts
    php
    sei
    ldx #$DF
    stx $0402
    ldx #$01
    stx $0403
    sta $0404
    sty $0405
    plp
    rts
    php
    sei
    lda #$DF
    sta $0402
    lda #$01
    sta $0403
    lda $0404
    sta $BF83
    lda $0405
    sta $BF84
    plp
    rts
    php
    sei
    jsr $BDDB
    lda $BF72
    ldy $BF73
    jsr $BF00
    plp
    clc
    lda $BF72
    adc #$40
    sta $BF72
    bcc M101_07DBE
    inc $BF73
M101_07DBE:
    inc $BF79
    lda $BF79
    cmp $BF7A
    bcc M101_07DCC
    sta $BF7A
M101_07DCC:
    rts
    php
    sei
    jsr $BDDB
    lda #$00
    ldy #$D2
    jsr $BF00
    plp
    rts
    jsr $5165
    lda $BF79
    asl
    tax
    st0 #$00
    lda $C004,x
    sta.w $0002
    lda $C005,x
    sta.w $0003
    st0 #$02
    lda #$02
    sta.b $F7
    rts
    ldx $BF76
    lda $C087,x
    sta $BF7D
    lda $C088,x
    sta $BF7E
    stz $BF7F
    lda #$E7
    ldy $C089,x
    beq M101_07E13
    lda #$E7
M101_07E13:
    sta $BF80
    stz.b $42
    lda #$34
    sta.b $43
    clx
    cpx $BF78
    bne M101_07E23
    rts
M101_07E23:
    lda.b $43
    cmp #$36
    bne M101_07E2A
    rts
M101_07E2A:
    cly
    lda ($42),y
    iny
    ora ($42),y
    bne M101_07EA6
    lda #$00
    sta ($42),y
    lda $BF80
    dey
    sta ($42),y
    iny
    iny
    lda $BF7E
    sta ($42),y
    iny
    lda $BF7F
    sta ($42),y
    iny
    phx
    txa
    asl
    tax
    lda $C004,x
    lsr
    lsr
    lsr
    lsr
    lsr
    sta $BF82
    lda $C005,x
    asl
    asl
    asl
    ora $BF82
    sta ($42),y
    lda $C005,x
    lsr
    lsr
    lsr
    lsr
    lsr
    iny
    sta ($42),y
    plx
    iny
    lda #$8D
    sta ($42),y
    iny
    cla
    sta ($42),y
    inx
    lda $BF7E
    clc
    adc #$10
    sta $BF7E
    bcc M101_07E88
    inc $BF7F
M101_07E88:
    dec $BF7D
    bne M101_07EA6
    phx
    ldx $BF76
    lda $C089,x
    sta $BF7D
    lda $C08A,x
    sta $BF7E
    stz $BF7F
    lda #$F7
    sta $BF80
    plx
M101_07EA6:
    lda.b $42
    clc
    adc #$08
    sta.b $42
    bcc M101_07EB1
    inc.b $43
M101_07EB1:
    jmp $BE1D
.ends

.bank 94 slot 0
.org $1F00
.section "M101_007F00_0085" force
M101_07F00_BossTransfer:
    sta $BF19
    sty $BF1A
    clc
    adc #$20
    sta $BF20
    sta $BF27
    tya
    adc #$00
    sta $BF21
    sta $BF28
    tia $FFFF,$0002,$0040
    tia $FFFF,$0002,$0020
    tia $FFFF,$0002,$0020
    rts
    cmp #$00
    beq M101_07F42
    sta $BF40
    stx $BF3C
    sty $BF3D
    tia $FFFF,$0002,$0001
M101_07F42:
    rts
    lda $BF7C
    bne M101_07F55
    inc $BF7C
    jsr $BD87
    lda #$FF
    ldy #$01
    jmp $BD73
M101_07F55:
    rts
    lda $BF83
    ldy $BF84
    jmp $BD73
    stz $BF74
    stz $BF75
    rts
    lda $2315
    cmp #$07
    bne M101_07F71
    tst #$FF,$BF7A
M101_07F71:
    rts
    .db $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00
    .db $00, $00, $00
.ends

.bank 95 slot 0
.org $12AD
.section "M101_0092AD_0005" force
M101_092AD:
    jsr $BF66
    nop
    nop
.ends

.bank 96 slot 0
.org $0200
.section "M101_01A200_0061" force
M101_1A200_BossBankTransfer:
    phy
    ldx #$07
M101_1A203:
    lda.b $F8,x
    pha
    dex
    bpl M101_1A203
    tma #$40
    pha
    lda #$6F
    tam #$40
    lda #$03
    sta.b $F8
    stz.b $F9
    stz.b $FA
    lda #$C0
    sta.b $FB
    stz.b $FC
    lda #$32
    sta.b $FD
    lda #$96
    sta.b $FE
    lda #$01
    sta.b $FF
    jsr $E009
    cmp #$00
    bne M101_1A253
    lda $C000
    cmp #$54
    bne M101_1A253
    lda $C001
    cmp #$32
    bne M101_1A253
    lda $C002
    cmp #$0A
    bne M101_1A253
    lda $C003
    cmp #$43
    bne M101_1A253
    inc $BF74
    inc $BF75
M101_1A253:
    pla
    tam #$40
    clx
M101_1A257:
    pla
    sta.b $F8,x
    inx
    cpx #$08
    bcc M101_1A257
    ply
    rts
.ends

.bank 97 slot 0
.org $1359
.section "M101_02D359_0012" force
M101_2D359:
    .db $00, $00, $00, $08, $FF, $FF, $19, $00, $FF, $FF, $00, $50, $FF, $FF, $5F, $00
    .db $00, $00
.ends

; ===== Module 102 / sector 11778 =====

.bank 98 slot 0
.org $0100
.section "M102_000100_0013" force
M102_00100_StageEntry:
    EnterStage
.ends

.bank 98 slot 0
.org $01F0
.section "M102_0001F0_0005" force
M102_001F0_StageEntryJump:
    JumpToStageEntry
.ends

.bank 98 slot 0
.org $02F7
.section "M102_0002F7_0003" force
M102_002F7:
    jsr $BC6A
.ends

.bank 98 slot 0
.org $0950
.section "M102_000950_0008" force
M102_00950_CollisionMapX:
    ReadCollisionMapX
.ends

.bank 98 slot 0
.org $1376
.section "M102_001376_000D" force
    QueueDisplayX
.ends

.bank 99 slot 0
.org $0ED6
.section "M102_002ED6_0039" force
M102_02ED6_RightLimitMapX:
    ReadLimitMapX
.ends

.bank 99 slot 0
.org $0F0F
.section "M102_002F0F_001B" force
    ClampMissingPage
.ends

.bank 99 slot 0
.org $0F8C
.section "M102_002F8C_0032" force
M102_02F8C_LeftLimitMapX:
    LeftLimitAndEdge
.ends

.bank 100 slot 0
.org $1803
.section "M102_007803_0003" force
M102_07803:
    jsr $BBF7
.ends

.bank 100 slot 0
.org $184E
.section "M102_00784E_0003" force
M102_0784E:
    jsr $BC20
.ends

.bank 100 slot 0
.org $1912
.section "M102_007912_0003" force
M102_07912:
    jsr $BC20
.ends

.bank 100 slot 0
.org $1BF7
.section "M102_007BF7_02E0" force
M102_07BF7_BossEvent:
    php
    phx
    cmp #$0B
    bne M102_07C1B
    ldx $2300
    cpx #$04
    bne M102_07C1B
    ldx $BF76
    bne M102_07C1B
    pha
    tma #$10
    pha
    lda #$6C
    tam #$10
    jsr $9D00
    pla
    tam #$10
    pla
    jmp $BC4A
M102_07C1B:
    plx
    plp
    jmp $B91A
    jsr $E012
    php
    pha
    cmp #$00
    bne M102_07C47
    lda $2315
    cmp #$0B
    bne M102_07C47
    lda $BF77
    beq M102_07C47
    stz $4113
    stz $4114
    stz $BF78
    stz $BF79
    stz $BF7B
    inc $4115
M102_07C47:
    pla
    plp
    rts
    plx
    plp
    jsr $B91A
    php
    pha
    phx
    lda $BF77
    beq M102_07C66
    ldx #$08
M102_07C59:
    lda #$01
    sta $2432
M102_07C5E:
    lda $2432
    bne M102_07C5E
    dex
    bne M102_07C59
M102_07C66:
    plx
    pla
    plp
    rts
    php
    pha
    lda $4115
    ora $BF7C
    ora $BF7E
    beq M102_07CA0
    phx
    phy
    lda.b $40
    pha
    lda.b $41
    pha
    lda.b $42
    pha
    lda.b $43
    pha
    tma #$40
    pha
    lda #$6D
    tam #$40
    jsr $BCA5
    pla
    tam #$40
    pla
    sta.b $43
    pla
    sta.b $42
    pla
    sta.b $41
    pla
    sta.b $40
    ply
    plx
M102_07CA0:
    pla
    plp
    jmp $52D0
    lda $4115
    bne M102_07CAD
    jmp $BD45
M102_07CAD:
    lda $2315
    cmp #$07
    bne M102_07CB8
    stz $4115
    rts
M102_07CB8:
    ldx $BF78
    lda $C082,x
    cmp #$FF
    bne M102_07CC5
    jmp $BD45
M102_07CC5:
    lda $4113
    cmp $C083,x
    lda $4114
    sbc $C084,x
    bcc M102_07CE2
    txa
    clc
    adc #$0A
    tax
    stx $BF78
    stz $BF79
    stz $BF7B
    rts
M102_07CE2:
    lda $BF79
    bne M102_07D16
    lda $C081,x
    sec
    sbc $4113
    tay
    lda $C082,x
    sbc $4114
    bcc M102_07CFD
    bne M102_07D3D
    cpy #$0C
    bcs M102_07D3D
M102_07CFD:
    lda $C085,x
    sta $BF74
    lda $C086,x
    sta $BF75
    lda $C087,x
    clc
    adc $C089,x
    sta $BF7A
    inc $BF79
M102_07D16:
    lda $BF7B
    cmp $BF7A
    beq M102_07D2C
    jsr $BDC4
    lda $BF7B
    cmp $BF7A
    beq M102_07D2C
    jmp $BDC4
M102_07D2C:
    ldx $BF78
    lda $4113
    cmp $C081,x
    lda $4114
    sbc $C082,x
    bcs M102_07D3E
M102_07D3D:
    rts
M102_07D3E:
    jsr $BF43
    jmp $BE1B
    rts
    lda $BF7E
    beq M102_07D50
    stz $BF7E
    jsr $BF56
M102_07D50:
    ldx $BF7C
    beq M102_07D5D
    jsr $BD64
    ldx $BF7C
    bne M102_07D63
M102_07D5D:
    stz $4115
    jmp $BF5F
M102_07D63:
    rts
    dex
    stx $BF7B
    stx $BF7C
    php
    sei
    jsr $BDFE
    ldx $BF7B
    lda $C068,x
    pha
    txa
    asl
    tax
    lda $C036,x
    sta $BD8A
    lda $C037,x
    sta $BD8B
    pla
    tam #$40
    tia $FFFF,$0002,$0080
    lda #$6D
    tam #$40
    plp
    rts
    php
    sei
    ldx #$DF
    stx $0402
    ldx #$01
    stx $0403
    sta $0404
    sty $0405
    plp
    rts
    php
    sei
    lda #$DF
    sta $0402
    lda #$01
    sta $0403
    lda $0404
    sta $BF85
    lda $0405
    sta $BF86
    plp
    rts
    php
    sei
    jsr $BDFE
    lda $BF74
    ldy $BF75
    jsr $BF00
    plp
    clc
    lda $BF74
    adc #$40
    sta $BF74
    bcc M102_07DE1
    inc $BF75
M102_07DE1:
    inc $BF7B
    lda $BF7B
    cmp $BF7C
    bcc M102_07DEF
    sta $BF7C
M102_07DEF:
    rts
    php
    sei
    jsr $BDFE
    lda #$00
    ldy #$D5
    jsr $BF00
    plp
    rts
    jsr $5165
    lda $BF7B
    asl
    tax
    st0 #$00
    lda $C004,x
    sta.w $0002
    lda $C005,x
    sta.w $0003
    st0 #$02
    lda #$02
    sta.b $F7
    rts
    ldx $BF78
    lda $C087,x
    sta $BF7F
    lda $C088,x
    sta $BF80
    stz $BF81
    lda #$E7
    ldy $C089,x
    beq M102_07E36
    lda #$E7
M102_07E36:
    sta $BF82
    stz.b $42
    lda #$34
    sta.b $43
    clx
    cpx $BF7A
    bne M102_07E46
    rts
M102_07E46:
    lda.b $43
    cmp #$36
    bne M102_07E4D
    rts
M102_07E4D:
    cly
    lda ($42),y
    iny
    ora ($42),y
    bne M102_07EC9
    lda #$00
    sta ($42),y
    lda $BF82
    dey
    sta ($42),y
    iny
    iny
    lda $BF80
    sta ($42),y
    iny
    lda $BF81
    sta ($42),y
    iny
    phx
    txa
    asl
    tax
    lda $C004,x
    lsr
    lsr
    lsr
    lsr
    lsr
    sta $BF84
    lda $C005,x
    asl
    asl
    asl
    ora $BF84
    sta ($42),y
    lda $C005,x
    lsr
    lsr
    lsr
    lsr
    lsr
    iny
    sta ($42),y
    plx
    iny
    lda #$8D
    sta ($42),y
    iny
    cla
    sta ($42),y
    inx
    lda $BF80
    clc
    adc #$10
    sta $BF80
    bcc M102_07EAB
    inc $BF81
M102_07EAB:
    dec $BF7F
    bne M102_07EC9
    phx
    ldx $BF78
    lda $C089,x
    sta $BF7F
    lda $C08A,x
    sta $BF80
    stz $BF81
    lda #$F7
    sta $BF82
    plx
M102_07EC9:
    lda.b $42
    clc
    adc #$08
    sta.b $42
    bcc M102_07ED4
    inc.b $43
M102_07ED4:
    jmp $BE40
.ends

.bank 100 slot 0
.org $1F00
.section "M102_007F00_0087" force
M102_07F00_BossTransfer:
    sta $BF19
    sty $BF1A
    clc
    adc #$20
    sta $BF20
    sta $BF27
    tya
    adc #$00
    sta $BF21
    sta $BF28
    tia $FFFF,$0002,$0040
    tia $FFFF,$0002,$0020
    tia $FFFF,$0002,$0020
    rts
    cmp #$00
    beq M102_07F42
    sta $BF40
    stx $BF3C
    sty $BF3D
    tia $FFFF,$0002,$0001
M102_07F42:
    rts
    lda $BF7E
    bne M102_07F55
    inc $BF7E
    jsr $BDAA
    lda #$FF
    ldy #$01
    jmp $BD96
M102_07F55:
    rts
    lda $BF85
    ldy $BF86
    jmp $BD96
    rts
    lda $2315
    cmp #$07
    bne M102_07F73
    tst #$FF,$BF7C
    bne M102_07F73
    stz $BF76
    stz $BF77
M102_07F73:
    rts
    .db $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00
    .db $00, $00, $00
.ends

.bank 101 slot 0
.org $0E07
.section "M102_008E07_0005" force
M102_08E07:
    jsr $BF60
    nop
    nop
.ends

.bank 102 slot 0
.org $1D00
.section "M102_019D00_0061" force
M102_19D00_BossBankTransfer:
    phy
    ldx #$07
M102_19D03:
    lda.b $F8,x
    pha
    dex
    bpl M102_19D03
    tma #$40
    pha
    lda #$6D
    tam #$40
    lda #$03
    sta.b $F8
    stz.b $F9
    stz.b $FA
    lda #$C0
    sta.b $FB
    stz.b $FC
    lda #$32
    sta.b $FD
    lda #$8B
    sta.b $FE
    lda #$01
    sta.b $FF
    jsr $E009
    cmp #$00
    bne M102_19D53
    lda $C000
    cmp #$54
    bne M102_19D53
    lda $C001
    cmp #$32
    bne M102_19D53
    lda $C002
    cmp #$0B
    bne M102_19D53
    lda $C003
    cmp #$43
    bne M102_19D53
    inc $BF76
    inc $BF77
M102_19D53:
    pla
    tam #$40
    clx
M102_19D57:
    pla
    sta.b $F8,x
    inx
    cpx #$08
    bcc M102_19D57
    ply
    rts
.ends

.bank 103 slot 0
.org $1359
.section "M102_02D359_0002" force
M102_2D359:
    .db $00, $00
.ends

; ===== Module 103 / sector 11906 =====

.bank 104 slot 0
.org $0100
.section "M103_000100_0013" force
M103_00100_StageEntry:
    EnterStage
.ends

.bank 104 slot 0
.org $01F0
.section "M103_0001F0_0005" force
M103_001F0_StageEntryJump:
    JumpToStageEntry
.ends

.bank 104 slot 0
.org $02F7
.section "M103_0002F7_0003" force
M103_002F7:
    jsr $BC47
.ends

.bank 104 slot 0
.org $0950
.section "M103_000950_0008" force
M103_00950_CollisionMapX:
    ReadCollisionMapX
.ends

.bank 104 slot 0
.org $1376
.section "M103_001376_000D" force
    QueueDisplayX
.ends

.bank 105 slot 0
.org $0ED6
.section "M103_002ED6_0039" force
M103_02ED6_RightLimitMapX:
    ReadLimitMapX
.ends

.bank 105 slot 0
.org $0F0F
.section "M103_002F0F_001B" force
    ClampMissingPage
.ends

.bank 105 slot 0
.org $0F8C
.section "M103_002F8C_0032" force
M103_02F8C_LeftLimitMapX:
    LeftLimitAndEdge
.ends

.bank 106 slot 0
.org $1803
.section "M103_007803_0003" force
M103_07803:
    jsr $BBF7
.ends

.bank 106 slot 0
.org $184E
.section "M103_00784E_0003" force
M103_0784E:
    jsr $BC1D
.ends

.bank 106 slot 0
.org $1912
.section "M103_007912_0003" force
M103_07912:
    jsr $BC1D
.ends

.bank 106 slot 0
.org $1BF7
.section "M103_007BF7_02DD" force
M103_07BF7_BossEvent:
    php
    phx
    cmp #$0C
    bne M103_07C18
    ldx $2300
    cpx #$06
    bne M103_07C18
    ldx $BFEA
    bne M103_07C18
    pha
    tma #$10
    pha
    lda #$6D
    tam #$10
    jsr $8200
    pla
    tam #$10
    pla
M103_07C18:
    plx
    plp
    jmp $B91A
    jsr $E012
    php
    pha
    cmp #$00
    bne M103_07C44
    lda $2315
    cmp #$0C
    bne M103_07C44
    lda $BFEB
    beq M103_07C44
    stz $4113
    stz $4114
    stz $BFEC
    stz $BFED
    stz $BFEF
    inc $4115
M103_07C44:
    pla
    plp
    rts
    php
    pha
    lda $4115
    ora $BFF0
    ora $BFF2
    beq M103_07C7D
    phx
    phy
    lda.b $40
    pha
    lda.b $41
    pha
    lda.b $42
    pha
    lda.b $43
    pha
    tma #$40
    pha
    lda #$6F
    tam #$40
    jsr $BC82
    pla
    tam #$40
    pla
    sta.b $43
    pla
    sta.b $42
    pla
    sta.b $41
    pla
    sta.b $40
    ply
    plx
M103_07C7D:
    pla
    plp
    jmp $52D0
    lda $4115
    bne M103_07C8A
    jmp $BD22
M103_07C8A:
    lda $2315
    cmp #$07
    bne M103_07C95
    stz $4115
    rts
M103_07C95:
    ldx $BFEC
    lda $C082,x
    cmp #$FF
    bne M103_07CA2
    jmp $BD22
M103_07CA2:
    lda $4113
    cmp $C083,x
    lda $4114
    sbc $C084,x
    bcc M103_07CBF
    txa
    clc
    adc #$0A
    tax
    stx $BFEC
    stz $BFED
    stz $BFEF
    rts
M103_07CBF:
    lda $BFED
    bne M103_07CF3
    lda $C081,x
    sec
    sbc $4113
    tay
    lda $C082,x
    sbc $4114
    bcc M103_07CDA
    bne M103_07D1A
    cpy #$0F
    bcs M103_07D1A
M103_07CDA:
    lda $C085,x
    sta $BFE8
    lda $C086,x
    sta $BFE9
    lda $C087,x
    clc
    adc $C089,x
    sta $BFEE
    inc $BFED
M103_07CF3:
    lda $BFEF
    cmp $BFEE
    beq M103_07D09
    jsr $BDA1
    lda $BFEF
    cmp $BFEE
    beq M103_07D09
    jmp $BDA1
M103_07D09:
    ldx $BFEC
    lda $4113
    cmp $C081,x
    lda $4114
    sbc $C082,x
    bcs M103_07D1B
M103_07D1A:
    rts
M103_07D1B:
    jsr $BEB1
    jmp $BDF5
    rts
    lda $BFF2
    beq M103_07D2D
    stz $BFF2
    jsr $BEC4
M103_07D2D:
    ldx $BFF0
    beq M103_07D3A
    jsr $BD41
    ldx $BFF0
    bne M103_07D40
M103_07D3A:
    stz $4115
    jmp $BECD
M103_07D40:
    rts
    dex
    stx $BFEF
    stx $BFF0
    php
    sei
    jsr $BDD8
    ldx $BFEF
    lda $C068,x
    pha
    txa
    asl
    tax
    lda $C036,x
    sta $BD67
    lda $C037,x
    sta $BD68
    pla
    tam #$40
    tia $FFFF,$0002,$0080
    lda #$6F
    tam #$40
    plp
    rts
    php
    sei
    ldx #$DF
    stx $0402
    ldx #$01
    stx $0403
    sta $0404
    sty $0405
    plp
    rts
    php
    sei
    lda #$DF
    sta $0402
    lda #$01
    sta $0403
    lda $0404
    sta $BFF9
    lda $0405
    sta $BFFA
    plp
    rts
    lda $BFE8
    sta.b $40
    lda $BFE9
    sta.b $41
    jsr $BF4F
    lda.b $40
    sta $BFE8
    lda.b $41
    sta $BFE9
    jsr $BDCA
    inc $BFEF
    lda $BFEF
    cmp $BFF0
    bcc M103_07DC9
    sta $BFF0
M103_07DC9:
    rts
    php
    sei
    jsr $BDD8
    lda #$00
    ldy #$D5
    jsr $BF00
    plp
    rts
    jsr $5165
    lda $BFEF
    asl
    tax
    st0 #$00
    lda $C004,x
    sta.w $0002
    lda $C005,x
    sta.w $0003
    st0 #$02
    lda #$02
    sta.b $F7
    rts
    ldx $BFEC
    lda $C087,x
    sta $BFF3
    lda $C088,x
    sta $BFF4
    stz $BFF5
    lda #$E7
    ldy $C089,x
    beq M103_07E10
    lda #$E7
M103_07E10:
    sta $BFF6
    stz.b $42
    lda #$34
    sta.b $43
    clx
    cpx $BFEE
    bne M103_07E20
    rts
M103_07E20:
    lda.b $43
    cmp #$36
    bne M103_07E27
    rts
M103_07E27:
    cly
    lda ($42),y
    iny
    ora ($42),y
    bne M103_07EA3
    lda #$00
    sta ($42),y
    lda $BFF6
    dey
    sta ($42),y
    iny
    iny
    lda $BFF4
    sta ($42),y
    iny
    lda $BFF5
    sta ($42),y
    iny
    phx
    txa
    asl
    tax
    lda $C004,x
    lsr
    lsr
    lsr
    lsr
    lsr
    sta $BFF8
    lda $C005,x
    asl
    asl
    asl
    ora $BFF8
    sta ($42),y
    lda $C005,x
    lsr
    lsr
    lsr
    lsr
    lsr
    iny
    sta ($42),y
    plx
    iny
    lda #$8D
    sta ($42),y
    iny
    cla
    sta ($42),y
    inx
    lda $BFF4
    clc
    adc #$10
    sta $BFF4
    bcc M103_07E85
    inc $BFF5
M103_07E85:
    dec $BFF3
    bne M103_07EA3
    phx
    ldx $BFEC
    lda $C089,x
    sta $BFF3
    lda $C08A,x
    sta $BFF4
    stz $BFF5
    lda #$F7
    sta $BFF6
    plx
M103_07EA3:
    lda.b $42
    clc
    adc #$08
    sta.b $42
    bcc M103_07EAE
    inc.b $43
M103_07EAE:
    jmp $BE1A
    lda $BFF2
    bne M103_07EC3
    inc $BFF2
    jsr $BD87
    lda #$FF
    ldy #$01
    jmp $BD73
M103_07EC3:
    rts
    lda $BFF9
    ldy $BFFA
    jmp $BD73
    stz $BFEA
    stz $BFEB
    rts
.ends

.bank 106 slot 0
.org $1F00
.section "M103_007F00_00FB" force
M103_07F00_BossTransfer:
    sta $BF19
    sty $BF1A
    clc
    adc #$20
    sta $BF20
    sta $BF27
    tya
    adc #$00
    sta $BF21
    sta $BF28
    tia $FFFF,$0002,$0040
    tia $FFFF,$0002,$0020
    tia $FFFF,$0002,$0020
    rts
    cmp #$00
    beq M103_07F42
    sta $BF40
    stx $BF3C
    sty $BF3D
    tia $FFFF,$0002,$0001
M103_07F42:
    rts
M103_07F43_BossGlyphExpand:
    lda $2315
    cmp #$07
    bne M103_07F4E
    tst #$FF,$BFF0
M103_07F4E:
    rts
    stz $D500
    tii $D500,$D501,$0003
    stz $D51C
    tii $D51C,$D51D,$0007
    stz $D53C
    tii $D53C,$D53D,$0003
    cly
    ldx #$04
M103_07F70:
    lda ($40),y
    sta $D520,x
    iny
    lda ($40),y
    sta $D521,x
    iny
    lda ($40),y
    iny
    lsr
    sta $BFF7
    lda $D521,x
    ror
    ora $D521,x
    sta $D501,x
    lda $D520,x
    ror
    ora $D520,x
    sta $D500,x
    lsr $BFF7
    lda $D520,x
    rol
    ora $D500,x
    sta $D500,x
    lda $D521,x
    rol
    ora $D501,x
    sta $D501,x
    inx
    inx
    cpy #$24
    bcc M103_07F70
    tya
    clc
    adc.b $40
    sta.b $40
    bcc M103_07FBE
    inc.b $41
M103_07FBE:
    ldx #$00
    jsr $BFC5
    ldx #$01
    stz $BFF7
    stz $D51E,x
M103_07FCB:
    lda $D500,x
    tay
    ora $D502,x
    ora $BFF7
    sta $D500,x
    sty $BFF7
    inx
    inx
    cpx #$1E
    bcc M103_07FCB
    lda $BFF7
    sta $D500,x
    rts
    .db $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00
    .db $00, $00, $00
.ends

.bank 107 slot 0
.org $1532
.section "M103_009532_0005" force
M103_09532:
    jsr $BF43
    nop
    nop
.ends

.bank 108 slot 0
.org $0200
.section "M103_01A200_0061" force
M103_1A200_BossBankTransfer:
    phy
    ldx #$07
M103_1A203:
    lda.b $F8,x
    pha
    dex
    bpl M103_1A203
    tma #$40
    pha
    lda #$6F
    tam #$40
    lda #$02
    sta.b $F8
    stz.b $F9
    stz.b $FA
    lda #$C0
    sta.b $FB
    stz.b $FC
    lda #$32
    sta.b $FD
    lda #$8E
    sta.b $FE
    lda #$01
    sta.b $FF
    jsr $E009
    cmp #$00
    bne M103_1A253
    lda $C000
    cmp #$54
    bne M103_1A253
    lda $C001
    cmp #$32
    bne M103_1A253
    lda $C002
    cmp #$0C
    bne M103_1A253
    lda $C003
    cmp #$43
    bne M103_1A253
    inc $BFEA
    inc $BFEB
M103_1A253:
    pla
    tam #$40
    clx
M103_1A257:
    pla
    sta.b $F8,x
    inx
    cpx #$08
    bcc M103_1A257
    ply
    rts
.ends

.bank 109 slot 0
.org $1371
.section "M103_02D371_000A" force
M103_2D371:
    .db $00, $00, $00, $00, $FF, $FF, $3F, $00, $00, $00
.ends

; ===== Module 104 / sector 3714 =====

.bank 110 slot 0
.org $0100
.section "M104_000100_0013" force
M104_00100_StageEntry:
    EnterStage
.ends

.bank 110 slot 0
.org $01F0
.section "M104_0001F0_0005" force
M104_001F0_StageEntryJump:
    JumpToStageEntry
.ends

.bank 110 slot 0
.org $02F7
.section "M104_0002F7_0003" force
M104_002F7:
    jsr $BC47
.ends

.bank 110 slot 0
.org $0950
.section "M104_000950_0008" force
M104_00950_CollisionMapX:
    ReadCollisionMapX
.ends

.bank 110 slot 0
.org $1376
.section "M104_001376_000D" force
    QueueDisplayX
.ends

.bank 111 slot 0
.org $0ED6
.section "M104_002ED6_0039" force
M104_02ED6_RightLimitMapX:
    ReadLimitMapX
.ends

.bank 111 slot 0
.org $0F0F
.section "M104_002F0F_001B" force
    ClampMissingPage
.ends

.bank 111 slot 0
.org $0F8C
.section "M104_002F8C_0032" force
M104_02F8C_LeftLimitMapX:
    LeftLimitAndEdge
.ends

.bank 112 slot 0
.org $1803
.section "M104_007803_0003" force
M104_07803:
    jsr $BBF7
.ends

.bank 112 slot 0
.org $184E
.section "M104_00784E_0003" force
M104_0784E:
    jsr $BC1D
.ends

.bank 112 slot 0
.org $1912
.section "M104_007912_0003" force
M104_07912:
    jsr $BC1D
.ends

.bank 112 slot 0
.org $1A7C
.section "M104_007A7C_0007" force
M104_AutoScrollStopMapX:
    ReadAutoScrollStopMapX
.ends

.bank 112 slot 0
.org $1BF7
.section "M104_007BF7_02BD" force
M104_07BF7_BossEvent:
    php
    phx
    cmp #$0D
    bne M104_07C18
    ldx $2300
    cpx #$08
    bne M104_07C18
    ldx $BF74
    bne M104_07C18
    pha
    tma #$10
    pha
    lda #$6D
    tam #$10
    jsr $8200
    pla
    tam #$10
    pla
M104_07C18:
    plx
    plp
    jmp $B91A
    jsr $E012
    php
    pha
    cmp #$00
    bne M104_07C44
    lda $2315
    cmp #$0D
    bne M104_07C44
    lda $BF75
    beq M104_07C44
    stz $4113
    stz $4114
    stz $BF76
    stz $BF77
    stz $BF79
    inc $4115
M104_07C44:
    pla
    plp
    rts
    php
    pha
    lda $4115
    ora $BF7A
    ora $BF7C
    beq M104_07C7D
    phx
    phy
    lda.b $40
    pha
    lda.b $41
    pha
    lda.b $42
    pha
    lda.b $43
    pha
    tma #$40
    pha
    lda #$6F
    tam #$40
    jsr $BC82
    pla
    tam #$40
    pla
    sta.b $43
    pla
    sta.b $42
    pla
    sta.b $41
    pla
    sta.b $40
    ply
    plx
M104_07C7D:
    pla
    plp
    jmp $52D0
    lda $4115
    bne M104_07C8A
    jmp $BD22
M104_07C8A:
    lda $2315
    cmp #$07
    bne M104_07C95
    stz $4115
    rts
M104_07C95:
    ldx $BF76
    lda $C082,x
    cmp #$FF
    bne M104_07CA2
    jmp $BD22
M104_07CA2:
    lda $4113
    cmp $C083,x
    lda $4114
    sbc $C084,x
    bcc M104_07CBF
    txa
    clc
    adc #$0A
    tax
    stx $BF76
    stz $BF77
    stz $BF79
    rts
M104_07CBF:
    lda $BF77
    bne M104_07CF3
    lda $C081,x
    sec
    sbc $4113
    tay
    lda $C082,x
    sbc $4114
    bcc M104_07CDA
    bne M104_07D1A
    cpy #$0C
    bcs M104_07D1A
M104_07CDA:
    lda $C085,x
    sta $BF72
    lda $C086,x
    sta $BF73
    lda $C087,x
    clc
    adc $C089,x
    sta $BF78
    inc $BF77
M104_07CF3:
    lda $BF79
    cmp $BF78
    beq M104_07D09
    jsr $BDA1
    lda $BF79
    cmp $BF78
    beq M104_07D09
    jmp $BDA1
M104_07D09:
    ldx $BF76
    lda $4113
    cmp $C081,x
    lda $4114
    sbc $C082,x
    bcs M104_07D1B
M104_07D1A:
    rts
M104_07D1B:
    jsr $BF43
    jmp $BDF8
    rts
    lda $BF7C
    beq M104_07D2D
    stz $BF7C
    jsr $BF56
M104_07D2D:
    ldx $BF7A
    beq M104_07D3A
    jsr $BD41
    ldx $BF7A
    bne M104_07D40
M104_07D3A:
    stz $4115
    jmp $BF5F
M104_07D40:
    rts
    dex
    stx $BF79
    stx $BF7A
    php
    sei
    jsr $BDDB
    ldx $BF79
    lda $C068,x
    pha
    txa
    asl
    tax
    lda $C036,x
    sta $BD67
    lda $C037,x
    sta $BD68
    pla
    tam #$40
    tia $FFFF,$0002,$0080
    lda #$6F
    tam #$40
    plp
    rts
    php
    sei
    ldx #$DF
    stx $0402
    ldx #$01
    stx $0403
    sta $0404
    sty $0405
    plp
    rts
    php
    sei
    lda #$DF
    sta $0402
    lda #$01
    sta $0403
    lda $0404
    sta $BF83
    lda $0405
    sta $BF84
    plp
    rts
    php
    sei
    jsr $BDDB
    lda $BF72
    ldy $BF73
    jsr $BF00
    plp
    clc
    lda $BF72
    adc #$40
    sta $BF72
    bcc M104_07DBE
    inc $BF73
M104_07DBE:
    inc $BF79
    lda $BF79
    cmp $BF7A
    bcc M104_07DCC
    sta $BF7A
M104_07DCC:
    rts
    php
    sei
    jsr $BDDB
    lda #$00
    ldy #$D5
    jsr $BF00
    plp
    rts
    jsr $5165
    lda $BF79
    asl
    tax
    st0 #$00
    lda $C004,x
    sta.w $0002
    lda $C005,x
    sta.w $0003
    st0 #$02
    lda #$02
    sta.b $F7
    rts
    ldx $BF76
    lda $C087,x
    sta $BF7D
    lda $C088,x
    sta $BF7E
    stz $BF7F
    lda #$E7
    ldy $C089,x
    beq M104_07E13
    lda #$E7
M104_07E13:
    sta $BF80
    stz.b $42
    lda #$34
    sta.b $43
    clx
    cpx $BF78
    bne M104_07E23
    rts
M104_07E23:
    lda.b $43
    cmp #$36
    bne M104_07E2A
    rts
M104_07E2A:
    cly
    lda ($42),y
    iny
    ora ($42),y
    bne M104_07EA6
    lda #$00
    sta ($42),y
    lda $BF80
    dey
    sta ($42),y
    iny
    iny
    lda $BF7E
    sta ($42),y
    iny
    lda $BF7F
    sta ($42),y
    iny
    phx
    txa
    asl
    tax
    lda $C004,x
    lsr
    lsr
    lsr
    lsr
    lsr
    sta $BF82
    lda $C005,x
    asl
    asl
    asl
    ora $BF82
    sta ($42),y
    lda $C005,x
    lsr
    lsr
    lsr
    lsr
    lsr
    iny
    sta ($42),y
    plx
    iny
    lda #$8D
    sta ($42),y
    iny
    cla
    sta ($42),y
    inx
    lda $BF7E
    clc
    adc #$10
    sta $BF7E
    bcc M104_07E88
    inc $BF7F
M104_07E88:
    dec $BF7D
    bne M104_07EA6
    phx
    ldx $BF76
    lda $C089,x
    sta $BF7D
    lda $C08A,x
    sta $BF7E
    stz $BF7F
    lda #$F7
    sta $BF80
    plx
M104_07EA6:
    lda.b $42
    clc
    adc #$08
    sta.b $42
    bcc M104_07EB1
    inc.b $43
M104_07EB1:
    jmp $BE1D
.ends

.bank 112 slot 0
.org $1F00
.section "M104_007F00_0085" force
M104_07F00_BossTransfer:
    sta $BF19
    sty $BF1A
    clc
    adc #$20
    sta $BF20
    sta $BF27
    tya
    adc #$00
    sta $BF21
    sta $BF28
    tia $FFFF,$0002,$0040
    tia $FFFF,$0002,$0020
    tia $FFFF,$0002,$0020
    rts
    cmp #$00
    beq M104_07F42
    sta $BF40
    stx $BF3C
    sty $BF3D
    tia $FFFF,$0002,$0001
M104_07F42:
    rts
    lda $BF7C
    bne M104_07F55
    inc $BF7C
    jsr $BD87
    lda #$FF
    ldy #$01
    jmp $BD73
M104_07F55:
    rts
    lda $BF83
    ldy $BF84
    jmp $BD73
    stz $BF74
    stz $BF75
    rts
    lda $2315
    cmp #$07
    bne M104_07F71
    tst #$FF,$BF7A
M104_07F71:
    rts
    .db $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00
    .db $00, $00, $00
.ends

.bank 113 slot 0
.org $092C
.section "M104_00892C_0005" force
M104_0892C:
    jsr $BF66
    nop
    nop
.ends

.bank 114 slot 0
.org $0200
.section "M104_01A200_0061" force
M104_1A200_BossBankTransfer:
    phy
    ldx #$07
M104_1A203:
    lda.b $F8,x
    pha
    dex
    bpl M104_1A203
    tma #$40
    pha
    lda #$6F
    tam #$40
    lda #$01
    sta.b $F8
    stz.b $F9
    stz.b $FA
    lda #$C0
    sta.b $FB
    stz.b $FC
    lda #$32
    sta.b $FD
    lda #$90
    sta.b $FE
    lda #$01
    sta.b $FF
    jsr $E009
    cmp #$00
    bne M104_1A253
    lda $C000
    cmp #$54
    bne M104_1A253
    lda $C001
    cmp #$32
    bne M104_1A253
    lda $C002
    cmp #$0D
    bne M104_1A253
    lda $C003
    cmp #$43
    bne M104_1A253
    inc $BF74
    inc $BF75
M104_1A253:
    pla
    tam #$40
    clx
M104_1A257:
    pla
    sta.b $F8,x
    inx
    cpx #$08
    bcc M104_1A257
    ply
    rts
.ends

.bank 115 slot 0
.org $1359
.section "M104_02D359_0002" force
M104_2D359:
    .db $00, $00
.ends

.bank 115 slot 0
.org $1381
.section "M104_02D381_0002" force
M104_2D381:
    .db $00, $00
.ends

; ===== Module 105 / sector 3970 =====

.bank 116 slot 0
.org $0950
.section "M105_000950_0008" force
M105_00950_CollisionMapX:
    ReadCollisionMapX
.ends

.bank 116 slot 0
.org $1376
.section "M105_001376_000D" force
    QueueDisplayX
.ends

.bank 117 slot 0
.org $0ED6
.section "M105_002ED6_0039" force
M105_02ED6_RightLimitMapX:
    ReadLimitMapX
.ends

.bank 117 slot 0
.org $0F0F
.section "M105_002F0F_001B" force
    ClampMissingPage
.ends

.bank 117 slot 0
.org $0F8C
.section "M105_002F8C_0032" force
M105_02F8C_LeftLimitMapX:
    LeftLimitAndEdge
.ends

.bank 118 slot 0
.org $1389
.section "M105_02D389_000A" force
M105_2D389:
    .db $00, $00, $00, $08, $1F, $00, $10, $00, $00, $00
.ends

; ===== Module 106 / sector 4482 =====

.bank 119 slot 0
.org $0950
.section "M106_000950_0008" force
M106_00950_CollisionMapX:
    ReadCollisionMapX
.ends

.bank 119 slot 0
.org $1376
.section "M106_001376_000D" force
    QueueDisplayX
.ends

.bank 120 slot 0
.org $0ED6
.section "M106_002ED6_0039" force
M106_02ED6_RightLimitMapX:
    ReadLimitMapX
.ends

.bank 120 slot 0
.org $0F0F
.section "M106_002F0F_001B" force
    ClampMissingPage
.ends

.bank 120 slot 0
.org $0F8C
.section "M106_002F8C_0032" force
M106_02F8C_LeftLimitMapX:
    LeftLimitAndEdge
.ends

.bank 121 slot 0
.org $1A7C
.section "M106_007A7C_0007" force
M106_AutoScrollStopMapX:
    ReadAutoScrollStopMapX
.ends

.bank 121 slot 0
.org $13A1
.section "M106_02D3A1_0002" force
M106_2D3A1:
    .db $00, $00
.ends

; ===== Module 107 / sector 4226 =====

.bank 122 slot 0
.org $0100
.section "M107_000100_0013" force
M107_00100_StageEntry:
    EnterStage
.ends

.bank 122 slot 0
.org $01F0
.section "M107_0001F0_0005" force
M107_001F0_StageEntryJump:
    JumpToStageEntry
.ends

.bank 122 slot 0
.org $02F7
.section "M107_0002F7_0003" force
M107_002F7:
    jsr $BC47
.ends

.bank 122 slot 0
.org $0950
.section "M107_000950_0008" force
M107_00950_CollisionMapX:
    ReadCollisionMapX
.ends

.bank 122 slot 0
.org $1376
.section "M107_001376_000D" force
    QueueDisplayX
.ends

.bank 123 slot 0
.org $0ED6
.section "M107_002ED6_0039" force
M107_02ED6_RightLimitMapX:
    ReadLimitMapX
.ends

.bank 123 slot 0
.org $0F0F
.section "M107_002F0F_001B" force
    ClampMissingPage
.ends

.bank 123 slot 0
.org $0F8C
.section "M107_002F8C_0032" force
M107_02F8C_LeftLimitMapX:
    LeftLimitAndEdge
.ends

.bank 124 slot 0
.org $1803
.section "M107_007803_0003" force
M107_07803:
    jsr $BBF7
.ends

.bank 124 slot 0
.org $184E
.section "M107_00784E_0003" force
M107_0784E:
    jsr $BC1D
.ends

.bank 124 slot 0
.org $1912
.section "M107_007912_0003" force
M107_07912:
    jsr $BC1D
.ends

.bank 124 slot 0
.org $1A7C
.section "M107_007A7C_0007" force
M107_AutoScrollStopMapX:
    ReadAutoScrollStopMapX
.ends

.bank 124 slot 0
.org $1BF7
.section "M107_007BF7_02DD" force
M107_07BF7_BossEvent:
    php
    phx
    cmp #$0E
    bne M107_07C18
    ldx $2300
    cpx #$0D
    bne M107_07C18
    ldx $BFEA
    bne M107_07C18
    pha
    tma #$10
    pha
    lda #$6D
    tam #$10
    jsr $8200
    pla
    tam #$10
    pla
M107_07C18:
    plx
    plp
    jmp $B91A
    jsr $E012
    php
    pha
    cmp #$00
    bne M107_07C44
    lda $2315
    cmp #$0E
    bne M107_07C44
    lda $BFEB
    beq M107_07C44
    stz $4113
    stz $4114
    stz $BFEC
    stz $BFED
    stz $BFEF
    inc $4115
M107_07C44:
    pla
    plp
    rts
    php
    pha
    lda $4115
    ora $BFF0
    ora $BFF2
    beq M107_07C7D
    phx
    phy
    lda.b $40
    pha
    lda.b $41
    pha
    lda.b $42
    pha
    lda.b $43
    pha
    tma #$40
    pha
    lda #$6F
    tam #$40
    jsr $BC82
    pla
    tam #$40
    pla
    sta.b $43
    pla
    sta.b $42
    pla
    sta.b $41
    pla
    sta.b $40
    ply
    plx
M107_07C7D:
    pla
    plp
    jmp $52D0
    lda $4115
    bne M107_07C8A
    jmp $BD22
M107_07C8A:
    lda $2315
    cmp #$07
    bne M107_07C95
    stz $4115
    rts
M107_07C95:
    ldx $BFEC
    lda $C082,x
    cmp #$FF
    bne M107_07CA2
    jmp $BD22
M107_07CA2:
    lda $4113
    cmp $C083,x
    lda $4114
    sbc $C084,x
    bcc M107_07CBF
    txa
    clc
    adc #$0A
    tax
    stx $BFEC
    stz $BFED
    stz $BFEF
    rts
M107_07CBF:
    lda $BFED
    bne M107_07CF3
    lda $C081,x
    sec
    sbc $4113
    tay
    lda $C082,x
    sbc $4114
    bcc M107_07CDA
    bne M107_07D1A
    cpy #$0C
    bcs M107_07D1A
M107_07CDA:
    lda $C085,x
    sta $BFE8
    lda $C086,x
    sta $BFE9
    lda $C087,x
    clc
    adc $C089,x
    sta $BFEE
    inc $BFED
M107_07CF3:
    lda $BFEF
    cmp $BFEE
    beq M107_07D09
    jsr $BDA1
    lda $BFEF
    cmp $BFEE
    beq M107_07D09
    jmp $BDA1
M107_07D09:
    ldx $BFEC
    lda $4113
    cmp $C081,x
    lda $4114
    sbc $C082,x
    bcs M107_07D1B
M107_07D1A:
    rts
M107_07D1B:
    jsr $BEB1
    jmp $BDF5
    rts
    lda $BFF2
    beq M107_07D2D
    stz $BFF2
    jsr $BEC4
M107_07D2D:
    ldx $BFF0
    beq M107_07D3A
    jsr $BD41
    ldx $BFF0
    bne M107_07D40
M107_07D3A:
    stz $4115
    jmp $BECD
M107_07D40:
    rts
    dex
    stx $BFEF
    stx $BFF0
    php
    sei
    jsr $BDD8
    ldx $BFEF
    lda $C068,x
    pha
    txa
    asl
    tax
    lda $C036,x
    sta $BD67
    lda $C037,x
    sta $BD68
    pla
    tam #$40
    tia $FFFF,$0002,$0080
    lda #$6F
    tam #$40
    plp
    rts
    php
    sei
    ldx #$DF
    stx $0402
    ldx #$01
    stx $0403
    sta $0404
    sty $0405
    plp
    rts
    php
    sei
    lda #$DF
    sta $0402
    lda #$01
    sta $0403
    lda $0404
    sta $BFF9
    lda $0405
    sta $BFFA
    plp
    rts
    lda $BFE8
    sta.b $40
    lda $BFE9
    sta.b $41
    jsr $BF4F
    lda.b $40
    sta $BFE8
    lda.b $41
    sta $BFE9
    jsr $BDCA
    inc $BFEF
    lda $BFEF
    cmp $BFF0
    bcc M107_07DC9
    sta $BFF0
M107_07DC9:
    rts
    php
    sei
    jsr $BDD8
    lda #$00
    ldy #$D5
    jsr $BF00
    plp
    rts
    jsr $5165
    lda $BFEF
    asl
    tax
    st0 #$00
    lda $C004,x
    sta.w $0002
    lda $C005,x
    sta.w $0003
    st0 #$02
    lda #$02
    sta.b $F7
    rts
    ldx $BFEC
    lda $C087,x
    sta $BFF3
    lda $C088,x
    sta $BFF4
    stz $BFF5
    lda #$E7
    ldy $C089,x
    beq M107_07E10
    lda #$E7
M107_07E10:
    sta $BFF6
    stz.b $42
    lda #$34
    sta.b $43
    clx
    cpx $BFEE
    bne M107_07E20
    rts
M107_07E20:
    lda.b $43
    cmp #$36
    bne M107_07E27
    rts
M107_07E27:
    cly
    lda ($42),y
    iny
    ora ($42),y
    bne M107_07EA3
    lda #$00
    sta ($42),y
    lda $BFF6
    dey
    sta ($42),y
    iny
    iny
    lda $BFF4
    sta ($42),y
    iny
    lda $BFF5
    sta ($42),y
    iny
    phx
    txa
    asl
    tax
    lda $C004,x
    lsr
    lsr
    lsr
    lsr
    lsr
    sta $BFF8
    lda $C005,x
    asl
    asl
    asl
    ora $BFF8
    sta ($42),y
    lda $C005,x
    lsr
    lsr
    lsr
    lsr
    lsr
    iny
    sta ($42),y
    plx
    iny
    lda #$8D
    sta ($42),y
    iny
    cla
    sta ($42),y
    inx
    lda $BFF4
    clc
    adc #$10
    sta $BFF4
    bcc M107_07E85
    inc $BFF5
M107_07E85:
    dec $BFF3
    bne M107_07EA3
    phx
    ldx $BFEC
    lda $C089,x
    sta $BFF3
    lda $C08A,x
    sta $BFF4
    stz $BFF5
    lda #$F7
    sta $BFF6
    plx
M107_07EA3:
    lda.b $42
    clc
    adc #$08
    sta.b $42
    bcc M107_07EAE
    inc.b $43
M107_07EAE:
    jmp $BE1A
    lda $BFF2
    bne M107_07EC3
    inc $BFF2
    jsr $BD87
    lda #$FF
    ldy #$01
    jmp $BD73
M107_07EC3:
    rts
    lda $BFF9
    ldy $BFFA
    jmp $BD73
    stz $BFEA
    stz $BFEB
    rts
.ends

.bank 124 slot 0
.org $1F00
.section "M107_007F00_00FB" force
M107_07F00_BossTransfer:
    sta $BF19
    sty $BF1A
    clc
    adc #$20
    sta $BF20
    sta $BF27
    tya
    adc #$00
    sta $BF21
    sta $BF28
    tia $FFFF,$0002,$0040
    tia $FFFF,$0002,$0020
    tia $FFFF,$0002,$0020
    rts
    cmp #$00
    beq M107_07F42
    sta $BF40
    stx $BF3C
    sty $BF3D
    tia $FFFF,$0002,$0001
M107_07F42:
    rts
M107_07F43_BossGlyphExpand:
    lda $2315
    cmp #$07
    bne M107_07F4E
    tst #$FF,$BFF0
M107_07F4E:
    rts
    stz $D500
    tii $D500,$D501,$0003
    stz $D51C
    tii $D51C,$D51D,$0007
    stz $D53C
    tii $D53C,$D53D,$0003
    cly
    ldx #$04
M107_07F70:
    lda ($40),y
    sta $D520,x
    iny
    lda ($40),y
    sta $D521,x
    iny
    lda ($40),y
    iny
    lsr
    sta $BFF7
    lda $D521,x
    ror
    ora $D521,x
    sta $D501,x
    lda $D520,x
    ror
    ora $D520,x
    sta $D500,x
    lsr $BFF7
    lda $D520,x
    rol
    ora $D500,x
    sta $D500,x
    lda $D521,x
    rol
    ora $D501,x
    sta $D501,x
    inx
    inx
    cpy #$24
    bcc M107_07F70
    tya
    clc
    adc.b $40
    sta.b $40
    bcc M107_07FBE
    inc.b $41
M107_07FBE:
    ldx #$00
    jsr $BFC5
    ldx #$01
    stz $BFF7
    stz $D51E,x
M107_07FCB:
    lda $D500,x
    tay
    ora $D502,x
    ora $BFF7
    sta $D500,x
    sty $BFF7
    inx
    inx
    cpx #$1E
    bcc M107_07FCB
    lda $BFF7
    sta $D500,x
    rts
    .db $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00
    .db $00, $00, $00
.ends

.bank 125 slot 0
.org $1C64
.section "M107_009C64_0005" force
M107_09C64:
    jsr $BF43
    nop
    nop
.ends

.bank 126 slot 0
.org $0200
.section "M107_01A200_0061" force
M107_1A200_BossBankTransfer:
    phy
    ldx #$07
M107_1A203:
    lda.b $F8,x
    pha
    dex
    bpl M107_1A203
    tma #$40
    pha
    lda #$6F
    tam #$40
    lda #$02
    sta.b $F8
    stz.b $F9
    stz.b $FA
    lda #$C0
    sta.b $FB
    stz.b $FC
    lda #$32
    sta.b $FD
    lda #$92
    sta.b $FE
    lda #$01
    sta.b $FF
    jsr $E009
    cmp #$00
    bne M107_1A253
    lda $C000
    cmp #$54
    bne M107_1A253
    lda $C001
    cmp #$32
    bne M107_1A253
    lda $C002
    cmp #$0E
    bne M107_1A253
    lda $C003
    cmp #$43
    bne M107_1A253
    inc $BFEA
    inc $BFEB
M107_1A253:
    pla
    tam #$40
    clx
M107_1A257:
    pla
    sta.b $F8,x
    inx
    cpx #$08
    bcc M107_1A257
    ply
    rts
.ends

.bank 127 slot 0
.org $1359
.section "M107_02D359_0002" force
M107_2D359:
    .db $00, $00
.ends

.bank 127 slot 0
.org $1399
.section "M107_02D399_0002" force
M107_2D399:
    .db $00, $00
.ends
