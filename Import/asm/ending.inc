; Valis Korean v1.0.2 | Track 23 CG, dialogue, lyrics and credits
; subtitles.update_track23 composites cues 25-26 into moving graphics and 28-29 into stationary graphics.
; Exclude these four from ordinary slot updates. The other 68 packets retain their VRAM word allocations.
; PanTile emits four plane index low bytes, then packs their upper two bits each into byte five.

.macro PanTile
    .db <(\1), <(\2), <(\3), <(\4)
    .db >(\1) | (>(\2) << 2) | (>(\3) << 4) | (>(\4) << 6)
.endm
; Store Y lookup index, X low, pattern low and attributes. The last byte also carries X and pattern high bits.
.macro PanSprite
    .db \1, <(\2), <(\3), \4 | ((\2 >> 3) & $60) | ((\3 >> 1) & $80)
.endm
; Pack destination and source tile in word one. Word two holds column, scanline relative to 184 and mask flags.
.macro PanUpload
    .dw \1 | (\2 << 7), \3 | ((\4 - 184) << 4) | (\5 << 10)
.endm
; Within a 128-byte cell, store match length + 125 and backward distance in decoded bytes.
.macro PanMatch
    .db \1 + 125, \2
.endm
; Encode the first argument minus one, followed by the second argument unchanged.
.macro PanRepeat
    .db \1 - 1, \2
.endm
; See doc/korean-source-structure-map.md for the fixed module offsets.

; ===== Module 23 / sector 1794 =====

.bank 67 slot 0
.org $0001
.section "M23_000001_0F3F" force
M23_00001:
    phx
    phy
    ldx $2AE1
    lda.b $F9
    cmp #$01
    bne M23_00015
    sta $4FDC,x
    lda #$00
    ldy #$00
    bra M23_00036
M23_00015:
    asl
    lda #$00
    rol
    sta $4FDC,x
    lda.b $F8
    sta $402B
    lda.b $F9
    and #$7F
    sta $402C
    ldy #$00
M23_0002A:
    lda $FFFF,y
    sta ($0A),y
    iny
    cpy #$18
    bne M23_0002A
    lda #$00
M23_00036:
    sta ($0A),y
    iny
    cpy #$20
    bne M23_00036
    ply
    plx
    rts
    .db $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00
T23_BatGlyph: ; copied to or resident at $4050
    phx
    jsr $675B
    plx
    phx
    txa
    eor #$FF
    sec
    adc $2AE1
    tax
    lda $4FDC,x
    beq T23_FullAdvance
    dec $243D
T23_FullAdvance:
    plx
    rts
    .dsb 8,0 ; align center routine at $4070
M23_00070:
    phx
    phy
    ldx #$00
    ldy #$00
M23_00076:
    lda ($04),y
    beq M23_00086
    bmi M23_00081
    cmp #$01
    beq M23_00081
    inx
M23_00081:
    inx
    iny
    iny
    bra M23_00076
M23_00086:
    stx $243D
    lda #$20
    sec
    sbc $243D
    lsr
    sta $243D
    ply
    plx
    jmp $65B6
    .dsb 8,0 ; glyph 0 starts at $40A0
T23_CreditFont:
    .dsb 156*24,0 ; generated from Credits_Kor.csv and the font
.ends

.bank 67 slot 0
.org $1C90
.section "M23_001C90_0024" force
M23_01C90:
    jsr $7A69
    jmp $5CB4
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $C12A
    pla
    tam #$40
    lda $2066
    rts
    lda $7BAF
    bpl M23_01CB0
    lda.b $F3
    and.b $24
M23_01CB0:
    sta $5094
    rts
.ends

.bank 68 slot 0
.org $060B
.section "M23_00260B_0003" force
M23_0260B:
    jsr $4001
.ends

.bank 68 slot 0
.org $06FE
.section "M23_0026FE_0003" force
M23_026FE:
    jsr $4050
.ends

.bank 68 slot 0
.org $0F5F
.section "M23_002F5F_007E" force
M23_02F5F:
    lda $502F
    beq M23_02F76
    sta $502E
    tma #$40
    pha
    lda #$85
    tam #$40
    lda #$4C
    sta $DFF2
    pla
    tam #$40
M23_02F76:
    jmp $7ACB
    tst #$80,$7BAE
    beq M23_02FA4
    pha
    lda.b $F3
    and #$C0
    bne M23_02F9C
    lda $7BAF
    bmi M23_02FA3
    ora #$40
    sta $7BAF
    tst #$02,$502E
    bne M23_02FA3
    inc $502E
    sec
    bra M23_02FA0
M23_02F9C:
    jsr $6FA5
    clc
M23_02FA0:
    jsr $6FB7
M23_02FA3:
    pla
M23_02FA4:
    rts
    stz $502E
    lda #$60
    sta $DFF2
    rts
    ora #$40
    sta.w $0002
    rts
    jsr $6FAE
    clv
M23_02FB8:
    tma #$20
    pha
    bvs M23_02FC6
    lda #$87
    tam #$20
    jsr $BFBF
    bra M23_02FCD
M23_02FC6:
    lda #$84
    tam #$20
    jsr $BF40
M23_02FCD:
    pla
    tam #$20
    rts
    bit $6FD6
    bra M23_02FB8
    rti
    bit $20D6
    jmp $653C
.ends

.bank 68 slot 0
.org $1A4E
.section "M23_003A4E_0162" force
M23_03A4E:
    lda #$00
    jmp $7A53
M23_03A53_CaptionBankBridge:
    php
    sei
    phx
    tax
    tma #$40
    pha
    lda #$85
    tam #$40
    txa
    jsr $C000
    pla
    tam #$40
    plx
    plp
    cla
    rts
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $C01F
    pla
    tam #$40
    rts
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $C067
    pla
    tam #$40
    rts
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $C0E1
    pla
    tam #$40
    rts
    php
    sei
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $DFD6
    pla
    tam #$40
    plp
    cla
    sta.b $04
    rts
    php
    sei
    pha
    lda #$AA
    sta $508F
    lda #$50
    sta $5090
    pla
    plp
    jmp $7AEE
    php
    sei
    pha
    lda #$8D
    sta $508F
    lda #$7B
    sta $5090
    pla
    plp
    jmp $7AE9
    lda #$C0
    sta $7AD5
    trb.b $F3
    lda #$01
    rts
    .db $00, $00
    rts
    php
    sei
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $C7A9
    pla
    tam #$40
    plp
    rts
    jsr $E084
    bra M23_03AF1
    jsr $E087
M23_03AF1:
    php
    pha
    sei
    tst #$04,$5094
    beq M23_03B13
    lda.b $F3
    and #$3B
    sta $5095
    lda $5094
    and #$C4
    ora $5095
    st0 #$05
    sta.w $0002
    lda.b $33
    sta.w $0000
M23_03B13:
    pla
    plp
    rts
    sta $7B66
    sta $22D2
    rts
    .db $00
    jsr $5606
    php
    sei
    pha
    lda #$00
    bra M23_03B30
    jsr $5606
    php
    sei
    pha
    lda #$01
M23_03B30:
    phx
    phy
    tax
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $C95D
    pla
    tam #$40
    ply
    plx
    pla
    plp
    rts
    sei
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $DCAF
    pla
    tam #$40
    lda #$00
    cli
    rts
    .db $00
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $DE3C
    pla
    tam #$40
    rts
    .db $00, $00, $FF, $00
    rts
    lda #$03
    jmp $7A53
    tma #$40
    sta $7BAD
    lda #$85
    tam #$40
    jsr $C0A0
    st0 #$00
    lda.b $1E
    rts
    jsr $C0D0
    lda $7BAD
    tam #$40
    st0 #$13
    cla
    rts
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $C195
    pla
    tam #$40
    lda.b $01
    beq M23_03BAA
    tst #$FF,$7B57
    bne M23_03BAA
    stz $22D2
    jmp $5096
M23_03BAA:
    jmp $51BC
    .db $00, $00, $80
.ends

.bank 68 slot 0
.org $1CBC
.section "M23_003CBC_0003" force
M23_03CBC:
    jsr $9870
.ends

.bank 68 slot 0
.org $1D0D
.section "M23_003D0D_0004" force
M23_03D0D:
    jsr $7A93
    nop
.ends

.bank 68 slot 0
.org $1D61
.section "M23_003D61_0017" force
M23_03D61:
    jsr $7AD8
    lda #$60
    sta.b $F8
    lda #$A2
    sta.b $F9
    jsr $75A0
    lda #$01
    jsr $8FC8
    nop
    nop
    nop
    nop
.ends

.bank 68 slot 0
.org $1DA6
.section "M23_003DA6_000A" force
M23_03DA6:
    jsr $7AD8
    jsr $9842
    nop
    nop
    nop
    nop
.ends

.bank 68 slot 0
.org $1E29
.section "M23_003E29_0003" force
M23_03E29:
    jsr $7B1E
.ends

.bank 68 slot 0
.org $1E9E
.section "M23_003E9E_002C" force
M23_03E9E:
    stz $243E
    sta $2874
    sta $2875
    stz $2872
    sta $2873
    lda #$D1
    sta.b $06
    lda #$57
    sta.b $07
    stz.b $08
    lda #$01
    sta $22D2
    lda #$C1
    sta.b $09
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    jsr $7AD8
.ends

.bank 68 slot 0
.org $1F15
.section "M23_003F15_001D" force
M23_03F15:
    bra M23_03F1A
    nop
    nop
    nop
M23_03F1A:
    lda $22D2
    bne M23_03F1A
    jsr $E084
M23_03F22:
    lda $297A
    and #$80
    beq M23_03F22
    stz $204B
    jsr $6F5F
    nop
    nop
    nop
.ends

.bank 68 slot 0
.org $1F8A
.section "M23_003F8A_0003" force
M23_03F8A:
    jsr $7B1E
.ends

.bank 69 slot 0
.org $0057
.section "M23_004057_0003" force
M23_04057:
    jsr $7B45
.ends

.bank 69 slot 0
.org $0088
.section "M23_004088_0003" force
M23_04088:
    jsr $6FD1
.ends

.bank 69 slot 0
.org $00B9
.section "M23_0040B9_0009" force
M23_040B9:
    jsr $7D78
    jsr $6F5F
    nop
    nop
    nop
.ends

.bank 69 slot 0
.org $0113
.section "M23_004113_0003" force
M23_04113:
    jsr $7B16
.ends

.bank 69 slot 0
.org $0181
.section "M23_004181_0003" force
M23_04181:
    jsr $7D82
.ends

.bank 69 slot 0
.org $01EB
.section "M23_0041EB_0003" force
M23_041EB:
    jsr $DE6D
.ends

.bank 69 slot 0
.org $021C
.section "M23_00421C_001E" force
M23_0421C:
    jsr $7D97
M23_0421F:
    lda $297A
    and #$80
    beq M23_0421F
    stz $204B
    jsr $7ACB
    nop
    nop
    nop
    sta $22D2
M23_04232:
    lda $22D2
    bne M23_04232
    jsr $7A4E
.ends

.bank 69 slot 0
.org $02F5
.section "M23_0042F5_0009" force
M23_042F5:
    jsr $6F5F
    nop
    nop
    nop
    jsr $7B16
.ends

.bank 69 slot 0
.org $0353
.section "M23_004353_0003" force
M23_04353:
    jsr $8FB7
.ends

.bank 69 slot 0
.org $036F
.section "M23_00436F_0003" force
M23_0436F:
    jsr $8FB7
.ends

.bank 69 slot 0
.org $03A0
.section "M23_0043A0_0003" force
M23_043A0:
    jsr $8FB7
.ends

.bank 69 slot 0
.org $03E7
.section "M23_0043E7_0003" force
M23_043E7:
    jsr $8FB7
.ends

.bank 69 slot 0
.org $049D
.section "M23_00449D_0004" force
M23_0449D:
    jsr $7E57
    nop
.ends

.bank 69 slot 0
.org $0501
.section "M23_004501_0020" force
M23_04501:
    jsr $7E87
M23_04504:
    lda $297A
    and #$80
    beq M23_04504
    stz $204B
    jsr $7ACB
    nop
    nop
    nop
    sta $22D2
M23_04517:
    lda $22D2
    bne M23_04517
    jsr $8FDB
    nop
    nop
.ends

.bank 69 slot 0
.org $055D
.section "M23_00455D_0003" force
M23_0455D:
    jsr $8FB7
.ends

.bank 69 slot 0
.org $0579
.section "M23_004579_0003" force
M23_04579:
    jsr $8FB7
.ends

.bank 69 slot 0
.org $0689
.section "M23_004689_0003" force
M23_04689:
    jsr $7D97
.ends

.bank 69 slot 0
.org $06DC
.section "M23_0046DC_0019" force
M23_046DC:
    jsr $DFA6
    jsr $62E3
    nop
    lda #$A8
    sta.b $96
    lda #$29
    sta.b $97
    jsr $62E3
    lda #$C0
    trb.b $F3
    jsr $7A4E
.ends

.bank 69 slot 0
.org $07B0
.section "M23_0047B0_0038" force
M23_047B0:
    ldx #$00
    ldy #$02
    jsr $8882
    bra <($47E8-$47B9)
M23_047B9_MotionTable:
    .db $10, $0A, $B9, $10, $11, $0A, $A1, $20, $11, $DC, $B0, $50, $11, $42, $BE, $60
    .db $12, $4B, $A8, $70
M23_047CD_fastCallback:
    ldx #$0A
    jmp $653C
; Both call variants copy five bytes to $650C. Include the LDX below in the restore range.
M23_047D2_nativeCallback:
    ldx #$65
    phx
    ldx #$0A
    .dsb 17,$00
.ends

.bank 69 slot 0
.org $0813
.section "M23_004813_0016" force
M23_04813:
    jsr $7E00
M23_04816:
    lda $297A
    and #$80
    beq M23_04816
    stz $204B
    jsr $7ACB
    nop
    nop
    nop
    jsr $7B16
.ends

.bank 69 slot 0
.org $0879
.section "M23_004879_0054" force
M23_04879:
    ldx #$08
    ldy #$03
    jsr $8882
    bra <($48CD-$4882)
M23_04882_decodeGroup:
    tii $87CD,$650C,$0005
M23_04889_next:
    lda $87B9,x
    sta $2AD9
    lda $87BA,x
    sta.b $D0
    lda $87BB,x
    sta.b $D1
    lda $87BC,x
    sta.b $D3
    stz.b $D2
    stz.b $D4
    stz.b $D5
    dey
    beq M23_048B4_last
    phx
    phy
    jsr $6404
    ply
    plx
    inx
    inx
    inx
    inx
    bra M23_04889_next
M23_048B4_last:
    jsr $6404
    tii $87D2,$650C,$0005
    rts
    .db $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00
.ends

.bank 69 slot 0
.org $08F8
.section "M23_0048F8_0016" force
M23_048F8:
    jsr $7E00
M23_048FB:
    lda $297A
    and #$80
    beq M23_048FB
    stz $204B
    jsr $7ACB
    nop
    nop
    nop
    jsr $7B16
.ends

.bank 69 slot 0
.org $09B4
.section "M23_0049B4_0009" force
M23_049B4:
    jsr $7ACB
    nop
    nop
    nop
    jsr $7B16
.ends

.bank 69 slot 0
.org $0A43
.section "M23_004A43_002D" force
M23_04A43:
    jsr $8FB7
    lda #$00
    sta $243D
    lda #$00
    sta $243E
    lda #$00
    sta.b $04
    lda #$C0
    sta.b $05
    jsr $7DB2
    lda #$0B
    sta.b $F8
    lda #$A3
    sta.b $F9
    jsr $75A0
    lda #$01
    sta $204B
    lda #$01
    jsr $7B16
.ends

.bank 69 slot 0
.org $0AC3
.section "M23_004AC3_0005" force
M23_04AC3:
    jsr $7D9F
    nop
    nop
.ends

.bank 69 slot 0
.org $0AEC
.section "M23_004AEC_0005" force
M23_04AEC:
    jsr $7DA2
    nop
    nop
.ends

.bank 69 slot 0
.org $0B15
.section "M23_004B15_0004" force
M23_04B15:
    jsr $7E08
    nop
.ends

.bank 69 slot 0
.org $0B64
.section "M23_004B64_0003" force
M23_04B64:
    jsr $DFE8
.ends

.bank 69 slot 0
.org $0B88
.section "M23_004B88_0006" force
M23_04B88:
    jsr $7ACB
    jsr $DE33
.ends

.bank 69 slot 0
.org $0C95
.section "M23_004C95_0017" force
M23_04C95:
    jsr $7ACB
    nop
    stz $2992
    jsr $7747
    lda #$01
    jsr $7B16
M23_04CA4:
    lda $22D2
    bne M23_04CA4
    jsr $7A4E
.ends

.bank 69 slot 0
.org $0CE0
.section "M23_004CE0_000C" force
M23_04CE0:
    jsr $7EB2
M23_04CE3:
    lda $22D2
    bne M23_04CE3
    jsr $7DF2
    nop
.ends

.bank 69 slot 0
.org $0D52
.section "M23_004D52_0007" force
M23_04D52:
    jsr $8FB7
    ldy #$0F
    ldx #$3A
.ends

.bank 69 slot 0
.org $0D71
.section "M23_004D71_0003" force
M23_04D71:
    jsr $7EB2
.ends

.bank 69 slot 0
.org $0D9E
.section "M23_004D9E_0004" force
M23_04D9E:
    jsr $7DF6
    nop
.ends

.bank 69 slot 0
.org $0DBB
.section "M23_004DBB_0003" force
M23_04DBB:
    jsr $DFA0
.ends

.bank 69 slot 0
.org $0E47
.section "M23_004E47_0003" force
M23_04E47:
    jsr $8FB7
.ends

.bank 69 slot 0
.org $0E66
.section "M23_004E66_0004" force
M23_04E66:
    ldy #$00
    ldx #$3B
.ends

.bank 69 slot 0
.org $0F7D
.section "M23_004F7D_000B" force
M23_04F7D:
    jsr $7DF6
    nop
    jsr $8FB7
    nop
    jsr $988D
.ends

.bank 69 slot 0
.org $0FB7
.section "M23_004FB7_0048" force
M23_04FB7:
    php
    sei
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $D601
    pla
    tam #$40
    plp
    rts
    php
M23_04FC9:
    lda.b $00
    cmp $50B6
    beq M23_04FC9
    plp
    lda #$01
    sta $204B
    lda #$C0
    tsb.b $F3
    rts
    php
    sei
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $D767
    pla
    tam #$40
    plp
    lda #$02
    sta $2ACE
    rts
; Only the high operand byte of the original JSR $E00F at $8FEF falls in this range.
M23_04FF1_originalCallHigh: .db >$E00F
; Native workspace accessed by the routine at $9075-$9191.
M23_04FF2_workPointer: .dw $0000
M23_04FF4_workBase: .dw $0000
M23_04FF6_workIndex: .db 0
M23_04FF7_workRow: .db 0
M23_04FF8_workCountdown: .db 0
M23_04FF9_workValue: .dw $04C0
    jsr $7A09
    nop
.ends

.bank 69 slot 0
.org $107D
.section "M23_00507D_000A" force
M23_0507D:
    jsr $DFB0
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.ends

.bank 69 slot 0
.org $111D
.section "M23_00511D_0003" force
M23_0511D:
    jsr $4070
.ends

.bank 69 slot 0
.org $123F
.section "M23_00523F_0896" force
M23_0523F:
T23_CreditRoll: ; generated by graphics.ending_credits
    .dsb $5842-$523F,0
M23_05842_foregroundWait:
    lda $985F
    bne M23_05857_nativeWait
    inc $985F
    tma #$40
    pha
    lda #$86
    tam #$40
    jsr $C080
    pla
    tam #$40
M23_05857_nativeWait:
    lda $297A
    and #$80
    beq M23_05857_nativeWait
    rts
    .db $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00
    .db $00
    php
    pha
    phx
    phy
    jsr $98A1
    jsr $E039
    lda #$FF
    sta $4001
    tii $4001,$4002,$0F3E
    ply
    plx
    pla
    plp
    jmp $A1EA
    stz.b $02
    stz.b $03
    phx
    phy
    jsr $98A1
    jsr $E036
    ply
    plx
    jmp $523F
    nop
    nop
    nop
    lda #$01
    sta.b $FA
    lda #$40
    sta.b $FB
    stz.b $FC
    lda #$F0
    sta.b $FD
    stz.b $FF
    lda #$3F
    sta.b $F8
    lda #$0F
    sta.b $F9
    rts
; Service the CD clock before publishing the two-byte position at $AFFE/$AFFF.
M23_058BA_clockTick:
    jsr $98CA
    lda $9860
    sta $AFFE
    lda $9861
    sta $AFFF
    rts
M23_058CA_serviceClock:
    lda $9863
    beq M23_058E5_poll
    lda $9862
    clc
    adc #$41
    sta $9862
    lda $9860
    adc #$01
    sta $9860
    bcc M23_058E5_poll
    inc $9861
M23_058E5_poll:
    lda $9863
    beq M23_05939_idle
    lda $9864
    bne M23_0593A_active
    lda $BD8C
    cmp #$48
    bcs M23_05939_idle
    cmp #$17
    bcc M23_058FE_checkDrive
    cmp #$1A
    bcc M23_05939_idle
M23_058FE_checkDrive:
    lda $986F
    beq M23_05907_checkDriveStatus
    dec $986F
    rts
M23_05907_checkDriveStatus:
    lda $22A4
    bne M23_05939_idle
    lda $1800
M23_0590F_checkBusIdle:
    bmi M23_05939_idle
    lda $1802
    and #$1F
    sta $9865
    sta $1802
    lda #$81
    sta $1801
    sta $1800
    stz $9866
    stz $9867
    stz $9868
    lda #$FF
    sta $9869
    lda #$30
    sta $9864
    bra M23_0593A_active
M23_05939_idle:
    rts
M23_0593A_active:
    dec $9864
    bne M23_05942_slice
    jmp $99E0
M23_05942_slice:
    ldy #$08
M23_05944_busLoop:
    lda $1800
M23_05947_busPhaseRead:
    and #$F8
    tax
    lda $9868
    beq M23_0595E_request
    txa
    and #$40
    bne M23_059AA_next
    lda #$80
    trb $1802
    stz $9868
    bra M23_059AA_next
M23_0595E_request:
    txa
    bpl M23_059AE_finish
    and #$40
    beq M23_059AA_next
    cpx #$D0
    bne M23_0597B_readByte
    ldx $9866
    cpx #$0A
    bcs M23_059E0_release
    lda $9ABF,x
    sta $1801
    inc $9866
    bra M23_059A2_acknowledge
M23_0597B_readByte:
    lda $1801
    cpx #$C8
    bne M23_0599B_statusByte
    ldx $9867
    cpx #$0A
    bcs M23_059E0_release
    sta $9AC9,x
    cpx #$00
    bne M23_05996_nextReply
    lda $BD88
    sta $9AD3
M23_05996_nextReply:
    inc $9867
    bra M23_059A2_acknowledge
M23_0599B_statusByte:
    cpx #$D8
    bne M23_059A2_acknowledge
    sta $9869
M23_059A2_acknowledge:
    lda #$80
    tsb $1802
    inc $9868
M23_059AA_next:
    dey
    bne M23_05944_busLoop
M23_059AD_done:
    rts
M23_059AE_finish:
    lda $9866
    beq M23_059AD_done
    lda $9869
    bne M23_059E0_release
    lda $9867
    cmp #$0A
    bne M23_059E0_release
    jsr $99F1
    bcc M23_059E0_release
    lda $BD88
    sec
    sbc $9AD3
    tax
    lsr
    lsr
    stx $986C
    clc
    adc $986C
    adc $9860
    sta $9860
    bcc M23_059E0_release
    inc $9861
M23_059E0_release:
    lda $9865
    sta $1802
    stz $9864
    lda #$20
    sta $986F
    rts
M23_059EF_invalidHeader:
    clc
    rts
M23_059F1_acceptReply:
    lda $9AC9
    bne M23_059EF_invalidHeader
    lda $9ACB
    cmp #$23
    bne M23_059EF_invalidHeader
    lda $9ACD
    cmp #$07
    bcs M23_059EF_invalidHeader
    tax
    lda $9AA7,x
    sta $986A
    lda $9AAE,x
    sta $986B
    lda $9ACE
    jsr $9A88
    bcs M23_059EF_invalidHeader
    cmp #$3C
    bcs M23_059EF_invalidHeader
    sta $986C
    stz $986D
    asl
    adc $986C
    sta $986E
    lda $986C
    asl
    asl
    asl
    rol $986D
    clc
    adc $986C
    bcc M23_05A3C_secondsNine
    inc $986D
M23_05A3C_secondsNine:
    asl
    rol $986D
    asl
    rol $986D
    asl
    rol $986D
    clc
    adc $986E
    bcc M23_05A51_secondsComplete
    inc $986D
M23_05A51_secondsComplete:
    clc
    adc $986A
    sta $986A
    lda $986B
    adc $986D
    sta $986B
M23_05A61_addFrames:
    lda $9ACF
    jsr $9A88
    bcs M23_05A86_invalid
    cmp #$4B
    bcs M23_05A86_invalid
    clc
    adc $986A
    sta $9860
    lda $986B
    adc #$00
    sta $9861
    stz $9862
    lda #$01
    sta $9863
    sec
    rts
M23_05A86_invalid:
    clc
    rts
M23_05A88_fromBcd:
    pha
    and #$0F
    cmp #$0A
    bcs M23_05AA4_bcdInvalid
    sta $986C
    pla
    lsr
    lsr
    lsr
    lsr
    cmp #$0A
    bcs M23_05AA5_bcdHighInvalid
    tax
    lda $9AB5,x
    adc $986C
    clc
    rts
M23_05AA4_bcdInvalid:
    pla
M23_05AA5_bcdHighInvalid:
    sec
    rts
M23_05AA7_minuteLow:
    .db $00, $94, $28, $BC, $50, $E4, $78
M23_05AAE_minuteHigh:
    .db $00, $11, $23, $34, $46, $57, $69
M23_05AB5_tens:
    .db $00, $0A, $14, $1E, $28, $32, $3C, $46, $50, $5A, $DD, $0A, $00, $00, $00, $00
    .db $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00
.ends

.bank 70 slot 0
.org $0375
.section "M23_006375_0001" force
M23_06375:
    .db $0A
.ends

.bank 70 slot 0
.org $0A9D
.section "M23_006A9D_0001" force
M23_06A9D:
    .db $21
.ends

.bank 71 slot 0
.org $1A48
.section "M23_009A48_02E6" force
M23_09A48:
T23_Cue60_Packet:
    .dw $0F40, $0F80, $7DC0, $7E00, $7E40, $7E80, $7EC0, $7F00, $7F40, $7F80, $7FC0
    .dsb 49,0
T23_Cue61_Packet:
    .dw $7A80, $7AC0, $7B00, $7B40, $7B80, $7BC0, $7C00, $7C40, $7C80, $7CC0, $7D00, $7D40, $7D80
    .dsb 59,0
T23_Cue63_Packet:
    .dw $0F40, $0F80, $7D40, $7D80, $7DC0, $7E00, $7E40, $7E80, $7EC0, $7F00, $7F40, $7F80
    .dsb 44,0
T23_Cue64_Packet:
    .dw $0F40, $0F80, $7D80, $7DC0, $7E00, $7E40, $7E80, $7EC0, $7F00, $7F40, $7F80, $7FC0
    .dsb 44,0
T23_Cue65_Packet:
    .dw $0F40, $0F80, $7F80, $7FC0
    .dsb 16,0
T23_Cue66_Packet:
    .dw $7E40, $7E80, $7EC0, $7F00, $7F40
    .dsb 19,0
T23_Cue67_Packet:
    .dw $0F40, $0F80, $7D40, $7D80, $7DC0, $7E00, $7F80, $7FC0
    .dsb 31,0
T23_Cue68_Packet:
    .dw $0F40, $0F80, $7D00, $7D40, $7D80, $7DC0, $7E00, $7E40, $7E80, $7EC0, $7F00, $7F40
    .dsb 44,0
T23_Cue69_Packet:
    .dw $0F40, $0F80, $7D80, $7DC0, $7E00, $7E40, $7E80, $7EC0, $7F00, $7F40, $7F80, $7FC0
    .dsb 44,0
T23_Cue70_Packet:
    .dw $7C80, $7CC0, $7D00, $7D40
    .dsb 16,0
T23_Cue71_Packet:
    .dw $0F40, $0F80, $7F40, $7F80, $7FC0
    .dsb 19,0
T23_Cue72_Packet:
    .dw $7D00, $7D40, $7D80, $7DC0, $7E00, $7E40, $7E80, $7EC0, $7F00
    .dsb 34,0
PanSatGuardStart:
    ; Copy to $4F40. Both pan sequences keep the native SAT construction path.
    lda $502C
    dea
    bne PanNativeEntry
    lda $98C2
    cmp #$0E
    beq PanNativeEntry
    cmp #$0F
    beq PanCheckTransfer
    pla
    pla
    rts
PanCheckTransfer:
    ; Pan26 tick $0FA7 publishes the split upload before the top raster.
    lda $98C1
    cmp #$A7
    beq PanRasterSafeEntry
PanNativeEntry:
    jmp $7B70
PanRasterSafeEntry:
    ; $7B70 maps bank $85. Reuse its interrupt window between whole SAT
    ; records and the paired restore hook after the last record.
    jsr $7B70
    jmp $DF99
    .dsb 4,$EA
PanSatGuardEnd:
    .assert PanSatGuardStart - M23_09A48 == $DCC1 - $DA48
    .assert PanSatGuardEnd - PanSatGuardStart == $4F68 - $4F40
    php
    sei
    jsr $DD0B
    nop
    nop
    nop
    nop
    tii $DD05,$5D04,$0003
    plp
    jsr $93FE
    tii $DD08,$5D04,$0003
    rts
    jsr $4F40
    jsr $7B70
M23_09D0B_installPanActivationGuard:
    tii $DCC1,$4F40,PanSatGuardEnd-PanSatGuardStart
    tii $DD1A,$4F68,$0014
    rts
M23_09D1A_panActivationGuard:
    lda #$01
    sta $98BA
    tma #$20
    pha
    lda #$87
    tam #$20
    lda $BFFE
    lsr
    pla
    tam #$20
    rts
PanActivationGuardEnd:
    .assert M23_09D1A_panActivationGuard - M23_09A48 == $DD1A - $DA48
    .assert PanActivationGuardEnd - M23_09D1A_panActivationGuard == $14
.ends

.bank 71 slot 0
.org $1E33
.section "M23_009E33_01CD" force
M23_09E33:
    sei
    pha
    lda #$99
    sta $DFF1
    jsr $DFEC
    pla
    rts
    .db $FF
M23_09E40_installEndingResidentAndGate:
    tii $DF0B,$5000,$0030
M23_09E47:
    tii $DE56,$7E54,$0003
    tii $BF43,$51BC,$0005
    rts
    jsr $DE59
    smb3 $F3
    lda #$05
    sta.b $F7
    sta.w $0000
    lda.b $F3
    jsr $650B
    jsr $650B
    jmp $7AF1
    phx
    phy
    tma #$10
    pha
    lda #$7B
    tam #$10
    jsr $DCE9
    pla
    tam #$10
    ply
    plx
    rts
    .db $FF
    ldy $BD8A
    ldx #$00
M23_09E85:
    tya
    cmp $BDDC,x
    bcc M23_09E8F
    inx
    inx
    bra M23_09E85
M23_09E8F:
    lda $BDDB,x
    sta $DF0A
M23_09E95:
    stz $BFFF
    beq M23_09EA1
    cpy #$1D
    bne M23_09EA1
    inc $BFFF
M23_09EA1:
    asl
    asl
    asl
    sta $BD92
    cla
    adc #$00
    sta $BD93
    sta $BD95
    lda $BD92
    tst #$FF,$BFFF
    beq M23_09EBC
    sec
    sbc #$08
M23_09EBC:
    sta $BD94
    lda $DF0A
    sec
    sbc $BFFF
    clc
    adc $502C
    cmp #$40
    beq M23_09F09
    cmp #$13
    bne M23_09EDB
    tst #$FF,$BD90
    bne M23_09F09
    inc $BD90
M23_09EDB:
    pha
    asl
    asl
    clc
    adc #$40
    st0 #$00
    sta.w $0002
    lda #$0E
    adc #$00
    sta.w $0003
    st0 #$02
    pla
    eor #$FF
    sec
    adc #$40
    tax
M23_09EF6:
    st1 #$00
    st2 #$03
    st1 #$00
    st2 #$00
    st1 #$00
    st2 #$00
    st1 #$00
    st2 #$00
    dex
    bne M23_09EF6
M23_09F09:
    rts
    .db $00
    lda.w $0000
    bit #$20
    beq M23_09F15
    sta $502B
M23_09F15:
    rts
    lda $502B
    beq M23_09F1E
    clx
    bsr M23_09F28
M23_09F1E:
    lda.b $33
    sta.w $0000
    rts
    sta $502D
    tax
M23_09F28:
    tma #$20
    pha
    lda #$87
    tam #$20
    jsr $AAC8
    pla
    tam #$20
    rts
    .db $00, $00, $0C, $00, $00, $00, $00, $00, $FF, $FF
    sei
    tma #$40
    pha
    lda #$85
    tam #$40
    lda #$EA
    sta $C214
    sta $C215
    sta $C216
    jsr $7B45
    sei
    lda #$20
    sta $C214
    lda #$85
    sta $C215
    lda #$C1
    sta $C216
    pla
    tam #$40
    cli
    rts
    pla
    tam #$20
    rts
    .db $FF
    lda $C3F1
    sta.w $0003
    st0 #$02
    tia $D19E,$0002,$0100
    lda $502C
    beq M23_09F98
    asl
    asl
    adc #$40
    st0 #$00
    sta.w $0002
    st2 #$0E
    st0 #$02
    tia $D19E,$0002,$0100
M23_09F98:
    rts
    jsr $DFE7
    .dsb 4,$FF ; gap before the next entry
    jsr $5234
    jmp $7A21
    tma #$20
    pha
    lda #$87
    tam #$20
    jmp $AA49
    lda #$FF
    sta $6F5F
    tii $6F5F,$6F60,$007F
    tii $DFCE,$4FC0,$001A
    lda #$5F
    sta $2AE3
    lda #$6F
    sta $2AE4
    rts
    tma #$40
    pha
    lda #$85
    tam #$40
    tma #$08
    pha
    lda #$81
    tam #$08
    jsr $C6AE
    pla
    tam #$08
    pla
    tam #$40
    jmp $51BC
    sei
    sta $2AD9
    lda #$85
    tam #$20
    tii $DFFD,$A173,$0003
    lda #$83
    tam #$20
    cli
    rts
    .db $2D, $68, $7B
.ends

.bank 72 slot 0
.org $0000
.section "M23_00A000_2000" force
M23_0A000_CaptionDispatch:
    jsr $C599
    tax
    lda $C33E,x
    sta $C121
    lda $C33F,x
    sta $C122
    lda $C340,x
    sta $C123
    jsr $C04E
    lda #$0D
    sta.b $33
    cla
    rts
    lda $2ACF
    sec
    sbc #$02
    asl
    asl
    asl
    sta $C121
    lda $2AD3
    sec
    sbc #$0F
    sta $C122
    jsr $C583
    clc
    adc $2AD4
    ina
    sta $C123
    jsr $D0C8
    lda $2AD4
    cmp #$EF
    bcc M23_0A04E
    lda #$F0
    sta $C123
M23_0A04E:
    st0 #$0A
    st1 #$02
    st2 #$02
    st0 #$0B
    st1 #$1F
    st2 #$04
    st0 #$0C
    st1 #$02
    st2 #$0F
    st0 #$0D
    st1 #$EF
    st2 #$00
    rts
    jsr $C344
    jsr $C75A
    bcs M23_0A09F
    jsr $D6EA
    bcs M23_0A09F
    jsr $D2BE
    st0 #$07
    sec
    lda $2431
    sbc $C121
    sta.w $0002
    lda $2432
    sbc #$00
    sta.w $0003
    st0 #$08
    sec
    lda $2433
    sbc $C122
    sta.w $0002
    lda $2434
    sbc #$00
    sta.w $0003
M23_0A09F:
    rts
    tii $2052,$C124,$0004
    sec
    lda.b $52
    sbc $C121
    sta.b $52
    lda.b $53
    sbc #$00
    sta.b $53
    sec
    lda.b $54
    sbc $C121
    sta.b $54
    lda.b $55
    sbc #$00
    sta.b $55
    jsr $C3C8
    jsr $C877
    jsr $C9B2
    jsr $D3E0
    rts
    tii $C124,$2052,$0004
    jsr $C8DA
    jsr $C9E3
    jsr $C3E4
    rts
    lda ($14),y
    sec
    sbc.b $56,x
    sta $C128
    iny
    lda ($14),y
    sbc.b $57,x
    and #$03
    sta $C129
    ora $C128
    beq M23_0A11A
    lda $C128
    cmp $C3F3
    lda $C129
    sbc $C3F4
    bcs M23_0A11A
    lda $C128
    clc
    adc $C122
    sta.w $0002
    lda $C129
    adc #$00
    sta.w $0003
    iny
    rts
M23_0A11A:
    stz.w $0002
    st2 #$03
    iny
    rts
    .db $00, $00, $F0, $00, $00, $00, $00, $00, $00
    lda $7BAE
    bne M23_0A184
    lda $29C0
    bne M23_0A17F
    lda.b $F3
    and.b $24
    bit #$C0
    bne M23_0A148
    lda $C123
    cmp #$F0
    bcs M23_0A17F
    jsr $C2CF
    bra M23_0A173
M23_0A148:
    lda $C122
    bne M23_0A168
    lda $C123
    cmp #$F0
    bcs M23_0A17F
    lda #$02
    sta $C33D
    lda $C123
    dea
    jsr $C185
    lda.b $F3
    and.b $24
    ora #$04
    bra M23_0A173
M23_0A168:
    jsr $C367
    lda.b $F3
    and.b $24
    and #$3F
    ora #$44
M23_0A173:
    jsr $DFE7
    sta $5094
    st0 #$05
    sta.w $0002
    rts
M23_0A17F:
    lda #$04
    sta $C33D
M23_0A184:
    rts
    clc
    adc #$40
    st0 #$06
    sta.w $0002
    lda #$00
    adc #$00
    sta.w $0003
    rts
    stz $7A4D
    jsr $5000
    sta $C33C
    tst #$FF,$7B66
    beq M23_0A1A9
    and #$F7
    sta $C33C
M23_0A1A9:
    jsr $C2F8
    lda $C33C
    and #$04
    bne M23_0A1B6
    jmp $C269
M23_0A1B6:
    lda $C33D
    cmp #$04
    bcc M23_0A1C0
    jmp $C269
M23_0A1C0:
    inc $C33D
    cmp #$03
    bcs M23_0A221
    cmp #$01
    beq M23_0A1E1
    cmp #$02
    beq M23_0A211
    lda $C122
    dea
    jsr $C185
    lda.b $F3
    and.b $24
    and #$3F
    ora #$04
    jmp $C25E
M23_0A1E1:
    tst #$FF,$D19D
    bne M23_0A1F9
    lda $C123
    dea
    jsr $C185
    lda.b $F3
    and.b $24
    ora $7AD5
    ora #$04
    bra M23_0A25E
M23_0A1F9:
    stz $D19D
    lda #$01
    sta $C33D
    lda $C122
    jsr $C185
    lda.b $F3
    and.b $24
    jsr $DFF9
    bra M23_0A261
    nop
M23_0A211:
    lda $C123
    jsr $C185
    lda.b $F3
    and.b $24
    and #$3F
    ora #$04
    bra M23_0A25E
M23_0A221:
    lda #$04
    sta $C33D
    lda $C33C
    and #$20
    bne M23_0A253
    lda.b $F3
    and #$08
    beq M23_0A25B
    lda #$80
    sta $7BAE
    stz $7AD5
    stz $7B66
    lda #$FF
    sta $7B68
    jsr $C3B4
    lda $C33C
    ora #$20
    sta $C33C
    jsr $C2A3
    bra M23_0A25E
M23_0A253:
    lda.b $F3
    and.b $24
    and #$3B
    bra M23_0A25E
M23_0A25B:
    jsr $C2A3
M23_0A25E:
    jsr $C173
M23_0A261:
    lda $C33C
    and #$FB
    sta.b $01
    rts
    tst #$FF,$7AD5
    beq M23_0A279
    lda $C33C
    cmp #$08
    bne M23_0A279
    stz.b $01
    rts
M23_0A279:
    jsr $C3F5
    bcs M23_0A29C
    lda $C33C
    and #$20
    beq M23_0A29D
    lda $7BAE
    beq M23_0A29D
    stz $7BAE
    lda #$80
    sta $7BAF
    jsr $C12A
    lda $C33C
    and #$DF
    sta.b $01
M23_0A29C:
    rts
M23_0A29D:
    lda $C33C
    sta.b $01
    rts
    lda.b $F3
    and.b $24
    bit #$C0
    beq M23_0A2BE
    tst #$FF,$C122
    beq M23_0A2F4
    lda #$01
    sta $C33B
    jsr $C367
    jsr $C2E3
    bra M23_0A2EC
M23_0A2BE:
    lda $C123
    cmp #$F0
    bcs M23_0A2F0
    lda #$02
    sta $C33B
    jsr $C2CF
    bra M23_0A2EC
    lda #$03
    sta $C33D
    lda $C123
    jsr $C185
    lda.b $F3
    and.b $24
    and #$3F
    ora #$04
    rts
    lda.b $F3
    and.b $24
    and #$3F
    ora #$44
    rts
M23_0A2EC:
    sta $7BAF
    rts
M23_0A2F0:
    lda.b $F3
M23_0A2F2:
    and.b $24
M23_0A2F4:
    and #$3B
    bra M23_0A2EC
    lda $C33B
    beq M23_0A33A
    lda $C33C
    and #$20
    beq M23_0A33A
    lda $C33B
    cmp #$02
    bne M23_0A327
    lda.b $F3
    and.b $24
    bit #$C0
    beq M23_0A327
    lda $C122
    beq M23_0A327
    dea
    jsr $C185
    lda #$01
    sta $C33D
    jsr $C2E3
    jsr $C173
M23_0A327:
    stz $C33B
    stz $7BAE
    lda #$80
    sta $7BAF
    lda $C33C
    and #$DF
    sta $C33C
M23_0A33A:
    rts
    .db $00, $00, $04, $40, $37, $B7, $00, $00
T23_ClockTail: .db $F0
T23_ClockReturnEntry:
    lda $C3F0
    bne M23_0A364
    lda.b $F3
    and #$C0
    beq M23_0A364
    inc $C3F0
    lda #$40
    sta $C121
    lda #$37
    sta $C122
    lda #$B7
    sta $C123
    jsr $C04E
M23_0A364:
    jmp $D011
    lda $D884
    cmp #$03
    bne M23_0A382
    lda.b $F3
    and #$C0
    cmp #$40
    bne M23_0A382
    lda #$02
    sta $C33D
    lda $C123
    dea
    jmp $C185
M23_0A382:
    lda $C122
    cmp #$18
    beq M23_0A3A2
    cmp #$37
    bne M23_0A395
    tst #$A0,$D884
    bne M23_0A3A2
    bra M23_0A3AD
M23_0A395:
    cmp #$20
    bne M23_0A3AD
    lda $C123
    cmp #$E0
    bne M23_0A3AD
    lda #$20
M23_0A3A2:
    dea
    pha
    lda #$01
    sta $C33D
    pla
    jmp $C185
M23_0A3AD:
    stz $C33D
    cla
    jmp $C185
    tst #$FF,$C3F2
    beq M23_0A3C7
    stz $C3F2
    st0 #$13
    st1 #$00
    lda $C3F1
    jsr $5019
M23_0A3C7:
    rts
    lda $C3F1
    eor #$01
    sta $5D0C
    lda $C123
    sec
    sbc $C122
    clc
    adc #$40
    sta $C3F3
    cla
    adc #$00
    sta $C3F4
    rts
    lda $5D0C
    sta $C3F1
    inc $C3F2
    rts
    .db $00, $00, $00, $0C, $00, $00, $00
    tst #$20,$C33C
    beq M23_0A41B
    tst #$FF,$7BAE
    bne M23_0A41B
    lda $C122
    cmp #$20
    bne M23_0A41B
    lda $C123
    cmp #$D0
    bne M23_0A41B
    jsr $C12A
    lda $C33C
    and #$DF
    sta.b $01
    sec
    rts
M23_0A41B:
    clc
    rts
    tii $C4EF,$508E,$0006
    tii $C4F5,$50A4,$0012
    stz $5094
    stz $5095
    tii $C507,$50B9,$0004
    tii $C50B,$50C0,$0003
    tii $C50E,$5D04,$0004
    tii $C512,$5D24,$0006
    tii $C518,$5D69,$000E
    tii $C526,$5D77,$000C
    tii $C535,$53AF,$0003
    tii $C532,$53F7,$0003
    tii $C535,$548E,$0003
    tii $C532,$54B5,$0003
    tii $C538,$65B8,$0003
    tii $C53B,$6643,$0003
    tii $C535,$6649,$0003
    tii $C532,$66B7,$0003
    tii $C53E,$7A09,$0045
    tii $C535,$675B,$0003
    tii $C532,$6819,$0003
    tii $C535,$7DB3,$0003
    tii $C532,$7DCF,$0003
    tii $C535,$7DDC,$0003
    tii $C532,$7E54,$0003
    tii $C535,$7ECA,$0003
    tii $C532,$7F1F,$0003
    tii $C535,$8403,$0003
    tii $C532,$8490,$0003
    tii $C535,$86FF,$0003
    tii $C532,$8784,$0003
    rts
    jmp $7B8D
    jmp $7B8D
    jsr $7A77
    jmp $50B7
    tma #$08
    cmp #$81
    beq <($5091-$50B0)
    lda.w $0000
    jmp $51C1
    jsr $5CA7
    nop
    jsr $5C96
    jsr $7B70
    nop
    jsr $C0E1
    jmp $5D35
    inc.b $15
    lda.b $68
    beq M23_0A520
    inx
    inx
M23_0A520:
    ldy #$00
    lda #$20
    bra <($5D22-$5D77)
    jsr $7B81
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    jsr $7AE9
    jsr $7AEE
    jsr $7AA7
    jsr $7AB9
    php
    sei
    phx
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $C605
    pla
    tam #$40
    plx
    plp
    lda #$80
    trb.b $F3
    rts
    nop
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $C5EF
    pla
    tam #$40
    jmp $6404
    sei
    lda $7A4D
    bne M23_0A574
    inc $7A4D
    st0 #$00
    jmp $654B
M23_0A574:
    jmp $6559
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    .db $00
    cmp #$3F
    bne M23_0A598
    tii $C5DA,$6548,$0003
    tii $C5E0,$650C,$0006
    stz $7A4D
M23_0A598:
    rts
    pha
    lda $C122
    cmp #$3F
    bne M23_0A5C6
    jsr $C5C8
    lda #$B7
    jsr $C185
    tma #$20
    pha
    lda #$86
    tam #$20
    tii $BC00,$7EB2,$0090
    lda #$FF
    sta $BC00
    tii $BC00,$BC01,$008F
    pla
    tam #$20
M23_0A5C6:
    pla
    rts
    tii $C5DD,$6548,$0003
    tii $C5E6,$650C,$0009
    stz $7A4D
    rts
    jmp $7A31
    sei
    st0 #$00
    jsr $650B
    jmp $653C
    ldx #$65
    phx
    ldx #$0A
    phx
    jmp ($20D6)
    jsr $D6BB
    jsr $C587
    tii $C5FD,$650C,$0008
    rts
    jsr $650B
    jmp $653C
    nop
    nop
    tii $C6FB,$7AE9,$0003
    tii $C6FE,$7AEE,$0003
    tii $C71A,$6819,$0003
    tii $C69E,$4FC0,$0010
    tii $C69B,$50B0,$0003
    tii $C662,$5D04,$000E
    tii $C670,$5D24,$0011
    tii $C681,$5D69,$000E
    tii $C68F,$5D77,$000C
    lda #$1A
    sta $5D21
    stz $C3F2
    lda #$01
    sta $298D
    jsr $DFF5
    nop
    nop
    st0 #$13
    st1 #$00
    lda #$0C
    jsr $5019
    jmp $5013
    st0 #$00
    lda #$00
    sta.w $0002
    lda #$0C
    sta.w $0003
    st0 #$02
    lda ($14),y
    sec
    sbc.b $56,x
    sta.w $0002
    iny
    lda ($14),y
    sbc.b $57,x
    sta.w $0003
    iny
    inc.b $15
    lda.b $68
    bne M23_0A68A
    jmp $5D1F
M23_0A68A:
    inx
    inx
    jmp $5D1F
    st0 #$13
    lda #$00
    sta.w $0002
    lda #$0C
    jsr $5019
    jmp $4FC0
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $C6AE
    pla
    tam #$40
    jmp $51BC
    jsr $5000
    and #$04
    beq M23_0A6D2
    lda $C33D
    dea
    cmp #$03
    bcs M23_0A6D2
    inc $C33D
    stz $C33C
    cmp #$01
    bcc M23_0A6CC
    beq M23_0A6CF
    jmp $C25B
M23_0A6CC:
    jmp $C1E1
M23_0A6CF:
    jmp $C211
M23_0A6D2:
    rts
    tma #$20
    pha
    lda #$86
    tam #$20
    lda #$FF
    sta $B800
    tii $B800,$B801,$01FF
    pla
    tam #$20
    tii $C701,$4F50,$0019
    tii $C71D,$4F80,$003D
    ldy #$08
    clx
    rts
    jsr $4F50
    jsr $4F53
    jmp $4F56
    jmp $4F5A
    smb3 $F3
    bra M23_0A70D
    rmb3 $F3
M23_0A70D:
    lda #$05
    sta.b $F7
    sta.w $0000
    lda.b $F3
    sta.w $0001
    rts
    jsr $4F80
    smb3 $F3
    lda #$05
    sta.b $F7
    sta.w $0000
    lda.b $F3
    sta.w $0001
    nop
    nop
    nop
    php
    pha
    sei
    tst #$04,$5094
    beq M23_0A750
    lda.b $F3
    and #$3B
    sta $5095
    lda $5094
    and #$C4
    ora $5095
    st0 #$05
    sta.w $0002
    lda.b $33
    sta.w $0000
M23_0A750:
    pla
    plp
    rmb3 $F3
    cli
    nop
    sei
    smb3 $F3
    rts
    tst #$FF,$CA0C
    beq M23_0A7A7
    tst #$FF,$C3F0
    beq M23_0A7A7
    lda $C122
    cmp #$37
    bne M23_0A79D
    lda #$02
    sta $CA0C
    lda $2433
    ora $2434
    bne M23_0A7A7
    lda $2431
    beq M23_0A789
    cmp #$80
    bne M23_0A7A7
    ldx #$49
    ldy #$01
    bra M23_0A78D
M23_0A789:
    ldx #$C9
    ldy #$00
M23_0A78D:
    st0 #$07
    st1 #$00
    st2 #$00
    st0 #$08
    stx.w $0002
    sty.w $0003
    sec
    rts
M23_0A79D:
    lda $CA0C
    cmp #$02
    bne M23_0A7A7
    stz $CA0C
M23_0A7A7:
    clc
    rts
    lda $243D
    sta $2444
    sta $CA0D
    stz $2445
    stz $CA0E
    stz $CA0F
    stz $C929
    beq M23_0A7DB
    lda.b $09
    cmp #$C1
    bne M23_0A7D3
    lda #$01
    sta $CA0C
    lda #$11
    ldy #$CE
    ldx #$06
    bra M23_0A7E6
M23_0A7D3:
    lda #$11
    ldy #$CC
    ldx #$06
    bra M23_0A7E6
M23_0A7DB:
    lda.b $00
    sta $50B6
    lda #$11
    ldy #$CA
    ldx #$04
M23_0A7E6:
    sta $C870
    sty $C871
    stx $CA10
    ldx #$10
M23_0A7F1:
    lda $C929
    beq M23_0A802
    cmp #$FF
    bne M23_0A7FF
    jsr $C936
    bra M23_0A802
M23_0A7FF:
    jsr $C90E
M23_0A802:
    st0 #$00
    lda $CA0D
    sta.w $0002
    lda $CA0E
    sta.w $0003
    st0 #$02
    jsr $C86F
    st0 #$00
    lda $CA0F
    sta.w $0002
    lda $CA10
    sta.w $0003
    st0 #$02
    tia $D5A4,$0002,$0010
    jsr $C86F
    tia $D5A4,$0002,$0010
    tst #$FF,$C929
    bne M23_0A84A
    clc
    lda $C870
    adc #$20
    sta $C870
    bcc M23_0A84A
    inc $C871
M23_0A84A:
    clc
    lda $CA0D
    adc #$20
    sta $CA0D
    bcc M23_0A858
    inc $CA0E
M23_0A858:
    clc
    lda $CA0F
    adc #$20
    sta $CA0F
    bcc M23_0A866
    inc $CA10
M23_0A866:
    dex
    bne M23_0A7F1
    lda #$02
    sta.b $33
    cly
    rts
    tia $CA11,$0002,$0020
    rts
    lda $C122
    cmp #$37
    bne M23_0A8D9
    lda $CA0C
    cmp #$02
    bne M23_0A8D9
    lda $2431
    cmp #$80
    bne M23_0A8D9
    ldx #$02
M23_0A88E:
    ldy $C900,x
    sec
    lda $3802,y
    sbc.b $52
    sta $C906
    lda $3803,y
    sbc.b $53
    and #$03
    bne M23_0A8D6
    lda $3807,y
    and #$01
    beq M23_0A8AE
    lda #$20
    bra M23_0A8B0
M23_0A8AE:
    lda #$10
M23_0A8B0:
    clc
    adc $C906
    bcs M23_0A8D6
    cmp #$61
    bcs M23_0A8D6
    lda $3800,y
    sta $C908,x
    lda $3801,y
    sta $C90B,x
    lda.b $56
    sta $3800,y
    lda.b $57
    sta $3801,y
    lda $C903,x
    tsb $C907
M23_0A8D6:
    dex
    bpl M23_0A88E
M23_0A8D9:
    rts
    tst #$FF,$C907
    beq M23_0A8FF
    ldx #$02
M23_0A8E2:
    lda $C903,x
    and $C907
    beq M23_0A8F9
    ldy $C900,x
    lda $C908,x
    sta $3800,y
    lda $C90B,x
    sta $3801,y
M23_0A8F9:
    dex
    bpl M23_0A8E2
    stz $C907
M23_0A8FF:
    rts
; Select three records relative to $3800. Keep mask bits aligned with both saved Y byte arrays.
M23_0A900_satOffsets: .db $28,$38,$50
M23_0A903_satMaskBits: .db 1,2,4
M23_0A906_relativeX: .db 0
M23_0A907_savedMask: .db 0
M23_0A908_savedYLo: .dsb 3,0
M23_0A90B_savedYHi: .dsb 3,0
    phx
    ldx #$00
    ldy #$10
M23_0A913:
    lda $C92A
    sta $D19E,x
    inc $C92A
    inx
    lda $C929
    sta $D19E,x
    inx
    dey
    bne M23_0A913
    plx
    rts
    .db $00, $00
    lda #$11
    sta $C938
    lda #$CE
    sta $C939
    rts
    phx
    tii $CE11,$D19E,$0020
    ldx #$1F
M23_0A940:
    lda $D19E,x
    sec
    sbc #$5B
    sta $D19E,x
    dex
    dex
    bpl M23_0A940
    clc
    lda $C938
    adc #$20
    sta $C938
    bcc M23_0A95B
    inc $C939
M23_0A95B:
    plx
    rts
    cpx #$00
    bne M23_0A971
    lda #$16
    sta $CA05
    lda #$04
    sta $CA06
    ldx #$10
    ldy #$14
    bra M23_0A97F
M23_0A971:
    lda #$18
    sta $CA05
    lda #$04
    sta $CA06
    ldx #$0C
    ldy #$10
M23_0A97F:
    sty $C997
M23_0A982:
    st0 #$00
    lda $CA05
    sta.w $0002
    lda $CA06
    sta.w $0003
    st0 #$02
    tia $D5A4,$0002,$0014
    clc
    lda $CA05
    adc #$20
    sta $CA05
    bcc M23_0A9A7
    inc $CA06
M23_0A9A7:
    dex
    bne M23_0A982
    ldy #$00
    lda.b $33
    sta.w $0000
    rts
    lda $C122
    cmp #$2F
    bne M23_0A9E2
    inc $CA07
    lda $3807
    sta $CA08
    lda $3817
    sta $CA09
    lda $381F
    sta $CA0A
    lda $3827
    sta $CA0B
    lda #$01
    trb $3807
    trb $3817
    trb $381F
    trb $3827
M23_0A9E2:
    rts
    tst #$FF,$CA07
    beq M23_0AA04
    stz $CA07
    lda $CA08
    sta $3807
    lda $CA09
    sta $3817
    lda $CA0A
    sta $381F
    lda $CA0B
    sta $3827
M23_0AA04:
    rts
T23_BatState:
    .db $00, $00, $00, $00, $00, $00, $00, $01, $00, $00, $00, $00
T23_Bat_AA11:
    BatRow16 $100, $11, $11, $31, $03, $00, $11, $11, $11
    BatRow16 $110, $33, $33, $11, $00, $00, $11, $11, $11
    BatRow16 $120, $11, $13, $11, $01, $30, $11, $11, $11
    BatRow16 $130, $11, $11, $11, $01, $31, $11, $11, $11
    BatRow16 $140, $21, $12, $11, $00, $31, $33, $33, $33
    BatRow16 $150, $22, $22, $22, $10, $31, $33, $33, $13
    BatRow16 $160, $22, $22, $22, $22, $12, $11, $31, $11
    BatRow16 $170, $22, $22, $22, $22, $22, $11, $11, $11
    BatRow16 $180, $22, $22, $22, $22, $22, $11, $11, $11
    BatRow16 $190, $22, $22, $22, $22, $22, $12, $11, $11
    BatRow16 $1A0, $22, $22, $22, $22, $22, $22, $11, $11
    BatRow16 $1B0, $22, $22, $22, $22, $22, $22, $22, $11
    BatRow16 $1C0, $22, $22, $22, $22, $22, $22, $22, $22
    BatRow16 $1D0, $22, $22, $22, $11, $21, $22, $22, $42
    BatRow16 $1E0, $22, $22, $11, $11, $21, $22, $42, $44
    BatRow16 $1F0, $22, $22, $11, $11, $21, $22, $42, $44
T23_Bat_AC11:
    BatRow16 $300, $55, $57, $65, $66, $86, $88, $58, $55
    BatRow16 $310, $55, $57, $55, $66, $86, $88, $58, $55
    BatRow16 $320, $55, $57, $55, $65, $86, $88, $58, $55
    BatRow16 $330, $75, $77, $55, $55, $86, $88, $58, $55
    BatRow16 $340, $75, $57, $55, $55, $86, $88, $56, $55
    BatRow16 $350, $77, $57, $75, $55, $86, $68, $55, $55
    BatRow16 $360, $77, $57, $55, $55, $55, $55, $55, $55
    BatRow16 $370, $77, $57, $55, $55, $55, $55, $75, $77
    BatRow16 $380, $77, $77, $57, $65, $56, $55, $75, $77
    BatRow16 $390, $77, $57, $67, $66, $56, $55, $77, $77
    BatRow16 $3A0, $77, $57, $65, $66, $56, $75, $77, $77
    BatRow16 $3B0, $77, $57, $55, $65, $56, $75, $77, $77
    BatRow16 $3C0, $77, $57, $55, $75, $57, $77, $77, $77
    BatRow16 $3D0, $77, $77, $57, $55, $55, $77, $77, $77
    BatRow16 $3E0, $77, $77, $57, $55, $75, $77, $77, $77
    BatRow16 $3F0, $77, $77, $57, $55, $75, $77, $77, $77
T23_Bat_AE11:
    BatRow16 $100, $AB, $BA, $BB, $BB, $DB, $DD, $BB, $BA
    BatRow16 $110, $AB, $BA, $BB, $BB, $DD, $DD, $BB, $BB
    BatRow16 $120, $AA, $AA, $BB, $BB, $DD, $DD, $BB, $BB
    BatRow16 $130, $AA, $AA, $BA, $BB, $DD, $DD, $BD, $AB
    BatRow16 $140, $AA, $AA, $AA, $AB, $DD, $DD, $BA, $CA
    BatRow16 $150, $AA, $AA, $AA, $AA, $DD, $AD, $AA, $CC
    BatRow16 $160, $AA, $AA, $AA, $AA, $BB, $AA, $CA, $CC
    BatRow16 $170, $AA, $AA, $BB, $AB, $AA, $AA, $CA, $CC
    BatRow16 $180, $AA, $BA, $BB, $AB, $AA, $AA, $CC, $CC
    BatRow16 $190, $AA, $BA, $BB, $AB, $AA, $CA, $CC, $CC
    BatRow16 $1A0, $AA, $BA, $BB, $AB, $CA, $CC, $CC, $CC
    BatRow16 $1B0, $AA, $BA, $BB, $AA, $CA, $CC, $CC, $CC
    BatRow16 $1C0, $AA, $BA, $BB, $AA, $CA, $CC, $CC, $CC
    BatRow16 $1D0, $AA, $BA, $BB, $AA, $CA, $CC, $CC, $CC
    BatRow16 $1E0, $AA, $BA, $BB, $AA, $CA, $CC, $CC, $CC
    BatRow16 $1F0, $AA, $AA, $AB, $AA, $CC, $CC, $CC, $CC
    lda $D19A
    beq M23_0B01B
    cmp #$02
    beq M23_0B067
    rts
M23_0B01B:
    lda $C122
    cmp #$37
    bne M23_0B066
    lda $2431
    cmp #$80
    bne M23_0B066
    jsr $D0A9
    tia $D5A4,$0002,$000A
    tia $CC11,$0002,$0020
    tia $CA11,$0002,$000C
    tia $D5A4,$0002,$000A
    lda #$20
    clc
    adc $D034
    sta $D034
    bcc M23_0B056
    inc $D035
M23_0B056:
    lda #$20
    clc
    adc $D03B
    sta $D03B
    bcc M23_0B08A
    inc $D03C
    bra M23_0B08A
M23_0B066:
    rts
M23_0B067:
    jsr $D0A9
    tia $D5A4,$0002,$0010
    lda $D19B
    asl
    asl
    asl
    asl
    ldx #$10
M23_0B07A:
    sta.w $0002
    st2 #$95
    ina
    dex
    bne M23_0B07A
    tia $D5A4,$0002,$0010
M23_0B08A:
    inc $D19B
    lda $D19B
    cmp #$10
    bne M23_0B0A8
    stz $D19B
    inc $D19A
    lda $D19A
    cmp #$03
    bne M23_0B0A8
    tii $DD29,$7D78,$00A8
M23_0B0A8:
    rts
    lda $D19B
    asl
    asl
    asl
    asl
    asl
    sta $D19C
    lda #$02
    adc #$00
    pha
    st0 #$00
    lda $D19C
    sta.w $0002
    pla
    sta.w $0003
    st0 #$02
    rts
    lda $D19A
    cmp #$01
    beq M23_0B0D4
    cmp #$03
    beq M23_0B0F3
    rts
M23_0B0D4:
    lda $C122
    cmp #$2F
    bne M23_0B0A8
    ldy #$00
    jsr $D111
    st0 #$00
    st1 #$00
    st2 #$10
    st0 #$02
    tia $D29E,$0002,$0020
    ldx #$51
    bra M23_0B109
M23_0B0F3:
    lda $C122
    cmp #$37
    bne M23_0B0A8
    ldy #$02
    jsr $D111
    lda #$60
    sta $C364
    inc $D19D
    ldx #$49
M23_0B109:
    inc $D19A
    ldy #$00
    jmp $C78D
    st0 #$01
    st1 #$00
    lda $C3F1
    sta.w $0003
    st0 #$02
    tai $0002,$D19E,$0100
    ldx #$00
M23_0B126:
    lda $D19F,x
    cmp #$03
    bcs M23_0B177
    lda $D19E,x
    ora $D19F,x
    beq M23_0B177
    cpy #$02
    bne M23_0B147
    lda $D1A1,x
    and #$03
    bne M23_0B16F
    lda $D1A0,x
    cmp #$C8
    bcs M23_0B16F
M23_0B147:
    clc
    lda $D19E,x
    adc $D196,y
    sta $D19E,x
    lda $D19F,x
    adc $D197,y
    sta $D19F,x
    clc
    lda $D1A0,x
    adc $D192,y
    sta $D1A0,x
    lda $D1A1,x
    adc $D193,y
    sta $D1A1,x
    bra M23_0B177
M23_0B16F:
    stz $D19E,x
    lda #$03
    sta $D19F,x
M23_0B177:
    txa
    clc
    adc #$08
    tax
    bne M23_0B126
    st0 #$00
    st1 #$00
    tma #$20
    pha
    lda #$84
    tam #$20
    jsr $BF70
    pla
    tam #$20
    rts
    nop
    nop
T23_SignedOffsets: .dw $FFE8, $0018, $FFF8, $0008
    .dsb 260,0
T23_MaskPattern:
    .db $04, $07, $00, $03, $00, $03, $02, $03, $02, $03, $00, $01, $00, $01, $00, $01
    .db $F8, $00, $FC, $00, $FC, $00, $FC, $00, $FC, $00, $FE, $00, $FE, $00, $FE, $00
    lda $C122
    cmp #$3F
    beq M23_0B2D3
    cmp #$20
    bne M23_0B311
    lda $C123
    cmp #$E0
    bne M23_0B311
    jmp $D335
M23_0B2D3:
    phx
    phy
    tst #$FF,$D5C8
    bne M23_0B2DE
    jsr $D312
M23_0B2DE:
    lda $2431
    cmp $D5C9
    beq M23_0B30F
    sta $D5C9
    and #$07
    beq M23_0B302
    cmp #$01
    bne M23_0B30F
    lda $D5C9
    lsr
    lsr
    lsr
    clc
    adc #$0E
    sta $D5CA
    jsr $D379
    bra M23_0B30F
M23_0B302:
    lda $D5C9
    lsr
    lsr
    lsr
    dea
    sta $D5CA
    jsr $D387
M23_0B30F:
    ply
    plx
M23_0B311:
    rts
    jsr $D335
    lda #$2E
    sta $D5CB
    lda #$06
    sta $D5CC
    ldx #$0E
M23_0B321:
    jsr $D3C0
    tia $D5A4,$0002,$0024
    jsr $D3D1
    dex
    bne M23_0B321
    inc $D5C8
    rts
    tst #$FF,$D5A3
    bne M23_0B360
    phx
    lda #$FF
    sta $D21E
    tii $D21E,$D21F,$001F
    stz $D23E
    tii $D23E,$D23F,$005F
    ldx #$00
M23_0B354:
    jsr $D361
    inx
    cpx #$05
    bne M23_0B354
    inc $D5A3
    plx
M23_0B360:
    rts
    st0 #$00
    lda $D593,x
    sta.w $0002
    lda $D59B,x
    sta.w $0003
    st0 #$02
    tia $D21E,$0002,$0080
    rts
    lda $D5CA
    and #$0F
    ora #$10
    sta $D5CD
    lda #$36
    bra M23_0B38D
    lda #$FF
    sta $D5CD
    cla
M23_0B38D:
    sta $D5CE
    lda $D5CA
    ora #$20
    sta $D5CB
    lda #$06
    sta $D5CC
    ldx #$0E
M23_0B39F:
    jsr $D3C0
    lda $D5CD
    sta.w $0002
    lda $D5CE
    sta.w $0003
    beq M23_0B3B9
    clc
    lda $D5CD
    adc #$10
    sta $D5CD
M23_0B3B9:
    jsr $D3D1
    dex
    bne M23_0B39F
    rts
    st0 #$00
    lda $D5CB
    sta.w $0002
    lda $D5CC
    sta.w $0003
    st0 #$02
    rts
    clc
    lda $D5CB
    adc #$20
    sta $D5CB
    bcc M23_0B3DF
    inc $D5CC
M23_0B3DF:
    rts
    stz.b $1E
    lda #$20
    sta $5D74
    lda $C122
    cmp #$3F
    bne M23_0B408
    tst #$FF,$D5A3
    beq M23_0B43C
    jsr $D4A6
    tia $D4B3,$0002,$0050
    lda #$16
    sta $5D74
    lda #$28
    sta.b $1E
    rts
M23_0B408:
    cmp #$18
    beq M23_0B43D
    cmp #$37
    beq M23_0B46E
    cmp #$20
    bne M23_0B43C
    lda $C123
    cmp #$E0
    bne M23_0B43C
    tst #$FF,$D5A3
    beq M23_0B43C
    lda $282D
    ora $282E
    bne M23_0B43C
    jsr $D4A6
    tia $D503,$0002,$0040
    lda #$14
    sta $5D74
    lda #$20
    sta.b $1E
M23_0B43C:
    rts
M23_0B43D:
    lda $C123
    cmp #$D8
    bne M23_0B43C
    tst #$FF,$D5A3
    beq M23_0B43C
    lda $264D
    ora $264E
    bne M23_0B43C
    jsr $D4A6
    tia $D543,$0002,$0010
    lda #$1E
    tst #$FF,$7B69
    beq M23_0B466
    lda #$16
M23_0B466:
    sta $5D74
    lda #$08
    sta.b $1E
    rts
M23_0B46E:
    tst #$20,$D884
    beq M23_0B43C
    lda $2431
    cmp #$80
    bne M23_0B43C
    jsr $DF80
    lda $244B
    ora $244C
    ora $264B
    ora $264C
    ora $282D
    ora $282E
    bne M23_0B43C
    jsr $D4A6
    tia $D553,$0002,$0040
    lda #$18
    sta $5D74
    lda #$20
    sta.b $1E
    rts
M23_0B4A6_VdcUpload:
    st0 #$00
    st1 #$00
    lda $5D0C
    sta.w $0003
    st0 #$02
    rts
T23_MaskSat:
    .dw $007F, $0058, $0050, $3080
    .dw $007F, $00D8, $0050, $3080
    .dw $00BF, $0058, $0050, $1080
    .dw $00BF, $00D8, $0050, $1080
    .dw $00DF, $0058, $0050, $0080
    .dw $00DF, $00D8, $0050, $0080
    .dw $00EF, $0060, $0050, $0180
    .dw $00EF, $0080, $0050, $0180
    .dw $00EF, $00A0, $0050, $0180
    .dw $00EF, $00C0, $0050, $0180
    .dw $0120, $0020, $0050, $018F
    .dw $0120, $0040, $0050, $018F
    .dw $0120, $0060, $0050, $018F
    .dw $0120, $0080, $0050, $018F
    .dw $0120, $00A0, $0050, $018F
    .dw $0120, $00C0, $0050, $018F
    .dw $0120, $00E0, $0050, $018F
    .dw $0120, $0100, $0050, $018F
    .dw $0038, $0090, $0050, $0180
    .dw $0048, $0090, $0050, $0180
    .dw $0037, $0060, $0050, $318F
    .dw $0037, $0080, $0050, $318F
    .dw $0037, $00A0, $0050, $318F
    .dw $0037, $00C0, $0050, $318F
    .dw $00F7, $0060, $0050, $318F
    .dw $00F7, $0080, $0050, $318F
    .dw $00F7, $00A0, $0050, $318F
    .dw $00F7, $00C0, $0050, $318F
T23_MaskAddressLow: .db $00,$80,$00,$80,$40,$C0,$40,$C0
T23_MaskAddressHigh: .db $0A,$0A,$0B,$0B,$0A,$0A,$0B,$0B
T23_MaskPatternBits: .dsw 18,$FF00
    .dsb 8,0
M23_0B5CF:
    tii $6FD7,$650C,$0006
    bra M23_0B5F1
M23_0B5D8:
    tii $D5FB,$650C,$0006
    bra M23_0B5F1
M23_0B5E1:
    tii $D5FE,$650C,$0003
    bra M23_0B5F1
    tii $D5FB,$650C,$0006
M23_0B5F1:
    cli
    jsr $6404
    sei
    jmp $C5C8
    nop
    nop
    nop
    nop
    nop
    jmp $653C
    tsx
    lda $2106,x
    cmp #$8F
    bne M23_0B60C
    jmp $C6D3
M23_0B60C:
    cmp #$85
    bne M23_0B613
    jmp $D5EA
M23_0B613:
    lda $2105,x
    cmp #$55
    beq M23_0B5CF
    cmp #$71
    beq M23_0B5CF
    cmp #$E9
    beq M23_0B5D8
    cmp #$45
    beq M23_0B5E1
    ldy #$06
M23_0B628:
    cmp $D885,y
    beq M23_0B633
    dey
    bpl M23_0B628
    jmp $5712
M23_0B633:
    cmp #$49
    bne M23_0B63A
    jmp $D6A6
M23_0B63A:
    cpy #$02
    bne M23_0B650
    tst #$20,$D884
    beq M23_0B650
    inc $D883
    jsr $DDD1
    jsr $7FA1
    jmp $5712
M23_0B650:
    cpy #$03
    bne M23_0B65E
    jsr $DDF5
    tii $DF79,$50CB,$0007
M23_0B65E:
    lda $D893,y
    sta $D884
    cpy #$01
    bne M23_0B675
    jsr $7E10
    jsr $7F8C
    tii $DF72,$50CB,$0007
M23_0B675:
    jsr $7126
    lda $2444
    sta $CA0D
    lda $2445
    sta $CA0E
    stz $CA0F
    stz $C92A
    lda $D8A8,y
    sta $C929
    cpy #$00
    bne M23_0B697
    jsr $C92B
M23_0B697:
    ldx $D88C,y
    lda $D89A,y
    pha
    lda $D8A1,y
    tay
    pla
    jmp $C7E6
    jsr $C5C8
    lda #$11
    sta $D884
    jsr $7126
    lda #$02
    sta.b $33
    sta.w $0000
    clx
    cly
    rts
    php
    sei
    pha
    phx
    phy
    lda.b $33
    pha
    stz $CA0D
    lda #$02
    sta $CA0E
    stz $CA0F
    stz $C92A
    lda #$61
    sta $C929
    lda #$9E
    ldy #$D1
    ldx #$06
    jsr $C7E6
    pla
    sta.b $33
    sta.w $0000
    ply
    plx
    pla
    plp
    rts
    lda $C122
    cmp #$37
    bne M23_0B757
    lda $2431
    beq M23_0B713
    cmp #$80
    bne M23_0B757
    tst #$20,$D884
    beq M23_0B703
    jmp $D7EE
M23_0B703:
    lda $2433
    ora $2434
    bne M23_0B757
    tst #$04,$D884
    bne M23_0B760
    clc
    rts
M23_0B713:
    tst #$FF,$D883
    beq M23_0B724
    lda $2433
    ora $2434
    bne M23_0B757
    jsr $D7FE
M23_0B724:
    lda $2433
    beq M23_0B73A
    cmp #$80
    bne M23_0B757
    lda $2434
    bne M23_0B757
    tst #$10,$D884
    bne M23_0B760
    clc
    rts
M23_0B73A:
    lda $2434
    beq M23_0B751
    cmp #$01
    bne M23_0B757
    tst #$08,$D884
    bne M23_0B759
    tst #$02,$D884
    bne M23_0B760
    clc
    rts
M23_0B751:
    tst #$01,$D884
    bne M23_0B759
M23_0B757:
    clc
    rts
M23_0B759:
    ldx #$C9
    ldy #$00
    jmp $C78D
M23_0B760:
    ldx #$49
    ldy #$01
    jmp $C78D
    phx
    jsr $D335
    ldx #$05
M23_0B76D:
    jsr $D361
    inx
    cpx #$08
    bne M23_0B76D
    lda #$10
    sta $CA0D
    stz $CA0E
    stz $CA0F
    lda #$04
    sta $CA10
    ldx #$20
M23_0B787:
    st0 #$01
    lda $CA0D
    sta.w $0002
    lda $CA0E
    sta.w $0003
    st0 #$02
    tai $0002,$D19E,$0020
    st0 #$00
    lda $CA0F
    sta.w $0002
    lda $CA10
    sta.w $0003
    st0 #$02
    tia $D5A4,$0002,$0010
    tia $D19E,$0002,$0020
    tia $D5A4,$0002,$0010
    clc
    lda $CA0D
    adc #$20
    sta $CA0D
    bcc M23_0B7D1
    inc $CA0E
M23_0B7D1:
    clc
    lda $CA0F
    adc #$20
    sta $CA0F
    bcc M23_0B7DF
    inc $CA10
M23_0B7DF:
    dex
    bne M23_0B787
    lda #$20
    sta $D884
    lda.b $33
    sta.w $0000
    plx
    rts
    clc
    lda $2433
    adc #$C9
    tax
    lda $2434
    adc #$00
    tay
    jmp $C78D
    tma #$20
    pha
    lda #$86
    tam #$20
    jsr $DF5F
    stz $D883
    lda #$81
    sta $D884
    lda #$00
    sta $D85D
    lda #$B8
    sta $D85E
    lda #$08
    sta $CA0F
    lda #$04
    sta $CA10
    ldx #$08
    jsr $D84C
    ldx #$2B
M23_0B82B:
    dex
    bne M23_0B82B
    tst #$FF,$F3
    pha
    pla
    lda #$01
    sta $0403
    lda $264B
    sta $0404
    ldx #$08
    jsr $D84C
    pla
    tam #$20
    lda #$02
    sta.b $33
    cly
    rts
M23_0B84C:
    st0 #$00
    lda $CA0F
    sta.w $0002
    lda $CA10
    sta.w $0003
    st0 #$02
    tia $B800,$0002,$0020
    clc
    lda $D85D
    adc #$20
    sta $D85D
    bcc M23_0B871
    inc $D85E
M23_0B871:
    clc
    lda $CA0F
    adc #$20
    sta $CA0F
    bcc M23_0B87F
    inc $CA10
M23_0B87F:
    dex
    bne M23_0B84C
    rts
T23_GridState:
    .db $00, $00, $1E, $A2, $8B, $15, $FA, $54, $49, $06, $04, $04, $06, $04, $04, $06
    .db $02, $03, $01, $05, $0C, $01, $11, $9E, $AF, $00, $9E, $9E, $AF, $9E, $D1, $D8
    .db $B8, $D1, $D1, $DA, $D1, $FF, $00, $00, $01, $15, $00, $61
T23_Bat_B8AF:
    BatRow16 $500, $AA, $AA, $BA, $99, $AB, $AA, $AA, $BA
    BatRow16 $510, $AA, $AA, $BA, $99, $BB, $CB, $AA, $BA
    BatRow16 $520, $AA, $AA, $9A, $99, $BB, $BB, $AA, $AA
    BatRow16 $530, $AA, $AA, $BA, $AB, $98, $BB, $AA, $AA
    BatRow16 $540, $AA, $AA, $CA, $8B, $88, $BB, $AA, $AA
    BatRow16 $550, $AA, $AA, $CC, $8B, $98, $B9, $AA, $AA
    BatRow16 $560, $AA, $AA, $BC, $9B, $99, $B9, $BB, $CC
    BatRow16 $570, $AA, $BA, $BC, $9B, $99, $B9, $BB, $CC
    BatRow16 $580, $AA, $BA, $BC, $9B, $99, $B8, $BB, $CB
    BatRow16 $590, $BA, $BA, $BB, $9B, $89, $88, $99, $BB
    BatRow16 $5A0, $AA, $BA, $BB, $9B, $8B, $88, $99, $BB
    BatRow16 $5B0, $CC, $BC, $BB, $BB, $BB, $88, $99, $BB
    BatRow16 $5C0, $CC, $BC, $BB, $BB, $BB, $BB, $99, $99
    BatRow16 $5D0, $CC, $CC, $BB, $BB, $BC, $BB, $BB, $9B
    BatRow16 $5E0, $CC, $CC, $BB, $BB, $BB, $BB, $BB, $9B
    BatRow16 $5F0, $CC, $CC, $CC, $CC, $BB, $BB, $BB, $9B
T23_Bat_BAAF:
    BatRow16 $600, $55, $44, $44, $44, $44, $44, $44, $54
    BatRow16 $610, $55, $44, $44, $44, $44, $44, $44, $44
    BatRow16 $620, $45, $44, $44, $44, $44, $44, $44, $44
    BatRow16 $630, $45, $44, $44, $44, $44, $44, $44, $44
    BatRow16 $640, $44, $44, $44, $44, $44, $44, $44, $44
    BatRow16 $650, $44, $44, $44, $44, $44, $44, $44, $44
    BatRow16 $660, $44, $44, $44, $44, $44, $44, $44, $44
    BatRow16 $670, $44, $44, $44, $44, $44, $44, $44, $44
    BatRow16 $680, $44, $44, $44, $44, $44, $44, $44, $55
    BatRow16 $690, $44, $44, $44, $44, $44, $44, $55, $55
    BatRow16 $6A0, $44, $44, $44, $44, $44, $44, $55, $55
    BatRow16 $6B0, $44, $44, $44, $44, $44, $54, $55, $55
    BatRow16 $6C0, $44, $44, $44, $44, $44, $54, $55, $55
    BatRow16 $6D0, $44, $44, $44, $44, $44, $55, $55, $55
    BatRow16 $6E0, $44, $44, $44, $44, $44, $55, $55, $55
    BatRow16 $6F0, $44, $44, $44, $44, $54, $55, $55, $55
    phx
    tsx
    lda $2105,x
    plx
    cmp #$59
    beq M23_0BCCF
    inc $7B57
    lda #$EA
    sta $5721
    cli
    jsr $5712
    sei
    lda #$78
    sta $5721
    stz $7B57
    rts
M23_0BCCF:
    sei
    phx
    phy
    lda.b $00
    sta $7B67
    lda #$01
    sta $7B57
    stz $DD28
    ldx #$00
    lda #$02
    sta.b $33
M23_0BCE5:
    sei
    st0 #$00
    stx.w $0002
    lda $DD28
    sta.w $0003
    st0 #$02
    tia $D5A4,$0002,$0020
    cli
    ldy #$3A
M23_0BCFD:
    dey
    bne M23_0BCFD
    txa
    clc
    adc #$10
    tax
    bcc M23_0BCE5
    inc $DD28
    lda $DD28
    cmp #$04
    bne M23_0BCE5
    sei
    st0 #$00
    st1 #$00
    st2 #$04
    st0 #$02
    stz.b $D4
    stz.b $D5
    stz $7B57
    ply
    plx
    clv
    sec
    lda #$00
    rts
    .db $00
M23_0BD29:
    lda.b $00
    cmp $7B67
    beq M23_0BD29
    jmp $7B45
    php
    sei
    sta $7B66
    sta $22D2
    st0 #$06
    st1 #$20
    st2 #$01
    lda.b $33
    sta.w $0000
    plp
    rts
M23_0BD48:
    bit $5094
    bpl M23_0BD48
    jmp $8FB7
    cla
    bra M23_0BD5A
    lda #$10
M23_0BD55:
    bit $5094
    bmi M23_0BD55
M23_0BD5A:
    bit $5094
    bpl M23_0BD5A
    sta $243D
    rts
    tii $7DC4,$5648,$0003
    jsr $7B28
    tii $7DC7,$5648,$0003
    rts
T23_WideRawJump:
    jmp $7DCA
T23_WideNativeRow:
    RestoreRowPrefix
T23_WriteWideRawRow:
    tii $2004,$7DD2,$0002
    tia $FFFF,$0002,$0030
    clc
    lda.b $04
    adc #$30
    sta.b $04
    bcc M23_0BD94
    inc.b $05
M23_0BD94:
    clx
    jmp $5661
    lda.b $00
M23_0BD9A:
    cmp.b $00
    beq M23_0BD9A
    lda #$C0
    tsb.b $F3
    rts
    lda #$40
    bra M23_0BDA9
    lda #$C0
M23_0BDA9:
    tsb.b $F3
    eor #$FF
    sta $7B68
    rts
M23_0BDB1:
    bit $5094
    bmi M23_0BDB1
    jmp $8FB7
    inc $7B69
    lda #$92
    sta.b $96
    rts
    lda #$86
    tam #$40
    tii $DE00,$7E57,$019E
    lda #$85
    tam #$40
    rts
    tii $DE1E,$8020,$001E
    tii $DE12,$51A6,$0003
    tii $DE15,$51AE,$0003
    tii $DE12,$5C48,$0003
    tii $DE15,$5C50,$0003
    rts
    tii $DE18,$51A6,$0003
    tii $DE1B,$51AE,$0003
    tii $DE18,$5C48,$0003
    tii $DE1B,$5C50,$0003
    rts
    jsr $8020
    jsr $802C
    jsr $60B4
    jsr $6155
    lda.b $01
    pha
    inc $7B57
    cli
    jsr $60B4
    bra M23_0BE34
    lda.b $01
    pha
    inc $7B57
    cli
    jsr $6155
M23_0BE34:
    sei
    stz $7B57
    pla
    sta.b $01
    rts
    lda $D884
    cmp #$03
    beq M23_0BE7A
    cmp #$81
    beq M23_0BE68
    cmp #$20
    bne M23_0BEA0
    lda $C122
    cmp #$37
    bne M23_0BEA0
    lda $2431
    cmp #$80
    bne M23_0BEA0
    lda $2432
    bne M23_0BEA0
    lda $244B
    ora $244C
    bne M23_0BEA0
    bra M23_0BE7A
M23_0BE68:
    lda $244B
    cmp $264B
    bne M23_0BEA0
    lda $244C
    eor $264C
    and #$01
    bne M23_0BEA0
M23_0BE7A:
    lda $264B
    cmp $DF70
    bne M23_0BEB0
    lda $264C
    and #$01
    cmp $DF71
    bne M23_0BEB0
    ora $DF70
    beq M23_0BEA0
    lda #$01
    sta $0402
    tia $244D,$0404,$03FE
    jmp $DF5E
M23_0BEA0:
    stz $DF70
    stz $DF71
    tia $244B,$0404,$0400
    jmp $DF5E
M23_0BEB0:
    lda $D884
    cmp #$03
    bne M23_0BEBA
    jmp $7ECD
M23_0BEBA:
    cmp #$81
    bne M23_0BEC1
    jmp $7ECD
M23_0BEC1:
    lda #$01
    sta $0402
    phx
    lda $29B6
    and #$07
    asl
    tax
    jmp ($7FE5,x)
    tia $244D,$0404,$0188
    lda $DF70
    ora $DF71
    bne M23_0BEF5
    lda #$F1
    sta $0402
    sta $0403
    stx $0404
    stz $0405
    bit $264B
    nop
    bra M23_0BEF7
    nop
M23_0BEF5:
    nop
    nop
M23_0BEF7:
    stz $0402
    stz $0403
    tia $264B,$0404,$0002
    stz $0402
    lda #$01
    sta $0403
    tia $264B,$0404,$0002
    stz $0403
    lda #$C5
    sta $0402
    tia $25D5,$0404,$0076
    lda #$01
    sta $0402
    sta $0403
    lda $DF70
    ora $DF71
    bne M23_0BF47
    tia $264D,$0404,$01E0
    lda #$F2
    sta $0402
    tia $282F,$0404,$001C
    bra M23_0BF4E
M23_0BF47:
    tia $264D,$0404,$01FE
M23_0BF4E:
    lda $264B
    sta $DF70
    lda $264C
    and #$01
    sta $DF71
    plx
    rts
    rts
    stz $0402
    stz $0403
    tia $244B,$0404,$0002
    stz $0402
    rts
    .db $00, $00
    jsr $7B58
    nop
    nop
    nop
    nop
    tia $244B,$0404,$0400
    lda $C33D
    cmp #$01
    bne M23_0BFA7
    lda $264B
    cmp $DF70
    bne M23_0BF99
    lda $264C
    and #$01
    cmp $DF71
    beq M23_0BFA7
M23_0BF99:
    tii $DFA8,$5D24,$0003
    tii $DFAB,$C3ED,$0003
M23_0BFA7:
    rts
    jsr $DFAE
    jmp $DFC9
    lda $C33D
    cmp #$01
    bne M23_0BFC6
    lda.b $01
    pha
    inc $7B57
    cli
    nop
    sei
    st0 #$02
    stz $7B57
    pla
    sta.b $01
M23_0BFC6:
    jmp $C0E1
    tii $C512,$5D24,$0003
    lda #$60
    sta $C3ED
    rts
    jsr $C41D
    tma #$20
    pha
    lda #$87
    tam #$20
    jsr $BF48
    pla
    tam #$20
    rts
    and $7B68
    tst #$FF,$502C
    beq M23_0BFF2
    ora #$40
M23_0BFF2:
    rts
    .db $79, $6F
    stz $DFEF
    rts
    and #$BF
    ora #$04
    jmp $C176
.ends

.bank 73 slot 0
.org $0080
.section "M23_00C080_0149" force
M23_0C080_foregroundStart:
    php
    pha
    phx
    phy
    lda $22A4
    bne M23_0C0D7_foregroundRestore
    lda $1802
    and #$1F
    pha
    lda $229B
    pha
    tii $20F8,$C0DC,$0008
    ldx #$33
M23_0C09C_saveWorkspace:
    lda $224C,x
    sta $C0E4,x
    dex
    bpl M23_0C09C_saveWorkspace
    lda #$C9
    sta.b $FA
    lda #$9A
    sta.b $FB
    jsr $E01E
    pha
    ldx #$33
; Restore the CD workspace and the eight saved parameter bytes before unwinding the caller state.
M23_0C0B3_restoreWorkspace:
    lda $C0E4,x
    sta $224C,x
    dex
    bpl M23_0C0B3_restoreWorkspace
    tii $C0DC,$20F8,$0008
    pla
    tax
    pla
    sta $229B
    pla
    sta $1802
    cpx #$00
    bne M23_0C0D7_foregroundRestore
    php
    sei
    jsr $99F1
    plp
M23_0C0D7_foregroundRestore:
    ply
    plx
    pla
    plp
    rts
T23_ForegroundParameters: .dsb 8,0
T23_ForegroundWorkspace: .dsb $34,0
M23_0C118_streamNativeSatStart:
    plp
    ply
    lda $BD92
    jmp $DFA1
M23_0C120_streamNativeSat:
    phy
    php
    pla
    pha
    and #$04
    beq M23_0C118_streamNativeSatStart
    cld
    cpx #$0C
    beq M23_0C131_checkLayout
    cpx #$0D
    bne M23_0C118_streamNativeSatStart
M23_0C131_checkLayout:
    lda $BFFF
    bne M23_0C118_streamNativeSatStart
    lda $29B4
    cmp #$C0
    bne M23_0C144_checkLength
    lda $29A9
    cmp #$C1
    beq M23_0C118_streamNativeSatStart
M23_0C144_checkLength:
    lda $BD93
    cmp $BD95
    bne M23_0C118_streamNativeSatStart
    cmp #$02
    bcs M23_0C118_streamNativeSatStart
    lda $BD92
    cmp $BD94
    bne M23_0C118_streamNativeSatStart
    tst #$07,$BD92
    bne M23_0C118_streamNativeSatStart
    lsr
    lsr
    lsr
    ldy $BD93
    beq M23_0C168_checkCapacity
    ora #$20
M23_0C168_checkCapacity:
    cmp #$10
    bcc M23_0C118_streamNativeSatStart
    tay
    clc
    adc $502C
    cmp #$41
    bcs M23_0C118_streamNativeSatStart
    st0 #$01
    st1 #$00
    stx.w $0003
    st0 #$00
    lda $502C
    asl
    asl
    adc #$40
    sta.w $0002
    st2 #$0E
    st0 #$02
M23_0C18C:
    lda.w $0002
    sta.w $0002
    lda.w $0003
    sta.w $0003
    lda.w $0002
    sta.w $0002
    lda.w $0003
    sta.w $0003
    lda.w $0002
    sta.w $0002
    lda.w $0003
    sta.w $0003
    lda.w $0002
    sta.w $0002
    lda.w $0003
    sta.w $0003
    dey
    bne M23_0C18C
    plp
    ply
    lda $502C
    asl
    asl
    adc #$40
    rts
.ends

.bank 73 slot 0
.org $0200
.section "M23_00C200_1800" force
M23_0C200:
T23_ColumnTop: ; generated by ending_packets
    .dsb 612,0
T23_ColumnBottom: ; generated by ending_packets
    .dsb 612,0
T23_ColumnTopBit8: ; generated by ending_packets
    .dsb 77,0
T23_TopPixels: ; generated by ending_packets
    .dsb 1116,0
T23_BottomPixels: ; generated by ending_packets
    .dsb 609,0
T23_Cue01_Packet:
    .dw $0F40, $0F80, $7540, $75C0, $7640, $76C0, $7740, $77C0, $7F00, $7F40, $7F80, $7FC0, $40C0
    .dsb 58,0
T23_Cue02_Packet:
    .dw $0F40, $0F80, $7440, $74C0, $7540, $75C0, $7640, $76C0, $7740, $77C0, $7F00, $7F40, $7F80, $7FC0
    .dsb 62,0
T23_Cue03_Packet:
    .dw $0F40, $0F80, $75C0, $7640, $76C0, $7740, $77C0, $7F00, $7F40, $7F80, $7FC0
    .dsb 44,0
T23_Cue04_Packet:
    .dw $6600, $6640, $7440, $74C0, $7540
    .dsb 25,0
T23_Cue05_Packet:
    .dw $0F40, $0F80, $6580, $75C0, $7640, $76C0, $7740, $77C0, $7F00, $7F40, $7F80, $7FC0
    .dsb 45,0
T23_Cue06_Packet:
    .dw $0F40, $0F80, $77C0, $7F00, $7F40, $7F80, $7FC0
    .dsb 32,0
T23_Cue07_Packet:
    .dw $4FC0, $6000, $6080, $6100, $6180, $61C0, $6200, $6240, $6280, $6580, $6600, $6640, $7440, $74C0, $7540, $75C0, $7640, $76C0, $7740
    .dsb 76,0
T23_Cue08_Packet:
    .dw $0F40, $0F80, $75C0, $7640, $76C0, $7740, $77C0, $7F00, $7F40, $7F80, $7FC0
    .dsb 52,0
T23_Cue09_Packet:
    .dw $6640, $7440, $74C0, $7540
    .dsb 19,0
T23_Cue10_Packet:
    .dw $0F40, $0F80, $7F00, $7F40, $7F80, $7FC0
    .dsb 26,0
T23_Cue11_Packet:
    .dw $74C0, $7540, $75C0, $7640, $76C0, $7740, $77C0
    .dsb 28,0
T23_Cue12_Packet:
    .dw $0F40, $0F80, $74C0, $7540, $75C0, $7640, $76C0, $7740, $77C0, $7F00, $7F40, $7F80, $7FC0
    .dsb 68,0
T23_Cue13_Packet:
    .dw $0F40, $0F80, $74C0, $7540, $75C0, $7640, $76C0, $7740, $77C0, $7F00, $7F40, $7F80
    .dsb 63,0
T23_Cue14_Packet:
    .dw $6180, $61C0, $6200, $6240, $6280, $6580, $6600, $6640, $7440
    .dsb 40,0
T23_Cue15_Packet:
    .dw $0F40, $0F80, $7F80, $7FC0
    .dsb 17,0
T23_Cue16_Packet:
    .dw $6100, $6180, $61C0, $6200, $6240, $6280, $6580, $6600, $6640, $7440, $74C0, $7540, $75C0, $7640, $76C0, $7740, $77C0, $7F00, $7F40
    .dsb 82,0
T23_Cue17_Packet:
    .dw $0F40, $0F80, $4280, $4E40, $4EC0, $6000, $6080, $7F80, $7FC0
    .dsb 42,0
T23_Cue18_Packet:
    .dw $0F40, $0F80, $7F00, $7F40, $7F80, $7FC0
    .dsb 29,0
T23_Cue19_Packet:
    .dw $6240, $6280, $6580, $6600, $6640, $7440, $74C0, $7540, $75C0, $7640, $76C0, $7740, $77C0, $3100
    .dsb 62,0
T23_Cue20_Packet:
    .dw $0F40, $0F80, $75C0, $7640, $76C0, $7740, $77C0, $7F00, $7F40, $7F80, $7FC0
    .dsb 50,0
T23_Cue21_Packet:
    .dw $61C0, $6200, $6240, $6280, $6580, $6600, $6640, $7440, $74C0, $7540
    .dsb 46,0
T23_Cue22_Packet:
    .dw $0F40, $0F80, $7F40, $7F80, $7FC0
    .dsb 21,0
T23_Cue23_Packet:
    .dw $0F40, $0F80, $7640, $76C0, $7740, $77C0, $7F00, $7F40, $7F80, $7FC0
    .dsb 48,0
T23_Cue24_Packet:
    .dw $0BC0, $0E00, $3100, $3840, $39C0, $3C00, $40C0, $4280, $4E40
    .dsb 37,0
T23_Cue27_Packet:
    .dw $0F40, $0F80, $7F00, $7F80
    .dsb 17,0
T23_Cue30_Packet:
    .dw $0F40, $0F80, $7E40, $7F00, $7F80
    .dsb 24,0
T23_Cue31_Packet:
    .dw $79C0, $7B00, $7B40, $7B80, $7BC0, $7D80, $7DC0
    .dsb 26,0
T23_Cue32_Packet:
    .dw $0F40, $0F80, $7F80, $7FC0
    .dsb 18,0
T23_Cue33_Packet:
    .dw $0F40, $0F80, $7F00, $7F40, $7F80, $7FC0
    .dsb 27,0
T23_Cue34_Packet:
    .dw $0F40, $0F80, $7FC0
    .dsb 19,0
T23_Cue35_Packet:
    .dw $0F40, $0F80
    .dsb 12,0
T23_Cue36_Packet:
    .dw $7E00, $7E40, $7E80, $7EC0, $7F40
    .dsb 21,0
T23_Cue37_Packet:
    .dw $0F40, $0F80, $7F00, $7F40, $7F80
    .dsb 23,0
T23_Cue38_Packet:
    .dw $7DC0, $7E00, $7E40, $7E80, $7EC0, $7FC0
    .dsb 27,0
T23_Cue39_Packet:
    .dw $0F40, $0F80, $7D40, $7D80, $7F00, $7F40, $7F80
    .dsb 33,0
T23_Cue40_Packet:
    .dw $7CC0, $7D00, $7DC0, $7E00, $7E40, $7E80, $7EC0
    .dsb 29,0
T23_Cue41_Packet:
    .dw $0F40, $0F80, $7F80, $7FC0
    .dsb 22,0
T23_Cue42_Packet:
    .dw $7E00, $7E40, $7E80, $7EC0, $7F00, $7F40
    .dsb 22,0
T23_Cue43_Packet:
    .dw $0F40, $0F80, $7D80, $7DC0, $7F80, $7FC0
    .dsb 25,0
T23_Cue44_Packet:
    .dw $7D00, $7D40, $7E00, $7E40, $7E80, $7EC0, $7F00, $7F40
    .dsb 38,0
T23_Cue45_Packet:
    .dw $0F40, $0F80, $7EC0, $7F00, $7F40, $7F80
    .dsb 30,0
T23_Cue46_Packet:
    .dw $7D80, $7DC0, $7E00, $7E40, $7E80, $7FC0
    .dsb 28,0
T23_Cue47_Packet:
    .dw $0F40, $0F80, $7AC0, $7B00, $7B40, $7B80, $7BC0, $7C00, $7C40, $7C80, $7CC0, $7D00, $7D40, $7EC0, $7F00, $7F40, $7F80
    .dsb 83,0
T23_Cue48_Packet:
    .dw $7A40, $7A80, $7D80, $7DC0, $7E00, $7E40, $7E80, $7FC0
    .dsb 35,0
T23_Cue49_Packet:
    .dw $0F40, $0F80, $7BC0, $7C00, $7C40, $7C80, $7CC0, $7D00, $7D40, $7EC0, $7F00, $7F40
    .dsb 44,0
T23_Cue50_Packet:
    .dw $0F40, $0F80, $7D80, $7DC0, $7E00, $7E40, $7E80, $7EC0, $7F00, $7F40, $7F80, $7FC0
    .dsb 44,0
T23_Cue51_Packet:
    .dw $0F40, $0F80, $7F80, $7FC0
    .dsb 16,0
T23_Cue52_Packet:
    .dw $7E40, $7E80, $7EC0, $7F00, $7F40
    .dsb 19,0
T23_Cue53_Packet:
    .dw $0F40, $0F80, $7D00, $7D40, $7D80, $7DC0, $7E00, $7F80, $7FC0
    .dsb 34,0
    .db $FF, $FF, $FF, $FF, $FF, $FF, $FF, $FF, $FF, $FF, $00, $F5, $01, $F5, $02, $E5
    .db $03, $E5, $04, $E5, $05, $E5, $06, $E5, $07, $E5, $08, $E5, $09, $E5, $0A, $E5
    .db $0B, $E5, $0C, $E5, $0D, $E5, $0E, $E5, $0F, $E5, $10, $F5, $11, $E5, $12, $E5
    .db $13, $E5, $14, $E5, $15, $E5, $16, $E5, $17, $E5, $18, $E5, $19, $E5, $1A, $E5
    .db $1B, $E5, $1C, $E5, $1D, $E5, $1E, $E5, $1F, $E5, $20, $F5, $21, $E5, $22, $E5
    .db $23, $E5, $24, $E5, $25, $E5, $26, $E5, $27, $E5, $28, $E5, $29, $E5, $2A, $E5
    .db $2B, $E5, $2C, $E5, $2D, $E5, $2E, $E5, $2F, $E5, $30, $F5, $31, $F5, $32, $E5
    .db $33, $E5, $34, $E5, $35, $E5, $36, $E5, $37, $E5, $38, $E5, $39, $E5, $3A, $E5
    .db $3B, $E5, $3C, $E5, $3D, $E5, $3E, $E5, $3F, $E5, $40, $F5, $41, $F5, $42, $F5
    .db $43, $E5, $44, $E5, $45, $E5, $46, $E5, $47, $E5, $48, $E5, $49, $E5, $4A, $E5
    .db $4B, $E5, $4C, $E5, $4D, $E5, $4E, $E5, $4F, $E5, $50, $F5, $51, $F5, $52, $F5
    .db $53, $F5, $54, $E5, $55, $E5, $56, $E5, $57, $E5, $58, $E5, $59, $E5, $5A, $E5
    .db $5B, $E5, $5C, $E5, $5D, $E5, $5E, $E5, $5F, $E5, $60, $F5, $61, $F5, $62, $F5
    .db $63, $F5, $64, $F5, $65, $F5, $66, $E5, $67, $E5, $68, $E5, $69, $E5, $6A, $E5
    .db $6B, $E5, $6C, $E5, $6D, $E5, $6E, $E5, $6F, $E5, $70, $F5, $71, $F5, $72, $F5
    .db $73, $F5, $74, $F5, $75, $F5, $76, $E5, $77, $E5, $78, $E5, $79, $E5, $7A, $E5
    .db $7B, $E5, $7C, $E5, $7D, $E5, $7E, $E5, $7F, $E5, $80, $F5, $81, $F5, $82, $F5
    .db $83, $F5, $84, $F5, $85, $F5, $86, $F5, $87, $E5, $88, $E5, $89, $E5, $8A, $E5
    .db $8B, $E5, $8C, $E5, $8D, $E5, $8E, $E5, $8F, $E5, $90, $F5, $91, $F5, $92, $F5
    .db $93, $F5, $94, $F5, $95, $F5, $96, $F5, $97, $E5, $98, $E5, $99, $E5, $9A, $E5
    .db $9B, $E5, $9C, $E5, $9D, $E5, $9E, $E5, $9F, $E5, $A0, $F5, $A1, $F5, $A2, $F5
    .db $A3, $F5, $A4, $F5, $A5, $F5, $A6, $F5, $A7, $F5, $A8, $E5, $A9, $E5, $AA, $E5
    .db $AB, $E5, $AC, $E5, $AD, $E5, $AE, $E5, $AF, $E5, $B0, $F5, $B1, $F5, $B2, $F5
    .db $B3, $F5, $B4, $F5, $B5, $F5, $B6, $F5, $B7, $E5, $B8, $E5, $B9, $E5, $BA, $E5
    .db $BB, $E5, $BC, $E5, $BD, $E5, $BE, $E5, $BF, $E5, $C0, $F5, $C1, $F5, $C2, $F5
    .db $C3, $F5, $C4, $F5, $C5, $F5, $C6, $F5, $C7, $E5, $C8, $E5, $C9, $E5, $CA, $E5
    .db $CB, $E5, $CC, $E5, $CD, $E5, $CE, $E5, $CF, $E5, $D0, $F5, $D1, $F5, $D2, $F5
    .db $D3, $F5, $D4, $F5, $D5, $F5, $D6, $F5, $D7, $E5, $D8, $E5, $D9, $E5, $DA, $E5
    .db $DB, $E5, $DC, $E5, $DD, $E5, $DE, $E5, $DF, $E5, $E0, $F5, $E1, $F5, $E2, $F5
    .db $E3, $F5, $E4, $F5, $E5, $F5, $E6, $F5, $E7, $E5, $E8, $E5, $E9, $E5, $EA, $E5
    .db $EB, $E5, $EC, $E5, $ED, $E5, $EE, $E5, $EF, $E5, $F0, $F5, $F1, $F5, $F2, $F5
    .db $F3, $F5, $F4, $E5, $F5, $E5, $F6, $E5, $F7, $E5, $F8, $E5, $F9, $E5, $FA, $E5
    .db $FB, $E5, $FC, $E5, $FD, $E5, $FE, $E5, $FF, $E5
.ends

.bank 73 slot 0
.org $1C00
.section "M23_00DC00_0400" force
M23_0DC00:
    tii $7ECD,$50CB,$0007
    tst #$FF,$264B
    beq M23_0DC11
    sta $22D2
    rts
M23_0DC11:
    lda #$40
    sta $7AD5
    lda #$01
    jmp $7B16
    jsr $7ED4
    nop
    nop
    nop
    nop
    phx
    lda #$01
    sta $0402
    lda $264B
    beq M23_0DC3F
    tia $244D,$0404,$019C
    lda $264B
    php
    plp
    nop
    nop
    ldx #$CF
    bra M23_0DC4A
M23_0DC3F:
    tia $244D,$0404,$0196
    nop
    nop
    ldx #$CC
M23_0DC4A:
    stz $0402
    lda #$01
    sta $0403
    tia $264B,$0404,$0002
    stz $0402
    stz $0403
    nop
    nop
    nop
    tia $244B,$0404,$0002
    stx $0402
    cpx #$CC
    beq M23_0DC79
    tia $25E9,$0404,$0262
    bra M23_0DC80
M23_0DC79:
    tia $25E3,$0404,$0268
M23_0DC80:
    tii $7F3B,$50CB,$0007
    plx
    rts
    tia $244B,$0404,$0400
T23_Cue54_Packet:
    .dw $0F40, $0F80, $7F40, $7F80
    .dsb 18,0
T23_Cue55_Packet:
    .dw $7D00, $7D40, $7D80, $7DC0, $7E00, $7E40, $7E80, $7EC0, $7F00, $7FC0
    .dsb 39,0
T23_Cue56_Packet:
    .dw $0F40, $0F80, $7AC0, $7B00, $7B40, $7B80, $7BC0, $7C00, $7C40, $7C80, $7CC0, $7F40, $7F80
    .dsb 66,0
T23_Cue57_Packet:
    .dw $0F40, $0F80, $7F80, $7FC0
    .dsb 20,0
T23_Cue58_Packet:
    .dw $7D80, $7DC0, $7E00, $7E40, $7E80, $7EC0, $7F00, $7F40
    .dsb 35,0
T23_Cue59_Packet:
    .dw $0F40, $0F80, $7B80, $7BC0, $7C00, $7C40, $7C80, $7CC0, $7D00, $7D40, $7F80
    .dsb 50,0
T23_Cue62_Packet:
    .dw $0F40, $0F80, $7F00, $7F40, $7F80, $7FC0
    .dsb 27,0
    .db $FF
; Copy $019E bytes from $DE00 to $7E57-$7FF4. Jump table entries use the relocated CPU addresses.
M23_0DE00_fadeImage:
    php
    sei
    tii $7E7B,$51A6,$0003
    tii $7E7E,$51AE,$0003
    tii $7E7B,$5C48,$0003
    tii $7E7E,$5C50,$0003
    lda #$C0
    tsb.b $F3
    plp
    rts
    jsr $7EAF
    jsr $7EBB
    jsr $60B4
    jsr $6155
    php
    cli
M23_0DE32:
    bit $5094
    bmi M23_0DE32
    sei
    tii $7E81,$51A6,$0003
    tii $7E84,$51AE,$0003
    tii $7E81,$5C48,$0003
    tii $7E84,$5C50,$0003
    plp
    jmp $5606
    lda.b $01
    pha
    inc $7B57
    cli
    jsr $60B4
    bra M23_0DE6E
    lda.b $01
    pha
    inc $7B57
    cli
    jsr $6155
M23_0DE6E:
    sei
    stz $7B57
    pla
    sta.b $01
    rts
    lda #$01
    sta $0402
    phx
    lda $29B6
    nop
    bit $29A9
    bpl M23_0DE87
    ora #$08
M23_0DE87:
    asl
    tax
    jmp ($7F6C,x)
T23_FadeAt7EE3:
    nop
T23_FadeAt7EE4:
    nop
T23_FadeAt7EE5:
    nop
T23_FadeAt7EE6:
    nop
T23_FadeAt7EE7:
    nop
    nop
    nop
T23_FadeAt7EEA:
    nop
T23_FadeAt7EEB:
    bra M23_0DEA1
T23_FadeAt7EED:
    nop
T23_FadeAt7EEE:
    nop
T23_FadeAt7EEF:
    nop
T23_FadeAt7EF0:
    nop
T23_FadeAt7EF1:
    nop
T23_FadeAt7EF2:
    nop
T23_FadeAt7EF3:
    lda $DF70
    bra M23_0DEA1
M23_0DEA1:
    ldx #$03
M23_0DEA3:
    dex
    bne M23_0DEA3
T23_FadeAt7EFD:
    sax
    tia $244D,$0404,$018A
    stz $0402
    php
    lda $DF70
    cmp #$FF
    bne M23_0DECD
    lda #$01
    sta $0403
    tia $264B,$0404,$0002
    stz $0402
    stz $0403
    bra M23_0DEDF
M23_0DECD:
    stz $0403
    tia $264B,$0404,$0002
    stz $0402
    lda #$01
    sta $0403
M23_0DEDF:
    tia $264B,$0404,$0002
    plp
    stz $0403
    lda #$C6
    sta $0402
    tia $25D7,$0404,$0074
    lda #$01
    sta $0403
    sta $0402
    tia $264D,$0404,$01FE
    lda $264B
    sta $DF70
    lda $264C
    and #$01
    sta $DF71
    plx
    rts
; After relocation, JMP ($7F6C,X) uses these 16 targets. X is twice the entry index.
M23_0DF15_fadeDispatch:
    .dw $7E57+(T23_FadeAt7EEF-M23_0DE00_fadeImage),$7E57+(T23_FadeAt7EE3-M23_0DE00_fadeImage)
    .dw $7E57+(T23_FadeAt7EED-M23_0DE00_fadeImage),$7E57+(T23_FadeAt7EE5-M23_0DE00_fadeImage)
    .dw $7E57+(T23_FadeAt7EE5-M23_0DE00_fadeImage),$7E57+(T23_FadeAt7EE4-M23_0DE00_fadeImage)
    .dw $7E57+(T23_FadeAt7EED-M23_0DE00_fadeImage),$7E57+(T23_FadeAt7EE5-M23_0DE00_fadeImage)
    .dw $7E57+(T23_FadeAt7EEF-M23_0DE00_fadeImage),$7E57+(T23_FadeAt7EF3-M23_0DE00_fadeImage)
    .dw $7E57+(T23_FadeAt7EF2-M23_0DE00_fadeImage),$7E57+(T23_FadeAt7EEA-M23_0DE00_fadeImage)
    .dw $7E57+(T23_FadeAt7EE7-M23_0DE00_fadeImage),$7E57+(T23_FadeAt7EFD-M23_0DE00_fadeImage)
    .dw $7E57+(T23_FadeAt7EF3-M23_0DE00_fadeImage),$7E57+(T23_FadeAt7EF1-M23_0DE00_fadeImage)
    lda #$86
    tam #$40
    lda #$FF
    sta $DE00
    tii $DE00,$DE01,$019D
    lda #$85
    tam #$40
    rts
; Copy eight words from $7FBD over the second half at $7F7C. Keep entries 0-7 intact.
M23_0DF4A_updateFadeDispatch:
    tii $7FBD,$7F7C,$0010
    lda #$85
    sta $7F03
    lda #$C3
    sta $7F42
    lda #$D1
    sta $7F47
    lda #$7A
    sta $7F4B
    rts
M23_0DF66_replacementDelays:
    .dw $7E57+(T23_FadeAt7EE4-M23_0DE00_fadeImage),$7E57+(T23_FadeAt7EF0-M23_0DE00_fadeImage)
    .dw $7E57+(T23_FadeAt7EF2-M23_0DE00_fadeImage),$7E57+(T23_FadeAt7EF2-M23_0DE00_fadeImage)
    .dw $7E57+(T23_FadeAt7EE6-M23_0DE00_fadeImage),$7E57+(T23_FadeAt7EE4-M23_0DE00_fadeImage)
    .dw $7E57+(T23_FadeAt7EEE-M23_0DE00_fadeImage),$7E57+(T23_FadeAt7EEB-M23_0DE00_fadeImage)
M23_0DF76_delayPad:
    nop
    nop
    nop
    nop
T23_FadeAt7FD1:
    nop
T23_FadeAt7FD2:
    nop
    nop
T23_FadeAt7FD4:
    nop
    nop
    jmp $DED1
    nop
T23_FadeAt7FDA:
    nop
T23_FadeAt7FDB:
    nop
T23_FadeAt7FDC:
    nop
    nop
    nop
T23_FadeAt7FDF:
    ldx $264B
    jmp $DED1
; The low three bits of $29B6 select one of eight entries. The remaining NOPs determine the delay.
M23_0DF8E_paletteDispatch:
    .dw $7E57+(T23_FadeAt7FDA-M23_0DE00_fadeImage),$7E57+(T23_FadeAt7FD2-M23_0DE00_fadeImage)
    .dw $7E57+(T23_FadeAt7FDC-M23_0DE00_fadeImage),$7E57+(T23_FadeAt7FDB-M23_0DE00_fadeImage)
    .dw $7E57+(T23_FadeAt7FD4-M23_0DE00_fadeImage),$7E57+(T23_FadeAt7FD1-M23_0DE00_fadeImage)
    .dw $7E57+(T23_FadeAt7FDB-M23_0DE00_fadeImage),$7E57+(T23_FadeAt7FDF-M23_0DE00_fadeImage)
    jmp $C120
    sta $DFC4
    lda $BD93
    sta $DFC5
    lda $BD94
    sta $DFFD
    lda $BD95
    sta $DFFE
    st0 #$01
    st1 #$00
    stx.w $0003
    st0 #$02
    tai $0002,$DA00,$0100
    lda $29B4
    cmp #$C0
    bne M23_0DFDB
    lda $29A9
    cmp #$C1
    bne M23_0DFDB
    tii $DA40,$DA00,$00C0
M23_0DFDB:
    tst #$FF,$BFFF
    beq M23_0DFE8
    tii $DB40,$DB38,$0060
M23_0DFE8:
    st0 #$00
    lda $502C
    asl
    asl
    adc #$40
    sta.w $0002
    st2 #$0E
    st0 #$02
    tia $DA00,$0002,$0100
    rts
.ends

.bank 74 slot 0
.org $0A00
.section "M23_00EA00_0600" force
M23_0EA00:
    lda $1403
    and #$02
    beq M23_0EA48
    tma #$40
    pha
    lda #$85
    tam #$40
    lda $C122
    cmp #$20
    bne M23_0EA45
    tst #$FF,$D19D
    bne M23_0EA3C
    lda.w $0000
    and #$04
    beq M23_0EA45
    inc $C33D
    lda.b $F3
    and.b $24
    ora $7AD5
    ora #$04
    jsr $C173
    lda $C123
    dea
    jsr $C185
    stz.b $01
    bra M23_0EA3F
M23_0EA3C:
    jsr $C195
M23_0EA3F:
    pla
    tam #$40
    jmp $AAF8
M23_0EA45:
    pla
    tam #$40
M23_0EA48:
    rts
    php
    sei
    tma #$40
    pha
    lda #$85
    tam #$40
    tst #$FF,$502C
    bne M23_0EA6D
    tii $AA87,$C173,$0003
    tii $AA8D,$DFAB,$0003
    tii $AA93,$DFD6,$0010
M23_0EA6D:
    lda #$29
    sta.b $97
    pla
    tam #$40
    plp
    jmp $DF6B
    tii $AA8A,$C173,$0003
    tii $AA90,$DFAB,$0003
    rts
    and $7B68
    jsr $DFE7
    jmp $DFD6
    jmp $DFC9
    tma #$20
    pha
    lda #$87
    tam #$20
    jsr $AA78
    pla
    tam #$20
    jmp $DFC9
M23_0EAA3_captionColumnBits:
    .db 1,2,4,8,16,32,64,128
M23_0EAAB_captionOriginalColumn: .dw 0
M23_0EAAD_selectEndingSat:
    lda $502C
    beq M23_0EABD_selectOriginalPage
    tst #$01,$BFFE
    bmi M23_0EABD_selectOriginalPage
    beq M23_0EAC1_selectComposite
    jmp $AB64
M23_0EABD_selectOriginalPage:
    stx.w $0003
    rts
M23_0EAC1_selectComposite:
    st0 #$13
    st1 #$40
    st2 #$0E
M23_0EAC7:
    rts
M23_0EAC8_captionDispatch:
    cpx #$00
    bne M23_0EAAD_selectEndingSat
    lda $5721
    bmi M23_0EAC7
    lda $502B
    jsr $AFF6
    beq M23_0EAF8
    lda $205A
    cmp #$45
    bne M23_0EAF8
    lda $205B
    cmp #$6F
    bne M23_0EAF8
    tma #$40
    pha
    lda #$85
    tam #$40
    ldx $C33D
    pla
    tam #$40
    cpx #$01
    beq M23_0EB51
M23_0EAF8:
    stz $502B
    tst #$01,$BFFE
    beq M23_0EB0E
    tma #$10
    pha
    lda #$7B
    tam #$10
    jsr $9F20
    pla
    tam #$10
M23_0EB0E:
    inc $BD88
    bne M23_0EB16
    inc $BD89
M23_0EB16:
    tst #$02,$BFFE
    beq M23_0EB1F
    jsr $AC29
M23_0EB1F:
    jsr $AFE4
    lda $BD8C
    cmp #$18
    bcc M23_0EB3A
    cmp #$1A
    bcs M23_0EB3A
    tma #$10
    pha
    lda #$7B
    tam #$10
    jsr $93F6
    pla
    tam #$10
M23_0EB3A:
    tst #$01,$BFFE
    bne M23_0EB50
    jsr $ABEF
    lda $502C
    beq M23_0EB50
    lda $BD92
    ora $BD93
    bne M23_0EB54
M23_0EB50:
    rts
M23_0EB51:
    jmp $AA00
M23_0EB54:
    tma #$40
    pha
    lda #$85
    tam #$40
    ldx $C3F1
    pla
    tam #$40
    jmp $ABE1
    tma #$10
    pha
    lda #$7B
    tam #$10
    jsr $9F14
    pla
    tam #$10
    jmp $AAC1
    lda $BD8A
    beq M23_0EBC9
    cmp #$19
    bcc M23_0EB88
    cmp #$1E
    bcs M23_0EB88
    cmp #$1B
    beq M23_0EB88
    jmp $AC0D
M23_0EB88:
    jsr $AC3A
    lda $BD8A
    dea
    tax
    lda $BC88,x
    ldy $5D21
    cpy #$1A
    bne M23_0EB9C
    lda #$13
M23_0EB9C:
    sta $502C
    tma #$40
    pha
    lda #$84
    tam #$40
    jsr $DE80
    pla
    tam #$40
    lda $502C
    asl
    asl
    asl
    pha
    st0 #$00
    st1 #$40
    st2 #$0E
    st0 #$02
    ldx #$4C
    ldy #$AF
    pla
    jsr $BF2E
    jsr $BF56
    jmp $AAC1
M23_0EBC9:
    tst #$01,$BFFE
    beq M23_0EBD6
    lda #$82
    sta $BFFE
    bra M23_0EBD9
M23_0EBD6:
    stz $502C
M23_0EBD9:
    lda $5D21
    cmp #$1A
    jmp $BFDF
    tma #$40
    pha
    lda #$86
    tam #$40
    jsr $DF9E
    pla
    tam #$40
    rts
    lda $BD8C
    cmp #$18
    bcc M23_0EC0A
    cmp #$1D
    bcs M23_0EC0A
    tma #$10
    pha
    lda #$7B
    tam #$10
    jsr $9EFA
    pla
    tam #$10
    bcc M23_0EC0A
    rts
M23_0EC0A:
    jmp $AC96
    tma #$10
    pha
    lda #$7B
    tam #$10
    jsr $9F07
    pla
    tam #$10
    inc $BFFE
    stz $BD92
    stz $BD93
    ldx $502D
    jmp $AB64
    stz $BFFE
    tma #$10
    pha
    lda #$7B
    tam #$10
    jsr $9F2C
    pla
    tam #$10
    rts
    tma #$10
    pha
    lda #$7B
    tam #$10
    jsr $9F3B
    pla
    tam #$10
    rts
M23_0EC48:
    ldx $BD8C
    cpx #$48
    bcs M23_0EC8A
    lda $AFFF
    cmp $BAD8,x
    bcc M23_0EC66
    bne M23_0EC61
    lda $AFFE
    cmp $BA90,x
    bcc M23_0EC66
M23_0EC61:
    inc $BD8C
    bra M23_0EC48
M23_0EC66:
    lda $AFFF
    cmp $BA48,x
    bcc M23_0EC8A
    bne M23_0EC78
    lda $AFFE
    cmp $BA00,x
    bcc M23_0EC8A
M23_0EC78:
    txa
    ina
    cmp $BD8A
    beq M23_0EC95
    cmp $BD8E
    bne M23_0EC95
    sta $BD8A
    jmp $AD99
M23_0EC8A:
    lda $BD8A
    beq M23_0EC95
    stz $BD8A
    jmp $AD99
M23_0EC95:
    rts
    ldx $BD8C
    txa
    ina
    cmp $BD8A
    bne M23_0ECA1
    inx
M23_0ECA1:
    cpx #$48
    bcs M23_0ED03
    txa
    ina
    cmp $BD8E
    beq M23_0ED03
    cmp $BD8D
    beq M23_0ECD3
    sta $BD8D
    lda $BBB0,x
    sta $BFF5
    lda $BBF8,x
    sta $BFF6
    lda $BC40,x
    sta $BFF7
    stz $BD8F
    stz $AF4C
    tii $AF4C,$AF4D,$0097
M23_0ECD3:
    lda $BD89
    cmp $BB68,x
    bcc M23_0ED03
    bne M23_0ECE5
    lda $BD88
    cmp $BB20,x
    bcc M23_0ED03
M23_0ECE5:
    lda $BD8F
    cmp $BC88,x
    bcs M23_0ECFD
    phx
    jsr $AD04
    plx
    inc $BD8F
    lda $BD8F
    cmp $BC88,x
    bcc M23_0ED03
M23_0ECFD:
    lda $BD8D
    sta $BD8E
M23_0ED03:
    rts
    tii $20E8,$BFFA,$0004
    tma #$40
    pha
    lda $BFF7
    tam #$40
    lda $BFF5
    sta.b $E8
    lda $BFF6
    sta.b $E9
    cly
    jsr $AD53
    tya
    clc
    adc $BFF5
    sta $BFF5
    bcc M23_0ED2E
    inc $BFF6
M23_0ED2E:
    pla
    tam #$40
    st0 #$00
    lda $BD98
    sta.w $0002
    lda $BD99
    sta.w $0003
    st0 #$02
    lda #$9A
    ldy #$BD
    jsr $BF00
    jsr $AD56
    tii $BFFA,$20E8,$0004
    rts
    jmp $AD9C
    lda $BD8F
    asl
    asl
    asl
    tax
    lda $BD96
    sta $AF4C,x
    lda $BD97
    sta $AF4D,x
    lda $BFF8
    sta $AF4E,x
    lda $BFF9
    sta $AF4F,x
    ldy #$05
M23_0ED77:
    lsr $BD99
    ror $BD98
    dey
    bne M23_0ED77
    lda $BD98
    sta $AF50,x
    lda $BD99
    sta $AF51,x
    ldy $BD8D
    dey
    lda $BCD0,y
    ora #$80
    sta $AF52,x
    rts
    jmp $AB74
    lda $BD8F
    beq M23_0EDC0
    lda $AF1F
    beq M23_0EDC0
    clc
    lda $BFF8
    adc #$10
    sta $BFF8
    bcc M23_0EDB4
    inc $BFF9
M23_0EDB4:
    tii $AF14,$AEFC,$0006
    ldx #$06
    jmp $BDF6
M23_0EDC0:
    lda ($E8),y
    sta $BFF8
    stz $BFF9
    iny
    lda ($E8),y
    clc
    adc #$40
    sta $BD96
    cla
    rol
    sta $BD97
    iny
    lda ($E8),y
    sta $AF1F
    iny
    clx
    jsr $BE12
    jmp $BDF6
M23_0EDE4:
    jsr $BE12
    cpx #$1E
    bcc M23_0EDE4
    phy
    tma #$40
    pha
    cly
    ldx #$04
    lda $AEFC,y
    sta $AF20
    lda $AF02,y
    sta $AF21
    lda $AF08,y
    sta $AF22
    lda $AF0E,y
    sta $AF23
    lda $AF14,y
    sta $AF24
    lda $AF20
    lsr
    lsr
    lsr
    lsr
    sta $AF27
    lda $AF22
    lsr
    lsr
    lsr
    lsr
    sta $AF26
    lda $AF21
    and #$F0
    ora $AF26
    sta $AF26
    lda $AF24
    lsr
    lsr
    lsr
    lsr
    sta $AF25
    lda $AF23
    and #$F0
    ora $AF25
    sta $AF25
    jsr $AE9F
    lda $AF20
    and #$0F
    sta $AF27
    lda $AF21
    asl
    asl
    asl
    asl
    sta $AF26
    lda $AF22
    and #$0F
    ora $AF26
    sta $AF26
    lda $AF23
    asl
    asl
    asl
    asl
    sta $AF25
    lda $AF24
    and #$0F
    ora $AF25
    sta $AF25
    jsr $AE9F
    iny
    cpy #$06
    bcs M23_0EE84
    jmp $ADF2
M23_0EE84:
    ldx #$00
M23_0EE86:
    lda $AF28,x
    ora $AF2A,x
    ora $AF2C,x
    sta $BD9A,x
    inx
    cpx #$20
    bcc M23_0EE86
    pla
    tam #$40
    ply
    dec $AF1F
    rts
    lda $AF25
    sta $AF2A,x
    lda $AF26
    sta $AF2B,x
    lsr $AF27
    ror $AF26
    ror $AF25
    lda $AF25
    sta $BDBA,x
    ora $AF2A,x
    sta $AF2A,x
    lda $AF26
    sta $BDBB,x
    ora $AF2B,x
    sta $AF2B,x
    lsr $AF27
    ror $AF26
    ror $AF25
    lda $AF25
    ora $AF2A,x
    sta $AF2A,x
    lda $AF26
    ora $AF2B,x
    sta $AF2B,x
    inx
    inx
    rts
    pha
    clc
    lda $BFF8
    adc #$04
    sta $BFF8
    clx
    jsr $BE12
    pla
    and #$7F
    rts
T23_captionColumnBuffer: .dsb 30,0
T23_captionColumnIndex: .dw 0
T23_captionHalfIndex: .dw 0
T23_captionColumnBit: .db 0
T23_captionLineTiles: .db 0
T23_captionSliceBytes: .dsb 5,0
T23_captionWindow: .dsb 3,0
T23_captionHorizontal: .dsb 36,0
T23_QueuedSat: .dsb 19*8,0
    phy
    tma #$10
    pha
    lda #$82
    tam #$10
    jsr $98BA
    pla
    tam #$10
    ply
    jmp $AC48
    bit #$08
    beq M23_0EFFD
    tst #$08,$01
M23_0EFFD:
    rts
    .db $00, $00
.ends

.bank 74 slot 0
.org $1A00
.section "M23_00FA00_0600" force
M23_0FA00:
T23_ShowTimeLo:
    .db $ED, $E6, $DF, $7B, $F5, $22, $8E, $0E, $AF, $FD, $4F, $E7, $FF, $F3, $84, $C3
    .db $94, $61, $DB, $A7, $59, $F9, $89, $24, $E9, $D7, $15, $C2, $CD, $06, $8E, $0B
    .db $19, $DE, $7B, $F3, $C2, $6B, $61, $26, $9B, $46, $3E, $05, $78, $70, $66, $16
    .db $48, $36, $24, $F2, $E7, $3D, $E9, $DF, $1B, $B7, $BB, $F5, $E4, $95, $C8, $B4
    .db $A2, $6C, $64, $D6, $BE, $AF, $77, $71
T23_ShowTimeHi:
    .db $00, $01, $02, $03, $03, $05, $05, $07, $07, $07, $08, $08, $09, $0A, $0B, $0B
    .db $0C, $0D, $0D, $0E, $0F, $0F, $10, $11, $11, $12, $14, $14, $15, $17, $17, $1C
    .db $1D, $1F, $21, $21, $36, $37, $38, $39, $3A, $3B, $3C, $3D, $3E, $3F, $40, $42
    .db $43, $45, $47, $47, $48, $52, $52, $53, $56, $56, $57, $59, $5B, $5D, $5E, $60
    .db $62, $63, $64, $6A, $6C, $6E, $6F, $70
T23_HideTimeLo:
    .db $B4, $93, $53, $D8, $C3, $7D, $B5, $96, $E3, $3B, $BC, $B6, $D3, $6A, $B5, $6D
    .db $29, $BF, $6E, $39, $E1, $59, $1B, $92, $B2, $BA, $76, $86, $C2, $64, $17, $7D
    .db $86, $2D, $D0, $62, $55, $4C, $07, $41, $31, $29, $EE, $2D, $6A, $56, $F7, $2E
    .db $E1, $ED, $C9, $C8, $D3, $D4, $C9, $B7, $B2, $A9, $B8, $D6, $8B, $87, $7F, $4D
    .db $4B, $4D, $9E, $7F, $90, $58, $57, $DF
T23_HideTimeHi:
    .db $01, $02, $03, $03, $04, $05, $06, $07, $07, $08, $08, $09, $0A, $0B, $0B, $0C
    .db $0D, $0D, $0E, $0F, $0F, $10, $11, $11, $12, $13, $14, $15, $16, $17, $18, $1C
    .db $1D, $20, $21, $22, $37, $38, $39, $3A, $3B, $3C, $3C, $3E, $3F, $40, $41, $43
    .db $44, $46, $47, $48, $4A, $52, $53, $55, $56, $57, $59, $5B, $5D, $5E, $60, $62
    .db $63, $64, $65, $6C, $6E, $6F, $70, $72
; These split tables schedule CG preparation independently of the SRT display times.
T23_PrepareTimeLo: ; $BB20, 72 cues
    .db $A0, $67, $2E, $AA, $0A, $FA, $50, $81, $02, $3F, $81, $FA, $DA, $9C, $10, $42
    .db $E9, $8C, $ED, $90, $1E, $9E, $11, $8C, $29, $E6, $E4, $6E, $43, $3D, $A9, $3D
    .db $14, $48, $92, $F6, $8B, $11, $D6, $73, $9D, $25, $EB, $8A, $B1, $77, $3B, $94
    .db $88, $12, $9C, $41, $04, $77, $00, $C4, $8C, $08, $D8, $9F, $29, $83, $78, $00
    .db $8A, $2C, $F1, $14, $9A, $26, $C5, $8D
T23_PrepareTimeHi: ; $BB68, 72 cues
    .db $00, $01, $02, $02, $03, $03, $04, $05, $06, $06, $06, $06, $07, $08, $09, $09
    .db $09, $0A, $0A, $0B, $0C, $0C, $0D, $0D, $0E, $0E, $0F, $10, $11, $12, $12, $16
    .db $17, $19, $1A, $1A, $2B, $2C, $2C, $2D, $2E, $2F, $2F, $30, $31, $32, $33, $34
    .db $35, $37, $38, $39, $3A, $41, $42, $42, $44, $45, $45, $47, $49, $4A, $4B, $4D
    .db $4E, $4F, $4F, $55, $56, $58, $58, $59
; Index low pointer, high pointer and bank with the same cue number. The four composited cues retain their indices.
T23_CaptionPtrLo:
    .db $D2, $26, $80, $C2, $E5, $2A, $58, $CA, $14, $2F, $55, $7F, $DD, $34, $6E, $87
    .db $FF, $3B, $64, $BE, $06, $48, $67, $AB, $E2, $E2, $E2, $FB, $FB, $FB, $1D, $45
    .db $5F, $86, $9F, $AF, $CE, $EF, $16, $45, $70, $8E, $B0, $D5, $0B, $35, $5D, $D2
    .db $05, $49, $8D, $A5, $C2, $90, $AA, $E5, $41, $5D, $90, $48, $8F, $D8, $E4, $28
    .db $6C, $84, $A1, $D0, $14, $58, $70, $8D
T23_CaptionPtrHi:
    .db $CD, $CE, $CE, $CE, $CE, $CF, $CF, $CF, $D0, $D0, $D0, $D0, $D0, $D1, $D1, $D1
    .db $D1, $D2, $D2, $D2, $D3, $D3, $D3, $D3, $D3, $D3, $D3, $D3, $D3, $D3, $D4, $D4
    .db $D4, $D4, $D4, $D4, $D4, $D4, $D5, $D5, $D5, $D5, $D5, $D5, $D6, $D6, $D6, $D6
    .db $D7, $D7, $D7, $D7, $D7, $DC, $DC, $DC, $DD, $DD, $DD, $DA, $DA, $DD, $DA, $DB
    .db $DB, $DB, $DB, $DB, $DC, $DC, $DC, $DC
T23_CaptionBank:
    .dsb 59, $86
    .db $84, $84, $86, $84, $84, $84, $84, $84, $84, $84, $84, $84, $84
T23_CaptionCapacity:
    .db $0D, $0E, $0B, $05, $0C, $07, $13, $0B, $04, $06, $07, $0D, $0C, $09, $04, $13
    .db $09, $06, $0E, $0B, $0A, $05, $0A, $09, $0D, $0F, $04, $0B, $0F, $05, $07, $04
    .db $06, $03, $02, $05, $05, $06, $07, $07, $04, $06, $06, $08, $06, $06, $11, $08
    .db $0C, $0C, $04, $05, $09, $04, $0A, $0D, $04, $08, $0B, $0B, $0D, $06, $0C, $0C
    .db $04, $05, $08, $0C, $0C, $04, $05, $09
    .dsb 23, $0A
    .db $05, $05, $05, $05, $05, $05, $05, $0A, $0A, $0A
    .dsb 39, $03
T23_PatternLo:
    .db $C0, $00, $40, $80, $00, $40, $C0, $00, $C0, $80, $40, $C0, $C0, $00, $80, $00
    .db $80, $C0, $00, $40, $80, $80, $00, $40, $40, $C0, $40, $C0, $40, $C0, $40, $C0
    .db $C0, $40, $80, $C0, $00, $40, $80, $C0, $00, $40, $80, $C0, $00, $40, $80, $C0
    .db $00, $40, $80, $C0, $00, $40, $80, $C0
T23_PatternHi:
    .db $0B, $0E, $0F, $0F, $31, $38, $39, $3C, $40, $42, $4E, $4E, $4F, $60, $60, $61
    .db $61, $61, $62, $62, $62, $65, $66, $66, $74, $74, $75, $75, $76, $76, $77, $77
    .db $79, $7A, $7A, $7A, $7B, $7B, $7B, $7B, $7C, $7C, $7C, $7C, $7D, $7D, $7D, $7D
    .db $7E, $7E, $7E, $7E, $7F, $7F, $7F, $7F
    .dsb 82, $00
    .db $01, $12, $04, $0B, $05, $12, $06, $1F, $08, $0B, $0E, $1F, $18, $34, $1E, $0D
    .db $20, $27, $21, $18, $22, $07, $23, $0C, $25, $00, $FF, $00
    lda ($E8),y
    iny
    cmp #$80
    bcc M23_0FE00
    jsr $AEEA
M23_0FE00:
    phx
    tax
    lda $BD18,x
    sta $BD98
    lda $BD50,x
    sta $BD99
    plx
    jmp $ADE4
    lda ($E8),y
    iny
    stz $AF1B
    cmp #$FD
    bcc M23_0FE2D
    sec
    sbc #$FD
    sta $AF1B
    lda ($E8),y
    iny
    clc
    adc #$FD
    bcc M23_0FE2D
    inc $AF1B
M23_0FE2D:
    sta $AF1A
    sta $AAAB
    lda $AF1B
    sta $AAAC
    phy
    tma #$40
    pha
    lda #$86
    tam #$40
    cly
    clc
    lda $AF1A
    adc #$00
    sta.b $EA
    lda $AF1B
    adc #$C2
    sta.b $EB
    lda ($EA),y
    sta $AF1C
    lda $AF1A
    and #$07
    phy
    tay
    lda $AAA3,y
    sta $AF1E
    ply
    lsr $AF1B
    ror $AF1A
    lsr $AF1B
    ror $AF1A
    lsr $AF1B
    ror $AF1A
    lda $AF1A
    tay
    lda $C6C8,y
    and $AF1E
    beq M23_0FE84
    lda #$01
M23_0FE84:
    sta $AF1D
    lda #$15
    ldy #$C7
    jsr $BEBE
    lda $AAAB
    sta $AF1A
    lda $AAAC
    sta $AF1B
    clc
    lda $AF1A
    adc #$64
    sta.b $EA
    lda $AF1B
    adc #$C4
    sta.b $EB
    cly
    lda ($EA),y
    sta $AF1C
    stz $AF1D
    lda #$71
    ldy #$CB
    jsr $BEBE
    pla
    tam #$40
    ply
    rts
    sta.b $EA
    sty.b $EB
    ldy $AF1D
    lda $AF1C
    asl
    rol $AF1D
    clc
    adc $AF1C
    bcc M23_0FED5
    inc $AF1D
M23_0FED5:
    cpy #$00
    beq M23_0FEDC
    inc $AF1D
M23_0FEDC:
    clc
    adc.b $EA
    sta.b $EA
    lda.b $EB
    adc $AF1D
    sta.b $EB
    cly
    lda ($EA),y
    sta $AEFC,x
    inx
    iny
    lda ($EA),y
    sta $AEFC,x
    inx
    iny
    lda ($EA),y
    sta $AEFC,x
    inx
    iny
    rts
    .db $FF
M23_0FF00_sharedSubtitleTile:
    EmitSharedSubtitleOutput
    jsr $500B
    nop
    nop
    tma #$40
    pha
    lda #$84
    tam #$40
    jsr $DE40
    pla
    tam #$40
    rts
    lda $BD8A
    cmp #$0E
    beq M23_0FF69
    cmp #$18
    beq M23_0FF69
    cmp #$1F
    beq M23_0FF69
    stz $502F
    rts
M23_0FF69:
    tma #$40
    pha
    lda #$7D
    tam #$40
    st0 #$00
    st1 #$00
    st2 #$08
    st0 #$02
    tia $DE00,$0002,$0200
    pla
    tam #$40
    st0 #$00
    st1 #$00
    st2 #$08
    st0 #$02
    lda $502C
    asl
    asl
    asl
    ldx #$4C
    ldy #$AF
    jsr $BF2E
    lda #$01
    sta $502F
    rts
    bcs M23_0FFAF
    tii $6FB0,$7B0B,$0003
    lda #$40
    sta $AAC4
    lda #$0E
    bra M23_0FFBB
M23_0FFAF:
    tii $6FB4,$7B0B,$0003
    stz $AAC4
    lda #$08
M23_0FFBB:
    sta $AAC6
    rts
    jsr $BF9D
    jmp $AAC1
    stz $502F
    lda $502E
    beq M23_0FFDE
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $6FA5
    pla
    tam #$40
    clc
    jmp $BF9D
M23_0FFDE:
    rts
    beq M23_0FFE8
    jsr $AC3A
    clx
M23_0FFE5:
    dex
    bne M23_0FFE5
M23_0FFE8:
    st0 #$13
    st1 #$00
    lda $502D
    sta.w $0003
    jmp $BFC5
    .db $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00
.ends

.bank 75 slot 0
.org $1235
.section "M23_035235_0DCB" force
M23_35235:
Pan25_PlaneCount:
    .dw $01C9
    ; Plane modes: 0 clear, 1 fill, 2 literal, 3 copy parent, 4 shift parent down, 5 shift parent up.
    ; Replace the words selected by the row mask in ascending row order.
Pan25_Plane000:
    .db $00
    .dw $0000
Pan25_Plane001:
    .db $01
    .dw $0000
Pan25_Plane002:
    .db $00
    .dw $0001, $0003
Pan25_Plane003:
    .db $00
    .dw $0001, $0004
Pan25_Plane004:
    .db $00
    .dw $0001, $0007
Pan25_Plane005:
    .db $00
    .dw $0001, $001F
Pan25_Plane006:
    .db $00
    .dw $0001, $003F
Pan25_Plane007:
    .db $00
    .dw $0001, $0200
Pan25_Plane008:
    .db $00
    .dw $0001, $0804
Pan25_Plane009:
    .db $00
    .dw $0001, $8000
Pan25_Plane010:
    .db $00
    .dw $0001, $C300
Pan25_Plane011:
    .db $00
    .dw $0001, $C600
Pan25_Plane012:
    .db $00
    .dw $0001, $CC00
Pan25_Plane013:
    .db $00
    .dw $0001, $CF80
Pan25_Plane014:
    .db $00
    .dw $0001, $FFBF
Pan25_Plane015:
    .db $00
    .dw $0001, $FFDF
Pan25_Plane016:
    .db $00
    .dw $0001, $FFFF
Pan25_Plane017:
    .db $00
    .dw $0002, $0008
Pan25_Plane018:
    .db $00
    .dw $0002, $0080
Pan25_Plane019:
    .db $00
    .dw $0008, $0200
Pan25_Plane020:
    .db $00
    .dw $0040, $4000
Pan25_Plane021:
    .db $00
    .dw $0400, $1000
Pan25_Plane022:
    .db $01
    .dw $8000, $0000
Pan25_Plane023:
    .db $05
    .dw $0016
    .dw $0000
Pan25_Plane024:
    .db $05
    .dw $0017
    .dw $0000
Pan25_Plane025:
    .db $05
    .dw $0018
    .dw $0000
Pan25_Plane026:
    .db $05
    .dw $0019
    .dw $0000
Pan25_Plane027:
    .db $05
    .dw $001A
    .dw $0000
Pan25_Plane028:
    .db $05
    .dw $001B
    .dw $0000
Pan25_Plane029:
    .db $05
    .dw $001C
    .dw $0000
Pan25_Plane030:
    .db $05
    .dw $001D
    .dw $0000
Pan25_Plane031:
    .db $05
    .dw $001E
    .dw $0000
Pan25_Plane032:
    .db $05
    .dw $001F
    .dw $0000
Pan25_Plane033:
    .db $05
    .dw $0020
    .dw $0000
Pan25_Plane034:
    .db $05
    .dw $0021
    .dw $0000
Pan25_Plane035:
    .db $05
    .dw $0022
    .dw $0000
Pan25_Plane036:
    .db $00
    .dw $8000, $07FF
Pan25_Plane037:
    .db $00
    .dw $8000, $2FFF
Pan25_Plane038:
    .db $00
    .dw $8000, $FFFE
Pan25_Plane039:
    .db $00
    .dw $8000, $FFFF
Pan25_Plane040:
    .db $01
    .dw $0001, $0000
Pan25_Plane041:
    .db $04
    .dw $0028
    .dw $0000
Pan25_Plane042:
    .db $04
    .dw $0029
    .dw $0000
Pan25_Plane043:
    .db $04
    .dw $002A
    .dw $0000
Pan25_Plane044:
    .db $04
    .dw $002B
    .dw $0000
Pan25_Plane045:
    .db $04
    .dw $002C
    .dw $0000
Pan25_Plane046:
    .db $04
    .dw $002D
    .dw $0000
Pan25_Plane047:
    .db $04
    .dw $002E
    .dw $0000
Pan25_Plane048:
    .db $04
    .dw $002F
    .dw $0000
Pan25_Plane049:
    .db $04
    .dw $0030
    .dw $0000
Pan25_Plane050:
    .db $04
    .dw $0031
    .dw $0000
Pan25_Plane051:
    .db $04
    .dw $0032
    .dw $0000
Pan25_Plane052:
    .db $04
    .dw $0033
    .dw $0000
Pan25_Plane053:
    .db $04
    .dw $0034
    .dw $0000
Pan25_Plane054:
    .db $00
    .dw $0003, $0007, $0001
Pan25_Plane055:
    .db $00
    .dw $0003, $0004, $0008
Pan25_Plane056:
    .db $00
    .dw $0003, $001F, $001F
Pan25_Plane057:
    .db $00
    .dw $0003, $003F, $003F
Pan25_Plane058:
    .db $00
    .dw $0003, $0200, $0200
Pan25_Plane059:
    .db $00
    .dw $0003, $E000, $7000
Pan25_Plane060:
    .db $00
    .dw $0003, $8000, $8000
Pan25_Plane061:
    .db $00
    .dw $0003, $C000, $8000
Pan25_Plane062:
    .db $00
    .dw $0003, $1804, $8E84
Pan25_Plane063:
    .db $00
    .dw $0003, $C600, $C200
Pan25_Plane064:
    .db $00
    .dw $0003, $C300, $C300
Pan25_Plane065:
    .db $00
    .dw $0003, $CC00, $C800
Pan25_Plane066:
    .db $00
    .dw $0003, $CF80, $CF80
Pan25_Plane067:
    .db $00
    .dw $0003, $F807, $FC07
Pan25_Plane068:
    .db $00
    .dw $0003, $FFBF, $FFBF
Pan25_Plane069:
    .db $00
    .dw $0003, $FFDF, $FFDF
Pan25_Plane070:
    .db $00
    .dw $0006, $0008, $0002
Pan25_Plane071:
    .db $03
    .dw $0037
    .dw $0004, $0002
Pan25_Plane072:
    .db $03
    .dw $0038
    .dw $0004, $003F
Pan25_Plane073:
    .db $00
    .dw $0006, $0080, $0080
Pan25_Plane074:
    .db $03
    .dw $003B
    .dw $0004, $1C00
Pan25_Plane075:
    .db $03
    .dw $003E
    .dw $0004, $6320
Pan25_Plane076:
    .db $03
    .dw $0043
    .dw $0004, $7F03
Pan25_Plane077:
    .db $03
    .dw $0040
    .dw $0004, $C300
Pan25_Plane078:
    .db $03
    .dw $0042
    .dw $0004, $CF80
Pan25_Plane079:
    .db $03
    .dw $0045
    .dw $0004, $FFFF
Pan25_Plane080:
    .db $03
    .dw $0048
    .dw $0008, $003F
Pan25_Plane081:
    .db $00
    .dw $000C, $0100, $0300
Pan25_Plane082:
    .db $03
    .dw $004A
    .dw $0008, $0700
Pan25_Plane083:
    .db $03
    .dw $004C
    .dw $0008, $1F83
Pan25_Plane084:
    .db $03
    .dw $004B
    .dw $0008, $98C8
Pan25_Plane085:
    .db $03
    .dw $004D
    .dw $0008, $C280
Pan25_Plane086:
    .db $03
    .dw $004F
    .dw $0008, $FFFF
Pan25_Plane087:
    .db $03
    .dw $0050
    .dw $0010, $003F
Pan25_Plane088:
    .db $03
    .dw $0052
    .dw $0010, $0380
Pan25_Plane089:
    .db $03
    .dw $0053
    .dw $0010, $07E3
Pan25_Plane090:
    .db $03
    .dw $0054
    .dw $0010, $2C70
Pan25_Plane091:
    .db $03
    .dw $0055
    .dw $0010, $C280
Pan25_Plane092:
    .db $03
    .dw $0056
    .dw $0010, $FFFF
Pan25_Plane093:
    .db $03
    .dw $0057
    .dw $0020, $003F
Pan25_Plane094:
    .db $03
    .dw $0058
    .dw $0020, $00E0
Pan25_Plane095:
    .db $03
    .dw $0059
    .dw $0020, $01F8
Pan25_Plane096:
    .db $03
    .dw $005A
    .dw $0020, $031D
Pan25_Plane097:
    .db $03
    .dw $005B
    .dw $0020, $C200
Pan25_Plane098:
    .db $03
    .dw $005C
    .dw $0020, $FFFF
Pan25_Plane099:
    .db $03
    .dw $005E
    .dw $0040, $0038
Pan25_Plane100:
    .db $03
    .dw $005D
    .dw $0040, $003F
Pan25_Plane101:
    .db $03
    .dw $005F
    .dw $0040, $007C
Pan25_Plane102:
    .db $03
    .dw $0060
    .dw $0040, $00C6
Pan25_Plane103:
    .db $03
    .dw $0062
    .dw $0040, $7FFF
Pan25_Plane104:
    .db $03
    .dw $0061
    .dw $0040, $C200
Pan25_Plane105:
    .db $03
    .dw $0063
    .dw $0080, $000C
Pan25_Plane106:
    .db $03
    .dw $0065
    .dw $0080, $001F
Pan25_Plane107:
    .db $03
    .dw $0066
    .dw $0080, $0033
Pan25_Plane108:
    .db $03
    .dw $0049
    .dw $0080, $0100
Pan25_Plane109:
    .db $03
    .dw $0068
    .dw $0080, $C200
Pan25_Plane110:
    .db $03
    .dw $006A
    .dw $0100, $0007
Pan25_Plane111:
    .db $03
    .dw $006B
    .dw $0100, $000F
Pan25_Plane112:
    .db $03
    .dw $006C
    .dw $0100, $0100
Pan25_Plane113:
    .db $03
    .dw $006D
    .dw $0100, $C600
Pan25_Plane114:
    .db $03
    .dw $006F
    .dw $0200, $0003
Pan25_Plane115:
    .db $03
    .dw $0071
    .dw $0200, $C500
Pan25_Plane116:
    .db $03
    .dw $0073
    .dw $0400, $C500
Pan25_Plane117:
    .db $03
    .dw $0069
    .dw $0800, $0001
Pan25_Plane118:
    .db $03
    .dw $0074
    .dw $0800, $C400
Pan25_Plane119:
    .db $03
    .dw $0075
    .dw $1000, $0001
Pan25_Plane120:
    .db $03
    .dw $0076
    .dw $1000, $C400
Pan25_Plane121:
    .db $03
    .dw $006E
    .dw $2000, $0001
Pan25_Plane122:
    .db $03
    .dw $0072
    .dw $2000, $0001
Pan25_Plane123:
    .db $03
    .dw $0070
    .dw $2000, $0200
Pan25_Plane124:
    .db $03
    .dw $0078
    .dw $2000, $C400
Pan25_Plane125:
    .db $03
    .dw $007B
    .dw $4000, $0200
Pan25_Plane126:
    .db $03
    .dw $007C
    .dw $4000, $C400
Pan25_Plane127:
    .db $00
    .dw $C000, $C7FF, $07FF
Pan25_Plane128:
    .db $03
    .dw $007F
    .dw $2000, $E3FF
Pan25_Plane129:
    .db $03
    .dw $0080
    .dw $1000, $F1FF
Pan25_Plane130:
    .db $03
    .dw $0081
    .dw $0800, $F1FF
Pan25_Plane131:
    .db $03
    .dw $0082
    .dw $0400, $F8FF
Pan25_Plane132:
    .db $03
    .dw $0083
    .dw $0200, $FCFF
Pan25_Plane133:
    .db $03
    .dw $0084
    .dw $0100, $FE7F
Pan25_Plane134:
    .db $03
    .dw $0085
    .dw $0080, $FE3F
Pan25_Plane135:
    .db $03
    .dw $0086
    .dw $0040, $FF4F
Pan25_Plane136:
    .db $03
    .dw $0087
    .dw $0020, $FF61
Pan25_Plane137:
    .db $03
    .dw $0088
    .dw $0008, $FE0F
Pan25_Plane138:
    .db $03
    .dw $0089
    .dw $0004, $FFCF
Pan25_Plane139:
    .db $03
    .dw $008A
    .dw $0002, $FFF7
Pan25_Plane140:
    .db $00
    .dw $C000, $07FF, $2FFF
Pan25_Plane141:
    .db $05
    .dw $007F
    .dw $8000, $2FFF
Pan25_Plane142:
    .db $05
    .dw $0080
    .dw $8000, $2FFF
Pan25_Plane143:
    .db $05
    .dw $0081
    .dw $8000, $2FFF
Pan25_Plane144:
    .db $05
    .dw $0082
    .dw $8000, $2FFF
Pan25_Plane145:
    .db $05
    .dw $0083
    .dw $8000, $2FFF
Pan25_Plane146:
    .db $05
    .dw $0084
    .dw $8000, $2FFF
Pan25_Plane147:
    .db $05
    .dw $0085
    .dw $8000, $2FFF
Pan25_Plane148:
    .db $05
    .dw $0086
    .dw $8000, $2FFF
Pan25_Plane149:
    .db $05
    .dw $0087
    .dw $8000, $2FFF
Pan25_Plane150:
    .db $05
    .dw $0088
    .dw $8000, $2FFF
Pan25_Plane151:
    .db $05
    .dw $0089
    .dw $8000, $2FFF
Pan25_Plane152:
    .db $05
    .dw $008A
    .dw $8000, $2FFF
Pan25_Plane153:
    .db $05
    .dw $008B
    .dw $8000, $2FFF
Pan25_Plane154:
    .db $00
    .dw $8400, $1000, $8000
Pan25_Plane155:
    .db $03
    .dw $007E
    .dw $8000, $C600
Pan25_Plane156:
    .db $00
    .dw $C000, $FFFF, $FFFE
Pan25_Plane157:
    .db $03
    .dw $009C
    .dw $2000, $7FFF
Pan25_Plane158:
    .db $03
    .dw $009D
    .dw $1000, $7FFF
Pan25_Plane159:
    .db $04
    .dw $009E
    .dw $0000
Pan25_Plane160:
    .db $03
    .dw $009E
    .dw $0800, $7FFF
Pan25_Plane161:
    .db $04
    .dw $00A0
    .dw $0000
Pan25_Plane162:
    .db $03
    .dw $00A0
    .dw $0400, $7FFF
Pan25_Plane163:
    .db $03
    .dw $00A2
    .dw $0200, $3FFF
Pan25_Plane164:
    .db $04
    .dw $00A3
    .dw $0000
Pan25_Plane165:
    .db $03
    .dw $00A3
    .dw $0100, $BFFF
Pan25_Plane166:
    .db $04
    .dw $00A5
    .dw $0000
Pan25_Plane167:
    .db $03
    .dw $00A5
    .dw $0080, $BFFF
Pan25_Plane168:
    .db $04
    .dw $00A7
    .dw $0000
Pan25_Plane169:
    .db $03
    .dw $00A7
    .dw $0040, $BFFF
Pan25_Plane170:
    .db $04
    .dw $00A9
    .dw $0000
Pan25_Plane171:
    .db $03
    .dw $00A9
    .dw $0020, $9FFF
Pan25_Plane172:
    .db $04
    .dw $00AB
    .dw $0000
Pan25_Plane173:
    .db $03
    .dw $00AB
    .dw $0010, $DFFF
Pan25_Plane174:
    .db $04
    .dw $00AD
    .dw $0000
Pan25_Plane175:
    .db $03
    .dw $00AD
    .dw $0008, $D700
Pan25_Plane176:
    .db $04
    .dw $00AF
    .dw $0000
Pan25_Plane177:
    .db $03
    .dw $00AF
    .dw $0004, $D00F
Pan25_Plane178:
    .db $04
    .dw $00B1
    .dw $0000
Pan25_Plane179:
    .db $03
    .dw $00B1
    .dw $0002, $F87F
Pan25_Plane180:
    .db $04
    .dw $00B3
    .dw $0000
Pan25_Plane181:
    .db $03
    .dw $00B3
    .dw $0001, $E43F
Pan25_Plane182:
    .db $04
    .dw $00B5
    .dw $0000
Pan25_Plane183:
    .db $04
    .dw $002C
    .dw $0040, $C000
Pan25_Plane184:
    .db $04
    .dw $0028
    .dw $0004, $3FFF
Pan25_Plane185:
    .db $04
    .dw $00B8
    .dw $0004, $9FFF
Pan25_Plane186:
    .db $05
    .dw $00B9
    .dw $0001, $4FFF
Pan25_Plane187:
    .db $04
    .dw $00BA
    .dw $0000
Pan25_Plane188:
    .db $03
    .dw $00BA
    .dw $4000, $0000
Pan25_Plane189:
    .db $03
    .dw $00BC
    .dw $2000, $0000
Pan25_Plane190:
    .db $03
    .dw $00BD
    .dw $1000, $0000
Pan25_Plane191:
    .db $03
    .dw $00BE
    .dw $0800, $0000
Pan25_Plane192:
    .db $03
    .dw $00BF
    .dw $0400, $0000
Pan25_Plane193:
    .db $04
    .dw $00C0
    .dw $0001, $2FFF
Pan25_Plane194:
    .db $03
    .dw $00C1
    .dw $0400, $0000
Pan25_Plane195:
    .db $04
    .dw $00BF
    .dw $0001, $2FFF
Pan25_Plane196:
    .db $04
    .dw $00BE
    .dw $0001, $2FFF
Pan25_Plane197:
    .db $04
    .dw $00BD
    .dw $0001, $2FFF
Pan25_Plane198:
    .db $04
    .dw $00BA
    .dw $0001, $2FFF
Pan25_Plane199:
    .db $03
    .dw $00B8
    .dw $0002, $9FFF
Pan25_Plane200:
    .db $03
    .dw $00BA
    .dw $8000, $FFFF
Pan25_Plane201:
    .db $04
    .dw $0028
    .dw $0004, $FFF3
Pan25_Plane202:
    .db $03
    .dw $00C9
    .dw $0002, $FFFD
Pan25_Plane203:
    .db $04
    .dw $00CA
    .dw $0002, $FFFC
Pan25_Plane204:
    .db $05
    .dw $00CB
    .dw $0000
Pan25_Plane205:
    .db $05
    .dw $00CB
    .dw $4000, $0000
Pan25_Plane206:
    .db $03
    .dw $00CD
    .dw $2000, $0000
Pan25_Plane207:
    .db $03
    .dw $00CE
    .dw $1000, $0000
Pan25_Plane208:
    .db $03
    .dw $00CF
    .dw $0800, $0000
Pan25_Plane209:
    .db $03
    .dw $00D0
    .dw $0400, $0000
Pan25_Plane210:
    .db $04
    .dw $00D1
    .dw $0001, $FFFE
Pan25_Plane211:
    .db $03
    .dw $00D2
    .dw $0400, $0000
Pan25_Plane212:
    .db $04
    .dw $00D0
    .dw $0001, $FFFE
Pan25_Plane213:
    .db $04
    .dw $00CF
    .dw $0001, $FFFE
Pan25_Plane214:
    .db $04
    .dw $00CE
    .dw $0001, $FFFE
Pan25_Plane215:
    .db $04
    .dw $00CD
    .dw $0001, $FFFE
Pan25_Plane216:
    .db $03
    .dw $00CB
    .dw $0001, $FFFE
Pan25_Plane217:
    .db $03
    .dw $00CA
    .dw $0001, $FFFC
Pan25_Plane218:
    .db $01
    .dw $0003, $0000, $FFDF
Pan25_Plane219:
    .db $04
    .dw $00DA
    .dw $0002, $FFEF
Pan25_Plane220:
    .db $05
    .dw $00DB
    .dw $0000
Pan25_Plane221:
    .db $05
    .dw $00DB
    .dw $4000, $0000
Pan25_Plane222:
    .db $03
    .dw $00DD
    .dw $2000, $0000
Pan25_Plane223:
    .db $03
    .dw $00DE
    .dw $1000, $0000
Pan25_Plane224:
    .db $03
    .dw $00DF
    .dw $0800, $0000
Pan25_Plane225:
    .db $03
    .dw $00E0
    .dw $0400, $0000
Pan25_Plane226:
    .db $04
    .dw $00E1
    .dw $0001, $FFEF
Pan25_Plane227:
    .db $03
    .dw $00E2
    .dw $0400, $0000
Pan25_Plane228:
    .db $04
    .dw $00E0
    .dw $0001, $FFEF
Pan25_Plane229:
    .db $03
    .dw $00DB
    .dw $0001, $FFEF
Pan25_Plane230:
    .db $01
    .dw $0003, $FFEF, $FFDF
Pan25_Plane231:
    .db $00
    .dw $0007, $001C, $0006, $0001
Pan25_Plane232:
    .db $03
    .dw $00E7
    .dw $8000, $FFEF
Pan25_Plane233:
    .db $03
    .dw $00E8
    .dw $4000, $FFF7
Pan25_Plane234:
    .db $00
    .dw $0007, $0007, $0009, $0002
Pan25_Plane235:
    .db $00
    .dw $0007, $3000, $4000, $8000
Pan25_Plane236:
    .db $03
    .dw $005D
    .dw $00C0, $403F, $803F
Pan25_Plane237:
    .db $03
    .dw $00EC
    .dw $0100, $303F
Pan25_Plane238:
    .db $03
    .dw $00ED
    .dw $0200, $783F
Pan25_Plane239:
    .db $03
    .dw $00EE
    .dw $0400, $F83F
Pan25_Plane240:
    .db $03
    .dw $00EF
    .dw $0800, $783F
Pan25_Plane241:
    .db $03
    .dw $00F0
    .dw $1000, $703F
Pan25_Plane242:
    .db $03
    .dw $00F1
    .dw $2000, $003F
Pan25_Plane243:
    .db $03
    .dw $00F2
    .dw $4000, $003F
Pan25_Plane244:
    .db $03
    .dw $00F3
    .dw $8000, $003F
Pan25_Plane245:
    .db $03
    .dw $00D3
    .dw $000A, $FFFE, $FFFD
Pan25_Plane246:
    .db $05
    .dw $00F5
    .dw $0200, $FFFF
Pan25_Plane247:
    .db $03
    .dw $00F5
    .dw $0400, $FFFF
Pan25_Plane248:
    .db $03
    .dw $00F6
    .dw $0400, $FFFF
Pan25_Plane249:
    .db $03
    .dw $00F7
    .dw $0800, $FFFF
Pan25_Plane250:
    .db $03
    .dw $00F8
    .dw $0800, $FFFF
Pan25_Plane251:
    .db $03
    .dw $00F9
    .dw $1000, $FFFF
Pan25_Plane252:
    .db $03
    .dw $00FA
    .dw $1000, $FFFF
Pan25_Plane253:
    .db $03
    .dw $00FC
    .dw $2000, $FFFF
Pan25_Plane254:
    .db $03
    .dw $00FD
    .dw $4000, $FFFF
Pan25_Plane255:
    .db $03
    .dw $00FE
    .dw $8000, $FFFF
Pan25_Plane256:
    .db $03
    .dw $00FF
    .dw $0001, $1300
Pan25_Plane257:
    .db $03
    .dw $0100
    .dw $0002, $1300
Pan25_Plane258:
    .db $03
    .dw $00E9
    .dw $2001, $0018, $FFF7
Pan25_Plane259:
    .db $01
    .dw $E000, $FFFE, $FFFE, $FFFE
Pan25_Plane260:
    .db $03
    .dw $0103
    .dw $0001, $1040
Pan25_Plane261:
    .db $03
    .dw $0104
    .dw $0002, $1040
Pan25_Plane262:
    .db $03
    .dw $0105
    .dw $0004, $1040
Pan25_Plane263:
    .db $04
    .dw $0105
    .dw $0001, $1040
Pan25_Plane264:
    .db $04
    .dw $0104
    .dw $0001, $1040
Pan25_Plane265:
    .db $04
    .dw $0103
    .dw $0001, $1040
Pan25_Plane266:
    .db $01
    .dw $0007, $02A0, $0400, $0440
Pan25_Plane267:
    .db $03
    .dw $010A
    .dw $0008, $0600
Pan25_Plane268:
    .db $01
    .dw $0007, $0001, $0000, $FFBE
Pan25_Plane269:
    .db $03
    .dw $010C
    .dw $0002, $FFBE
Pan25_Plane270:
    .db $04
    .dw $010D
    .dw $0001, $0001
Pan25_Plane271:
    .db $05
    .dw $010E
    .dw $0001, $FF9D
Pan25_Plane272:
    .db $03
    .dw $010F
    .dw $4000, $0000
Pan25_Plane273:
    .db $03
    .dw $0110
    .dw $2000, $0000
Pan25_Plane274:
    .db $03
    .dw $0111
    .dw $1000, $0000
Pan25_Plane275:
    .db $03
    .dw $0112
    .dw $0800, $0000
Pan25_Plane276:
    .db $03
    .dw $0113
    .dw $0400, $0000
Pan25_Plane277:
    .db $04
    .dw $0114
    .dw $0001, $FFDD
Pan25_Plane278:
    .db $03
    .dw $0115
    .dw $0400, $0000
Pan25_Plane279:
    .db $04
    .dw $0113
    .dw $0001, $FFDD
Pan25_Plane280:
    .db $04
    .dw $0112
    .dw $0001, $FFDD
Pan25_Plane281:
    .db $04
    .dw $0111
    .dw $0001, $FFDD
Pan25_Plane282:
    .db $04
    .dw $0110
    .dw $0001, $FFDD
Pan25_Plane283:
    .db $03
    .dw $010E
    .dw $0002, $FF9D
Pan25_Plane284:
    .db $04
    .dw $010F
    .dw $0001, $FFDD
Pan25_Plane285:
    .db $03
    .dw $010D
    .dw $0001, $FF9D
Pan25_Plane286:
    .db $00
    .dw $000F, $2C80, $2C00, $2C00, $2D80
Pan25_Plane287:
    .db $03
    .dw $011E
    .dw $0010, $2D80
Pan25_Plane288:
    .db $03
    .dw $011F
    .dw $0020, $2D00
Pan25_Plane289:
    .db $03
    .dw $0120
    .dw $0040, $2D00
Pan25_Plane290:
    .db $03
    .dw $0121
    .dw $0080, $2C00
Pan25_Plane291:
    .db $03
    .dw $0122
    .dw $0100, $2800
Pan25_Plane292:
    .db $03
    .dw $0123
    .dw $0200, $2B00
Pan25_Plane293:
    .db $03
    .dw $0124
    .dw $0400, $2B00
Pan25_Plane294:
    .db $03
    .dw $0125
    .dw $0800, $2A00
Pan25_Plane295:
    .db $03
    .dw $0126
    .dw $1000, $2A00
Pan25_Plane296:
    .db $03
    .dw $0127
    .dw $2000, $2800
Pan25_Plane297:
    .db $03
    .dw $0128
    .dw $4000, $2800
Pan25_Plane298:
    .db $03
    .dw $0129
    .dw $8000, $2A00
Pan25_Plane299:
    .db $00
    .dw $001D, $0100, $0200, $0200, $0200
Pan25_Plane300:
    .db $03
    .dw $00E9
    .dw $3800, $FFFB, $FFFB, $FFF7
Pan25_Plane301:
    .db $03
    .dw $012C
    .dw $0400, $FFFD
Pan25_Plane302:
    .db $03
    .dw $012D
    .dw $0200, $FFFD
Pan25_Plane303:
    .db $03
    .dw $012E
    .dw $0100, $FFFE
Pan25_Plane304:
    .db $03
    .dw $012F
    .dw $0080, $FFFE
Pan25_Plane305:
    .db $03
    .dw $0130
    .dw $0040, $FFFF
Pan25_Plane306:
    .db $03
    .dw $0131
    .dw $0020, $FFFF
Pan25_Plane307:
    .db $03
    .dw $0132
    .dw $0011, $0018, $FFFF
Pan25_Plane308:
    .db $03
    .dw $012C
    .dw $0806, $000E, $0003, $0000
Pan25_Plane309:
    .db $03
    .dw $012C
    .dw $A800, $FFFD, $FFFB, $FFF7
Pan25_Plane310:
    .db $03
    .dw $0135
    .dw $0400, $FFFD
Pan25_Plane311:
    .db $03
    .dw $0136
    .dw $0200, $FFFE
Pan25_Plane312:
    .db $03
    .dw $0137
    .dw $0100, $FFFE
Pan25_Plane313:
    .db $03
    .dw $0138
    .dw $0080, $FFFF
Pan25_Plane314:
    .db $03
    .dw $0139
    .dw $0040, $FFFF
Pan25_Plane315:
    .db $03
    .dw $013A
    .dw $0020, $FFFF
Pan25_Plane316:
    .db $03
    .dw $013B
    .dw $0011, $0018, $FFFF
Pan25_Plane317:
    .db $01
    .dw $00C3, $FFDF, $FFDF, $BFFF, $7FFF
Pan25_Plane318:
    .db $03
    .dw $013D
    .dw $0100, $CFFF
Pan25_Plane319:
    .db $03
    .dw $013E
    .dw $0200, $8FFF
Pan25_Plane320:
    .db $03
    .dw $013F
    .dw $0400, $57FF
Pan25_Plane321:
    .db $03
    .dw $0140
    .dw $0800, $AFFF
Pan25_Plane322:
    .db $03
    .dw $0141
    .dw $1000, $9FFF
Pan25_Plane323:
    .db $03
    .dw $0142
    .dw $8000, $7FFF
Pan25_Plane324:
    .db $00
    .dw $001F, $0040, $00C0, $0080, $0280, $0100
Pan25_Plane325:
    .db $03
    .dw $0144
    .dw $0020, $0100
Pan25_Plane326:
    .db $03
    .dw $0144
    .dw $000C, $0180, $0380
Pan25_Plane327:
    .db $03
    .dw $0146
    .dw $0020, $0100
Pan25_Plane328:
    .db $03
    .dw $0146
    .dw $00E2, $03C0, $0300, $0200, $0200
Pan25_Plane329:
    .db $03
    .dw $0148
    .dw $0100, $0200
Pan25_Plane330:
    .db $03
    .dw $0149
    .dw $0200, $0400
Pan25_Plane331:
    .db $03
    .dw $0132
    .dw $001E, $000E, $0003, $FFFF, $FFFF
Pan25_Plane332:
    .db $03
    .dw $014B
    .dw $0004, $FFFF
Pan25_Plane333:
    .db $03
    .dw $014C
    .dw $0002, $FFFF
Pan25_Plane334:
    .db $03
    .dw $014D
    .dw $0001, $FFFF
Pan25_Plane335:
    .db $04
    .dw $014E
    .dw $0001, $001C
Pan25_Plane336:
    .db $03
    .dw $014F
    .dw $0002, $000E
Pan25_Plane337:
    .db $03
    .dw $0150
    .dw $0004, $0003
Pan25_Plane338:
    .db $03
    .dw $0103
    .dw $000F, $DFC0, $DF40, $DF40, $DEC0
Pan25_Plane339:
    .db $03
    .dw $0152
    .dw $0010, $DEC0
Pan25_Plane340:
    .db $03
    .dw $0153
    .dw $0020, $DB80
Pan25_Plane341:
    .db $03
    .dw $0154
    .dw $0040, $DB80
Pan25_Plane342:
    .db $03
    .dw $0155
    .dw $0080, $DA80
Pan25_Plane343:
    .db $03
    .dw $0156
    .dw $0100, $DE80
Pan25_Plane344:
    .db $03
    .dw $0157
    .dw $0200, $DD80
Pan25_Plane345:
    .db $03
    .dw $0158
    .dw $0400, $DD80
Pan25_Plane346:
    .db $03
    .dw $0159
    .dw $0800, $DF00
Pan25_Plane347:
    .db $03
    .dw $015A
    .dw $1000, $DF00
Pan25_Plane348:
    .db $03
    .dw $015B
    .dw $2000, $DD00
Pan25_Plane349:
    .db $03
    .dw $015C
    .dw $4000, $DD00
Pan25_Plane350:
    .db $03
    .dw $015D
    .dw $8000, $DF00
Pan25_Plane351:
    .db $03
    .dw $0155
    .dw $2000, $FFFF
Pan25_Plane352:
    .db $03
    .dw $0154
    .dw $2000, $FFFF
Pan25_Plane353:
    .db $03
    .dw $0153
    .dw $2000, $FFFF
Pan25_Plane354:
    .db $03
    .dw $0152
    .dw $2000, $FFFF
Pan25_Plane355:
    .db $01
    .dw $001F, $02E0, $04C0, $05C0, $0780, $0580
Pan25_Plane356:
    .db $03
    .dw $0163
    .dw $0020, $0500
Pan25_Plane357:
    .db $03
    .dw $0164
    .dw $0040, $0500
Pan25_Plane358:
    .db $03
    .dw $012B
    .dw $006E, $0300, $0300, $0300, $0200, $0200
Pan25_Plane359:
    .db $03
    .dw $0166
    .dw $0200, $0400
Pan25_Plane360:
    .db $05
    .dw $0016
    .dw $3E00, $3FFF, $1FFC, $9FE0, $C008, $7FE0
Pan25_Plane361:
    .db $04
    .dw $0165
    .dw $003F, $03A0, $0400, $0740, $0700, $0680, $0400
Pan25_Plane362:
    .db $03
    .dw $0169
    .dw $0100, $0400
Pan25_Plane363:
    .db $03
    .dw $016A
    .dw $0200, $0200
Pan25_Plane364:
    .db $03
    .dw $016B
    .dw $0400, $0400
Pan25_Plane365:
    .db $03
    .dw $016C
    .dw $0800, $0000
Pan25_Plane366:
    .db $03
    .dw $016D
    .dw $1000, $0000
Pan25_Plane367:
    .db $03
    .dw $016E
    .dw $2000, $0000
Pan25_Plane368:
    .db $03
    .dw $016F
    .dw $4000, $0000
Pan25_Plane369:
    .db $03
    .dw $0170
    .dw $8000, $0000
Pan25_Plane370:
    .db $00
    .dw $00FF, $FFE0, $FFE0, $FFC0, $FFC0, $FFC0, $FFC0, $3FC0
    .dw $0FC0
Pan25_Plane371:
    .db $03
    .dw $0172
    .dw $0100, $07C0
Pan25_Plane372:
    .db $03
    .dw $0173
    .dw $0200, $3BC0
Pan25_Plane373:
    .db $03
    .dw $0174
    .dw $0400, $7BC0
Pan25_Plane374:
    .db $03
    .dw $0175
    .dw $0800, $3BC0
Pan25_Plane375:
    .db $03
    .dw $0176
    .dw $1000, $17C0
Pan25_Plane376:
    .db $03
    .dw $0177
    .dw $2000, $8FC0
Pan25_Plane377:
    .db $03
    .dw $0178
    .dw $4000, $FFC0
Pan25_Plane378:
    .db $03
    .dw $0179
    .dw $8000, $7FC0
Pan25_Plane379:
    .db $01
    .dw $FFC0, $BFFF, $BFFF, $BFFF, $BFFF, $BFFF, $3FFF, $3FFF
    .dw $3FFF, $3FFF, $3FFF
Pan25_Plane380:
    .db $00
    .dw $FF98, $2000, $4000, $0040, $0080, $4100, $0200, $8020
    .dw $A070, $A43C, $1E0F, $0003
Pan25_Plane381:
    .db $03
    .dw $017C
    .dw $0001, $0038
Pan25_Plane382:
    .db $00
    .dw $FFA8, $0001, $0002, $0001, $0001, $0002, $0007, $000F
    .dw $001B, $0036, $00E4, $0078
Pan25_Plane383:
    .db $01
    .dw $FFE0, $DFFF, $DFFF, $DFFF, $DFFF, $DFFF, $DFFF, $DFFF
    .dw $DFFF, $DFFF, $DFFF, $DFFF
Pan25_Plane384:
    .db $03
    .dw $0039
    .dw $D5FC, $007F, $007F, $007F, $007F, $007F, $00FF, $007E
    .dw $0004, $8000, $C000, $3400
Pan25_Plane385:
    .db $03
    .dw $0180
    .dw $F1C3, $007F, $007F, $00FF, $007F, $003F, $0003, $0003
    .dw $8003, $E003
Pan25_Plane386:
    .db $03
    .dw $0181
    .dw $FD80, $00FF, $007F, $0003, $0007, $0004, $0004, $0004
    .dw $C004
Pan25_Plane387:
    .db $05
    .dw $017F
    .dw $FE0F, $DFFF, $DFFF, $DFFF, $DFFF, $1FFF, $DFF8, $5FC3
    .dw $2016, $8018, $FFF0, $FFE0
Pan25_Plane388:
    .db $01
    .dw $FFF8, $FFFE, $FFFC, $FFFC, $FFC0, $F800, $E220, $8420
    .dw $0800, $0800, $0800, $0840, $0840, $0000
Pan25_Plane389:
    .db $00
    .dw $FE3F, $0140, $04B0, $C040, $8020, $0020, $0020, $2040
    .dw $00F0, $11D8, $418E, $40C3, $0070, $009C
Pan25_Plane390:
    .db $00
    .dw $9EFF, $BF00, $0F0C, $171A, $0104, $021A, $000D, $0002
    .dw $0002, $0040, $0060, $00C0, $0080, $0100
Pan25_Plane391:
    .db $03
    .dw $0186
    .dw $0C00, $0062, $00C2
Pan25_Plane392:
    .db $00
    .dw $FF8F, $3F60, $0F40, $0748, $0004, $0020, $0071, $0030
    .dw $0090, $0021, $0043, $01C0, $0180, $0180
Pan25_Plane393:
    .db $03
    .dw $0188
    .dw $03C0, $0001, $0021, $0073, $0032
Pan25_Plane394:
    .db $01
    .dw $AFEF, $FEFE, $FDFF, $FFBF, $FEDF, $FF6F, $FFF7, $FFBB
    .dw $FFFD, $FFDF, $FFFE, $FFEF, $FFF7, $FFFB
Pan25_Plane395:
    .db $03
    .dw $003C
    .dw $7FFC, $8000, $8000, $0001, $0001, $0003, $0006, $0006
    .dw $000D, $0019, $0013, $0026, $000C, $0018
Pan25_Plane396:
    .db $03
    .dw $018B
    .dw $FF54, $8001, $0003, $0007, $000E, $001D, $0018, $0030
    .dw $0024, $0049, $001A, $0004
Pan25_Plane397:
    .db $00
    .dw $7FFE, $8000, $C000, $6000, $B000, $B800, $5C00, $DC00
    .dw $A800, $E000, $C000, $C000, $E000, $6000, $6000
Pan25_Plane398:
    .db $03
    .dw $018D
    .dw $EFF8, $E000, $7000, $7800, $BC00, $BC00, $DC00, $D800
    .dw $E000, $E000, $E000, $E000, $E000
Pan25_Plane399:
    .db $03
    .dw $018E
    .dw $03F0, $F000, $F800, $FC00, $FC00, $FC00, $F800
Pan25_Plane400:
    .db $03
    .dw $00F4
    .dw $1FFF, $6787, $4F0F, $DE1F, $9C1F, $BC1F, $381F, $701F
    .dw $601F, $C01F, $801F, $801F, $001F, $001F
Pan25_Plane401:
    .db $05
    .dw $00F4
    .dw $8FFF, $1B4F, $B69F, $2D1F, $7E1F, $581F, $F41F, $A81F
    .dw $D01F, $E01F, $C01F, $003F, $803F, $007F
Pan25_Plane402:
    .db $04
    .dw $0191
    .dw $A7FF, $E4AB, $4957, $D28F, $810F, $A60F, $080F, $541F
    .dw $281F, $101F, $201F, $C03F, $001F, $007F
Pan25_Plane403:
    .db $01
    .dw $FFF9, $FFFD, $FFFC, $FFF8, $FFF4, $FF40, $E820, $A400
    .dw $8880, $01A0, $43A0, $C380, $C380, $C300, $C340
Pan25_Plane404:
    .db $01
    .dw $FFFA, $FFFD, $7FFF, $7FFE, $7FCE, $3EFC, $1FF0, $7D10
    .dw $FA90, $F5B0, $5790, $D7E0, $D7A0, $D720, $DF60
Pan25_Plane405:
    .db $02
    .dw $EE0F, $710F, $9CC7, $2717, $138F, $0CE2, $0339, $00CC
    .dw $0020, $0004, $0003, $0002, $0002, $0003, $0001, $0001
Pan25_Plane406:
    .db $03
    .dw $0195
    .dw $8000, $FFDD
Pan25_Plane407:
    .db $03
    .dw $0196
    .dw $4000, $FFCF
Pan25_Plane408:
    .db $03
    .dw $0197
    .dw $2000, $FFEB
Pan25_Plane409:
    .db $03
    .dw $0198
    .dw $1000, $FFEB
Pan25_Plane410:
    .db $03
    .dw $0199
    .dw $0800, $FFE7
Pan25_Plane411:
    .db $03
    .dw $019A
    .dw $0400, $FFF7
Pan25_Plane412:
    .db $03
    .dw $019B
    .dw $0200, $FFF7
Pan25_Plane413:
    .db $03
    .dw $019C
    .dw $0100, $FFEF
Pan25_Plane414:
    .db $03
    .dw $019D
    .dw $0080, $FFEF
Pan25_Plane415:
    .db $03
    .dw $019E
    .dw $0040, $7FEF
Pan25_Plane416:
    .db $03
    .dw $019F
    .dw $0020, $7FDF
Pan25_Plane417:
    .db $03
    .dw $01A0
    .dw $0010, $BFDF
Pan25_Plane418:
    .db $03
    .dw $01A1
    .dw $0008, $BFDF
Pan25_Plane419:
    .db $03
    .dw $01A2
    .dw $0004, $DFDF
Pan25_Plane420:
    .db $03
    .dw $01A3
    .dw $0003, $0E0C, $DFDF
Pan25_Plane421:
    .db $03
    .dw $01A4
    .dw $0001, $EF9F
Pan25_Plane422:
    .db $04
    .dw $01A5
    .dw $0001, $080C
Pan25_Plane423:
    .db $04
    .dw $01A4
    .dw $0003, $E80F, $710F
Pan25_Plane424:
    .db $03
    .dw $01A7
    .dw $0004, $9CC7
Pan25_Plane425:
    .db $03
    .dw $01A8
    .dw $0008, $4717
Pan25_Plane426:
    .db $03
    .dw $01A9
    .dw $0010, $138F
Pan25_Plane427:
    .db $03
    .dw $01AA
    .dw $0020, $0CE2
Pan25_Plane428:
    .db $03
    .dw $01AB
    .dw $0040, $0339
Pan25_Plane429:
    .db $03
    .dw $01AC
    .dw $0080, $00CC
Pan25_Plane430:
    .db $03
    .dw $01AD
    .dw $0100, $0020
Pan25_Plane431:
    .db $03
    .dw $01AE
    .dw $0200, $000C
Pan25_Plane432:
    .db $03
    .dw $01AF
    .dw $0400, $0003
Pan25_Plane433:
    .db $03
    .dw $01B0
    .dw $0800, $0002
Pan25_Plane434:
    .db $03
    .dw $01B1
    .dw $1000, $0002
Pan25_Plane435:
    .db $03
.define Pan25Parent435 $01B2
    .db <Pan25Parent435
.ends

.bank 76 slot 0
.org $0000
.section "M23_036000_1FCB" force
M23_36000:
    ldx $BD8C
    txa
    ina
    cmp $BD8A
    bne M23_3600B
    inx
M23_3600B:
    cpx #$1B
    beq M23_36015
    cpx #$1C
    beq M23_36015
    clc
    rts
M23_36015:
    txa
    ina
    cmp $BD8E
    bne M23_3601E
    sec
    rts
M23_3601E:
    cmp $81B9
    beq M23_36029
    sta $81B9
    stz $81BA
M23_36029:
    cpx #$1C
    beq M23_36035
    lda $BB20,x
    sec
    sbc #$10
    bra M23_3603B
M23_36035:
    lda $BB20,x
    sec
    sbc #$12
M23_3603B:
    sta $81BD
    lda $BB68,x
    sbc #$00
    cmp $BD89
    bcc M23_36052
    bne M23_360BD
    lda $BD88
    cmp $81BD
    bcc M23_360BD
M23_36052:
    jmp $9FA8
    st0 #$00
    cpx #$1B
    bne M23_36077
    lda $81DE,y
    sta $81B3
    lda $8206,y
    sta $81B4
    lda $822E,y
    sta.w $0002
    lda $8256,y
    sta.w $0003
    ldx #$28
    bra M23_36091
M23_36077:
    lda $8282,y
    sta $81B3
    lda $82AE,y
    sta $81B4
    lda $82DA,y
    sta.w $0002
    lda $8306,y
    sta.w $0003
    ldx #$2C
M23_36091:
    st0 #$02
    phx
    phy
    tma #$40
    pha
    lda #$86
    tam #$40
    jsr $816F
    tia $DA00,$0002,$0080
    pla
    tam #$40
    ply
    plx
    iny
    sty $81BA
    stx $81BB
    cpy $81BB
    bne M23_360BD
    lda $81B9
    sta $BD8E
M23_360BD:
    sec
    rts
    tii $270D,$81BE,$000E
    tii $81CC,$270D,$000E
    jsr $810F
    tia $81CC,$0404,$000E
    inc $81BC
    lda $BD8A
    cmp #$1C
    bne M23_360E5
    lda #$11
    bra M23_360E7
M23_360E5:
    lda #$11
M23_360E7:
    sta $502C
    rts
    lda $81BC
    beq M23_3610E
    stz $81BC
    tii $81BE,$270D,$000E
    jsr $810F
    tia $270D,$0404,$000E
    lda #$40
    sta $AAC4
    lda #$0E
    sta $AAC6
M23_3610E:
    rts
    lda #$61
    sta $0402
    lda #$01
    sta $0403
    rts
    st0 #$01
    st1 #$C3
    stx.w $0003
    st0 #$02
    clx
    lda.w $0002
    beq M23_36137
    lda.w $0003
    cmp #$10
    bne M23_36134
    ldx #$02
    bra M23_36137
M23_36134:
    asl
    ina
    tax
M23_36137:
    lda $BD8A
    cmp #$1C
    bne M23_36143
    lda $81DA,x
    bra M23_36146
M23_36143:
    lda $827E,x
M23_36146:
    sta $AAC6
    stz $AAC4
    rts
    tma #$40
    pha
    lda #$85
    tam #$40
    lda $C33D
    cmp #$01
    bne M23_3616B
    lda.w $0000
    cmp #$04
    bne M23_3616B
    sta $C33C
    inc $C33D
    jsr $C1E1
M23_3616B:
    pla
    tam #$40
    rts
    clx
    cly
M23_36171:
    jsr $81B2
    cmp #$80
    bcs M23_3618A
    ina
    sta $81B7
M23_3617C:
    jsr $81B2
    sta $DA00,y
    iny
    dec $81B7
    bne M23_3617C
    bra M23_361AD
M23_3618A:
    and #$7F
    clc
    adc #$03
    sta $81B7
    jsr $81B2
    sta $81B8
    phx
    tya
    sec
    sbc $81B8
    tax
M23_3619F:
    lda $DA00,x
    sta $DA00,y
    inx
    iny
    dec $81B7
    bne M23_3619F
    plx
M23_361AD:
    cpy #$80
    bcc M23_36171
    rts
    lda $FFFF,x
    inx
    rts
    .dsb 21, 0
Pan28Palette6:
    .dw $0000, $0005, $000B, $0020, $0095, $01FB, $01FF
Pan28PageTargets:
    .db $4E, $4B, $4A, $46
Pan28CellLo:
    .db <(PanCell00 - PanCell00 + $8332), <(PanCell01 - PanCell00 + $8332), <(PanCell02 - PanCell00 + $8332), <(PanCell03 - PanCell00 + $8332)
    .db <(PanCell04 - PanCell00 + $8332), <(PanCell05 - PanCell00 + $8332), <(PanCell06 - PanCell00 + $8332), <(PanCell07 - PanCell00 + $8332)
    .db <(PanCell08 - PanCell00 + $8332), <(PanCell09 - PanCell00 + $8332), <(PanCell10 - PanCell00 + $8332), <(PanCell11 - PanCell00 + $8332)
    .db <(PanCell12 - PanCell00 + $8332), <(PanCell13 - PanCell00 + $8332), <(PanCell14 - PanCell00 + $8332), <(PanCell15 - PanCell00 + $8332)
    .db <(PanCell16 - PanCell00 + $8332), <(PanCell17 - PanCell00 + $8332), <(PanCell18 - PanCell00 + $8332), <(PanCell19 - PanCell00 + $8332)
    .db <(PanCell20 - PanCell00 + $8332), <(PanCell21 - PanCell00 + $8332), <(PanCell22 - PanCell00 + $8332), <(PanCell23 - PanCell00 + $8332)
    .db <(PanCell24 - PanCell00 + $8332), <(PanCell25 - PanCell00 + $8332), <(PanCell26 - PanCell00 + $8332), <(PanCell27 - PanCell00 + $8332)
    .db <(PanCell24 - PanCell00 + $8332), <(PanCell25 - PanCell00 + $8332), <(PanCell28 - PanCell00 + $8332), <(PanCell27 - PanCell00 + $8332)
    .db <(PanCell24 - PanCell00 + $8332), <(PanCell25 - PanCell00 + $8332), <(PanCell29 - PanCell00 + $8332), <(PanCell27 - PanCell00 + $8332)
    .db <(PanCell24 - PanCell00 + $8332), <(PanCell25 - PanCell00 + $8332), <(PanCell30 - PanCell00 + $8332), <(PanCell27 - PanCell00 + $8332)
Pan28CellHi:
    .db >(PanCell00 - PanCell00 + $8332), >(PanCell01 - PanCell00 + $8332), >(PanCell02 - PanCell00 + $8332), >(PanCell03 - PanCell00 + $8332)
    .db >(PanCell04 - PanCell00 + $8332), >(PanCell05 - PanCell00 + $8332), >(PanCell06 - PanCell00 + $8332), >(PanCell07 - PanCell00 + $8332)
    .db >(PanCell08 - PanCell00 + $8332), >(PanCell09 - PanCell00 + $8332), >(PanCell10 - PanCell00 + $8332), >(PanCell11 - PanCell00 + $8332)
    .db >(PanCell12 - PanCell00 + $8332), >(PanCell13 - PanCell00 + $8332), >(PanCell14 - PanCell00 + $8332), >(PanCell15 - PanCell00 + $8332)
    .db >(PanCell16 - PanCell00 + $8332), >(PanCell17 - PanCell00 + $8332), >(PanCell18 - PanCell00 + $8332), >(PanCell19 - PanCell00 + $8332)
    .db >(PanCell20 - PanCell00 + $8332), >(PanCell21 - PanCell00 + $8332), >(PanCell22 - PanCell00 + $8332), >(PanCell23 - PanCell00 + $8332)
    .db >(PanCell24 - PanCell00 + $8332), >(PanCell25 - PanCell00 + $8332), >(PanCell26 - PanCell00 + $8332), >(PanCell27 - PanCell00 + $8332)
    .db >(PanCell24 - PanCell00 + $8332), >(PanCell25 - PanCell00 + $8332), >(PanCell28 - PanCell00 + $8332), >(PanCell27 - PanCell00 + $8332)
    .db >(PanCell24 - PanCell00 + $8332), >(PanCell25 - PanCell00 + $8332), >(PanCell29 - PanCell00 + $8332), >(PanCell27 - PanCell00 + $8332)
    .db >(PanCell24 - PanCell00 + $8332), >(PanCell25 - PanCell00 + $8332), >(PanCell30 - PanCell00 + $8332), >(PanCell27 - PanCell00 + $8332)
Pan28DestinationLo:
    .db $80, $C0, $80, $C0
    .db $00, $40, $80, $C0
    .db $80, $C0, $00, $40
    .db $80, $C0, $00, $40
    .db $80, $C0, $80, $00
    .db $40, $00, $00, $80
    .db $00, $40, $80, $C0
    .db $00, $40, $80, $C0
    .db $00, $40, $80, $C0
    .db $00, $40, $80, $C0
Pan28DestinationHi:
    .db $7D, $7D, $7B, $7B
    .db $7B, $7B, $79, $79
    .db $77, $77, $77, $77
    .db $76, $76, $75, $75
    .db $74, $74, $7F, $7F
    .db $7E, $79, $76, $75
    .db $4E, $4E, $4E, $4E
    .db $4B, $4B, $4B, $4B
    .db $4A, $4A, $4A, $4A
    .db $46, $46, $46, $46
Pan29PageTargets:
    .db $4E, $4B, $4A, $46
Pan29CellLo:
    .db <(PanCell31 - PanCell00 + $8332), <(PanCell32 - PanCell00 + $8332), <(PanCell33 - PanCell00 + $8332), <(PanCell34 - PanCell00 + $8332)
    .db <(PanCell35 - PanCell00 + $8332), <(PanCell36 - PanCell00 + $8332), <(PanCell37 - PanCell00 + $8332), <(PanCell38 - PanCell00 + $8332)
    .db <(PanCell39 - PanCell00 + $8332), <(PanCell40 - PanCell00 + $8332), <(PanCell41 - PanCell00 + $8332), <(PanCell42 - PanCell00 + $8332)
    .db <(PanCell43 - PanCell00 + $8332), <(PanCell44 - PanCell00 + $8332), <(PanCell45 - PanCell00 + $8332), <(PanCell46 - PanCell00 + $8332)
    .db <(PanCell47 - PanCell00 + $8332), <(PanCell48 - PanCell00 + $8332), <(PanCell49 - PanCell00 + $8332), <(PanCell50 - PanCell00 + $8332)
    .db <(PanCell51 - PanCell00 + $8332), <(PanCell52 - PanCell00 + $8332), <(PanCell53 - PanCell00 + $8332), <(PanCell54 - PanCell00 + $8332)
    .db <(PanCell55 - PanCell00 + $8332), <(PanCell56 - PanCell00 + $8332), <(PanCell57 - PanCell00 + $8332), <(PanCell05 - PanCell00 + $8332)
    .db <(PanCell58 - PanCell00 + $8332), <(PanCell59 - PanCell00 + $8332), <(PanCell60 - PanCell00 + $8332), <(PanCell27 - PanCell00 + $8332)
    .db <(PanCell58 - PanCell00 + $8332), <(PanCell61 - PanCell00 + $8332), <(PanCell62 - PanCell00 + $8332), <(PanCell27 - PanCell00 + $8332)
    .db <(PanCell58 - PanCell00 + $8332), <(PanCell63 - PanCell00 + $8332), <(PanCell64 - PanCell00 + $8332), <(PanCell27 - PanCell00 + $8332)
    .db <(PanCell58 - PanCell00 + $8332), <(PanCell65 - PanCell00 + $8332), <(PanCell66 - PanCell00 + $8332), <(PanCell27 - PanCell00 + $8332)
Pan29CellHi:
    .db >(PanCell31 - PanCell00 + $8332), >(PanCell32 - PanCell00 + $8332), >(PanCell33 - PanCell00 + $8332), >(PanCell34 - PanCell00 + $8332)
    .db >(PanCell35 - PanCell00 + $8332), >(PanCell36 - PanCell00 + $8332), >(PanCell37 - PanCell00 + $8332), >(PanCell38 - PanCell00 + $8332)
    .db >(PanCell39 - PanCell00 + $8332), >(PanCell40 - PanCell00 + $8332), >(PanCell41 - PanCell00 + $8332), >(PanCell42 - PanCell00 + $8332)
    .db >(PanCell43 - PanCell00 + $8332), >(PanCell44 - PanCell00 + $8332), >(PanCell45 - PanCell00 + $8332), >(PanCell46 - PanCell00 + $8332)
    .db >(PanCell47 - PanCell00 + $8332), >(PanCell48 - PanCell00 + $8332), >(PanCell49 - PanCell00 + $8332), >(PanCell50 - PanCell00 + $8332)
    .db >(PanCell51 - PanCell00 + $8332), >(PanCell52 - PanCell00 + $8332), >(PanCell53 - PanCell00 + $8332), >(PanCell54 - PanCell00 + $8332)
    .db >(PanCell55 - PanCell00 + $8332), >(PanCell56 - PanCell00 + $8332), >(PanCell57 - PanCell00 + $8332), >(PanCell05 - PanCell00 + $8332)
    .db >(PanCell58 - PanCell00 + $8332), >(PanCell59 - PanCell00 + $8332), >(PanCell60 - PanCell00 + $8332), >(PanCell27 - PanCell00 + $8332)
    .db >(PanCell58 - PanCell00 + $8332), >(PanCell61 - PanCell00 + $8332), >(PanCell62 - PanCell00 + $8332), >(PanCell27 - PanCell00 + $8332)
    .db >(PanCell58 - PanCell00 + $8332), >(PanCell63 - PanCell00 + $8332), >(PanCell64 - PanCell00 + $8332), >(PanCell27 - PanCell00 + $8332)
    .db >(PanCell58 - PanCell00 + $8332), >(PanCell65 - PanCell00 + $8332), >(PanCell66 - PanCell00 + $8332), >(PanCell27 - PanCell00 + $8332)
Pan29DestinationLo:
    .db $80, $C0, $80, $C0
    .db $00, $40, $80, $C0
    .db $80, $C0, $00, $40
    .db $80, $C0, $00, $40
    .db $80, $C0, $00, $40
    .db $80, $C0, $80, $00
    .db $40, $00, $00, $80
    .db $00, $40, $80, $C0
    .db $00, $40, $80, $C0
    .db $00, $40, $80, $C0
    .db $00, $40, $80, $C0
Pan29DestinationHi:
    .db $7D, $7D, $7B, $7B
    .db $7B, $7B, $79, $79
    .db $77, $77, $77, $77
    .db $76, $76, $75, $75
    .db $74, $74, $72, $72
    .db $71, $71, $7F, $7F
    .db $7E, $79, $76, $75
    .db $4E, $4E, $4E, $4E
    .db $4B, $4B, $4B, $4B
    .db $4A, $4A, $4A, $4A
    .db $46, $46, $46, $46
PanCell00:
    .db 1 - 1
    .db $00
    PanMatch 17, 1
    .db 1 - 1
    .db $03
    PanMatch 4, 2
    PanMatch 3, 8
    .db 1 - 1
    .db $01
    PanMatch 4, 8
    PanMatch 18, 31
    PanMatch 4, 26
    PanMatch 10, 10
    PanMatch 65, 32
PanCell01:
    .db 1 - 1
    .db $00
    PanMatch 17, 1
    .db 3 - 1
    .db $CF, $FF, $DF
    PanMatch 4, 2
    .db 8 - 1
    .db $F9, $DF, $FD, $FF, $FF, $FF, $DF, $00
    PanMatch 19, 1
    .db 12 - 1
    .db $87, $FC, $88, $20, $88, $20, $87, $50, $80, $88, $9F, $04
    PanMatch 64, 32
PanCell02:
    .db 10 - 1
    .db $01, $00, $19, $00, $39, $00, $11, $00, $10, $00
    PanMatch 8, 1
    .db 7 - 1
    .db $0F, $F8, $0F, $FC, $0F, $FC, $0E
    PanMatch 4, 2
    .db 4 - 1
    .db $FE, $0E, $FE, $00
    PanMatch 19, 1
    .db 4 - 1
    .db $07, $F0, $04, $08
    PanMatch 3, 2
    .db 5 - 1
    .db $F0, $04, $00, $04, $FC
    PanMatch 64, 32
PanCell03:
    .db 20 - 1
    .db $18, $0D, $08, $3C, $04, $04, $06, $04, $42, $04, $01, $06, $01, $02, $80, $06
    .db $00, $00, $9C, $FF
    PanMatch 5, 2
    .db 4 - 1
    .db $07, $9C, $07, $BE
    PanMatch 3, 2
    .db 1 - 1
    .db $00
    PanMatch 19, 1
    .db 4 - 1
    .db $08, $F2, $08, $02
    PanMatch 6, 2
    .db 2 - 1
    .db $14, $03
    PanMatch 64, 32
PanCell04:
    .db 1 - 1
    .db $00
    PanMatch 17, 1
    .db 2 - 1
    .db $F7, $7F
    PanMatch 3, 2
    .db 10 - 1
    .db $FF, $77, $F0, $77, $F0, $F7, $F8, $F7, $F8, $00
    PanMatch 19, 1
    .db 4 - 1
    .db $E2, $27, $22, $20
    PanMatch 6, 2
    .db 2 - 1
    .db $43, $30
    PanMatch 64, 32
PanCell05:
    .db 1 - 1
    .db $00
    PanMatch 28, 1
    .db 1 - 1
    .db $80
    PanMatch 3, 2
    PanMatch 95, 1
PanCell06:
    .db 3 - 1
    .db $03, $00, $01
    PanMatch 9, 2
    PanMatch 116, 1
PanCell07:
    .db 3 - 1
    .db $FF, $FF, $DC
    PanMatch 3, 2
    .db 1 - 1
    .db $DF
    PanMatch 5, 2
    .db 1 - 1
    .db $00
    PanMatch 21, 1
    .db 7 - 1
    .db $88, $FF, $88, $80, $88, $80, $8F
    PanMatch 3, 30
    PanMatch 84, 32
PanCell08:
    .db 8 - 1
    .db $FF, $FF, $FF, $03, $F1, $01, $FF, $FD
    PanMatch 3, 8
    .db 53 - 1
    .db $FD, $E4, $07, $C4, $8A, $C0, $4E, $81, $34, $81, $3D, $02, $29, $05, $32, $0B
    .db $52, $16, $64, $2C, $CC, $23, $00, $A0, $00, $88, $00, $80, $00, $FF, $F8, $00
    .db $02, $06, $00, $2C, $05, $09, $01, $40, $0B, $02, $02, $85, $16, $0A, $0D, $14
    .db $2C, $29, $1A, $53, $30
    PanMatch 4, 32
    .db 1 - 1
    .db $8E
    PanMatch 6, 32
    .db 26 - 1
    .db $00, $19, $00, $33, $01, $37, $01, $7E, $03, $7E, $02, $FC, $06, $F8, $0D, $F1
    .db $0D, $E3, $1B, $C7, $33, $2B, $00, $A8, $00, $86
    PanMatch 7, 32
    .db 20 - 1
    .db $FB, $03, $DB, $02, $FE, $06, $BF, $04, $FD, $0D, $7A, $09, $F4, $12, $E9, $13
    .db $D3, $25, $A7, $4F
PanCell09:
    .db 2 - 1
    .db $FF, $DF
    PanMatch 3, 2
    PanMatch 5, 1
    .db 12 - 1
    .db $01, $F8, $01, $78, $03, $B0, $03, $E0, $03, $60, $03, $C0
    PanMatch 3, 2
    .db 3 - 1
    .db $80, $03, $00
    PanMatch 4, 2
    .db 24 - 1
    .db $E0, $83, $0E, $80, $00, $00, $FD, $1F, $00, $80, $FF, $07, $FF, $97, $FF, $4F
    .db $FF, $3F, $FF, $9F, $FF, $7F, $FF, $BF
    PanMatch 3, 4
    PanMatch 5, 1
    .db 4 - 1
    .db $E0, $A3, $00, $A0
    PanMatch 7, 32
    .db 5 - 1
    .db $0F, $FF, $8F, $FF, $1F
    PanMatch 3, 2
    .db 1 - 1
    .db $3F
    PanMatch 3, 2
    PanMatch 3, 30
    PanMatch 6, 1
    .db 4 - 1
    .db $E6, $B3, $0E, $B0
    PanMatch 7, 32
    .db 3 - 1
    .db $2F, $FF, $5F
    PanMatch 3, 60
    .db 1 - 1
    .db $BF
    PanMatch 5, 30
    PanMatch 9, 1
PanCell10:
    .db 1 - 1
    .db $FF
    PanMatch 3, 1
    .db 1 - 1
    .db $FD
    PanMatch 3, 2
    .db 9 - 1
    .db $FE, $FF, $8F, $FF, $C6, $FF, $E1, $FF, $F0
    PanMatch 3, 2
    .db 2 - 1
    .db $F9, $FF
    PanMatch 10, 1
    .db 21 - 1
    .db $83, $FF, $03, $08, $11, $08, $C9, $FF, $14, $00, $4A, $FD, $A4, $FE, $53, $FF
    .db $A1, $FF, $DB, $FF, $E6
    PanMatch 3, 36
    .db 1 - 1
    .db $F8
    PanMatch 3, 2
    .db 1 - 1
    .db $FC
    PanMatch 3, 54
    .db 21 - 1
    .db $9C, $FF, $1C, $08, $1E, $08, $CE, $FF, $17, $00, $7B, $FE, $3C, $FF, $9F, $FF
    .db $CF, $FF, $EF, $FF, $F6
    PanMatch 5, 28
    .db 1 - 1
    .db $FA
    PanMatch 5, 86
    .db 23 - 1
    .db $80, $FF, $00, $08, $00, $08, $C0, $FF, $00, $00, $30, $FF, $98, $FF, $CC, $FF
    .db $EE, $FF, $F4, $FF, $F1, $FF, $FB
    PanMatch 9, 32
PanCell11:
    .db 6 - 1
    .db $F7, $FF, $77, $FC, $F7, $FF
    PanMatch 4, 2
    .db 41 - 1
    .db $77, $F1, $10, $F0, $10, $F2, $10, $65, $10, $E9, $10, $D0, $10, $10, $10, $20
    .db $10, $00, $10, $80, $08, $80, $23, $08, $20, $C8, $23, $08, $A2, $7F, $23, $00
    .db $00, $C0, $00, $00, $00, $20, $00, $80, $00
    PanMatch 12, 1
    PanMatch 4, 32
    .db 1 - 1
    .db $28
    PanMatch 5, 32
    PanMatch 3, 28
    PanMatch 3, 34
    PanMatch 4, 32
    PanMatch 13, 1
    PanMatch 3, 32
    .db 1 - 1
    .db $08
    PanMatch 5, 32
    PanMatch 8, 17
    .db 1 - 1
    .db $40
    PanMatch 3, 38
    .db 1 - 1
    .db $80
    PanMatch 10, 64
PanCell12:
    .db 13 - 1
    .db $E3, $FF, $F7, $FF, $FF, $FF, $7F, $FF, $3E, $FF, $00, $FF, $00
    PanMatch 19, 1
    .db 10 - 1
    .db $41, $FE, $41, $02, $22, $FE, $1C, $00, $00, $FE
    PanMatch 3, 13
    PanMatch 83, 32
PanCell13:
    .db 13 - 1
    .db $E7, $F9, $E7, $F3, $C7, $FF, $87, $7F, $07, $7F, $07, $70, $00
    PanMatch 19, 1
    .db 10 - 1
    .db $42, $20, $82, $20, $02, $21, $02, $26, $02, $20
    PanMatch 3, 13
    PanMatch 83, 32
PanCell14:
    .db 33 - 1
    .db $01, $A8, $01, $B0, $01, $D8, $81, $EC, $42, $6E, $02, $E3, $EB, $C0, $30, $C7
    .db $01, $62, $1F, $76, $1F, $72, $1F, $7F, $00, $7F, $80, $77, $7F, $7B, $FF, $76
    .db $00
    PanMatch 19, 1
    .db 3 - 1
    .db $0F, $20, $00
    PanMatch 7, 2
    .db 2 - 1
    .db $1F, $20
    PanMatch 64, 32
PanCell15:
    .db 19 - 1
    .db $77, $34, $77, $19, $F7, $09, $F7, $00, $77, $01, $77, $0F, $F7, $FE, $F7, $FF
    .db $F7, $FC, $FF
    PanMatch 4, 1
    .db 5 - 1
    .db $FD, $FF, $1D, $FF, $1F
    PanMatch 4, 9
    .db 9 - 1
    .db $07, $00, $07, $00, $87, $00, $87, $01, $87
    PanMatch 3, 8
    PanMatch 6, 2
    .db 19 - 1
    .db $02, $00, $78, $F8, $84, $08, $78, $08, $00, $08, $FE, $01, $20, $FC, $78, $00
    .db $78, $00, $F8
    PanMatch 3, 2
    .db 1 - 1
    .db $78
    PanMatch 9, 2
    .db 1 - 1
    .db $00
    PanMatch 13, 32
    .db 4 - 1
    .db $80, $00, $80, $00
    PanMatch 13, 1
    PanMatch 15, 32
PanCell16:
    .db 11 - 1
    .db $FB, $5F, $FB, $DF, $ED, $DF, $F5, $FF, $FF, $7F, $FB
    PanMatch 3, 2
    .db 7 - 1
    .db $EF, $7F, $E7, $7F, $F7, $DF, $FF
    PanMatch 3, 1
    .db 5 - 1
    .db $FD, $DF, $1D, $DD, $3D
    PanMatch 3, 6
    .db 2 - 1
    .db $09, $00
    PanMatch 4, 2
    .db 3 - 1
    .db $11, $00, $13
    PanMatch 5, 2
    .db 1 - 1
    .db $07
    PanMatch 3, 2
    .db 23 - 1
    .db $06, $00, $E6, $83, $10, $84, $08, $A8, $8A, $AA, $8A, $A8, $12, $A4, $FA, $1F
    .db $FA, $9F, $EE, $9F, $F6, $BF, $FC
    PanMatch 5, 2
    .db 1 - 1
    .db $E8
    PanMatch 3, 2
    .db 3 - 1
    .db $08, $18, $E0
    PanMatch 3, 32
    .db 16 - 1
    .db $0A, $A8, $E8, $88, $C8, $88, $12, $84, $04, $A0, $04, $20, $10, $20, $08, $00
    PanMatch 6, 1
    .db 1 - 1
    .db $10
    PanMatch 3, 2
    .db 2 - 1
    .db $00, $20
    PanMatch 3, 32
    .db 9 - 1
    .db $A4, $4A, $88, $6A, $A9, $4A, $89, $10, $A4
PanCell17:
    .db 20 - 1
    .db $1F, $E0, $1F, $F0, $1F, $C0, $9F, $E0, $5F, $A1, $5F, $E3, $5F, $82, $5B, $46
    .db $7B, $CC, $FB, $FF
    PanMatch 4, 2
    PanMatch 8, 1
    .db 6 - 1
    .db $07, $E0, $07, $F0, $07, $C0
    PanMatch 3, 6
    .db 1 - 1
    .db $80
    PanMatch 3, 6
    .db 4 - 1
    .db $C0, $03, $00, $23
    PanMatch 3, 2
    .db 4 - 1
    .db $83, $FF, $83, $00
    PanMatch 3, 2
    .db 7 - 1
    .db $FF, $03, $80, $03, $80, $18, $10
    PanMatch 3, 2
    .db 1 - 1
    .db $20
    PanMatch 3, 2
    .db 1 - 1
    .db $40
    PanMatch 3, 2
    .db 11 - 1
    .db $00, $1C, $80, $3C, $80, $3C, $00, $9C, $FF, $9C, $00
    PanMatch 3, 2
    .db 7 - 1
    .db $FF, $1C, $80, $1C, $80, $20, $00
    PanMatch 14, 2
    PanMatch 4, 1
    .db 5 - 1
    .db $80, $FF, $80, $00, $80
    PanMatch 3, 6
    PanMatch 4, 5
PanCell18:
    .db 6 - 1
    .db $20, $2F, $00, $21, $00, $20
    PanMatch 12, 2
    .db 2 - 1
    .db $F7, $FF
    PanMatch 4, 2
    .db 5 - 1
    .db $77, $F0, $7F, $E0, $FF
    PanMatch 3, 1
    .db 2 - 1
    .db $00, $C0
    PanMatch 17, 2
    .db 14 - 1
    .db $00, $23, $7F, $22, $40, $23, $40, $20, $40, $27, $40, $20, $7F, $00
    PanMatch 17, 1
    PanMatch 7, 32
    .db 1 - 1
    .db $50
    PanMatch 6, 32
    PanMatch 18, 64
    PanMatch 14, 32
PanCell19:
    .db 6 - 1
    .db $00, $16, $00, $06, $00, $02
    PanMatch 3, 2
    .db 1 - 1
    .db $03
    PanMatch 3, 2
    .db 7 - 1
    .db $01, $00, $01, $80, $01, $BE, $FF
    PanMatch 4, 1
    .db 3 - 1
    .db $F7, $FF, $E3
    PanMatch 5, 2
    PanMatch 3, 26
    .db 3 - 1
    .db $04, $00, $00
    PanMatch 4, 26
    PanMatch 3, 10
    .db 2 - 1
    .db $00, $80
    PanMatch 3, 2
    .db 14 - 1
    .db $00, $00, $1C, $FE, $22, $00, $41, $FE, $41, $20, $41, $FF, $41, $00
    PanMatch 17, 1
    PanMatch 15, 32
    PanMatch 32, 1
PanCell20:
    .db 13 - 1
    .db $0E, $FE, $0E, $80, $0F, $80, $0F, $FC, $0F, $FC, $00, $FC, $00
    PanMatch 14, 1
    .db 7 - 1
    .db $C0, $00, $60, $00, $38, $04, $00
    PanMatch 4, 2
    .db 5 - 1
    .db $07, $00, $00, $F8, $00
    PanMatch 16, 1
    .db 1 - 1
    .db $40
    PanMatch 3, 4
    .db 1 - 1
    .db $C8
    PanMatch 11, 32
    PanMatch 18, 1
    .db 4 - 1
    .db $80, $00, $E0, $00
    PanMatch 31, 1
PanCell21:
    .db 16 - 1
    .db $FF, $07, $FF, $07, $F7, $FF, $F7, $FF, $E3, $FF, $80, $07, $00, $03, $00, $02
    PanMatch 3, 2
    .db 1 - 1
    .db $04
    PanMatch 3, 2
    .db 1 - 1
    .db $08
    PanMatch 3, 2
    .db 8 - 1
    .db $10, $01, $30, $01, $20, $14, $02, $22
    PanMatch 3, 2
    .db 2 - 1
    .db $41, $F2
    PanMatch 3, 24
    PanMatch 21, 1
    PanMatch 64, 32
PanCell22:
    .db 7 - 1
    .db $7F, $73, $9C, $71, $FC, $F0, $1F
    PanMatch 4, 2
    .db 3 - 1
    .db $70, $01, $00
    PanMatch 11, 1
    .db 10 - 1
    .db $40, $00, $E0, $00, $20, $00, $60, $00, $20, $08
    PanMatch 5, 2
    .db 2 - 1
    .db $0F, $20
    PanMatch 5, 22
    PanMatch 14, 34
    .db 1 - 1
    .db $C0
    PanMatch 3, 2
    PanMatch 42, 32
    PanMatch 21, 1
PanCell23:
    .db 3 - 1
    .db $00, $80, $00
    PanMatch 125, 1
PanCell24:
    .db 13 - 1
    .db $00, $01, $40, $00, $EC, $03, $81, $01, $00, $01, $60, $00, $DC
    PanMatch 5, 8
    .db 3 - 1
    .db $E0, $00, $D8
    PanMatch 3, 8
    .db 1 - 1
    .db $10
    PanMatch 3, 24
    .db 1 - 1
    .db $CC
    PanMatch 5, 8
    .db 5 - 1
    .db $90, $00, $BC, $03, $89
    PanMatch 3, 8
    .db 3 - 1
    .db $B0, $00, $B8
    PanMatch 5, 8
    .db 3 - 1
    .db $D0, $00, $B4
    PanMatch 5, 40
    .db 7 - 1
    .db $80, $00, $A8, $03, $81, $00, $00
    PanMatch 3, 32
    .db 3 - 1
    .db $AA, $03, $88
    PanMatch 3, 8
    .db 5 - 1
    .db $A0, $00, $A4, $03, $89
    PanMatch 3, 8
    .db 3 - 1
    .db $B0, $00, $A6
    PanMatch 5, 16
    .db 5 - 1
    .db $C0, $00, $FC, $03, $83
    PanMatch 3, 8
    .db 7 - 1
    .db $D0, $00, $F8, $03, $86, $00, $10
    PanMatch 3, 96
    .db 1 - 1
    .db $F2
    PanMatch 5, 8
    .db 3 - 1
    .db $70, $00, $C8
    PanMatch 3, 56
    .db 1 - 1
    .db $10
    PanMatch 3, 64
    .db 1 - 1
    .db $B0
    PanMatch 3, 40
PanCell25:
    .db 19 - 1
    .db $10, $01, $F0, $00, $AC, $03, $81, $00, $20, $01, $20, $00, $50, $00, $8F, $01
    .db $20, $01, $40
    PanMatch 7, 8
    .db 1 - 1
    .db $60
    PanMatch 7, 8
    .db 1 - 1
    .db $80
    PanMatch 7, 8
    .db 1 - 1
    .db $A0
    PanMatch 7, 8
    .db 1 - 1
    .db $C0
    PanMatch 7, 8
    .db 1 - 1
    .db $E0
    PanMatch 7, 8
    .db 2 - 1
    .db $00, $01
    PanMatch 3, 8
    PanMatch 3, 14
    .db 23 - 1
    .db $D0, $00, $62, $02, $87, $10, $F0, $00, $C0, $00, $64, $02, $88, $00, $F0, $00
    .db $B0, $00, $46, $02, $89, $00, $E0
    PanMatch 3, 16
    .db 1 - 1
    .db $60
    PanMatch 3, 16
    .db 1 - 1
    .db $E0
    PanMatch 3, 16
    .db 1 - 1
    .db $42
    PanMatch 5, 8
    .db 14 - 1
    .db $A0, $00, $40, $02, $89, $10, $D0, $00, $80, $00, $BC, $01, $87, $00
PanCell26:
    .db 21 - 1
    .db $E0, $00, $80, $00, $20, $02, $89, $11, $A0, $00, $C0, $00, $F0, $01, $87, $31
    .db $A0, $00, $A0, $00, $D0
    PanMatch 5, 8
    .db 7 - 1
    .db $90, $00, $B2, $01, $87, $30, $C0
    PanMatch 3, 16
    .db 9 - 1
    .db $0C, $02, $8A, $01, $C0, $00, $60, $00, $08
    PanMatch 3, 8
    .db 7 - 1
    .db $B0, $00, $B0, $00, $04, $02, $8A
    PanMatch 3, 6
    .db 3 - 1
    .db $70, $00, $02
    PanMatch 3, 8
    PanMatch 4, 56
    .db 1 - 1
    .db $00
    PanMatch 3, 8
    .db 1 - 1
    .db $90
    PanMatch 3, 10
    .db 3 - 1
    .db $9E, $01, $8A
    PanMatch 3, 78
    .db 3 - 1
    .db $D0, $00, $9C
    PanMatch 3, 8
    .db 3 - 1
    .db $00, $03, $00
    PanMatch 4, 1
    PanMatch 33, 8
PanCell27:
    .db 3 - 1
    .db $00, $03, $00
    PanMatch 5, 1
    PanMatch 120, 8
PanCell28:
    .db 21 - 1
    .db $E0, $00, $80, $00, $20, $02, $89, $11, $A0, $00, $C0, $00, $F0, $01, $87, $31
    .db $A0, $00, $A0, $00, $D0
    PanMatch 5, 8
    .db 13 - 1
    .db $90, $00, $B2, $01, $87, $30, $F0, $00, $B0, $00, $7E, $02, $8A
    PanMatch 3, 30
    .db 3 - 1
    .db $B0, $00, $7C
    PanMatch 5, 8
    .db 7 - 1
    .db $70, $00, $78, $02, $8A, $01, $B0
    PanMatch 3, 16
    .db 1 - 1
    .db $1E
    PanMatch 3, 16
    .db 1 - 1
    .db $B0
    PanMatch 3, 64
    .db 1 - 1
    .db $1C
    PanMatch 3, 8
    PanMatch 3, 54
    .db 6 - 1
    .db $00, $38, $02, $8A, $10, $90
    PanMatch 3, 10
    .db 1 - 1
    .db $18
    PanMatch 3, 32
    .db 1 - 1
    .db $90
    PanMatch 3, 24
    .db 1 - 1
    .db $12
    PanMatch 3, 24
    .db 1 - 1
    .db $80
    PanMatch 3, 16
    .db 1 - 1
    .db $10
    PanMatch 3, 8
    .db 3 - 1
    .db $00, $03, $00
    PanMatch 4, 1
    PanMatch 17, 8
PanCell29:
    .db 21 - 1
    .db $E0, $00, $80, $00, $20, $02, $89, $11, $A0, $00, $C0, $00, $F0, $01, $87, $31
    .db $A0, $00, $A0, $00, $D0
    PanMatch 5, 8
    .db 15 - 1
    .db $90, $00, $B2, $01, $87, $30, $F0, $00, $B0, $00, $E8, $01, $8A, $01, $B0
    PanMatch 3, 32
    .db 5 - 1
    .db $E2, $01, $8A, $10, $D0
    PanMatch 3, 24
    PanMatch 3, 16
    PanMatch 3, 14
    .db 3 - 1
    .db $90, $00, $E4
    PanMatch 4, 8
    PanMatch 3, 64
    .db 1 - 1
    .db $C6
    PanMatch 3, 8
    .db 1 - 1
    .db $D0
    PanMatch 3, 8
    .db 1 - 1
    .db $CA
    PanMatch 5, 16
    .db 3 - 1
    .db $70, $00, $C4
    PanMatch 3, 8
    PanMatch 4, 64
    .db 1 - 1
    .db $C0
    PanMatch 3, 8
    .db 1 - 1
    .db $80
    PanMatch 3, 64
    .db 1 - 1
    .db $A2
    PanMatch 3, 56
    .db 1 - 1
    .db $E0
    PanMatch 3, 16
    .db 5 - 1
    .db $0E, $02, $8A, $00, $E0
    PanMatch 3, 32
    .db 2 - 1
    .db $08, $02
    PanMatch 4, 16
    .db 3 - 1
    .db $60, $00, $00
    PanMatch 3, 8
PanCell30:
    .db 21 - 1
    .db $E0, $00, $80, $00, $20, $02, $89, $11, $A0, $00, $C0, $00, $F0, $01, $87, $31
    .db $A0, $00, $A0, $00, $D0
    PanMatch 5, 8
    .db 7 - 1
    .db $90, $00, $B2, $01, $87, $30, $F0
    PanMatch 3, 24
    .db 9 - 1
    .db $EC, $01, $8A, $00, $E0, $00, $D0, $00, $EE
    PanMatch 3, 8
    .db 5 - 1
    .db $C0, $00, $B0, $00, $B8
    PanMatch 4, 8
    PanMatch 3, 32
    .db 5 - 1
    .db $98, $01, $8A, $01, $90
    PanMatch 3, 8
    .db 1 - 1
    .db $C8
    PanMatch 3, 16
    .db 9 - 1
    .db $B0, $00, $60, $00, $B0, $01, $8A, $10, $B0
    PanMatch 3, 64
    .db 1 - 1
    .db $96
    PanMatch 3, 16
    .db 1 - 1
    .db $90
    PanMatch 3, 34
    .db 1 - 1
    .db $94
    PanMatch 3, 8
    .db 1 - 1
    .db $80
    PanMatch 4, 42
    PanMatch 3, 40
    .db 1 - 1
    .db $80
    PanMatch 3, 24
    .db 1 - 1
    .db $8C
    PanMatch 3, 16
    .db 3 - 1
    .db $00, $03, $00
    PanMatch 4, 1
    PanMatch 9, 8
PanCell31:
    .db 10 - 1
    .db $01, $00, $19, $00, $39, $00, $11, $00, $10, $00
    PanMatch 10, 1
    PanMatch 3, 13
    .db 3 - 1
    .db $10, $00, $20
    PanMatch 3, 2
    .db 2 - 1
    .db $40, $00
    PanMatch 97, 1
PanCell32:
    .db 19 - 1
    .db $18, $0D, $08, $3C, $04, $04, $06, $04, $42, $04, $01, $06, $01, $02, $80, $06
    .db $00, $00, $83
    PanMatch 13, 2
    PanMatch 20, 1
    .db 1 - 1
    .db $01
    PanMatch 10, 2
    PanMatch 65, 32
PanCell33:
    .db 41 - 1
    .db $77, $34, $77, $19, $F7, $09, $F7, $00, $77, $01, $77, $0F, $F7, $FE, $F7, $FF
    .db $F7, $FC, $F7, $DF, $F7, $DF, $7F, $DC, $DF, $DC, $BE, $DD, $8E, $DE, $9E, $DE
    .db $07, $00, $07, $00, $87, $00, $87, $01, $87
    PanMatch 3, 8
    PanMatch 6, 2
    .db 19 - 1
    .db $04, $00, $01, $88, $02, $88, $14, $88, $05, $88, $34, $88, $64, $0C, $78, $00
    .db $78, $00, $F8
    PanMatch 3, 2
    .db 1 - 1
    .db $78
    PanMatch 11, 2
    .db 5 - 1
    .db $79, $88, $72, $88, $54
    PanMatch 3, 32
    PanMatch 3, 2
    .db 5 - 1
    .db $0C, $80, $00, $80, $00
    PanMatch 15, 1
    PanMatch 5, 64
    .db 3 - 1
    .db $24, $88, $44
    PanMatch 3, 32
    .db 2 - 1
    .db $15, $0C
PanCell34:
    .db 11 - 1
    .db $FB, $5F, $FB, $DF, $ED, $DF, $F5, $FF, $FF, $7F, $FB
    PanMatch 3, 2
    .db 8 - 1
    .db $EF, $7F, $E7, $7F, $FF, $FF, $FF, $F7
    PanMatch 3, 4
    .db 3 - 1
    .db $7F, $FF, $3F
    PanMatch 3, 4
    .db 3 - 1
    .db $FF, $09, $00
    PanMatch 4, 2
    .db 3 - 1
    .db $11, $00, $13
    PanMatch 5, 2
    .db 1 - 1
    .db $07
    PanMatch 3, 2
    .db 23 - 1
    .db $00, $00, $7F, $C2, $48, $22, $49, $92, $48, $52, $48, $DE, $7F, $D2, $FA, $1F
    .db $FA, $9F, $EE, $9F, $F6, $BF, $FC
    PanMatch 5, 2
    .db 1 - 1
    .db $E8
    PanMatch 3, 2
    .db 2 - 1
    .db $00, $18
    PanMatch 7, 32
    .db 13 - 1
    .db $92, $48, $1E, $7F, $12, $04, $A0, $04, $20, $10, $20, $08, $00
    PanMatch 6, 1
    .db 1 - 1
    .db $10
    PanMatch 3, 2
    PanMatch 3, 64
    .db 1 - 1
    .db $CA
    PanMatch 3, 32
    .db 7 - 1
    .db $12, $48, $D2, $48, $9E, $7F, $12
PanCell35:
    .db 1 - 1
    .db $00
    PanMatch 17, 1
    .db 3 - 1
    .db $73, $3E, $77
    PanMatch 7, 2
    .db 1 - 1
    .db $7F
    PanMatch 3, 1
    .db 1 - 1
    .db $00
    PanMatch 19, 1
    .db 3 - 1
    .db $21, $14, $22
    PanMatch 5, 2
    .db 4 - 1
    .db $21, $14, $30, $2A
    PanMatch 64, 32
PanCell36:
    .db 2 - 1
    .db $04, $80
    PanMatch 4, 2
    .db 1 - 1
    .db $00
    PanMatch 11, 1
    .db 4 - 1
    .db $03, $F7, $03, $FF
    PanMatch 3, 2
    .db 1 - 1
    .db $3F
    PanMatch 5, 6
    .db 2 - 1
    .db $FF, $00
    PanMatch 19, 1
    .db 4 - 1
    .db $01, $E2, $01, $12
    PanMatch 4, 2
    PanMatch 3, 8
    .db 1 - 1
    .db $02
    PanMatch 64, 32
PanCell37:
    .db 2 - 1
    .db $83, $00
    PanMatch 5, 2
    .db 13 - 1
    .db $01, $03, $01, $80, $01, $00, $03, $00, $02, $00, $02, $FF, $85
    PanMatch 3, 2
    .db 11 - 1
    .db $89, $C1, $89, $C1, $91, $E3, $B1, $E3, $A1, $01, $00
    PanMatch 6, 2
    PanMatch 12, 1
    .db 3 - 1
    .db $9F, $00, $80
    PanMatch 7, 2
    .db 2 - 1
    .db $C1, $00
    PanMatch 64, 32
PanCell38:
    .db 7 - 1
    .db $E7, $87, $DF, $87, $FF, $FF, $FE
    PanMatch 3, 2
    .db 4 - 1
    .db $C6, $07, $01, $00
    PanMatch 4, 1
    .db 2 - 1
    .db $C0, $DD
    PanMatch 4, 2
    .db 5 - 1
    .db $FF, $DD, $FF, $FD, $FF
    PanMatch 3, 1
    .db 11 - 1
    .db $81, $02, $82, $02, $84, $02, $98, $FA, $80, $02, $00
    PanMatch 9, 1
    .db 2 - 1
    .db $80, $88
    PanMatch 4, 2
    .db 6 - 1
    .db $FF, $88, $00, $88, $FF, $0D
    PanMatch 64, 32
PanCell39:
    .db 83 - 1
    .db $3E, $9F, $7F, $9F, $7F, $1C, $F7, $1C, $E3, $1F, $E2, $1D, $E4, $07, $C4, $8A
    .db $C0, $4E, $FD, $3F, $FD, $3F, $FE, $3F, $1D, $F7, $9F, $DF, $9E, $EF, $BC, $EF
    .db $C4, $08, $84, $08, $82, $09, $01, $09, $10, $08, $07, $02, $06, $00, $2C, $05
    .db $09, $01, $00, $00, $CA, $1F, $09, $02, $0A, $0A, $08, $A2, $29, $15, $4B, $D5
    .db $05, $08, $04, $08, $02, $08, $09, $08, $1C, $08, $18, $00, $19, $00, $33, $01
    .db $37, $01, $02
    PanMatch 3, 32
    .db 7 - 1
    .db $08, $02, $E8, $0A, $69, $82, $6B
    PanMatch 3, 32
    .db 32 - 1
    .db $35, $08, $74, $08, $72, $08, $F9, $08, $EC, $09, $FD, $01, $FB, $03, $DB, $02
    .db $FE, $06, $03, $00, $C9, $1F, $0A, $02, $E8, $12, $69, $92, $4B, $05, $2B, $C5
PanCell40:
    .db 1 - 1
    .db $FF
    PanMatch 3, 1
    .db 3 - 1
    .db $7F, $FF, $3F
    PanMatch 3, 2
    .db 18 - 1
    .db $1F, $3F, $01, $78, $03, $B0, $03, $E0, $FF, $6F, $FF, $CF, $FF, $CF, $C7, $81
    .db $E7, $03
    PanMatch 4, 2
    .db 36 - 1
    .db $02, $D2, $3F, $92, $8F, $22, $D0, $C2, $CF, $0A, $E0, $40, $FF, $97, $FF, $4F
    .db $FF, $3F, $00, $90, $F2, $77, $82, $B0, $BA, $7E, $9A, $FC, $5A, $FD, $5A, $FD
    .db $02, $12, $3F, $12
    PanMatch 5, 32
    .db 17 - 1
    .db $02, $E0, $C8, $FF, $8F, $FF, $1F, $FF, $1F, $00, $30, $F2, $37, $82, $70, $BA
    .db $FE
    PanMatch 10, 32
    PanMatch 7, 64
    .db 7 - 1
    .db $A8, $FF, $5F, $FF, $9F, $FF, $BF
    PanMatch 3, 32
    .db 3 - 1
    .db $77, $82, $F0
    PanMatch 8, 32
PanCell41:
    .db 20 - 1
    .db $FF, $F9, $FF, $FB, $FF, $FF, $FF, $EF, $9F, $FF, $9F, $FF, $C6, $FF, $E1, $FF
    .db $F0, $FF, $F7, $FF
    PanMatch 12, 1
    .db 32 - 1
    .db $8A, $00, $8A, $E0, $0A, $81, $4A, $56, $4A, $90, $40, $3D, $A4, $FE, $53, $FF
    .db $A1, $FF, $88, $00, $A2, $7E, $A2, $02, $2B, $FA, $EA, $02, $2A, $7E, $2A, $04
    PanMatch 8, 32
    .db 5 - 1
    .db $6A, $90, $60, $3E, $3C
    PanMatch 3, 68
    .db 1 - 1
    .db $CF
    PanMatch 5, 32
    .db 1 - 1
    .db $AA
    PanMatch 15, 32
    .db 13 - 1
    .db $0A, $56, $2A, $90, $20, $3F, $98, $FF, $CC, $FF, $EE, $FF, $80
    PanMatch 13, 32
PanCell42:
    .db 34 - 1
    .db $20, $F1, $00, $F0, $30, $F0, $10, $D0, $10, $D1, $10, $F1, $10, $F0, $10, $F2
    .db $10, $65, $FF, $EF, $FF, $D7, $FF, $FF, $1F, $FF, $3F, $FF, $FD, $87, $F9, $FF
    .db $00, $C0
    PanMatch 11, 2
    .db 19 - 1
    .db $00, $00, $20, $00, $80, $00, $00, $7C, $02, $04, $02, $07, $FE, $08, $02, $10
    .db $02, $60, $02
    PanMatch 3, 18
    PanMatch 9, 2
    PanMatch 3, 34
    PanMatch 18, 32
    PanMatch 16, 1
    .db 5 - 1
    .db $40, $00, $C0, $7C, $82
    PanMatch 10, 32
PanCell43:
    .db 5 - 1
    .db $7F, $7F, $FF, $FF, $F1
    PanMatch 5, 2
    .db 2 - 1
    .db $71, $00
    PanMatch 20, 1
    .db 6 - 1
    .db $27, $2A, $20, $2A, $20, $49
    PanMatch 3, 2
    PanMatch 3, 12
    PanMatch 84, 32
PanCell44:
    .db 4 - 1
    .db $7F, $FF, $7F, $FF
    PanMatch 7, 1
    .db 7 - 1
    .db $F7, $FF, $E7, $FF, $CF, $FF, $9F
    PanMatch 3, 2
    .db 3 - 1
    .db $3F, $FF, $1F
    PanMatch 3, 4
    .db 1 - 1
    .db $7F
    PanMatch 3, 4
    .db 12 - 1
    .db $FF, $01, $FA, $01, $82, $01, $9E, $01, $82, $00, $82, $00
    PanMatch 21, 1
    PanMatch 64, 32
PanCell45:
    .db 1 - 1
    .db $FF
    PanMatch 31, 1
    .db 10 - 1
    .db $81, $00, $82, $00, $84, $00, $98, $FC, $80, $00
    PanMatch 22, 1
    PanMatch 64, 32
PanCell46:
    .db 1 - 1
    .db $FF
    PanMatch 31, 1
    .db 3 - 1
    .db $00, $08, $80
    PanMatch 5, 2
    .db 3 - 1
    .db $FF, $08, $00
    PanMatch 21, 1
    PanMatch 64, 32
PanCell47:
    .db 1 - 1
    .db $FF
    PanMatch 9, 1
    .db 33 - 1
    .db $1E, $FF, $35, $FF, $68, $FF, $77, $FF, $65, $FF, $48, $FF, $70, $FF, $01, $FF
    .db $02, $FE, $05, $FE, $0B, $FE, $08, $05, $88, $08, $88, $08, $48, $10, $08, $80
    .db $00
    PanMatch 21, 1
    PanMatch 64, 32
PanCell48:
    .db 20 - 1
    .db $FF, $F7, $FF, $EF, $7F, $DF, $7F, $BF, $FF, $7E, $FF, $D8, $FF, $B1, $FF, $E3
    .db $FF, $C7, $FF, $0F
    PanMatch 3, 2
    .db 4 - 1
    .db $1F, $FF, $7F, $FF
    PanMatch 5, 1
    .db 10 - 1
    .db $42, $01, $22, $02, $22, $02, $12, $04, $02, $00
    PanMatch 22, 1
    PanMatch 64, 32
PanCell49:
    .db 1 - 1
    .db $FF
    PanMatch 31, 1
    .db 10 - 1
    .db $E3, $04, $20, $08, $20, $10, $27, $60, $20, $00
    PanMatch 22, 1
    PanMatch 64, 32
PanCell50:
    .db 1 - 1
    .db $FF
    PanMatch 10, 1
    .db 3 - 1
    .db $E7, $FF, $F7
    PanMatch 7, 2
    .db 3 - 1
    .db $F3, $FF, $FB
    PanMatch 8, 2
    .db 10 - 1
    .db $00, $FE, $08, $20, $08, $20, $15, $FF, $22, $00
    PanMatch 22, 1
    PanMatch 64, 32
PanCell51:
    .db 1 - 1
    .db $FF
    PanMatch 31, 1
    .db 11 - 1
    .db $02, $04, $02, $84, $02, $84, $F2, $47, $02, $20, $00
    PanMatch 21, 1
    PanMatch 64, 32
PanCell52:
    .db 6 - 1
    .db $00, $80, $00, $00, $00, $78
    PanMatch 7, 2
    PanMatch 26, 1
    .db 1 - 1
    .db $30
    PanMatch 3, 2
    .db 1 - 1
    .db $00
    PanMatch 84, 32
PanCell53:
    .db 29 - 1
    .db $01, $A8, $01, $B0, $01, $D8, $81, $EC, $42, $6E, $02, $E3, $EB, $C0, $30, $C7
    .db $01, $62, $FF, $F7, $FF, $B7, $FF, $BF, $C1, $9F, $C1, $BF, $C3
    PanMatch 3, 2
    .db 1 - 1
    .db $00
    PanMatch 19, 1
    .db 3 - 1
    .db $9F, $02, $80
    PanMatch 6, 2
    .db 3 - 1
    .db $1E, $81, $02
    PanMatch 64, 32
PanCell54:
    .db 19 - 1
    .db $1F, $E0, $1F, $F0, $1F, $C0, $9F, $E0, $5F, $A1, $5F, $E3, $5F, $82, $5B, $46
    .db $7B, $CC, $FF
    PanMatch 6, 1
    .db 1 - 1
    .db $F8
    PanMatch 5, 2
    .db 7 - 1
    .db $F9, $07, $E0, $07, $F0, $07, $C0
    PanMatch 3, 6
    .db 1 - 1
    .db $80
    PanMatch 3, 6
    .db 21 - 1
    .db $C0, $03, $00, $23, $00, $00, $00, $CA, $27, $4A, $20, $4A, $E0, $4A, $20, $7A
    .db $20, $4A, $20, $18, $10
    PanMatch 3, 2
    .db 1 - 1
    .db $20
    PanMatch 3, 2
    .db 1 - 1
    .db $40
    PanMatch 3, 2
    .db 5 - 1
    .db $00, $1C, $80, $3C, $80
    PanMatch 14, 32
    .db 2 - 1
    .db $20, $00
    PanMatch 13, 2
    PanMatch 3, 62
    PanMatch 14, 32
PanCell55:
    .db 6 - 1
    .db $20, $2F, $00, $21, $00, $20
    PanMatch 19, 2
    .db 9 - 1
    .db $30, $40, $20, $40, $20, $60, $10, $00, $C0
    PanMatch 23, 2
    .db 1 - 1
    .db $E0
    PanMatch 4, 2
    PanMatch 3, 8
    PanMatch 24, 1
    .db 1 - 1
    .db $30
    PanMatch 4, 70
    PanMatch 3, 8
    PanMatch 24, 64
    .db 1 - 1
    .db $D0
    PanMatch 6, 70
PanCell56:
    .db 6 - 1
    .db $00, $16, $00, $06, $00, $02
    PanMatch 3, 2
    .db 1 - 1
    .db $03
    PanMatch 3, 2
    .db 4 - 1
    .db $01, $00, $01, $80
    PanMatch 4, 2
    .db 4 - 1
    .db $00, $80, $00, $C0
    PanMatch 3, 2
    .db 1 - 1
    .db $60
    PanMatch 3, 2
    PanMatch 3, 26
    .db 3 - 1
    .db $04, $00, $00
    PanMatch 4, 26
    PanMatch 3, 10
    .db 1 - 1
    .db $00
    PanMatch 3, 26
    PanMatch 4, 12
    .db 2 - 1
    .db $00, $40
    PanMatch 3, 2
    .db 3 - 1
    .db $80, $00, $20
    PanMatch 3, 6
    PanMatch 31, 1
    PanMatch 33, 64
PanCell57:
    .db 4 - 1
    .db $20, $00, $10, $00
    PanMatch 3, 1
    .db 4 - 1
    .db $04, $00, $06, $00
    PanMatch 7, 1
    .db 1 - 1
    .db $FF
    PanMatch 5, 1
    .db 2 - 1
    .db $07, $FE
    PanMatch 6, 2
    PanMatch 4, 32
    PanMatch 16, 1
    .db 4 - 1
    .db $F2, $A7, $02, $A4
    PanMatch 6, 2
    .db 2 - 1
    .db $03, $A4
    PanMatch 3, 15
    PanMatch 29, 32
    PanMatch 32, 64
PanCell58:
    .db 21 - 1
    .db $00, $01, $60, $00, $EC, $03, $81, $01, $00, $01, $90, $00, $DC, $03, $89, $01
    .db $10, $01, $50, $00, $D8
    PanMatch 3, 16
    .db 5 - 1
    .db $10, $01, $70, $00, $CC
    PanMatch 4, 8
    PanMatch 3, 24
    .db 1 - 1
    .db $BC
    PanMatch 5, 24
    .db 3 - 1
    .db $B0, $00, $B8
    PanMatch 3, 8
    .db 1 - 1
    .db $20
    PanMatch 3, 32
    .db 1 - 1
    .db $B4
    PanMatch 3, 24
    .db 1 - 1
    .db $20
    PanMatch 3, 32
    .db 1 - 1
    .db $A8
    PanMatch 4, 8
    PanMatch 3, 32
    .db 1 - 1
    .db $A4
    PanMatch 4, 8
    PanMatch 3, 32
    .db 1 - 1
    .db $90
    PanMatch 5, 8
    .db 3 - 1
    .db $D0, $00, $8C
    PanMatch 5, 80
    .db 7 - 1
    .db $80, $00, $FC, $03, $81, $00, $00
    PanMatch 3, 24
    .db 3 - 1
    .db $F8, $03, $88
    PanMatch 3, 8
    .db 5 - 1
    .db $C0, $00, $F2, $03, $83
    PanMatch 3, 8
    .db 7 - 1
    .db $D0, $00, $C8, $03, $87, $00, $10
    PanMatch 3, 8
    .db 1 - 1
    .db $B0
    PanMatch 3, 24
PanCell59:
    .db 31 - 1
    .db $10, $01, $E0, $00, $AC, $03, $81, $00, $E0, $00, $D0, $00, $62, $02, $87, $10
    .db $F0, $00, $C0, $00, $64, $02, $88, $00, $F0, $00, $B0, $00, $46, $02, $89
    PanMatch 3, 24
    .db 3 - 1
    .db $C0, $00, $60
    PanMatch 3, 16
    .db 1 - 1
    .db $E0
    PanMatch 3, 16
    .db 1 - 1
    .db $42
    PanMatch 5, 8
    .db 13 - 1
    .db $A0, $00, $40, $02, $89, $10, $D0, $00, $80, $00, $BC, $01, $87
    PanMatch 3, 16
    .db 7 - 1
    .db $80, $00, $20, $02, $89, $11, $A0
    PanMatch 3, 40
    .db 5 - 1
    .db $F0, $01, $87, $31, $A0
    PanMatch 3, 32
    .db 1 - 1
    .db $D0
    PanMatch 5, 8
    .db 7 - 1
    .db $90, $00, $B2, $01, $87, $30, $C0
    PanMatch 3, 16
    .db 4 - 1
    .db $0C, $02, $8A, $01
    PanMatch 3, 70
    .db 2 - 1
    .db $00, $08
    PanMatch 3, 8
    .db 1 - 1
    .db $B0
    PanMatch 3, 72
    .db 3 - 1
    .db $04, $02, $8A
    PanMatch 3, 6
    .db 3 - 1
    .db $70, $00, $02
    PanMatch 3, 8
PanCell60:
    .db 21 - 1
    .db $A0, $00, $C0, $00, $00, $02, $8A, $00, $90, $00, $A0, $00, $9E, $01, $8A, $00
    .db $80, $00, $D0, $00, $9C
    PanMatch 3, 8
    .db 3 - 1
    .db $00, $03, $00
    PanMatch 4, 1
    PanMatch 97, 8
PanCell61:
    .db 31 - 1
    .db $10, $01, $E0, $00, $AC, $03, $81, $00, $E0, $00, $D0, $00, $62, $02, $87, $10
    .db $F0, $00, $C0, $00, $64, $02, $88, $00, $F0, $00, $B0, $00, $46, $02, $89
    PanMatch 3, 24
    .db 3 - 1
    .db $C0, $00, $60
    PanMatch 3, 16
    .db 1 - 1
    .db $E0
    PanMatch 3, 16
    .db 1 - 1
    .db $42
    PanMatch 5, 8
    .db 13 - 1
    .db $A0, $00, $40, $02, $89, $10, $D0, $00, $80, $00, $BC, $01, $87
    PanMatch 3, 16
    .db 7 - 1
    .db $80, $00, $20, $02, $89, $11, $A0
    PanMatch 3, 40
    .db 5 - 1
    .db $F0, $01, $87, $31, $A0
    PanMatch 3, 32
    .db 1 - 1
    .db $D0
    PanMatch 5, 8
    .db 6 - 1
    .db $90, $00, $B2, $01, $87, $30
    PanMatch 4, 72
    .db 3 - 1
    .db $7E, $02, $8A
    PanMatch 3, 30
    .db 3 - 1
    .db $B0, $00, $7C
    PanMatch 5, 8
    .db 7 - 1
    .db $70, $00, $78, $02, $8A, $01, $B0
    PanMatch 3, 16
    .db 1 - 1
    .db $1E
    PanMatch 3, 16
PanCell62:
    .db 17 - 1
    .db $B0, $00, $80, $00, $1C, $02, $8A, $00, $A0, $00, $D0, $00, $38, $02, $8A, $10
    .db $90
    PanMatch 3, 10
    .db 5 - 1
    .db $18, $02, $8A, $01, $90
    PanMatch 3, 24
    .db 1 - 1
    .db $12
    PanMatch 3, 24
    .db 1 - 1
    .db $80
    PanMatch 3, 16
    .db 1 - 1
    .db $10
    PanMatch 3, 8
    .db 3 - 1
    .db $00, $03, $00
    PanMatch 4, 1
    PanMatch 81, 8
PanCell63:
    .db 31 - 1
    .db $10, $01, $E0, $00, $AC, $03, $81, $00, $E0, $00, $D0, $00, $62, $02, $87, $10
    .db $F0, $00, $C0, $00, $64, $02, $88, $00, $F0, $00, $B0, $00, $46, $02, $89
    PanMatch 3, 24
    .db 3 - 1
    .db $C0, $00, $60
    PanMatch 3, 16
    .db 1 - 1
    .db $E0
    PanMatch 3, 16
    .db 1 - 1
    .db $42
    PanMatch 5, 8
    .db 13 - 1
    .db $A0, $00, $40, $02, $89, $10, $D0, $00, $80, $00, $BC, $01, $87
    PanMatch 3, 16
    .db 7 - 1
    .db $80, $00, $20, $02, $89, $11, $A0
    PanMatch 3, 40
    .db 5 - 1
    .db $F0, $01, $87, $31, $A0
    PanMatch 3, 32
    .db 1 - 1
    .db $D0
    PanMatch 5, 8
    .db 6 - 1
    .db $90, $00, $B2, $01, $87, $30
    PanMatch 4, 72
    .db 5 - 1
    .db $E8, $01, $8A, $01, $B0
    PanMatch 3, 32
    .db 3 - 1
    .db $E2, $01, $8A
    PanMatch 3, 56
    .db 1 - 1
    .db $90
    PanMatch 4, 16
    PanMatch 3, 14
    .db 3 - 1
    .db $90, $00, $E4
    PanMatch 3, 8
PanCell64:
    .db 9 - 1
    .db $C0, $00, $80, $00, $C6, $01, $8A, $00, $D0
    PanMatch 3, 8
    .db 1 - 1
    .db $CA
    PanMatch 3, 8
    .db 5 - 1
    .db $C0, $00, $70, $00, $C4
    PanMatch 3, 8
    .db 5 - 1
    .db $A0, $00, $90, $00, $C0
    PanMatch 3, 8
    .db 9 - 1
    .db $80, $00, $B0, $00, $A2, $01, $8A, $10, $E0
    PanMatch 3, 16
    .db 5 - 1
    .db $0E, $02, $8A, $00, $E0
    PanMatch 3, 32
    .db 2 - 1
    .db $08, $02
    PanMatch 4, 16
    .db 3 - 1
    .db $60, $00, $00
    PanMatch 3, 8
    .db 3 - 1
    .db $00, $03, $00
    PanMatch 5, 1
    PanMatch 56, 8
PanCell65:
    .db 31 - 1
    .db $10, $01, $E0, $00, $AC, $03, $81, $00, $E0, $00, $D0, $00, $62, $02, $87, $10
    .db $F0, $00, $C0, $00, $64, $02, $88, $00, $F0, $00, $B0, $00, $46, $02, $89
    PanMatch 3, 24
    .db 3 - 1
    .db $C0, $00, $60
    PanMatch 3, 16
    .db 1 - 1
    .db $E0
    PanMatch 3, 16
    .db 1 - 1
    .db $42
    PanMatch 5, 8
    .db 13 - 1
    .db $A0, $00, $40, $02, $89, $10, $D0, $00, $80, $00, $BC, $01, $87
    PanMatch 3, 16
    .db 7 - 1
    .db $80, $00, $20, $02, $89, $11, $A0
    PanMatch 3, 40
    .db 5 - 1
    .db $F0, $01, $87, $31, $A0
    PanMatch 3, 32
    .db 1 - 1
    .db $D0
    PanMatch 5, 8
    .db 6 - 1
    .db $90, $00, $B2, $01, $87, $30
    PanMatch 4, 80
    .db 3 - 1
    .db $EC, $01, $8A
    PanMatch 5, 96
    .db 1 - 1
    .db $EE
    PanMatch 3, 8
    .db 1 - 1
    .db $C0
    PanMatch 3, 72
    .db 1 - 1
    .db $B8
    PanMatch 4, 8
    PanMatch 3, 32
    .db 4 - 1
    .db $98, $01, $8A, $01
PanCell66:
    .db 21 - 1
    .db $90, $00, $90, $00, $C8, $01, $8A, $00, $B0, $00, $60, $00, $B0, $01, $8A, $10
    .db $B0, $00, $A0, $00, $96
    PanMatch 3, 16
    .db 5 - 1
    .db $90, $00, $C0, $00, $94
    PanMatch 3, 8
    .db 1 - 1
    .db $80
    PanMatch 3, 8
    .db 5 - 1
    .db $90, $01, $8A, $01, $80
    PanMatch 3, 24
    .db 1 - 1
    .db $8C
    PanMatch 3, 16
    .db 3 - 1
    .db $00, $03, $00
    PanMatch 4, 1
    PanMatch 73, 8
PanMovingOffsets:
    ; Cues 25-26: plane pointers, low bytes then high bytes.
    .db <0, <13139, >0, >13139
    ; Tile pointers, low bytes then high bytes.
    .db <4079, <18407, >4079, >18407
    ; Mask pointers, low bytes then high bytes.
    .db <5579, <19987, >5579, >19987
    ; Sprite pointers, low bytes then high bytes.
    .db <6216, <20689, >6216, >20689
    ; Command pointers, low bytes then high bytes.
    .db <10213, <25340, >10213, >25340
    lda $BD8C
    sec
    sbc #$18
    cmp $98B9
    bne M23_373CD
    lda $98BA
    beq M23_373CD
    lda $BD8C
    ina
    sta $BD8E
M23_373CD:
    sec
    rts
    lda #$01
    sta $502C
    sta $98BB
    rts
    ldx $98BC
    lda $98B5,x
    sta $AAC4
    lda $98B7,x
    sta $AAC6
    rts
    stz $98BB
    lda #$40
    sta $AAC4
    lda #$0E
    sta $AAC6
    rts
    tii $BD88,$98C1,$0002
    rts
    tma #$40
    pha
    jsr $9457
M23_37404:
    lda ($96)
    bne M23_3740B
    jmp $944C
M23_3740B:
    lda $98C4
    cmp $98C2
    bcc M23_3741F
    bne M23_37404
    lda $98C3
    cmp $98C1
    bcc M23_3741F
    bne M23_37404
M23_3741F:
    jsr $9735
    jsr $9550
    jsr $951B
    bcc M23_37404
    lda $98B9
    bne M23_37443
M23_3742F:
    lda ($96)
    beq M23_3744C
    lda $98BB
    bne M23_3742F
    jsr $9821
    inc $98B9
    jsr $9457
    bra M23_37404
M23_37443:
    lda ($96)
    beq M23_3744C
    lda $98BB
    bne M23_37443
M23_3744C:
    jsr $9821
M23_3744F:
    lda ($96)
    bne M23_3744F
    pla
    tam #$40
    rts
    stz $98BA
    stz $9A51
    stz $9A52
    ldy $98B9
    ldx $93A2,y
    lda $93A4,y
    jsr $9D30
    jsr $9D7F
    sta $98BD
    jsr $9D7F
    sta $98BE
M23_37478:
    jsr $9966
    lda $9A51
    cmp $98BD
    bne M23_37478
    lda $9A52
    cmp $98BE
    bne M23_37478
    ldy $98B9
    ldx $93AA,y
    lda $93AC,y
    jsr $9D30
    jsr $9741
    lda #$6A
    tam #$40
    stz $D600
    tii $D600,$D601,$003F
    ldy $98B9
    ldx $93AE,y
    lda $93B0,y
    jsr $9D30
    jsr $9A78
    tii $9DBB,$98C7,$0002
    ldy $98B9
    ldx $93B2,y
    lda $93B4,y
    jsr $9D30
    jsr $9D7F
    sta $98CD
    jsr $9D7F
    sta $98CE
    tii $9DBB,$98C9,$0002
    lda $98CD
    asl
    sta $98CC
    cla
    rol
    tax
    clc
    lda $98C9
    adc $98CC
    sta $98CB
    txa
    adc $98CA
    sta $98CC
    clc
    lda $98CB
    adc $98CE
    tax
    lda $98CC
    adc #$00
    jsr $9D30
    jsr $9D7F
    sta $98BF
    jsr $9D7F
    sta $98C0
    tii $9DBB,$98C5,$0002
    ldx $98C5
    lda $98C6
    jsr $9D30
    jsr $9D7F
    cmp #$FF
    beq M23_3754E
    clc
    adc $98BF
    sta $98C3
    lda $98C0
    adc #$00
    sta $98C4
    jsr $9D7F
    sta $98CF
    and #$0F
    sta $98D0
    tii $9DBB,$98C5,$0002
    clc
    rts
M23_3754E:
    sec
    rts
    lda $98D0
    beq M23_37579
M23_37555:
    jsr $95E2
    clx
M23_37559:
    jsr $9D7F
    sta $98D2,x
    inx
    cpx #$04
    bne M23_37559
    tii $9DBB,$98C5,$0002
    jsr $95EB
    jsr $97A2
    jsr $970E
    dec $98D0
    bne M23_37555
M23_37579:
    tst #$10,$98CF
    beq M23_375AA
    jsr $95E2
    jsr $9D7F
    and #$01
    sta $98D1
    tii $9DBB,$98C5,$0002
    ldx $98C7
    lda $98C8
    jsr $9D30
    jsr $9AB1
    tii $9DBB,$98C7,$0002
    jsr $96EA
    nop
    nop
    nop
M23_375AA:
    tst #$20,$98CF
    beq M23_375E1
    jsr $95E2
    jsr $9D7F
    and #$01
    sta $98BC
    tii $9DBB,$98C5,$0002
    php
    sei
    jsr $4F68
    bcc M23_375E0
    ldx $98BC
    nop
    st0 #$13
    lda $98B5,x
    sta.w $0002
    lda $98B7,x
    sta.w $0003
    lda.b $33
    sta.w $0000
M23_375E0:
    plp
M23_375E1:
    rts
    ldx $98C5
    lda $98C6
    jmp $9D30
    lda $98D2
    and #$7F
    asl
    clc
    adc $98C9
    tax
    lda $98CA
    adc #$00
    jsr $9D30
    jsr $9D7F
    sta $98D6
    jsr $9D7F
    sta $98D7
    lda $98D2
    asl
    lda $98D3
    rol
    sta $98D8
    cla
    rol
    sta $98D9
    lda $98D4
    and #$0F
    sta $98E1
    lda $98D5
    and #$03
    asl
    asl
    asl
    asl
    sta $98E2
    lda $98D4
    lsr
    lsr
    lsr
    lsr
    ora $98E2
    clc
    adc #$B8
    sta $98E2
    lda $98D5
    lsr
    lsr
    beq M23_3765B
    clc
    adc $98CB
    tax
    lda $98CC
    adc #$00
    jsr $9D30
    jsr $9D7F
    sta $98E3
    jmp $9DDC
M23_3765B:
    tii $98D8,$98DA,$0002
    asl $98DA
    rol $98DB
    asl $98DA
    rol $98DB
    clc
    lda $98D8
    adc $98DA
    sta $98DA
    lda $98D9
    adc $98DB
    sta $98DB
    ldy $98B9
    clc
    lda $98DA
    adc $93A6,y
    tax
    lda $98DB
    adc $93A8,y
    jsr $9D30
    clx
M23_37696:
    jsr $9D7F
    sta $98DC,x
    inx
    cpx #$04
    bne M23_37696
    jsr $9D7F
    sta $98E0
    lda #$E6
    sta $96CC
    lda #$98
    sta $96CD
    cly
M23_376B2:
    ldx $98DC,y
    lda $98E0
    and #$03
    jsr $9A37
    lda $9A53
    sta $96CA
    lda $9A54
    sta $96CB
    tii $FFFF,$FFFF,$0020
    clc
    lda $96CC
    adc #$20
    sta $96CC
    bcc M23_376DE
    inc $96CD
M23_376DE:
    lsr $98E0
    lsr $98E0
    iny
    cpy #$04
    bne M23_376B2
    rts
    jsr $9735
    lda #$6A
    tam #$40
    ldx $98D1
    lda $98B5,x
    sta $98D6
    lda $98B7,x
    sta $98D7
    php
    sei
    jsr $9724
    tia $D200,$0002,$0200
    bra M23_3771D
    jsr $9735
    php
    sei
    jsr $9724
    tia $98E6,$0002,$0080
M23_3771D:
    lda.b $33
    sta.w $0000
    plp
    rts
    st0 #$00
    lda $98D6
    sta.w $0002
    lda $98D7
    sta.w $0003
    st0 #$02
    rts
    lda #$85
    tam #$40
M23_37739:
    lda $C33D
    cmp #$02
    bne M23_37739
    rts
    lda #$D8
    sta $978A
    stz $9789
M23_37749:
    clx
M23_3774A:
    jsr $9D7F
    bmi M23_3775D
    ina
    tay
M23_37751:
    jsr $9D7F
    sta $98E6,x
    inx
    dey
    bne M23_37751
    bra M23_3777E
M23_3775D:
    and #$7F
    clc
    adc #$03
    sta $98E4
    jsr $9D7F
    sta $98E5
    txa
    sec
    sbc $98E5
    tay
M23_37771:
    lda $98E6,y
    sta $98E6,x
    iny
    inx
    dec $98E4
    bne M23_37771
M23_3777E:
    cpx #$80
    bne M23_3774A
    lda #$6A
    tam #$40
    tii $98E6,$D800,$0080
    lda $9789
    eor #$80
    sta $9789
    bmi M23_37749
    inc $978A
    lda $978A
    cmp #$E0
    bcc M23_37749
    rts
    lda $98D7
    cmp #$60
    bcc M23_37820
    cmp #$68
    bcc M23_377D8
    cmp #$6F
    bne M23_377BB
    tst #$01,$98B9
    beq M23_37820
    lda #$07
    bra M23_377DA
M23_377BB:
    cmp #$71
    bcc M23_37820
    cmp #$74
    bcs M23_377CE
    ldx $98B9
    beq M23_37820
    and #$03
    adc #$02
    bra M23_377DA
M23_377CE:
    cmp #$78
    bcc M23_37820
    and #$07
    ora #$08
    bra M23_377DA
M23_377D8:
    and #$07
M23_377DA:
    asl
    asl
    sta $98B4
    lda $98D6
    lsr
    lsr
    lsr
    lsr
    lsr
    lsr
    ora $98B4
    tax
    lda #$6A
    tam #$40
    lda $D600,x
    bne M23_37820
    inc $D600,x
    jsr $9887
    sta $9817
    sty $9816
    php
    sei
    st0 #$01
    lda $98D6
    sta.w $0002
    lda $98D7
    sta.w $0003
    st0 #$02
    tai $0002,$FFFF,$0080
    lda.b $33
    sta.w $0000
    plp
M23_37820:
    rts
    jsr $9735
    clx
M23_37825:
    lda #$6A
    tam #$40
    lda $D600,x
    beq M23_37881
    stz $D600,x
    txa
    and #$03
    asl
    asl
    asl
    asl
    asl
    asl
    sta $98D6
    txa
    lsr
    lsr
    cmp #$08
    bcc M23_37848
    adc #$6F
    bra M23_37863
M23_37848:
    ldy $98B9
    beq M23_37861
    cmp #$07
    bne M23_37855
    lda #$6F
    bra M23_37863
M23_37855:
    cmp #$03
    bcc M23_37861
    cmp #$06
    bcs M23_37861
    adc #$6E
    bra M23_37863
M23_37861:
    ora #$60
M23_37863:
    sta $98D7
    jsr $9887
    sta $9876
    sty $9875
    php
    sei
    jsr $9724
    tia $FFFF,$0002,$0080
    lda.b $33
    sta.w $0000
    plp
M23_37881:
    inx
    cpx #$40
    bne M23_37825
    rts
    tst #$01,$98B9
    bne M23_37895
    cpx #$20
    bcs M23_37899
    lda #$6A
    bra M23_378A8
M23_37895:
    lda #$7C
    bra M23_378A8
M23_37899:
    lda #$69
    tam #$40
    cly
    txa
    lsr
    bcc M23_378A4
    ldy #$80
M23_378A4:
    lsr
    jmp $9BFE  ; Pan25BackupHigh, keep the second pair bit in carry
M23_378A8:
    tam #$40
    cly
    txa
    lsr
    bcc M23_378B1
    ldy #$80
M23_378B1:
    ora #$C0
    rts
movingBorrowIndex: .db 0

movingPageLow: .db $40,$00
movingPageHigh: .db $0E,$08
movingScene: .db 0
movingFirstReady: .db 0
movingActive: .db 0
movingPage: .db 0
movingPlaneTotal: .dw 0
movingEpochBase: .dw 0
movingField: .dw 0
movingNextField: .dw 0
movingCommandOffset: .dw 0
movingSatOffset: .dw 0
movingDestTable: .dw 0
movingColorTable: .dw 0
movingDestSize: .db 0
movingColorSize: .db 0
movingPacketFlags: .db 0
movingJobCount: .db 0
movingPacketPage: .db 0
movingTileCommand: .dsb 4,0
movingDestination: .dw 0
movingSeedId: .dw 0
movingSeedOffset: .dw 0
movingSeedPlanes: .dsb 4,0
movingSeedHigh: .db 0
movingOperandA: .db 0
movingOperandB: .db 0
movingOperandC: .db 0
movingMaskLength: .db 0
movingMaskDistance: .db 0
movingOutput128: .dsb 128,0
    tma #$40
    pha
    jsr $9D7F
    sta $9A55
    cmp #$02
    beq M23_37986
    bcs M23_37994
    clx
    cmp #$01
    bne M23_3797C
    lda #$FF
M23_3797C:
    sta $9A58,x
    inx
    cpx #$20
    bne M23_3797C
    bra M23_379E8
M23_37986:
    clx
M23_37987:
    jsr $9D7F
    sta $9A58,x
    inx
    cpx #$20
    bne M23_37987
    bra M23_37A0F
M23_37994:
    jsr $9D7F
    tax
    jsr $9D7F
    jsr $9A37
    ldx $9A53
    ldy $9A54
    lda $9A55
    cmp #$03
    beq M23_379DB
    cmp #$04
    beq M23_379C6
    inx
    inx
    stx $99B8
    sty $99B9
    tii $FFFF,$9A58,$001E
    stz $9A76
    stz $9A77
    bra M23_379E8
M23_379C6:
    stx $99D3
    sty $99D4
    stz $9A58
    stz $9A59
    tii $FFFF,$9A5A,$001E
    bra M23_379E8
M23_379DB:
    stx $99E2
    sty $99E3
    tii $FFFF,$9A58,$0020
M23_379E8:
    jsr $9D7F
    sta $9A56
    jsr $9D7F
    sta $9A57
    clx
M23_379F5:
    lsr $9A57
    ror $9A56
    bcc M23_37A09
    jsr $9D7F
    sta $9A58,x
    jsr $9D7F
    sta $9A59,x
M23_37A09:
    inx
    inx
    cpx #$20
    bne M23_379F5
M23_37A0F:
    ldx $9A51
    lda $9A52
    jsr $9A37
    lda $9A53
    sta $9A27
    lda $9A54
    sta $9A28
    tii $9A58,$FFFF,$0020
    inc $9A51
    bne M23_37A33
    inc $9A52
M23_37A33:
    pla
    tam #$40
    rts
    clc
    adc #$68
    tam #$40
    txa
    and #$07
    asl
    asl
    asl
    asl
    asl
    sta $9A53
    txa
    lsr
    lsr
    lsr
    ora #$C0
    sta $9A54
    rts
    .db $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00
    .db $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00
    .db $00, $00, $00, $00, $00, $00, $00
    jsr $9D7F
    sta $9C53
    jsr $9D7F
    sta $9C54
    clx
M23_37A85:
    jsr $9D7F
    sta $9C5D,x
    inx
    cpx $9C53
    bne M23_37A85
    clx
M23_37A92:
    jsr $9D7F
    sta $9CE7,x
    inx
    cpx #$23
    bne M23_37A92
    clx
M23_37A9E:
    jsr $9D7F
    sta $9D0A,x
    jsr $9D7F
    sta $9D1D,x
    inx
    cpx $9C54
    bne M23_37A9E
    rts
    jsr $9D7F
    sta $9C55
    jsr $9D7F
    sta $9C56
    sta $9C57
    lda #$10  ; leave two fixed edge sprites before the moving records
    sta $9C48
    lda #$D2
    sta $9C49
    jsr $9D7F
    pha
    and #$3F
    ina
    sta $9C58
    pla
    and #$40
    bne M23_37B31
    jsr $9D7F
    jsr $9C17
    lda $9C5B
    sta $9B0C
    lda $9C5C
    sta $9B0D
    lda #$6A
    tam #$40
    tii $9C48,$9B0E,$0002
    lda $9C58
    stz $9B11
    asl
    rol $9B11
    asl
    rol $9B11
    asl
    rol $9B11
    sta $9B10
    tii $FFFF,$FFFF,$FFFF
    clc
    lda $9C48
    adc $9B10
    sta $9C48
    lda $9C49
    adc $9B11
    sta $9C49
    sec
    lda $9C57
    sbc $9C58
    sta $9C57
    bra M23_37BA4
M23_37B31:
    jsr $9D7F
    tax
    lda $9C5D,x
    jsr $9C41
    txa
    and #$03
    tay
    txa
    lsr
    lsr
    tax
    lda $9CE7,x
M23_37B46:
    cpy #$00
    beq M23_37B4F
    lsr
    lsr
    dey
    bra M23_37B46
M23_37B4F:
    and #$03
    jsr $9C41
    jsr $9D7F
    jsr $9C41
    jsr $9D7F
    sta $9C59
    jsr $9D7F
    pha
    and #$60
    lsr
    lsr
    lsr
    lsr
    lsr
    jsr $9C41
    lda $9C59
    asl
    sta $9C59
    cla
    rol
    sta $9C5A
    lda $9C59
    jsr $9C41
    pla
    pha
    asl
    cla
    rol
    asl
    ora $9C5A
    jsr $9C41
    pla
    and #$1F
    tax
    lda $9D0A,x
    jsr $9C41
    lda $9D1D,x
    jsr $9C41
    dec $9C57
    dec $9C58
    bne M23_37B31
M23_37BA4:
    lda $9C57
    beq M23_37BAC
    jmp $9ACA
M23_37BAC:
    jsr $9735
    lda #$6A
    tam #$40
    ; Keep the delta dictionary in the original record order, before scrolling.
    tii $D210,$D400,$01F0
    ldx $9C56
    cly
PanBandPair:
    ; All pages contain at least 30 moving entries. Slots 0/1 are replaced below.
    clc
    lda $D200,y
    adc $9C55
    sta $D200,y
    lda $D201,y
    adc #$00
    and #$03
    sta $D201,y
    cpx #31
    bcc PanUnusedSlot
    clc
    lda $D300,y
    adc $9C55
    sta $D300,y
    lda $D301,y
    adc #$00
    and #$03
    bra PanStoreY
PanUnusedSlot:
    lda #$03
PanStoreY:
    sta $D301,y
    dex
    tya
    clc
    adc #$08
    tay
    bcc PanBandPair
    tii $9C07,$D200,$0010
    rts
; Plane 456 ends at $69:D91F. The next full page starts at $DA00.
; Pairs 38/44/46/54/60/62 use DA/DB/DC/DE/DF/DD. Never enter BIOS.
Pan25BackupHigh:
    adc #$D0
    cmp #$E0
    bcc Pan25BackupReady
    lda #$DD
Pan25BackupReady:
    rts
PanEdgeSprites:
    .dw 264,96,$03F8,$0181
    .dw 264,192,$03FC,$0181
    sta $9C5B
    stz $9C5C
    asl $9C5B
    rol $9C5C
    asl $9C5B
    rol $9C5C
    asl $9C5B
    rol $9C5C
    clc
    lda $9C5B
    adc #$00
    sta $9C5B
    lda $9C5C
    adc #$D4
    sta $9C5C
    rts
    pha
    lda #$6A
    tam #$40
    pla
    sta $FFFF
    inc $9C48
    bne M23_37C52
    inc $9C49
M23_37C52:
    rts

movingSatTableLength: .db 0
movingSatAttrLength: .db 0
movingSatDecodeBand: .db 0
movingSatRecordCount: .db 0
movingSatRemaining: .db 0
movingSatRunCount: .db 0
movingSatDecodePattern: .dw 0
movingSatWorkPointer: .dw 0
movingSatHeightLow: .dsb 138,0
movingSatHeightHigh: .dsb (138+3)/4,0
movingSatAttrLow: .dsb 19,0
movingSatAttrHigh: .dsb 19,0
    phy
    sta $9DBA
    stx $9DB9
    sta $9DBC
    stx $9DBB
    cly
M23_37D3E:
    lda $9DB9
    sec
    sbc $9DC3,y
    tax
    lda $9DBA
    sbc $9DC8,y
    bcc M23_37D57
    sta $9DBA
    stx $9DB9
    iny
    bra M23_37D3E
M23_37D57:
    sty $9DBD
    lda $9DB9
    clc
    adc $9DCD,y
    sta $9D84
    lda $9DBA
    adc $9DD2,y
    sta $9D85
    jsr $9D72
    ply
    rts
    lda $9DBE,y
    sta $9D80
    lda $9DD7,y
    sta $9D9B
    rts
    lda #$7A
    tam #$40
    lda $D235
    inc $9DBB
    bne M23_37D8E
    inc $9DBC
M23_37D8E:
    inc $9D84
    bne M23_37DB6
    pha
    inc $9D85
    lda $9D85
    cmp #$E0
    bne M23_37DB5
    inc $9DBD
    phy
    ldy $9DBD
    lda $9DCD,y
    sta $9D84
    lda $9DD2,y
    sta $9D85
    jsr $9D72
    ply
M23_37DB5:
    pla
M23_37DB6:
    ora #$00
    rts
    .db $00, $00, $00, $00, $00, $7A, $7C, $7D, $7E, $7F, $CB, $00, $00, $58, $00, $0D
    .db $20, $1E, $0B, $1C, $35, $00, $00, $A8, $00, $D2, $C0, $C0, $D4, $C4, $E0
    cpx #$DE
    cpx #$E0
    jsr $965B
    lda $98E2
    cmp #$B9
    bcc M23_37E05
    cmp #$E8
    bcs M23_37E05
    sec
    sbc #$C8
    bcc M23_37DF9
    asl
    asl
    sta $9EF7
    stz $9EF8
    bra M23_37E06
M23_37DF9:
    eor #$FF
    ina
    asl
    sta $9EF8
    stz $9EF7
    bra M23_37E06
M23_37E05:
    rts
M23_37E06:
    lda #$6A
    tam #$40
    lda $98E1
    lsr
    sta $9EF9
    lda $98E1
    and #$01
    asl
    asl
    asl
    asl
    asl
    asl
    asl
    clc
    adc #$00
    sta $9EA6
    lda $9EF9
    adc #$D8
    sta $9EA7
    clc
    lda $9EA6
    adc #$02
    sta $9EB3
    lda $9EA7
    adc #$00
    sta $9EB4
    lda $98E3
    sta $9EF6
    jsr $9E7D
    sta $9EC5
    stx $9EC6
    jsr $9E7D
    sta $9ED1
    stx $9ED2
    jsr $9E7D
    sta $9EDD
    stx $9EDE
    jsr $9E7D
    sta $9EE9
    stx $9EEA
    ldx $9EF7
    ldy $9EF8
M23_37E6C:
    jsr $9EA5
    jsr $9EA5
    inx
    inx
    cpx #$80
    bcs M23_37E7C
    cpy #$20
    bcc M23_37E6C
M23_37E7C:
    rts
    lda $9EF6
    lsr $9EF6
    and #$11
    cmp #$11
    beq M23_37E96
    cmp #$10
    beq M23_37E9B
    cmp #$01
    beq M23_37EA0
    ldx #$9E
    lda #$F1
    rts
M23_37E96:
    ldx #$9E
    lda #$F2
    rts
M23_37E9B:
    ldx #$9E
    lda #$F3
    rts
M23_37EA0:
    ldx #$9E
    lda #$F4
    rts
    lda $FFFF,x
    beq M23_37EEE
    sta $9EF2
    eor #$FF
    sta $9EF5
    lda $FFFF,x
    sta $9EF3
    eor $9EF2
    sta $9EF4
    lda $98E6,y
    and $9EF5
    ora $FFFF
    sta $98E6,y
    lda $9906,y
    and $9EF5
    ora $FFFF
    sta $9906,y
    lda $9926,y
    and $9EF5
    ora $FFFF
    sta $9926,y
    lda $9946,y
    and $9EF5
    ora $FFFF
    sta $9946,y
M23_37EEE:
    inx
    iny
    rts
    .db $00, $00, $00, $00, $00, $00, $00, $00, $00
    lda $BD8C
    cmp #$1A
    bcc M23_37F04
    jmp $8000
M23_37F04:
    jmp $93B6
    lda $BD8A
    cmp #$1B
    bcc M23_37F11
    jmp $80BF
M23_37F11:
    jmp $93CF
    tst #$01,$98BB
    beq M23_37F1D
    jmp $93D8
M23_37F1D:
    jmp $811A
    tst #$01,$98BB
    beq M23_37F29
    jmp $93F6
M23_37F29:
    jmp $814D
    stz $502C
    tst #$01,$98BB
    beq M23_37F38
    jmp $93E8
M23_37F38:
    jmp $80EB
    lda $BD8A
    beq M23_37F45
    dea
    tax
    lda $BCD0,x
M23_37F45:
    cmp $BD91
    beq M23_37F7E
    pha
    jsr $9F7F
    pla
    sta $BD91
    beq M23_37F7E
    asl
    asl
    asl
    asl
    pha
    ora #$01
    sta $0402
    lda #$01
    sta $0403
    stz $0404
    stz $0405
    pla
    ora #$0F
    sta $0402
    lda #$01
    sta $0403
    lda #$FF
    sta $0404
    lda #$01
    sta $0405
M23_37F7E:
    rts
    lda $BD91
    beq M23_37F7E
    asl
    asl
    asl
    asl
    pha
    ora #$01
    jsr $9F91
    pla
    ora #$0F
    sta $0402
    asl
    tax
    lda #$01
    sta $0403
    lda $264B,x
    sta $0404
    lda $264C,x
    sta $0405
    rts
    lda $BD89
    cmp #$10
    beq M23_37FBC
    cmp #$11
    bne M23_37FC5
    lda $BD88
    cmp #$56
    beq M23_37FC3
    bra M23_37FC5
M23_37FBC:
    lda $BD88
    cmp #$79
    bne M23_37FC5
M23_37FC3:
    sec
    rts
M23_37FC5:
    ldy $81BA
    jmp $8055
.ends

.bank 77 slot 0
.org $0000
.section "M23_038000_2000" force
M23_38000:
    .db >Pan25Parent435
    .dw $2000, $0003
Pan25_Plane436:
    .db $03
    .dw $01B3
    .dw $4000, $0001
Pan25_Plane437:
    .db $03
    .dw $01B4
    .dw $8000, $0001
Pan25_Plane438:
    .db $04
    .dw $019E
    .dw $F0FF, $FFFD, $FEFD, $FF7E, $FF7E, $FFBF, $FFBF, $FFDF
    .dw $FFDF, $FFFB, $FFFB, $FFFD, $FFFD
Pan25_Plane439:
    .db $02
    .dw $0040, $0040, $0000, $0080, $0080, $0080, $0080, $0080
    .dw $01C1, $00BF, $000C, $0008, $000B, $C00B, $300B, $000B
Pan25_Plane440:
    .db $03
    .dw $01B7
    .dw $0084, $0080, $0180
Pan25_Plane441:
    .db $02
    .dw $3FFF, $3FFF, $3FFF, $3FFF, $3FFF, $3FFF, $3FFF, $3FFF
    .dw $3FFF, $3FFE, $DFF4, $5F22, $2011, $0007, $000F, $001F
Pan25_Plane442:
    .db $02
    .dw $0100, $0780, $8FC0, $1FE0, $3FE0, $FFE0, $FFC0, $FF80
    .dw $FF00, $BE40, $BCE0, $3DF8, $4DFC, $48FF, $007F, $001F
Pan25_Plane443:
    .db $02
    .dw $185C, $B0B8, $2130, $62B0, $4130, $C610, $8A20, $9420
    .dw $2820, $5020, $2060, $C060, $4020, $8020, $0000, $0040
Pan25_Plane444:
    .db $03
    .dw $01BB
    .dw $1060, $C630, $8A00, $4060
Pan25_Plane445:
    .db $02
    .dw $9CF3, $0EED, $12D6, $01DA, $02DE, $002C, $0030, $0038
    .dw $0078, $0078, $00F0, $00A9, $00DB, $01F0, $01A0, $01E0
Pan25_Plane446:
    .db $02
    .dw $C20C, $311E, $1937, $073B, $033E, $00DC, $0048, $0060
    .dw $00C1, $0091, $0198, $0171, $0163, $0340, $0250, $0380
Pan25_Plane447:
    .db $03
    .dw $01BE
    .dw $3FF0, $033F, $00DE, $004D, $0065, $00C7, $0097, $019D
    .dw $0175, $0167, $0343
Pan25_Plane448:
    .db $02
    .dw $87BC, $CFCC, $BFF8, $5FF0, $BFF0, $FFF0, $FFE0, $FFA0
    .dw $FF40, $BEF0, $FD88, $7F06, $5F01, $5B80, $E1C0, $1E70
Pan25_Plane449:
    .db $03
    .dw $01C0
    .dw $F801, $8784, $7F26, $5F71, $5BBC, $E1CF, $1E73
Pan25_Plane450:
    .db $02
    .dw $FFFE, $FFFE, $FFFE, $FFFE, $FFFC, $FFF8, $FF80, $F020
    .dw $C5C0, $0B40, $6660, $A440, $2440, $2400, $2480, $2CC0
Pan25_Plane451:
    .db $02
    .dw $6001, $C001, $C002, $C003, $8004, $8006, $8008, $8009
    .dw $8011, $8022, $8026, $804C, $8059, $80B2, $81E5, $81FA
Pan25_Plane452:
    .db $02
    .dw $0003, $0003, $0003, $0003, $0003, $2003, $6003, $6003
    .dw $6001, $6001, $6001, $E001, $E001, $E001, $E001, $E000
Pan25_Plane453:
    .db $02
    .dw $8000, $4000, $0000, $8000, $E800, $D400, $FA00, $EE00
    .dw $FE00, $BC00, $F000, $F000, $5000, $F000, $B000, $F000
Pan25_Plane454:
    .db $03
    .dw $01C5
    .dw $0005, $C000, $2000
Pan25_Plane455:
    .db $02
    .dw $FDFF, $FFFE, $FEFD, $FFBF, $FF5E, $FFDF, $FFAF, $FFE7
    .dw $FFD3, $FFF1, $FFE9, $FFF8, $FFF4, $FFFC, $FFFA, $FFFE
Pan25_Plane456:
    .db $02
    .dw $E000, $E000, $E000, $E000, $E000, $E000, $E000, $E000
    .dw $E000, $E001, $E00F, $60FF, $3FF5, $8017, $FFEF, $FFFF
Pan25_Tiles:
    PanTile 0, 0, 0, 0
    PanTile 38, 0, 0, 0
    PanTile 36, 0, 0, 0
    PanTile 37, 0, 0, 0
    PanTile 39, 0, 0, 0
    PanTile 140, 0, 0, 0
    PanTile 127, 0, 0, 0
    PanTile 156, 0, 0, 0
    PanTile 53, 0, 0, 0
    PanTile 159, 0, 0, 0
    PanTile 157, 0, 0, 0
    PanTile 141, 0, 0, 0
    PanTile 128, 0, 0, 0
    PanTile 52, 0, 0, 0
    PanTile 161, 0, 0, 0
    PanTile 158, 0, 0, 0
    PanTile 142, 0, 0, 0
    PanTile 129, 0, 0, 0
    PanTile 51, 0, 0, 0
    PanTile 160, 0, 0, 0
    PanTile 143, 0, 0, 0
    PanTile 130, 0, 0, 0
    PanTile 50, 0, 0, 0
    PanTile 164, 0, 0, 0
    PanTile 162, 0, 0, 0
    PanTile 144, 0, 0, 0
    PanTile 131, 0, 0, 0
    PanTile 49, 0, 0, 0
    PanTile 163, 0, 0, 0
    PanTile 166, 0, 0, 0
    PanTile 145, 0, 0, 0
    PanTile 132, 0, 0, 0
    PanTile 48, 0, 0, 0
    PanTile 133, 0, 0, 0
    PanTile 165, 0, 0, 0
    PanTile 168, 0, 0, 0
    PanTile 146, 0, 0, 0
    PanTile 47, 0, 0, 0
    PanTile 134, 0, 0, 0
    PanTile 147, 0, 0, 0
    PanTile 167, 0, 0, 0
    PanTile 170, 0, 0, 0
    PanTile 46, 0, 0, 0
    PanTile 183, 100, 20, 103
    PanTile 148, 0, 0, 0
    PanTile 135, 0, 0, 0
    PanTile 172, 0, 0, 0
    PanTile 169, 0, 0, 0
    PanTile 45, 0, 0, 0
    PanTile 45, 93, 0, 98
    PanTile 149, 0, 0, 0
    PanTile 136, 0, 0, 0
    PanTile 171, 0, 0, 0
    PanTile 174, 0, 0, 0
    PanTile 44, 0, 0, 0
    PanTile 44, 87, 0, 92
    PanTile 176, 0, 0, 0
    PanTile 150, 0, 0, 0
    PanTile 173, 0, 0, 0
    PanTile 43, 0, 0, 0
    PanTile 43, 80, 0, 86
    PanTile 175, 0, 0, 0
    PanTile 178, 0, 0, 0
    PanTile 137, 0, 0, 0
    PanTile 42, 0, 0, 0
    PanTile 42, 72, 0, 79
    PanTile 177, 0, 0, 0
    PanTile 151, 0, 0, 0
    PanTile 180, 0, 0, 0
    PanTile 138, 0, 0, 0
    PanTile 201, 0, 0, 0
    PanTile 184, 0, 0, 0
    PanTile 185, 0, 0, 0
    PanTile 41, 0, 0, 0
    PanTile 41, 56, 0, 69
    PanTile 41, 57, 60, 68
    PanTile 182, 0, 0, 0
    PanTile 179, 0, 0, 0
    PanTile 152, 0, 0, 0
    PanTile 218, 0, 0, 0
    PanTile 219, 0, 0, 0
    PanTile 139, 0, 0, 0
    PanTile 203, 0, 0, 0
    PanTile 202, 0, 0, 0
    PanTile 187, 0, 0, 0
    PanTile 199, 0, 0, 0
    PanTile 40, 0, 0, 0
    PanTile 40, 5, 0, 15
    PanTile 40, 6, 9, 14
    PanTile 257, 63, 58, 65
    PanTile 256, 11, 7, 12
    PanTile 235, 61, 61, 0
    PanTile 453, 397, 398, 399
    PanTile 454, 397, 398, 399
    PanTile 456, 441, 387, 360
    PanTile 268, 0, 0, 0
    PanTile 270, 0, 0, 0
    PanTile 283, 0, 0, 0
    PanTile 269, 0, 0, 0
    PanTile 451, 396, 395, 382
    PanTile 452, 379, 383, 1
    PanTile 422, 8, 8, 2
    PanTile 420, 8, 8, 2
    PanTile 446, 445, 392, 390
    PanTile 447, 445, 393, 391
    PanTile 426, 90, 89, 88
    PanTile 437, 122, 121, 119
    PanTile 436, 122, 121, 119
    PanTile 435, 122, 121, 119
    PanTile 434, 114, 110, 119
    PanTile 433, 114, 110, 117
    PanTile 432, 114, 110, 105
    PanTile 431, 114, 110, 105
    PanTile 430, 111, 110, 105
    PanTile 429, 107, 106, 105
    PanTile 428, 102, 101, 99
    PanTile 427, 96, 95, 94
    PanTile 425, 84, 83, 82
    PanTile 424, 75, 76, 74
    PanTile 423, 62, 67, 59
    PanTile 416, 90, 89, 88
    PanTile 405, 122, 121, 119
    PanTile 406, 122, 121, 119
    PanTile 407, 122, 121, 119
    PanTile 408, 114, 110, 119
    PanTile 409, 114, 110, 117
    PanTile 410, 114, 110, 105
    PanTile 411, 114, 110, 105
    PanTile 412, 111, 110, 105
    PanTile 413, 107, 106, 105
    PanTile 414, 102, 101, 99
    PanTile 415, 96, 95, 94
    PanTile 417, 84, 83, 82
    PanTile 418, 75, 76, 74
    PanTile 419, 62, 67, 59
    PanTile 258, 0, 0, 0
    PanTile 307, 0, 0, 0
    PanTile 316, 0, 0, 0
    PanTile 231, 234, 54, 0
    PanTile 232, 234, 54, 0
    PanTile 233, 234, 54, 0
    PanTile 300, 234, 54, 0
    PanTile 309, 234, 54, 0
    PanTile 301, 234, 54, 0
    PanTile 310, 234, 54, 0
    PanTile 302, 234, 54, 0
    PanTile 311, 234, 54, 0
    PanTile 303, 234, 54, 0
    PanTile 312, 234, 54, 0
    PanTile 304, 234, 54, 0
    PanTile 313, 234, 54, 0
    PanTile 305, 234, 54, 0
    PanTile 314, 234, 54, 0
    PanTile 306, 234, 54, 0
    PanTile 315, 234, 54, 0
    PanTile 308, 3, 71, 70
    PanTile 331, 3, 71, 70
    PanTile 337, 3, 71, 70
    PanTile 332, 3, 55, 17
    PanTile 336, 3, 55, 17
    PanTile 333, 4, 4, 0
    PanTile 335, 4, 4, 0
    PanTile 181, 0, 0, 0
    PanTile 439, 384, 385, 386
    PanTile 440, 384, 385, 386
    PanTile 262, 77, 73, 78
    PanTile 263, 77, 73, 78
    PanTile 261, 64, 18, 66
    PanTile 264, 64, 18, 66
    PanTile 260, 10, 0, 13
    PanTile 265, 10, 0, 13
    PanTile 443, 402, 400, 401
    PanTile 444, 402, 400, 401
    PanTile 449, 389, 442, 380
    PanTile 276, 0, 0, 0
    PanTile 275, 0, 0, 0
    PanTile 274, 0, 0, 0
    PanTile 273, 0, 0, 0
    PanTile 272, 0, 0, 0
    PanTile 271, 0, 0, 0
    PanTile 285, 0, 0, 0
    PanTile 421, 0, 0, 0
    PanTile 267, 19, 19, 19
    PanTile 266, 0, 0, 0
    PanTile 369, 330, 359, 299
    PanTile 368, 330, 359, 299
    PanTile 367, 330, 359, 299
    PanTile 366, 330, 359, 299
    PanTile 365, 330, 359, 299
    PanTile 364, 330, 359, 299
    PanTile 363, 330, 359, 299
    PanTile 362, 329, 358, 299
    PanTile 361, 328, 358, 299
    PanTile 448, 389, 442, 381
    PanTile 350, 155, 298, 125
    PanTile 349, 126, 297, 125
    PanTile 348, 124, 296, 123
    PanTile 347, 120, 295, 112
    PanTile 346, 118, 294, 112
    PanTile 345, 116, 293, 112
    PanTile 344, 115, 292, 112
    PanTile 343, 113, 291, 112
    PanTile 342, 109, 290, 108
    PanTile 341, 104, 289, 73
    PanTile 351, 104, 289, 73
    PanTile 340, 97, 288, 73
    PanTile 352, 97, 288, 73
    PanTile 339, 91, 287, 73
    PanTile 353, 91, 287, 73
    PanTile 338, 85, 286, 73
    PanTile 354, 85, 286, 73
    PanTile 278, 0, 0, 0
    PanTile 277, 0, 0, 0
    PanTile 279, 0, 0, 0
    PanTile 280, 0, 0, 0
    PanTile 281, 0, 0, 0
    PanTile 282, 0, 0, 0
    PanTile 284, 0, 0, 0
    PanTile 323, 244, 378, 154
    PanTile 322, 241, 375, 21
    PanTile 322, 242, 376, 21
    PanTile 322, 243, 377, 21
    PanTile 321, 240, 374, 21
    PanTile 320, 239, 373, 21
    PanTile 319, 238, 372, 0
    PanTile 318, 237, 371, 0
    PanTile 317, 236, 370, 0
    PanTile 357, 81, 327, 325
    PanTile 356, 81, 327, 325
    PanTile 355, 81, 326, 324
    PanTile 225, 0, 0, 0
    PanTile 224, 0, 0, 0
    PanTile 223, 0, 0, 0
    PanTile 222, 0, 0, 0
    PanTile 221, 0, 0, 0
    PanTile 220, 0, 0, 0
    PanTile 230, 0, 0, 0
    PanTile 227, 0, 0, 0
    PanTile 226, 0, 0, 0
    PanTile 228, 0, 0, 0
    PanTile 229, 0, 0, 0
    PanTile 153, 0, 0, 0
    PanTile 209, 0, 0, 0
    PanTile 208, 0, 0, 0
    PanTile 207, 0, 0, 0
    PanTile 206, 0, 0, 0
    PanTile 205, 0, 0, 0
    PanTile 204, 0, 0, 0
    PanTile 217, 0, 0, 0
    PanTile 394, 455, 438, 1
    PanTile 211, 0, 0, 0
    PanTile 210, 0, 0, 0
    PanTile 212, 0, 0, 0
    PanTile 213, 0, 0, 0
    PanTile 214, 0, 0, 0
    PanTile 215, 0, 0, 0
    PanTile 216, 0, 0, 0
    PanTile 246, 0, 0, 0
    PanTile 248, 0, 0, 0
    PanTile 250, 0, 0, 0
    PanTile 252, 0, 0, 0
    PanTile 253, 0, 0, 0
    PanTile 254, 0, 0, 0
    PanTile 255, 0, 0, 0
    PanTile 245, 0, 0, 0
    PanTile 247, 0, 0, 0
    PanTile 249, 0, 0, 0
    PanTile 251, 0, 0, 0
    PanTile 194, 0, 0, 0
    PanTile 193, 0, 0, 0
    PanTile 195, 0, 0, 0
    PanTile 196, 0, 0, 0
    PanTile 197, 0, 0, 0
    PanTile 198, 0, 0, 0
    PanTile 192, 0, 0, 0
    PanTile 191, 0, 0, 0
    PanTile 190, 0, 0, 0
    PanTile 189, 0, 0, 0
    PanTile 188, 0, 0, 0
    PanTile 186, 0, 0, 0
    PanTile 200, 0, 0, 0
    PanTile 16, 0, 0, 0
    PanTile 404, 403, 450, 388
    PanTile 35, 0, 0, 0
    PanTile 34, 0, 0, 0
    PanTile 33, 0, 0, 0
    PanTile 32, 0, 0, 0
    PanTile 31, 0, 0, 0
    PanTile 30, 0, 0, 0
    PanTile 334, 0, 0, 0
    PanTile 29, 0, 0, 0
    PanTile 28, 0, 0, 0
    PanTile 27, 0, 0, 0
    PanTile 26, 0, 0, 0
    PanTile 25, 0, 0, 0
    PanTile 24, 0, 0, 0
    PanTile 259, 0, 0, 0
    PanTile 23, 0, 0, 0
    PanTile 22, 0, 0, 0
    PanTile 1, 0, 0, 0
Pan25_MaskColumn00:
    .db $00
    .db $00
    PanMatch 127, 1
Pan25_MaskColumn01:
    .db $00
    .db $00
    PanMatch 127, 1
Pan25_MaskColumn02:
    .db $00
    .db $00
    PanMatch 127, 1
Pan25_MaskColumn03:
    .db $00
    .db $00
    PanMatch 67, 1
    .db $00
    .db $0F
    PanMatch 5, 4
    .db $00
    .db $07
    PanMatch 3, 4
    .db $02
    .db $01, $00, $03
    PanMatch 10, 4
    PanMatch 3, 18
    PanMatch 4, 4
    .db $00
    .db $02
    PanMatch 4, 4
    PanMatch 3, 28
    PanMatch 4, 4
    .db $00
    .db $04
    PanMatch 3, 4
    PanMatch 14, 1
Pan25_MaskColumn04:
    .db $00
    .db $00
    PanMatch 67, 1
    .db $01
    .db $FF, $FF
    PanMatch 4, 4
    .db $06
    .db $7E, $EA, $FF, $FF, $40, $2A, $E0
    PanMatch 7, 4
    PanMatch 4, 12
    PanMatch 3, 20
    .db $00
    .db $2E
    PanMatch 3, 28
    .db $03
    .db $4A, $7F, $FF, $3F
    PanMatch 3, 4
    .db $00
    .db $20
    PanMatch 4, 4
    .db $06
    .db $8A, $7F, $DF, $3F, $0A, $7F, $1F
    PanMatch 10, 60
Pan25_MaskColumn05:
    .db $00
    .db $00
    PanMatch 68, 1
    .db $00
    .db $77
    PanMatch 5, 4
    .db $0C
    .db $22, $00, $7F, $00, $22, $FF, $7F, $00, $32, $FF, $7F, $FE, $23
    PanMatch 3, 8
    .db $06
    .db $20, $FF, $7F, $FF, $27, $FF, $FF
    PanMatch 3, 28
    .db $02
    .db $F7, $00, $E2
    PanMatch 3, 4
    .db $01
    .db $02, $FF
    PanMatch 5, 4
    .db $01
    .db $FE, $E3
    PanMatch 3, 8
    PanMatch 9, 1
Pan25_MaskColumn06:
    .db $00
    .db $00
    PanMatch 3, 1
    .db $00
    .db $7C
    PanMatch 3, 4
    .db $0A
    .db $FE, $00, $38, $00, $FF, $01, $44, $00, $EF, $01, $82
    PanMatch 4, 4
    PanMatch 4, 12
    PanMatch 5, 20
    .db $00
    .db $FC
    PanMatch 3, 28
    .db $02
    .db $E0, $00, $40
    PanMatch 5, 4
    .db $00
    .db $FF
    PanMatch 5, 4
    .db $00
    .db $7F
    PanMatch 3, 4
    PanMatch 14, 1
    .db $01
    .db $FD, $03
    PanMatch 4, 4
    .db $08
    .db $F8, $01, $FD, $03, $08, $00, $3F, $00, $08
    PanMatch 3, 34
    .db $0E
    .db $13, $00, $FF, $83, $20, $00, $F1, $83, $C0, $01, $FD, $83, $00, $00, $1D
    PanMatch 4, 20
    PanMatch 3, 4
    .db $02
    .db $FF, $01, $36
    PanMatch 3, 4
    .db $03
    .db $C1, $00, $E3, $01
    PanMatch 10, 60
Pan25_MaskColumn07:
    .db $00
    .db $00
    PanMatch 3, 1
    .db $01
    .db $EE, $FF
    PanMatch 4, 4
    .db $07
    .db $C4, $4F, $EE, $FF, $44, $40, $EF, $E1
    PanMatch 3, 4
    .db $18
    .db $E3, $86, $40, $CF, $FF, $04, $41, $8F, $FF, $04, $4E, $0E, $FF, $04, $40, $0E
    .db $EE, $04, $44, $0E, $EE, $00, $04, $FE, $EF
    PanMatch 4, 4
    .db $01
    .db $FC, $C7
    PanMatch 3, 8
    PanMatch 13, 1
    .db $11
    .db $9C, $CF, $00, $00, $DC, $DF, $08, $87, $FC, $FF, $88, $88, $FC, $FD, $48, $90
    .db $FC, $F8
    PanMatch 14, 4
    PanMatch 4, 20
    PanMatch 3, 28
    .db $00
    .db $08
    PanMatch 3, 36
    .db $06
    .db $07, $9C, $CF, $08, $80, $1C, $C0
    PanMatch 10, 60
Pan25_MaskColumn08:
    .db $00
    .db $00
    PanMatch 3, 1
    .db $17
    .db $E7, $FF, $00, $00, $EF, $FF, $C3, $7F, $FF, $FF, $04, $40, $FE, $FF, $C8, $7F
    .db $FC, $FF, $08, $00, $FC, $FF, $E8, $FF
    PanMatch 5, 8
    PanMatch 3, 16
    .db $10
    .db $FE, $FF, $48, $00, $FF, $FF, $C4, $7F, $EF, $FF, $03, $40, $E7, $FF, $C0, $7F
    .db $E0
    PanMatch 3, 48
    PanMatch 12, 1
    .db $01
    .db $F7, $0F
    PanMatch 4, 4
    .db $07
    .db $E2, $07, $F7, $0F, $22, $04, $7F, $0E
    PanMatch 4, 4
    .db $02
    .db $2E, $04, $FF
    PanMatch 3, 12
    PanMatch 6, 20
    .db $0A
    .db $02, $00, $07, $07, $02, $02, $07, $07, $00, $02, $FF
    PanMatch 5, 4
    .db $01
    .db $FE, $03
    PanMatch 3, 8
    PanMatch 9, 1
Pan25_MaskColumn09:
    .db $00
    .db $00
    PanMatch 4, 1
    .db $00
    .db $CE
    PanMatch 3, 4
    .db $06
    .db $EE, $00, $84, $00, $FE, $00, $44
    PanMatch 3, 4
    .db $02
    .db $24, $00, $7E
    PanMatch 14, 4
    PanMatch 4, 20
    PanMatch 4, 28
    PanMatch 4, 36
    PanMatch 3, 44
    .db $03
    .db $04, $00, $0E, $00
    PanMatch 13, 1
    .db $11
    .db $F3, $FF, $00, $00, $F7, $FF, $21, $7F, $FF, $FF, $22, $08, $7F, $1C, $24, $08
    .db $FF, $3F
    PanMatch 4, 4
    .db $08
    .db $E2, $14, $F7, $3F, $21, $14, $77, $7F, $20
    PanMatch 3, 4
    .db $03
    .db $22, $22, $F7, $F7
    PanMatch 5, 4
    .db $05
    .db $41, $F7, $E3, $23, $00, $77
    PanMatch 11, 60
Pan25_MaskColumn10:
    .db $00
    .db $00
    PanMatch 67, 1
    .db $01
    .db $FF, $E7
    PanMatch 3, 4
    .db $0B
    .db $F7, $7F, $C2, $FF, $FF, $08, $22, $1C, $7F, $08, $12, $3E
    PanMatch 4, 4
    .db $1C
    .db $FF, $14, $22, $3E, $F7, $14, $C2, $7F, $E7, $14, $02, $7F, $07, $22, $02, $F7
    .db $07, $22, $00, $F7, $FF, $41, $00, $E3, $FF, $00, $FE, $00, $FF
    PanMatch 10, 60
Pan25_MaskColumn11:
    .db $00
    .db $00
    PanMatch 68, 1
    .db $00
    .db $F0
    PanMatch 5, 4
    .db $00
    .db $20
    PanMatch 5, 4
    .db $00
    .db $70
    PanMatch 18, 4
    .db $01
    .db $80, $77
    PanMatch 3, 4
    .db $02
    .db $F7, $00, $23
    PanMatch 7, 4
    .db $00
    .db $21
    PanMatch 3, 16
    .db $02
    .db $02, $00, $07
    PanMatch 6, 59
Pan25_MaskColumn12:
    .db $00
    .db $00
    PanMatch 127, 1
Pan25_MaskColumn13:
    .db $00
    .db $00
    PanMatch 127, 1
Pan25_MaskColumn14:
    .db $00
    .db $00
    PanMatch 127, 1
Pan25_MaskColumn15:
    .db $00
    .db $00
    PanMatch 127, 1
Pan25_PageCount:
    .dw $0036
Pan25_DictionarySizes:
    .db $8A, $13
Pan25_HeightLo:
    .db $00, $01, $02, $03, $04, $05, $06, $07, $0A, $0B, $0E, $0F, $10, $12, $13, $16
    .db $17, $19, $1A, $1B, $1D, $1E, $1F, $20, $21, $22, $23, $25, $26, $27, $28, $29
    .db $2A, $2B, $2C, $2D, $2E, $2F, $30, $31, $32, $33, $34, $35, $36, $40, $50, $57
    .db $58, $59, $5A, $5B, $5C, $5D, $5E, $5F, $60, $61, $62, $63, $64, $65, $66, $70
    .db $B0, $B7, $B8, $B9, $BA, $BB, $BC, $BD, $BE, $BF, $C0, $C1, $C2, $C3, $C4, $C5
    .db $C6, $C7, $C8, $C9, $CA, $CB, $CC, $CD, $CE, $CF, $D0, $D1, $D2, $D3, $D4, $D5
    .db $D6, $D7, $D8, $D9, $DA, $DB, $DC, $DD, $DE, $DF, $E0, $E1, $E2, $E3, $E4, $E5
    .db $E6, $E7, $E8, $E9, $EA, $EB, $EC, $ED, $EE, $EF, $F0, $F1, $F2, $F3, $F4, $F5
    .db $F6, $F7, $F8, $F9, $FA, $FB, $FC, $FD, $FE, $FF
Pan25_HeightHiPacked:
    .db $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00
    .db $FF, $FF, $FF, $FF, $FF, $FF, $FF, $FF, $FF, $FF, $FF, $FF, $FF, $FF, $FF, $FF
    .db $FF, $FF, $0F
Pan25_Attributes:
    .dw $0081, $0083, $0087, $0088, $0089, $008A, $0181, $0183
    .dw $0187, $0188, $0189, $018A, $018F, $1089, $108A, $3087
    .dw $3089, $3187, $3189
Pan25_Page00:
    .db $BE, $35
    .db $40 + 53 - 1
    PanSprite 58, 32, 40, 12
    PanSprite 58, 224, 40, 12
    PanSprite 58, 256, 40, 12
    PanSprite 45, 128, 476, 10
    PanSprite 45, 160, 38, 10
    PanSprite 46, 80, 492, 6
    PanSprite 46, 112, 466, 9
    PanSprite 46, 144, 468, 9
    PanSprite 46, 192, 456, 6
    PanSprite 56, 80, 474, 6
    PanSprite 56, 112, 478, 6
    PanSprite 56, 160, 486, 7
    PanSprite 56, 192, 454, 6
    PanSprite 45, 112, 45, 5
    PanSprite 46, 176, 47, 3
    PanSprite 56, 144, 43, 0
    PanSprite 63, 64, 36, 12
    PanSprite 63, 96, 36, 12
    PanSprite 63, 128, 36, 12
    PanSprite 63, 160, 36, 12
    PanSprite 63, 192, 36, 12
    PanSprite 23, 128, 208, 2
    PanSprite 23, 96, 192, 8
    PanSprite 122, 208, 305, 15
    PanSprite 12, 192, 308, 13
    PanSprite 12, 176, 293, 13
    PanSprite 0, 192, 306, 3
    PanSprite 0, 176, 291, 4
    PanSprite 122, 192, 304, 3
    PanSprite 122, 176, 289, 3
    PanSprite 122, 160, 288, 16
    PanSprite 106, 128, 222, 2
    PanSprite 122, 128, 272, 18
    PanSprite 64, 192, 248, 17
    PanSprite 64, 160, 232, 17
    PanSprite 64, 144, 217, 15
    PanSprite 38, 128, 280, 4
    PanSprite 38, 144, 281, 4
    PanSprite 38, 128, 210, 4
    PanSprite 38, 96, 194, 11
    PanSprite 38, 192, 312, 13
    PanSprite 38, 160, 296, 10
    PanSprite 45, 112, 267, 4
    PanSprite 40, 192, 246, 5
    PanSprite 25, 208, 247, 5
    PanSprite 2, 176, 220, 5
    PanSprite 2, 144, 204, 11
    PanSprite 92, 144, 228, 5
    PanSprite 124, 96, 216, 14
    PanSprite 124, 160, 203, 5
    PanSprite 92, 192, 202, 5
    PanSprite 76, 192, 200, 11
    PanSprite 76, 160, 198, 5
Pan25_Page01:
    .db $BE, $35
    PanRepeat 3, 0
    .db $40 + 1 - 1
    PanSprite 45, 128, 494, 10
    PanRepeat 3, 4
    .db $40 + 1 - 1
    PanSprite 46, 144, 502, 9
    PanRepeat 4, 8
    .db $40 + 1 - 1
    PanSprite 56, 192, 384, 6
    PanRepeat 2, 13
    .db $40 + 1 - 1
    PanSprite 56, 144, 56, 0
    PanRepeat 37, 16
Pan25_Page02:
    .db $BF, $35
    .db $40 + 13 - 1
    PanSprite 57, 32, 40, 12
    PanSprite 57, 224, 40, 12
    PanSprite 57, 256, 40, 12
    PanSprite 45, 128, 394, 10
    PanSprite 45, 160, 392, 10
    PanSprite 46, 80, 402, 6
    PanSprite 46, 112, 406, 9
    PanSprite 46, 144, 404, 9
    PanSprite 46, 192, 400, 6
    PanSprite 56, 80, 388, 6
    PanSprite 56, 112, 396, 6
    PanSprite 56, 160, 390, 7
    PanSprite 56, 192, 398, 6
    PanRepeat 1, 13
    .db $40 + 7 - 1
    PanSprite 46, 176, 62, 3
    PanSprite 56, 144, 61, 0
    PanSprite 63, 64, 386, 12
    PanSprite 63, 96, 386, 12
    PanSprite 63, 128, 386, 12
    PanSprite 63, 160, 386, 12
    PanSprite 63, 192, 386, 12
    PanRepeat 22, 21
    .db $40 + 10 - 1
    PanSprite 39, 192, 246, 5
    PanSprite 24, 208, 247, 5
    PanSprite 1, 176, 220, 5
    PanSprite 1, 144, 204, 11
    PanSprite 91, 144, 228, 5
    PanSprite 123, 96, 216, 14
    PanSprite 123, 160, 203, 5
    PanSprite 91, 192, 202, 5
    PanSprite 75, 192, 200, 11
    PanSprite 75, 160, 198, 5
Pan25_Page03:
    .db $BF, $32
    PanRepeat 43, 0
    .db $40 + 7 - 1
    PanSprite 1, 160, 262, 11
    PanSprite 1, 96, 260, 11
    PanSprite 123, 176, 258, 5
    PanSprite 123, 112, 257, 5
    PanSprite 107, 192, 256, 5
    PanSprite 91, 160, 207, 5
    PanSprite 75, 208, 206, 5
Pan25_Page04:
    .db $BF, $32
    PanRepeat 3, 0
    .db $40 + 1 - 1
    PanSprite 45, 128, 454, 10
    PanRepeat 3, 4
    .db $40 + 1 - 1
    PanSprite 46, 144, 456, 9
    PanRepeat 2, 8
    .db $40 + 1 - 1
    PanSprite 56, 112, 38, 6
    PanRepeat 1, 11
    .db $40 + 1 - 1
    PanSprite 56, 192, 36, 6
    PanRepeat 2, 13
    .db $40 + 1 - 1
    PanSprite 56, 144, 43, 0
    PanRepeat 34, 16
Pan25_Page05:
    .db $C0, $2D
    .db $40 + 13 - 1
    PanSprite 56, 32, 40, 12
    PanSprite 56, 224, 40, 12
    PanSprite 56, 256, 40, 12
    PanSprite 45, 128, 486, 10
    PanSprite 45, 160, 494, 10
    PanSprite 46, 80, 492, 6
    PanSprite 46, 112, 384, 9
    PanSprite 46, 144, 474, 9
    PanSprite 46, 192, 476, 6
    PanSprite 56, 80, 468, 6
    PanSprite 56, 112, 478, 6
    PanSprite 56, 144, 466, 6
    PanSprite 56, 176, 502, 6
    PanRepeat 1, 13
    .db $40 + 2 - 1
    PanSprite 46, 176, 56, 3
    PanSprite 56, 208, 47, 0
    PanRepeat 22, 21
    .db $40 + 7 - 1
    PanSprite 0, 160, 262, 11
    PanSprite 0, 96, 260, 11
    PanSprite 122, 176, 258, 5
    PanSprite 122, 112, 257, 5
    PanSprite 106, 192, 256, 5
    PanSprite 90, 160, 207, 5
    PanSprite 74, 208, 206, 5
Pan25_Page06:
    .db $C0, $2F
    PanRepeat 38, 0
    .db $40 + 9 - 1
    PanSprite 38, 176, 319, 5
    PanSprite 0, 176, 318, 5
    PanSprite 0, 112, 316, 11
    PanSprite 122, 176, 271, 5
    PanSprite 122, 128, 270, 5
    PanSprite 106, 208, 284, 14
    PanSprite 90, 160, 268, 11
    PanSprite 90, 128, 265, 5
    PanSprite 74, 160, 264, 5
Pan25_Page07:
    .db $C0, $2F
    PanRepeat 3, 0
    .db $40 + 1 - 1
    PanSprite 45, 128, 36, 10
    PanRepeat 6, 4
    .db $40 + 3 - 1
    PanSprite 56, 112, 38, 6
    PanSprite 56, 144, 454, 6
    PanSprite 56, 176, 456, 6
    PanRepeat 2, 13
    .db $40 + 1 - 1
    PanSprite 56, 208, 43, 0
    PanRepeat 31, 16
Pan25_Page08:
    .db $C1, $2F
    .db $40 + 13 - 1
    PanSprite 55, 32, 40, 12
    PanSprite 55, 224, 40, 12
    PanSprite 55, 256, 40, 12
    PanSprite 45, 128, 390, 10
    PanSprite 45, 160, 400, 10
    PanSprite 46, 80, 394, 6
    PanSprite 46, 112, 398, 9
    PanSprite 46, 144, 392, 9
    PanSprite 46, 192, 404, 6
    PanSprite 56, 80, 396, 6
    PanSprite 56, 112, 386, 6
    PanSprite 56, 144, 388, 6
    PanSprite 56, 176, 402, 6
    PanRepeat 1, 13
    .db $40 + 2 - 1
    PanSprite 46, 176, 62, 3
    PanSprite 56, 208, 61, 0
    PanRepeat 22, 16
    .db $40 + 9 - 1
    PanSprite 37, 176, 319, 5
    PanSprite 137, 176, 318, 5
    PanSprite 137, 112, 316, 11
    PanSprite 121, 176, 271, 5
    PanSprite 121, 128, 270, 5
    PanSprite 105, 208, 284, 14
    PanSprite 89, 160, 268, 11
    PanSprite 89, 128, 265, 5
    PanSprite 73, 160, 264, 5
Pan25_Page09:
    .db $C1, $32
    PanRepeat 38, 0
    .db $40 + 12 - 1
    PanSprite 37, 176, 244, 11
    PanSprite 121, 192, 241, 14
    PanSprite 11, 144, 244, 5
    PanSprite 137, 144, 242, 5
    PanSprite 137, 128, 227, 5
    PanSprite 11, 128, 229, 5
    PanSprite 137, 112, 226, 5
    PanSprite 105, 144, 224, 5
    PanSprite 73, 176, 209, 14
    PanSprite 22, 144, 263, 5
    PanSprite 22, 112, 260, 14
    PanSprite 22, 96, 256, 14
Pan25_Page10:
    .db $C1, $32
    PanRepeat 3, 0
    .db $40 + 1 - 1
    PanSprite 45, 128, 36, 10
    PanRepeat 3, 4
    .db $40 + 2 - 1
    PanSprite 46, 144, 38, 9
    PanSprite 46, 192, 454, 6
    PanRepeat 2, 9
    .db $40 + 2 - 1
    PanSprite 56, 144, 456, 6
    PanSprite 56, 176, 466, 6
    PanRepeat 37, 13
Pan25_Page11:
    .db $C2, $32
    .db $40 + 13 - 1
    PanSprite 54, 32, 40, 12
    PanSprite 54, 224, 40, 12
    PanSprite 54, 256, 40, 12
    PanSprite 45, 128, 478, 10
    PanSprite 45, 160, 502, 10
    PanSprite 46, 80, 406, 6
    PanSprite 46, 112, 468, 9
    PanSprite 46, 144, 474, 9
    PanSprite 46, 192, 492, 6
    PanSprite 56, 80, 384, 6
    PanSprite 56, 112, 494, 6
    PanSprite 56, 144, 486, 6
    PanSprite 56, 176, 476, 6
    PanRepeat 1, 13
    .db $40 + 2 - 1
    PanSprite 46, 176, 43, 3
    PanSprite 56, 208, 47, 0
    PanRepeat 22, 16
    .db $40 + 12 - 1
    PanSprite 36, 176, 244, 11
    PanSprite 120, 192, 241, 14
    PanSprite 10, 144, 244, 5
    PanSprite 136, 144, 242, 5
    PanSprite 136, 128, 227, 5
    PanSprite 10, 128, 229, 5
    PanSprite 136, 112, 226, 5
    PanSprite 104, 144, 224, 5
    PanSprite 72, 176, 209, 14
    PanSprite 21, 144, 263, 5
    PanSprite 21, 112, 260, 14
    PanSprite 21, 96, 256, 14
Pan25_Page12:
    .db $C2, $30
    PanRepeat 38, 0
    .db $40 + 10 - 1
    PanSprite 36, 192, 246, 5
    PanSprite 21, 208, 247, 5
    PanSprite 136, 176, 220, 5
    PanSprite 136, 144, 204, 11
    PanSprite 88, 144, 228, 5
    PanSprite 120, 96, 216, 14
    PanSprite 120, 160, 203, 5
    PanSprite 88, 192, 202, 5
    PanSprite 72, 192, 200, 11
    PanSprite 72, 160, 198, 5
Pan25_Page13:
    .db $C2, $30
    PanRepeat 3, 0
    .db $40 + 1 - 1
    PanSprite 45, 128, 36, 10
    PanRepeat 3, 4
    .db $40 + 2 - 1
    PanSprite 46, 144, 38, 9
    PanSprite 46, 192, 466, 6
    PanRepeat 2, 9
    .db $40 + 2 - 1
    PanSprite 56, 144, 454, 6
    PanSprite 56, 176, 456, 6
    PanRepeat 2, 13
    .db $40 + 1 - 1
    PanSprite 56, 208, 56, 0
    PanRepeat 32, 16
Pan25_Page14:
    .db $C3, $31
    .db $40 + 12 - 1
    PanSprite 53, 32, 40, 12
    PanSprite 53, 224, 40, 12
    PanSprite 53, 256, 40, 12
    PanSprite 45, 128, 402, 10
    PanSprite 45, 160, 394, 10
    PanSprite 46, 80, 398, 6
    PanSprite 46, 144, 388, 9
    PanSprite 46, 192, 386, 6
    PanSprite 56, 80, 392, 6
    PanSprite 56, 112, 390, 6
    PanSprite 56, 144, 396, 6
    PanSprite 56, 176, 400, 6
    PanRepeat 1, 13
    .db $40 + 4 - 1
    PanSprite 46, 112, 196, 3
    PanSprite 46, 128, 61, 0
    PanSprite 46, 176, 62, 3
    PanSprite 56, 208, 225, 0
    PanRepeat 22, 16
    .db $40 + 10 - 1
    PanSprite 35, 192, 246, 5
    PanSprite 20, 208, 247, 5
    PanSprite 135, 176, 220, 5
    PanSprite 135, 144, 204, 11
    PanSprite 87, 144, 228, 5
    PanSprite 119, 96, 216, 14
    PanSprite 119, 160, 203, 5
    PanSprite 87, 192, 202, 5
    PanSprite 71, 192, 200, 11
    PanSprite 71, 160, 198, 5
Pan25_Page15:
    .db $C3, $2E
    PanRepeat 39, 0
    .db $40 + 7 - 1
    PanSprite 135, 160, 262, 11
    PanSprite 135, 96, 260, 11
    PanSprite 119, 176, 258, 5
    PanSprite 119, 112, 257, 5
    PanSprite 103, 192, 256, 5
    PanSprite 87, 160, 207, 5
    PanSprite 71, 208, 206, 5
Pan25_Page16:
    .db $C3, $2E
    PanRepeat 3, 0
    .db $40 + 1 - 1
    PanSprite 45, 128, 454, 10
    PanRepeat 2, 4
    .db $40 + 2 - 1
    PanSprite 46, 144, 36, 9
    PanSprite 46, 192, 38, 6
    PanRepeat 2, 8
    .db $40 + 2 - 1
    PanSprite 56, 144, 466, 6
    PanSprite 56, 176, 456, 6
    PanRepeat 4, 12
    .db $40 + 1 - 1
    PanSprite 56, 208, 43, 0
    PanRepeat 29, 17
Pan25_Page17:
    .db $C4, $2E
    .db $40 + 12 - 1
    PanSprite 52, 32, 40, 12
    PanSprite 52, 224, 40, 12
    PanSprite 52, 256, 40, 12
    PanSprite 45, 128, 486, 10
    PanSprite 45, 160, 474, 10
    PanSprite 46, 80, 492, 6
    PanSprite 46, 144, 476, 9
    PanSprite 46, 192, 384, 6
    PanSprite 56, 80, 502, 6
    PanSprite 56, 112, 478, 6
    PanSprite 56, 144, 494, 6
    PanSprite 56, 176, 468, 6
    PanRepeat 1, 12
    .db $40 + 4 - 1
    PanSprite 46, 112, 56, 3
    PanSprite 46, 128, 240, 1
    PanSprite 46, 176, 47, 3
    PanSprite 56, 208, 231, 0
    PanRepeat 22, 17
    .db $40 + 7 - 1
    PanSprite 134, 160, 262, 11
    PanSprite 134, 96, 260, 11
    PanSprite 118, 176, 258, 5
    PanSprite 118, 112, 257, 5
    PanSprite 102, 192, 256, 5
    PanSprite 86, 160, 207, 5
    PanSprite 70, 208, 206, 5
Pan25_Page18:
    .db $C4, $30
    PanRepeat 39, 0
    .db $40 + 9 - 1
    PanSprite 34, 176, 319, 5
    PanSprite 134, 176, 318, 5
    PanSprite 134, 112, 316, 11
    PanSprite 118, 176, 271, 5
    PanSprite 118, 128, 270, 5
    PanSprite 102, 208, 284, 14
    PanSprite 86, 160, 268, 11
    PanSprite 86, 128, 265, 5
    PanSprite 70, 160, 264, 5
Pan25_Page19:
    .db $C4, $30
    PanRepeat 3, 0
    .db $40 + 1 - 1
    PanSprite 45, 128, 454, 10
    PanRepeat 2, 4
    .db $40 + 2 - 1
    PanSprite 46, 144, 386, 9
    PanSprite 46, 192, 38, 6
    PanRepeat 1, 8
    .db $40 + 3 - 1
    PanSprite 56, 112, 36, 6
    PanSprite 56, 144, 466, 6
    PanSprite 56, 176, 456, 6
    PanRepeat 4, 12
    .db $40 + 1 - 1
    PanSprite 56, 208, 43, 0
    PanRepeat 31, 17
Pan25_Page20:
    .db $C5, $2E
    .db $40 + 13 - 1
    PanSprite 51, 32, 40, 12
    PanSprite 51, 224, 40, 12
    PanSprite 51, 256, 40, 12
    PanSprite 45, 128, 392, 10
    PanSprite 45, 160, 404, 10
    PanSprite 46, 80, 398, 6
    PanSprite 46, 112, 400, 9
    PanSprite 46, 144, 406, 9
    PanSprite 46, 192, 396, 6
    PanSprite 56, 96, 402, 6
    PanSprite 56, 128, 388, 6
    PanSprite 56, 160, 394, 6
    PanSprite 56, 192, 390, 6
    PanRepeat 1, 12
    .db $40 + 1 - 1
    PanSprite 46, 176, 61, 3
    PanRepeat 22, 17
    .db $40 + 9 - 1
    PanSprite 33, 176, 319, 5
    PanSprite 133, 176, 318, 5
    PanSprite 133, 112, 316, 11
    PanSprite 117, 176, 271, 5
    PanSprite 117, 128, 270, 5
    PanSprite 101, 208, 284, 14
    PanSprite 85, 160, 268, 11
    PanSprite 85, 128, 265, 5
    PanSprite 69, 160, 264, 5
Pan25_Page21:
    .db $C5, $31
    PanRepeat 37, 0
    .db $40 + 12 - 1
    PanSprite 33, 176, 244, 11
    PanSprite 117, 192, 241, 14
    PanSprite 9, 144, 244, 5
    PanSprite 133, 144, 242, 5
    PanSprite 133, 128, 227, 5
    PanSprite 9, 128, 229, 5
    PanSprite 133, 112, 226, 5
    PanSprite 101, 144, 224, 5
    PanSprite 69, 176, 209, 14
    PanSprite 19, 144, 263, 5
    PanSprite 19, 112, 260, 14
    PanSprite 19, 96, 256, 14
Pan25_Page22:
    .db $C5, $31
    PanRepeat 3, 0
    .db $40 + 1 - 1
    PanSprite 45, 128, 468, 10
    PanRepeat 2, 4
    .db $40 + 3 - 1
    PanSprite 46, 112, 466, 9
    PanSprite 46, 144, 474, 9
    PanSprite 46, 192, 456, 6
    PanRepeat 1, 9
    .db $40 + 3 - 1
    PanSprite 56, 128, 38, 6
    PanSprite 56, 160, 36, 6
    PanSprite 56, 192, 454, 6
    PanRepeat 36, 13
Pan25_Page23:
    .db $C6, $31
    .db $40 + 13 - 1
    PanSprite 50, 32, 40, 12
    PanSprite 50, 224, 40, 12
    PanSprite 50, 256, 40, 12
    PanSprite 45, 128, 492, 10
    PanSprite 45, 160, 478, 10
    PanSprite 46, 80, 408, 6
    PanSprite 46, 112, 386, 9
    PanSprite 46, 144, 476, 9
    PanSprite 46, 192, 410, 6
    PanSprite 56, 96, 502, 6
    PanSprite 56, 128, 494, 6
    PanSprite 56, 160, 384, 6
    PanSprite 56, 192, 486, 6
    PanRepeat 1, 13
    .db $40 + 1 - 1
    PanSprite 46, 176, 43, 3
    PanRepeat 22, 15
    .db $40 + 12 - 1
    PanSprite 32, 176, 244, 11
    PanSprite 116, 192, 241, 14
    PanSprite 8, 144, 244, 5
    PanSprite 132, 144, 242, 5
    PanSprite 132, 128, 227, 5
    PanSprite 8, 128, 229, 5
    PanSprite 132, 112, 226, 5
    PanSprite 100, 144, 224, 5
    PanSprite 68, 176, 209, 14
    PanSprite 18, 144, 263, 5
    PanSprite 18, 112, 260, 14
    PanSprite 18, 96, 256, 14
Pan25_Page24:
    .db $C6, $2F
    PanRepeat 37, 0
    .db $40 + 10 - 1
    PanSprite 32, 192, 246, 5
    PanSprite 18, 208, 247, 5
    PanSprite 132, 176, 220, 5
    PanSprite 132, 144, 204, 11
    PanSprite 84, 144, 228, 5
    PanSprite 116, 96, 216, 14
    PanSprite 116, 160, 203, 5
    PanSprite 84, 192, 202, 5
    PanSprite 68, 192, 200, 11
    PanSprite 68, 160, 198, 5
Pan25_Page25:
    .db $C6, $2F
    PanRepeat 3, 0
    .db $40 + 1 - 1
    PanSprite 45, 128, 38, 10
    PanRepeat 2, 4
    .db $40 + 3 - 1
    PanSprite 46, 112, 474, 9
    PanSprite 46, 144, 456, 9
    PanSprite 46, 192, 454, 6
    PanRepeat 1, 9
    .db $40 + 3 - 1
    PanSprite 56, 128, 466, 6
    PanSprite 56, 160, 468, 6
    PanSprite 56, 192, 36, 6
    PanRepeat 34, 13
Pan25_Page26:
    .db $C7, $32
    .db $40 + 9 - 1
    PanSprite 49, 32, 40, 12
    PanSprite 49, 224, 40, 12
    PanSprite 49, 256, 40, 12
    PanSprite 45, 128, 396, 10
    PanSprite 45, 160, 392, 10
    PanSprite 46, 80, 394, 6
    PanSprite 46, 112, 400, 9
    PanSprite 46, 144, 390, 9
    PanSprite 46, 192, 388, 6
    PanRepeat 1, 13
    .db $40 + 6 - 1
    PanSprite 46, 176, 47, 3
    PanSprite 56, 64, 398, 12
    PanSprite 56, 96, 398, 12
    PanSprite 56, 128, 398, 12
    PanSprite 56, 160, 398, 12
    PanSprite 56, 192, 398, 12
    PanRepeat 17, 15
    .db $40 + 1 - 1
    PanSprite 56, 144, 287, 4
    PanRepeat 4, 32
    .db $40 + 1 - 1
    PanSprite 56, 160, 302, 10
    PanRepeat 1, 36
    .db $40 + 10 - 1
    PanSprite 31, 192, 246, 5
    PanSprite 17, 208, 247, 5
    PanSprite 131, 176, 220, 5
    PanSprite 131, 144, 204, 11
    PanSprite 83, 144, 228, 5
    PanSprite 115, 96, 216, 14
    PanSprite 115, 160, 203, 5
    PanSprite 83, 192, 202, 5
    PanSprite 67, 192, 200, 11
    PanSprite 67, 160, 198, 5
Pan25_Page27:
    .db $C7, $2F
    PanRepeat 40, 0
    .db $40 + 7 - 1
    PanSprite 131, 160, 262, 11
    PanSprite 131, 96, 260, 11
    PanSprite 115, 176, 258, 5
    PanSprite 115, 112, 257, 5
    PanSprite 99, 192, 256, 5
    PanSprite 83, 160, 207, 5
    PanSprite 67, 208, 206, 5
Pan25_Page28:
    .db $C7, $2F
    PanRepeat 6, 0
    .db $40 + 3 - 1
    PanSprite 46, 112, 36, 9
    PanSprite 46, 144, 38, 9
    PanSprite 46, 192, 454, 6
    PanRepeat 38, 9
Pan25_Page29:
    .db $C8, $2F
    .db $40 + 9 - 1
    PanSprite 48, 32, 40, 12
    PanSprite 48, 224, 40, 12
    PanSprite 48, 256, 40, 12
    PanSprite 45, 128, 466, 10
    PanSprite 45, 160, 476, 10
    PanSprite 46, 80, 486, 6
    PanSprite 46, 112, 456, 9
    PanSprite 46, 144, 478, 9
    PanSprite 46, 192, 474, 6
    PanRepeat 1, 9
    .db $40 + 6 - 1
    PanSprite 46, 176, 43, 3
    PanSprite 56, 64, 468, 12
    PanSprite 56, 96, 468, 12
    PanSprite 56, 128, 468, 12
    PanSprite 56, 160, 468, 12
    PanSprite 56, 192, 468, 12
    PanRepeat 24, 16
    .db $40 + 7 - 1
    PanSprite 130, 160, 262, 11
    PanSprite 130, 96, 260, 11
    PanSprite 114, 176, 258, 5
    PanSprite 114, 112, 257, 5
    PanSprite 98, 192, 256, 5
    PanSprite 82, 160, 207, 5
    PanSprite 66, 208, 206, 5
Pan25_Page30:
    .db $C8, $31
    PanRepeat 40, 0
    .db $40 + 9 - 1
    PanSprite 30, 176, 319, 5
    PanSprite 130, 176, 318, 5
    PanSprite 130, 112, 316, 11
    PanSprite 114, 176, 271, 5
    PanSprite 114, 128, 270, 5
    PanSprite 98, 208, 284, 14
    PanSprite 82, 160, 268, 11
    PanSprite 82, 128, 265, 5
    PanSprite 66, 160, 264, 5
Pan25_Page31:
    .db $C8, $31
    PanRepeat 6, 0
    .db $40 + 3 - 1
    PanSprite 46, 112, 454, 9
    PanSprite 46, 144, 36, 9
    PanSprite 46, 192, 38, 6
    PanRepeat 40, 9
Pan25_Page32:
    .db $C9, $33
    .db $40 + 7 - 1
    PanSprite 47, 32, 40, 12
    PanSprite 47, 224, 40, 12
    PanSprite 47, 256, 40, 12
    PanSprite 45, 144, 502, 10
    PanSprite 46, 80, 386, 6
    PanSprite 46, 128, 492, 9
    PanSprite 46, 192, 384, 6
    PanRepeat 1, 9
    .db $40 + 10 - 1
    PanSprite 45, 128, 62, 3
    PanSprite 45, 176, 47, 4
    PanSprite 46, 112, 56, 1
    PanSprite 46, 160, 61, 1
    PanSprite 46, 176, 196, 3
    PanSprite 56, 64, 494, 12
    PanSprite 56, 96, 494, 12
    PanSprite 56, 128, 494, 12
    PanSprite 56, 160, 494, 12
    PanSprite 56, 192, 494, 12
    PanRepeat 24, 16
    .db $40 + 9 - 1
    PanSprite 29, 176, 319, 5
    PanSprite 129, 176, 318, 5
    PanSprite 129, 112, 316, 11
    PanSprite 113, 176, 271, 5
    PanSprite 113, 128, 270, 5
    PanSprite 97, 208, 284, 14
    PanSprite 81, 160, 268, 11
    PanSprite 81, 128, 265, 5
    PanSprite 65, 160, 264, 5
Pan25_Page33:
    .db $C9, $36
    PanRepeat 42, 0
    .db $40 + 12 - 1
    PanSprite 29, 176, 244, 11
    PanSprite 113, 192, 241, 14
    PanSprite 7, 144, 244, 5
    PanSprite 129, 144, 242, 5
    PanSprite 129, 128, 227, 5
    PanSprite 7, 128, 229, 5
    PanSprite 129, 112, 226, 5
    PanSprite 97, 144, 224, 5
    PanSprite 65, 176, 209, 14
    PanSprite 16, 144, 263, 5
    PanSprite 16, 112, 260, 14
    PanSprite 16, 96, 256, 14
Pan25_Page34:
    .db $C9, $36
    PanRepeat 5, 0
    .db $40 + 2 - 1
    PanSprite 46, 128, 36, 9
    PanSprite 46, 192, 38, 6
    PanRepeat 5, 7
    .db $40 + 1 - 1
    PanSprite 46, 176, 43, 3
    PanRepeat 41, 13
Pan25_Page35:
    .db $BA, $35
    .db $40 + 53 - 1
    PanSprite 62, 32, 40, 12
    PanSprite 62, 224, 40, 12
    PanSprite 62, 256, 40, 12
    PanSprite 45, 128, 388, 10
    PanSprite 45, 160, 474, 10
    PanSprite 46, 80, 478, 6
    PanSprite 46, 144, 466, 10
    PanSprite 46, 192, 486, 6
    PanSprite 56, 80, 476, 6
    PanSprite 56, 128, 456, 9
    PanSprite 56, 192, 454, 6
    PanSprite 45, 192, 240, 4
    PanSprite 46, 112, 225, 5
    PanSprite 46, 128, 266, 3
    PanSprite 46, 176, 313, 4
    PanSprite 56, 112, 315, 1
    PanSprite 56, 160, 259, 1
    PanSprite 56, 176, 231, 3
    PanSprite 63, 64, 468, 12
    PanSprite 63, 96, 468, 12
    PanSprite 63, 128, 468, 12
    PanSprite 63, 160, 468, 12
    PanSprite 63, 192, 468, 12
    PanSprite 38, 128, 208, 2
    PanSprite 38, 96, 192, 8
    PanSprite 0, 208, 305, 15
    PanSprite 23, 192, 308, 13
    PanSprite 23, 176, 293, 13
    PanSprite 12, 192, 306, 3
    PanSprite 12, 176, 291, 4
    PanSprite 0, 192, 304, 3
    PanSprite 0, 176, 289, 3
    PanSprite 0, 160, 288, 16
    PanSprite 122, 128, 222, 2
    PanSprite 0, 128, 272, 18
    PanSprite 74, 192, 248, 17
    PanSprite 74, 160, 232, 17
    PanSprite 74, 144, 217, 15
    PanSprite 63, 144, 287, 4
    PanSprite 45, 96, 194, 11
    PanSprite 63, 160, 302, 10
    PanSprite 44, 176, 244, 11
    PanSprite 128, 192, 241, 14
    PanSprite 15, 144, 244, 5
    PanSprite 6, 144, 242, 5
    PanSprite 6, 128, 227, 5
    PanSprite 15, 128, 229, 5
    PanSprite 6, 112, 226, 5
    PanSprite 112, 144, 224, 5
    PanSprite 80, 176, 209, 14
    PanSprite 28, 144, 263, 5
    PanSprite 28, 112, 260, 14
    PanSprite 28, 96, 256, 14
Pan25_Page36:
    .db $BA, $33
    PanRepeat 41, 0
    .db $40 + 10 - 1
    PanSprite 44, 192, 246, 5
    PanSprite 28, 208, 247, 5
    PanSprite 6, 176, 220, 5
    PanSprite 6, 144, 204, 11
    PanSprite 96, 144, 228, 5
    PanSprite 128, 96, 216, 14
    PanSprite 128, 160, 203, 5
    PanSprite 96, 192, 202, 5
    PanSprite 80, 192, 200, 11
    PanSprite 80, 160, 198, 5
Pan25_Page37:
    .db $BA, $33
    PanRepeat 3, 0
    .db $40 + 1 - 1
    PanSprite 45, 128, 38, 10
    PanRepeat 2, 4
    .db $40 + 1 - 1
    PanSprite 46, 144, 494, 10
    PanRepeat 2, 7
    .db $40 + 3 - 1
    PanSprite 56, 128, 36, 9
    PanSprite 56, 192, 492, 6
    PanSprite 45, 192, 43, 4
    PanRepeat 5, 12
    .db $40 + 1 - 1
    PanSprite 56, 176, 45, 3
    PanRepeat 33, 18
Pan25_Page38:
    .db $BB, $33
    .db $40 + 23 - 1
    PanSprite 61, 32, 40, 12
    PanSprite 61, 224, 40, 12
    PanSprite 61, 256, 40, 12
    PanSprite 45, 128, 396, 10
    PanSprite 45, 160, 384, 10
    PanSprite 46, 80, 386, 6
    PanSprite 46, 144, 398, 10
    PanSprite 46, 192, 394, 6
    PanSprite 56, 80, 390, 6
    PanSprite 56, 128, 502, 9
    PanSprite 56, 192, 392, 6
    PanSprite 45, 192, 240, 4
    PanSprite 46, 112, 62, 5
    PanSprite 46, 128, 47, 3
    PanSprite 46, 176, 449, 4
    PanSprite 56, 112, 61, 1
    PanSprite 56, 160, 56, 1
    PanSprite 56, 176, 196, 3
    PanSprite 63, 64, 400, 12
    PanSprite 63, 96, 400, 12
    PanSprite 63, 128, 400, 12
    PanSprite 63, 160, 400, 12
    PanSprite 63, 192, 400, 12
    PanRepeat 18, 23
    .db $40 + 10 - 1
    PanSprite 43, 192, 246, 5
    PanSprite 27, 208, 247, 5
    PanSprite 5, 176, 220, 5
    PanSprite 5, 144, 204, 11
    PanSprite 95, 144, 228, 5
    PanSprite 127, 96, 216, 14
    PanSprite 127, 160, 203, 5
    PanSprite 95, 192, 202, 5
    PanSprite 79, 192, 200, 11
    PanSprite 79, 160, 198, 5
Pan25_Page39:
    .db $BB, $30
    PanRepeat 41, 0
    .db $40 + 7 - 1
    PanSprite 5, 160, 262, 11
    PanSprite 5, 96, 260, 11
    PanSprite 127, 176, 258, 5
    PanSprite 127, 112, 257, 5
    PanSprite 111, 192, 256, 5
    PanSprite 95, 160, 207, 5
    PanSprite 79, 208, 206, 5
Pan25_Page40:
    .db $BB, $30
    PanRepeat 3, 0
    .db $40 + 1 - 1
    PanSprite 45, 128, 456, 10
    PanRepeat 2, 4
    .db $40 + 1 - 1
    PanSprite 46, 144, 36, 10
    PanRepeat 2, 7
    .db $40 + 3 - 1
    PanSprite 56, 128, 454, 9
    PanSprite 56, 192, 38, 6
    PanSprite 45, 192, 43, 4
    PanRepeat 5, 12
    .db $40 + 1 - 1
    PanSprite 56, 176, 45, 3
    PanRepeat 30, 18
Pan25_Page41:
    .db $BC, $2F
    .db $40 + 22 - 1
    PanSprite 60, 32, 40, 12
    PanSprite 60, 224, 40, 12
    PanSprite 60, 256, 40, 12
    PanSprite 45, 128, 492, 10
    PanSprite 45, 160, 474, 10
    PanSprite 46, 80, 494, 6
    PanSprite 46, 128, 388, 10
    PanSprite 46, 160, 466, 10
    PanSprite 46, 192, 402, 6
    PanSprite 56, 80, 476, 6
    PanSprite 56, 112, 468, 6
    PanSprite 56, 192, 478, 6
    PanSprite 45, 192, 240, 4
    PanSprite 46, 112, 231, 5
    PanSprite 56, 144, 259, 3
    PanSprite 56, 160, 225, 1
    PanSprite 56, 176, 266, 3
    PanSprite 63, 64, 486, 12
    PanSprite 63, 96, 486, 12
    PanSprite 63, 128, 486, 12
    PanSprite 63, 160, 486, 12
    PanSprite 63, 192, 486, 12
    PanRepeat 18, 23
    .db $40 + 7 - 1
    PanSprite 4, 160, 262, 11
    PanSprite 4, 96, 260, 11
    PanSprite 126, 176, 258, 5
    PanSprite 126, 112, 257, 5
    PanSprite 110, 192, 256, 5
    PanSprite 94, 160, 207, 5
    PanSprite 78, 208, 206, 5
Pan25_Page42:
    .db $BC, $31
    PanRepeat 40, 0
    .db $40 + 9 - 1
    PanSprite 42, 176, 319, 5
    PanSprite 4, 176, 318, 5
    PanSprite 4, 112, 316, 11
    PanSprite 126, 176, 271, 5
    PanSprite 126, 128, 270, 5
    PanSprite 110, 208, 284, 14
    PanSprite 94, 160, 268, 11
    PanSprite 94, 128, 265, 5
    PanSprite 78, 160, 264, 5
Pan25_Page43:
    .db $BC, $31
    PanRepeat 3, 0
    .db $40 + 1 - 1
    PanSprite 45, 128, 36, 10
    PanRepeat 6, 4
    .db $40 + 3 - 1
    PanSprite 56, 112, 454, 6
    PanSprite 56, 192, 38, 6
    PanSprite 45, 192, 47, 4
    PanRepeat 1, 13
    .db $40 + 1 - 1
    PanSprite 56, 144, 45, 3
    PanRepeat 1, 15
    .db $40 + 1 - 1
    PanSprite 56, 176, 43, 3
    PanRepeat 32, 17
Pan25_Page44:
    .db $BD, $31
    .db $40 + 22 - 1
    PanSprite 59, 32, 40, 12
    PanSprite 59, 224, 40, 12
    PanSprite 59, 256, 40, 12
    PanSprite 45, 128, 396, 10
    PanSprite 45, 160, 384, 10
    PanSprite 46, 80, 400, 6
    PanSprite 46, 128, 502, 10
    PanSprite 46, 160, 390, 10
    PanSprite 46, 192, 386, 6
    PanSprite 56, 80, 456, 6
    PanSprite 56, 160, 392, 7
    PanSprite 56, 192, 398, 6
    PanSprite 45, 192, 240, 4
    PanSprite 46, 112, 61, 5
    PanSprite 56, 112, 62, 0
    PanSprite 56, 128, 56, 1
    PanSprite 56, 144, 196, 3
    PanSprite 63, 64, 394, 12
    PanSprite 63, 96, 394, 12
    PanSprite 63, 128, 394, 12
    PanSprite 63, 160, 394, 12
    PanSprite 63, 192, 394, 12
    PanRepeat 18, 22
    .db $40 + 9 - 1
    PanSprite 41, 176, 319, 5
    PanSprite 3, 176, 318, 5
    PanSprite 3, 112, 316, 11
    PanSprite 125, 176, 271, 5
    PanSprite 125, 128, 270, 5
    PanSprite 109, 208, 284, 14
    PanSprite 93, 160, 268, 11
    PanSprite 93, 128, 265, 5
    PanSprite 77, 160, 264, 5
Pan25_Page45:
    .db $BD, $34
    PanRepeat 40, 0
    .db $40 + 12 - 1
    PanSprite 41, 176, 244, 11
    PanSprite 125, 192, 241, 14
    PanSprite 14, 144, 244, 5
    PanSprite 3, 144, 242, 5
    PanSprite 3, 128, 227, 5
    PanSprite 14, 128, 229, 5
    PanSprite 3, 112, 226, 5
    PanSprite 109, 144, 224, 5
    PanSprite 77, 176, 209, 14
    PanSprite 26, 144, 263, 5
    PanSprite 26, 112, 260, 14
    PanSprite 26, 96, 256, 14
Pan25_Page46:
    .db $BD, $34
    PanRepeat 3, 0
    .db $40 + 1 - 1
    PanSprite 45, 128, 38, 10
    PanRepeat 6, 4
    .db $40 + 3 - 1
    PanSprite 56, 160, 36, 7
    PanSprite 56, 192, 454, 6
    PanSprite 45, 192, 47, 4
    PanRepeat 2, 13
    .db $40 + 2 - 1
    PanSprite 56, 128, 43, 1
    PanSprite 56, 144, 45, 3
    PanRepeat 35, 17
Pan25_Page47:
    .db $BE, $35
    .db $40 + 23 - 1
    PanSprite 58, 32, 40, 12
    PanSprite 58, 224, 40, 12
    PanSprite 58, 256, 40, 12
    PanSprite 45, 128, 466, 10
    PanSprite 45, 160, 486, 10
    PanSprite 46, 80, 492, 6
    PanSprite 46, 144, 478, 10
    PanSprite 46, 192, 476, 6
    PanSprite 56, 80, 474, 6
    PanSprite 56, 160, 468, 7
    PanSprite 56, 192, 388, 6
    PanSprite 45, 192, 240, 4
    PanSprite 46, 112, 313, 5
    PanSprite 46, 128, 225, 3
    PanSprite 46, 176, 266, 4
    PanSprite 56, 112, 315, 0
    PanSprite 56, 128, 259, 1
    PanSprite 56, 144, 231, 3
    PanSprite 63, 64, 494, 12
    PanSprite 63, 96, 494, 12
    PanSprite 63, 128, 494, 12
    PanSprite 63, 160, 494, 12
    PanSprite 63, 192, 494, 12
    PanRepeat 18, 22
    .db $40 + 12 - 1
    PanSprite 40, 176, 244, 11
    PanSprite 124, 192, 241, 14
    PanSprite 13, 144, 244, 5
    PanSprite 2, 144, 242, 5
    PanSprite 2, 128, 227, 5
    PanSprite 13, 128, 229, 5
    PanSprite 2, 112, 226, 5
    PanSprite 108, 144, 224, 5
    PanSprite 76, 176, 209, 14
    PanSprite 25, 144, 263, 5
    PanSprite 25, 112, 260, 14
    PanSprite 25, 96, 256, 14
Pan25_Page48:
    .db $BE, $33
    PanRepeat 41, 0
    .db $40 + 10 - 1
    PanSprite 40, 192, 246, 5
    PanSprite 25, 208, 247, 5
    PanSprite 2, 176, 220, 5
    PanSprite 2, 144, 204, 11
    PanSprite 92, 144, 228, 5
    PanSprite 124, 96, 216, 14
    PanSprite 124, 160, 203, 5
    PanSprite 92, 192, 202, 5
    PanSprite 76, 192, 200, 11
    PanSprite 76, 160, 198, 5
Pan25_Page49:
    .db $BE, $33
    PanRepeat 3, 0
    .db $40 + 1 - 1
    PanSprite 45, 128, 38, 10
    PanRepeat 2, 4
    .db $40 + 1 - 1
    PanSprite 46, 144, 454, 10
    PanRepeat 2, 7
    .db $40 + 3 - 1
    PanSprite 56, 160, 456, 7
    PanSprite 56, 192, 36, 6
    PanSprite 45, 192, 43, 4
    PanRepeat 4, 12
    .db $40 + 2 - 1
    PanSprite 56, 128, 45, 1
    PanSprite 56, 144, 47, 3
    PanRepeat 33, 18
Pan25_Page50:
    .db $BF, $33
    .db $40 + 23 - 1
    PanSprite 57, 32, 40, 12
    PanSprite 57, 224, 40, 12
    PanSprite 57, 256, 40, 12
    PanSprite 45, 128, 394, 10
    PanSprite 45, 160, 384, 10
    PanSprite 46, 80, 398, 6
    PanSprite 46, 144, 502, 10
    PanSprite 46, 192, 392, 6
    PanSprite 56, 80, 390, 6
    PanSprite 56, 144, 386, 7
    PanSprite 56, 192, 400, 6
    PanSprite 45, 192, 240, 4
    PanSprite 46, 112, 62, 5
    PanSprite 46, 128, 56, 3
    PanSprite 46, 176, 196, 4
    PanSprite 56, 112, 451, 0
    PanSprite 56, 128, 61, 3
    PanSprite 56, 176, 449, 1
    PanSprite 63, 64, 396, 12
    PanSprite 63, 96, 396, 12
    PanSprite 63, 128, 396, 12
    PanSprite 63, 160, 396, 12
    PanSprite 63, 192, 396, 12
    PanRepeat 18, 23
    .db $40 + 10 - 1
    PanSprite 39, 192, 246, 5
    PanSprite 24, 208, 247, 5
    PanSprite 1, 176, 220, 5
    PanSprite 1, 144, 204, 11
    PanSprite 91, 144, 228, 5
    PanSprite 123, 96, 216, 14
    PanSprite 123, 160, 203, 5
    PanSprite 91, 192, 202, 5
    PanSprite 75, 192, 200, 11
    PanSprite 75, 160, 198, 5
Pan25_Page51:
    .db $BF, $30
    PanRepeat 41, 0
    .db $40 + 7 - 1
    PanSprite 1, 160, 262, 11
    PanSprite 1, 96, 260, 11
    PanSprite 123, 176, 258, 5
    PanSprite 123, 112, 257, 5
    PanSprite 107, 192, 256, 5
    PanSprite 91, 160, 207, 5
    PanSprite 75, 208, 206, 5
Pan25_Page52:
    .db $BF, $30
    PanRepeat 3, 0
    .db $40 + 1 - 1
    PanSprite 45, 128, 456, 10
    PanRepeat 2, 4
    .db $40 + 1 - 1
    PanSprite 46, 144, 454, 10
    PanRepeat 2, 7
    .db $40 + 3 - 1
    PanSprite 56, 144, 36, 7
    PanSprite 56, 192, 38, 6
    PanSprite 45, 192, 47, 4
    PanRepeat 4, 12
    .db $40 + 2 - 1
    PanSprite 56, 128, 45, 3
    PanSprite 56, 176, 43, 1
    PanRepeat 30, 18
Pan25_Page53:
    .db $C0, $2A
    .db $40 + 17 - 1
    PanSprite 56, 32, 40, 12
    PanSprite 56, 224, 40, 12
    PanSprite 56, 256, 40, 12
    PanSprite 45, 128, 492, 10
    PanSprite 45, 160, 476, 10
    PanSprite 46, 80, 478, 6
    PanSprite 46, 144, 474, 10
    PanSprite 46, 192, 466, 6
    PanSprite 56, 80, 486, 6
    PanSprite 56, 112, 468, 6
    PanSprite 56, 144, 388, 6
    PanSprite 56, 176, 494, 6
    PanSprite 45, 192, 240, 4
    PanSprite 46, 112, 225, 5
    PanSprite 46, 128, 266, 3
    PanSprite 46, 176, 231, 4
    PanSprite 56, 208, 259, 0
    PanRepeat 18, 23
    .db $40 + 7 - 1
    PanSprite 0, 160, 262, 11
    PanSprite 0, 96, 260, 11
    PanSprite 122, 176, 258, 5
    PanSprite 122, 112, 257, 5
    PanSprite 106, 192, 256, 5
    PanSprite 90, 160, 207, 5
    PanSprite 74, 208, 206, 5
Pan25_Counts:
    .db $46, $02
Pan25_Destinations:
    .dw $0900, $0940, $0980, $09C0, $0AC0, $0B40, $0BC0, $0E00
    .dw $0F40, $0F80, $3100, $3840, $39C0, $3C00, $40C0, $4280
    .dw $4E40, $4EC0, $6000, $6040, $6080, $60C0, $6100, $6140
    .dw $6180, $61C0, $6200, $6240, $6280, $62C0, $6300, $6340
    .dw $6380, $63C0, $6400, $6440, $6480, $64C0, $6500, $6540
    .dw $6580, $65C0, $6600, $6640, $6680, $66C0, $7040, $70C0
    .dw $7180, $71C0, $7200, $7240, $7480, $74C0, $7500, $7540
    .dw $7680, $76C0, $7700, $7740, $7780, $77C0, $7980, $79C0
    .dw $7B00, $7B40, $7B80, $7BC0, $7D80, $7DC0
Pan25_Colors:
    .db $00, $F1
Pan25_OriginField:
    .dw $0E28
Pan25_Commands:
    ; Field 3624
    .db $00, $10
    .db $00
    ; Field 3628
    .db $04, $0B
    PanUpload 58, 193, 6, 190, 1
    PanUpload 59, 164, 7, 190, 1
    PanUpload 60, 73, 5, 222, 1
    PanUpload 61, 73, 6, 222, 1
    PanUpload 62, 75, 8, 222, 1
    PanUpload 63, 89, 9, 222, 1
    PanUpload 64, 0, 3, 206, 1
    PanUpload 65, 0, 4, 206, 1
    PanUpload 4, 95, 7, 222, 1
    PanUpload 5, 103, 0, 184, 0
    PanUpload 6, 194, 9, 206, 1
    ; Field 3632
    .db $08, $2E
    PanUpload 0, 283, 0, 184, 0
    PanUpload 1, 283, 0, 184, 0
    PanUpload 2, 94, 8, 190, 1
    PanUpload 3, 282, 9, 190, 1
    PanUpload 48, 70, 10, 222, 1
    PanUpload 49, 71, 11, 222, 1
    PanUpload 50, 0, 10, 206, 1
    PanUpload 51, 0, 11, 206, 1
    PanUpload 52, 184, 5, 206, 1
    PanUpload 53, 138, 6, 206, 1
    PanUpload 54, 121, 7, 206, 1
    PanUpload 55, 218, 8, 206, 1
    PanUpload 56, 0, 3, 222, 1
    PanUpload 57, 73, 4, 222, 1
    .db $00
    ; Field 3656
    .db $20, $13
    PanUpload 40, 184, 5, 207, 1
    PanUpload 41, 138, 6, 207, 1
    PanUpload 9, 194, 9, 207, 1
    .db $01
    ; Field 3657
    .db $21, $2E
    PanUpload 66, 193, 6, 190, 1
    PanUpload 67, 163, 7, 190, 1
    PanUpload 68, 106, 7, 206, 1
    PanUpload 69, 218, 8, 206, 1
    PanUpload 18, 70, 10, 222, 1
    PanUpload 19, 72, 11, 222, 1
    PanUpload 7, 96, 7, 222, 1
    PanUpload 34, 0, 10, 207, 1
    PanUpload 35, 0, 11, 207, 1
    PanUpload 36, 0, 3, 207, 1
    PanUpload 37, 0, 4, 207, 1
    PanUpload 38, 121, 7, 207, 1
    PanUpload 39, 218, 8, 207, 1
    PanUpload 8, 98, 7, 223, 1
    .db $01
    ; Field 3658
    .db $22, $3E
    PanUpload 20, 281, 0, 184, 0
    PanUpload 21, 281, 0, 184, 0
    PanUpload 22, 0, 3, 223, 1
    PanUpload 23, 86, 4, 223, 1
    PanUpload 24, 88, 8, 223, 1
    PanUpload 25, 90, 9, 223, 1
    PanUpload 26, 94, 8, 191, 1
    PanUpload 27, 282, 9, 191, 1
    PanUpload 28, 193, 6, 191, 1
    PanUpload 29, 164, 7, 191, 1
    PanUpload 30, 86, 5, 223, 1
    PanUpload 31, 79, 6, 223, 1
    PanUpload 32, 83, 10, 223, 1
    PanUpload 33, 85, 11, 223, 1
    .db $02
    .db $02
    ; Field 3659
    .db $23, $10
    .db $03
    ; Field 3662
    .db $26, $20
    .db $03
    ; Field 3663
    .db $27, $10
    .db $04
    ; Field 3665
    .db $29, $03
    PanUpload 18, 184, 5, 208, 1
    PanUpload 19, 138, 6, 208, 1
    PanUpload 7, 194, 9, 208, 1
    ; Field 3666
    .db $2A, $2E
    PanUpload 0, 82, 10, 223, 1
    PanUpload 1, 84, 11, 223, 1
    PanUpload 2, 86, 5, 223, 1
    PanUpload 3, 80, 6, 223, 1
    PanUpload 48, 193, 6, 191, 1
    PanUpload 49, 163, 7, 191, 1
    PanUpload 50, 106, 7, 207, 1
    PanUpload 51, 218, 8, 207, 1
    PanUpload 4, 97, 7, 223, 1
    PanUpload 66, 94, 8, 192, 1
    PanUpload 67, 282, 9, 192, 1
    PanUpload 68, 263, 9, 224, 1
    PanUpload 69, 248, 10, 224, 1
    PanUpload 6, 280, 11, 224, 1
    .db $04
    ; Field 3667
    .db $2B, $3E
    PanUpload 52, 180, 7, 224, 1
    PanUpload 53, 299, 8, 224, 1
    PanUpload 54, 0, 3, 224, 1
    PanUpload 55, 299, 4, 224, 1
    PanUpload 56, 121, 7, 208, 1
    PanUpload 57, 218, 8, 208, 1
    PanUpload 58, 0, 10, 208, 1
    PanUpload 59, 0, 11, 208, 1
    PanUpload 60, 299, 5, 224, 1
    PanUpload 61, 236, 6, 224, 1
    PanUpload 62, 193, 6, 192, 1
    PanUpload 63, 164, 7, 192, 1
    PanUpload 64, 0, 3, 208, 1
    PanUpload 65, 0, 4, 208, 1
    .db $05
    .db $05
    ; Field 3668
    .db $2C, $10
    .db $06
    ; Field 3670
    .db $2E, $20
    .db $06
    ; Field 3671
    .db $2F, $10
    .db $07
    ; Field 3674
    .db $32, $03
    PanUpload 38, 1, 10, 209, 1
    PanUpload 39, 3, 11, 209, 1
    PanUpload 9, 195, 9, 209, 1
    ; Field 3675
    .db $33, $2E
    PanUpload 0, 193, 6, 192, 1
    PanUpload 1, 163, 7, 192, 1
    PanUpload 2, 299, 5, 224, 1
    PanUpload 3, 240, 6, 224, 1
    PanUpload 48, 217, 7, 224, 1
    PanUpload 49, 299, 8, 224, 1
    PanUpload 50, 263, 9, 224, 1
    PanUpload 51, 256, 10, 224, 1
    PanUpload 4, 273, 11, 224, 1
    PanUpload 34, 94, 8, 193, 1
    PanUpload 35, 282, 9, 193, 1
    PanUpload 36, 262, 9, 225, 1
    PanUpload 37, 247, 10, 225, 1
    PanUpload 8, 279, 11, 225, 1
    .db $07
    ; Field 3676
    .db $34, $3E
    PanUpload 20, 298, 5, 225, 1
    PanUpload 21, 235, 6, 225, 1
    PanUpload 22, 179, 7, 225, 1
    PanUpload 23, 298, 8, 225, 1
    PanUpload 24, 193, 6, 193, 1
    PanUpload 25, 164, 7, 193, 1
    PanUpload 26, 122, 7, 209, 1
    PanUpload 27, 221, 8, 209, 1
    PanUpload 28, 0, 3, 209, 1
    PanUpload 29, 4, 4, 209, 1
    PanUpload 30, 0, 3, 225, 1
    PanUpload 31, 298, 4, 225, 1
    PanUpload 32, 185, 5, 209, 1
    PanUpload 33, 139, 6, 209, 1
    .db $08
    .db $08
    ; Field 3677
    .db $35, $10
    .db $09
    ; Field 3678
    .db $36, $20
    .db $09
    ; Field 3679
    .db $37, $10
    .db $0A
    ; Field 3683
    .db $3B, $04
    PanUpload 40, 0, 3, 210, 1
    PanUpload 41, 8, 4, 210, 1
    PanUpload 4, 196, 9, 210, 1
    PanUpload 6, 278, 11, 226, 1
    ; Field 3684
    .db $3C, $2E
    PanUpload 0, 193, 6, 193, 1
    PanUpload 1, 163, 7, 193, 1
    PanUpload 2, 107, 7, 209, 1
    PanUpload 3, 221, 8, 209, 1
    PanUpload 48, 1, 10, 209, 1
    PanUpload 49, 2, 11, 209, 1
    PanUpload 50, 216, 7, 225, 1
    PanUpload 51, 298, 8, 225, 1
    PanUpload 52, 262, 9, 225, 1
    PanUpload 53, 255, 10, 225, 1
    PanUpload 68, 94, 8, 194, 1
    PanUpload 69, 282, 9, 194, 1
    PanUpload 18, 0, 3, 226, 1
    PanUpload 19, 297, 4, 226, 1
    .db $0A
    ; Field 3685
    .db $3D, $3E
    PanUpload 54, 186, 5, 210, 1
    PanUpload 55, 140, 6, 210, 1
    PanUpload 56, 123, 7, 210, 1
    PanUpload 57, 220, 8, 210, 1
    PanUpload 58, 261, 9, 226, 1
    PanUpload 59, 246, 10, 226, 1
    PanUpload 60, 193, 6, 194, 1
    PanUpload 61, 164, 7, 194, 1
    PanUpload 62, 178, 7, 226, 1
    PanUpload 63, 297, 8, 226, 1
    PanUpload 64, 7, 10, 210, 1
    PanUpload 65, 5, 11, 210, 1
    PanUpload 66, 297, 5, 226, 1
    PanUpload 67, 234, 6, 226, 1
    .db $0B
    .db $0B
    ; Field 3686
    .db $3E, $30
    .db $0C
    .db $0C
    ; Field 3687
    .db $3F, $10
    .db $0D
    ; Field 3692
    .db $44, $05
    PanUpload 36, 193, 6, 195, 1
    PanUpload 37, 164, 7, 195, 1
    PanUpload 9, 197, 9, 211, 1
    PanUpload 10, 187, 5, 211, 1
    PanUpload 11, 277, 11, 227, 1
    ; Field 3693
    .db $45, $2E
    PanUpload 0, 193, 6, 194, 1
    PanUpload 1, 163, 7, 194, 1
    PanUpload 2, 108, 7, 210, 1
    PanUpload 3, 220, 8, 210, 1
    PanUpload 48, 215, 7, 226, 1
    PanUpload 49, 297, 8, 226, 1
    PanUpload 50, 261, 9, 226, 1
    PanUpload 51, 254, 10, 226, 1
    PanUpload 52, 7, 10, 210, 1
    PanUpload 53, 6, 11, 210, 1
    PanUpload 7, 272, 11, 226, 1
    PanUpload 34, 260, 9, 227, 1
    PanUpload 35, 245, 10, 227, 1
    PanUpload 8, 135, 6, 211, 1
    .db $0D
    ; Field 3694
    .db $46, $3E
    PanUpload 20, 10, 10, 211, 1
    PanUpload 21, 11, 11, 211, 1
    PanUpload 22, 124, 7, 211, 1
    PanUpload 23, 219, 8, 211, 1
    PanUpload 24, 295, 5, 227, 1
    PanUpload 25, 233, 6, 227, 1
    PanUpload 26, 0, 3, 227, 1
    PanUpload 27, 295, 4, 227, 1
    PanUpload 28, 94, 8, 195, 1
    PanUpload 29, 282, 9, 195, 1
    PanUpload 30, 177, 7, 227, 1
    PanUpload 31, 295, 8, 227, 1
    PanUpload 32, 0, 3, 211, 1
    PanUpload 33, 13, 4, 211, 1
    .db $0E
    .db $0E
    ; Field 3695
    .db $47, $30
    .db $0F
    .db $0F
    ; Field 3696
    .db $48, $10
    .db $10
    ; Field 3701
    .db $4D, $05
    PanUpload 18, 15, 10, 212, 1
    PanUpload 19, 16, 11, 212, 1
    PanUpload 7, 188, 5, 212, 1
    PanUpload 12, 276, 11, 228, 1
    PanUpload 13, 155, 6, 212, 1
    ; Field 3702
    .db $4E, $2E
    PanUpload 0, 109, 7, 211, 1
    PanUpload 1, 219, 8, 211, 1
    PanUpload 2, 9, 10, 211, 1
    PanUpload 3, 12, 11, 211, 1
    PanUpload 48, 193, 6, 195, 1
    PanUpload 49, 163, 7, 195, 1
    PanUpload 50, 267, 9, 227, 1
    PanUpload 51, 253, 10, 227, 1
    PanUpload 52, 214, 7, 227, 1
    PanUpload 53, 295, 8, 227, 1
    PanUpload 4, 271, 11, 227, 1
    PanUpload 68, 0, 3, 228, 1
    PanUpload 69, 294, 4, 228, 1
    PanUpload 6, 198, 9, 212, 1
    .db $10
    ; Field 3703
    .db $4F, $3E
    PanUpload 54, 259, 9, 228, 1
    PanUpload 55, 244, 10, 228, 1
    PanUpload 56, 94, 8, 196, 1
    PanUpload 57, 282, 9, 196, 1
    PanUpload 58, 125, 7, 212, 1
    PanUpload 59, 222, 8, 212, 1
    PanUpload 60, 294, 5, 228, 1
    PanUpload 61, 232, 6, 228, 1
    PanUpload 62, 193, 6, 196, 1
    PanUpload 63, 164, 7, 196, 1
    PanUpload 64, 0, 3, 212, 1
    PanUpload 65, 18, 4, 212, 1
    PanUpload 66, 176, 7, 228, 1
    PanUpload 67, 294, 8, 228, 1
    .db $11
    .db $11
    ; Field 3704
    .db $50, $30
    .db $12
    .db $12
    ; Field 3705
    .db $51, $10
    .db $13
    ; Field 3710
    .db $56, $06
    PanUpload 36, 293, 4, 229, 1
    PanUpload 37, 293, 4, 229, 1
    PanUpload 38, 94, 8, 197, 1
    PanUpload 39, 282, 9, 197, 1
    PanUpload 40, 126, 7, 213, 1
    PanUpload 41, 223, 8, 213, 1
    ; Field 3711
    .db $57, $2E
    PanUpload 0, 294, 5, 228, 1
    PanUpload 1, 239, 6, 228, 1
    PanUpload 2, 14, 10, 212, 1
    PanUpload 3, 17, 11, 212, 1
    PanUpload 48, 193, 6, 196, 1
    PanUpload 49, 163, 7, 196, 1
    PanUpload 50, 266, 9, 228, 1
    PanUpload 51, 252, 10, 228, 1
    PanUpload 52, 213, 7, 228, 1
    PanUpload 53, 294, 8, 228, 1
    PanUpload 20, 110, 7, 212, 1
    PanUpload 21, 222, 8, 212, 1
    PanUpload 4, 270, 11, 228, 1
    PanUpload 8, 199, 9, 213, 1
    .db $13
    ; Field 3712
    .db $58, $3E
    PanUpload 22, 231, 6, 229, 1
    PanUpload 23, 175, 7, 229, 1
    PanUpload 24, 243, 10, 229, 1
    PanUpload 25, 275, 11, 229, 1
    PanUpload 26, 193, 6, 197, 1
    PanUpload 27, 164, 7, 197, 1
    PanUpload 28, 293, 4, 229, 1
    PanUpload 29, 258, 9, 229, 1
    PanUpload 30, 19, 10, 213, 1
    PanUpload 31, 20, 11, 213, 1
    PanUpload 32, 0, 3, 213, 1
    PanUpload 33, 22, 4, 213, 1
    PanUpload 34, 189, 5, 213, 1
    PanUpload 35, 141, 6, 213, 1
    .db $14
    .db $14
    ; Field 3713
    .db $59, $10
    .db $15
    ; Field 3714
    .db $5A, $20
    .db $15
    ; Field 3715
    .db $5B, $10
    .db $16
    ; Field 3719
    .db $5F, $07
    PanUpload 20, 190, 5, 214, 1
    PanUpload 21, 143, 6, 214, 1
    PanUpload 42, 0, 3, 214, 1
    PanUpload 43, 27, 4, 214, 1
    PanUpload 44, 24, 10, 214, 1
    PanUpload 45, 25, 11, 214, 1
    PanUpload 4, 200, 9, 214, 1
    ; Field 3720
    .db $60, $2E
    PanUpload 0, 293, 4, 229, 1
    PanUpload 1, 265, 9, 229, 1
    PanUpload 2, 238, 6, 229, 1
    PanUpload 3, 212, 7, 229, 1
    PanUpload 48, 251, 10, 229, 1
    PanUpload 49, 269, 11, 229, 1
    PanUpload 50, 19, 10, 213, 1
    PanUpload 51, 21, 11, 213, 1
    PanUpload 52, 189, 5, 213, 1
    PanUpload 53, 142, 6, 213, 1
    PanUpload 54, 193, 6, 197, 1
    PanUpload 55, 163, 7, 197, 1
    PanUpload 56, 111, 7, 213, 1
    PanUpload 57, 223, 8, 213, 1
    .db $16
    ; Field 3721
    .db $61, $3E
    PanUpload 58, 127, 7, 214, 1
    PanUpload 59, 224, 8, 214, 1
    PanUpload 60, 94, 8, 198, 1
    PanUpload 61, 282, 9, 198, 1
    PanUpload 62, 242, 0, 184, 0
    PanUpload 63, 274, 11, 230, 1
    PanUpload 64, 193, 6, 198, 1
    PanUpload 65, 164, 7, 198, 1
    PanUpload 66, 230, 0, 184, 0
    PanUpload 67, 174, 0, 184, 0
    PanUpload 68, 292, 0, 184, 0
    PanUpload 69, 292, 0, 184, 0
    PanUpload 18, 292, 0, 184, 0
    PanUpload 19, 257, 0, 184, 0
    .db $17
    .db $17
    ; Field 3722
    .db $62, $10
    .db $18
    ; Field 3724
    .db $64, $20
    .db $18
    ; Field 3725
    .db $65, $10
    .db $19
    ; Field 3728
    .db $68, $01
    PanUpload 6, 201, 9, 215, 1
    ; Field 3729
    .db $69, $2E
    PanUpload 0, 250, 0, 184, 0
    PanUpload 1, 268, 11, 230, 1
    PanUpload 2, 193, 6, 198, 1
    PanUpload 3, 163, 7, 198, 1
    PanUpload 48, 23, 10, 214, 1
    PanUpload 49, 26, 11, 214, 1
    PanUpload 50, 112, 7, 214, 1
    PanUpload 51, 224, 8, 214, 1
    PanUpload 52, 237, 0, 184, 0
    PanUpload 53, 211, 0, 184, 0
    PanUpload 54, 292, 0, 184, 0
    PanUpload 55, 264, 0, 184, 0
    PanUpload 56, 190, 5, 214, 1
    PanUpload 57, 144, 6, 214, 1
    .db $19
    ; Field 3730
    .db $6A, $3E
    PanUpload 22, 28, 10, 215, 1
    PanUpload 23, 30, 11, 215, 1
    ; Destination and tile come first. The second word continues in the next window.
    .dw 24 | (128 << 7)
.ends

.bank 78 slot 0
.org $0000
.section "M23_03A000_2000" force
M23_3A000:
    .dw 7 | ((215 - 184) << 4) | (1 << 10)
    PanUpload 25, 225, 8, 215, 1
    PanUpload 26, 94, 8, 199, 1
    PanUpload 27, 282, 9, 199, 1
    PanUpload 28, 0, 3, 215, 1
    PanUpload 29, 32, 4, 215, 1
    PanUpload 30, 193, 6, 199, 1
    PanUpload 31, 164, 7, 199, 1
    PanUpload 32, 291, 0, 184, 0
    PanUpload 33, 291, 0, 184, 0
    PanUpload 34, 191, 5, 215, 1
    PanUpload 35, 145, 6, 215, 1
    .db $1A
    .db $1A
    ; Field 3731
    .db $6B, $10
    .db $1B
    ; Field 3733
    .db $6D, $20
    .db $1B
    ; Field 3734
    .db $6E, $10
    .db $1C
    ; Field 3738
    .db $72, $27
    PanUpload 0, 191, 5, 215, 1
    PanUpload 1, 146, 6, 215, 1
    PanUpload 2, 113, 7, 215, 1
    PanUpload 3, 225, 8, 215, 1
    PanUpload 48, 29, 10, 215, 1
    PanUpload 49, 31, 11, 215, 1
    PanUpload 4, 202, 9, 216, 1
    .db $1C
    ; Field 3739
    .db $73, $3E
    PanUpload 50, 192, 5, 216, 1
    PanUpload 51, 147, 6, 216, 1
    PanUpload 52, 193, 6, 200, 1
    PanUpload 53, 164, 7, 200, 1
    PanUpload 54, 290, 0, 184, 0
    PanUpload 55, 290, 0, 184, 0
    PanUpload 56, 34, 10, 216, 1
    PanUpload 57, 36, 11, 216, 1
    PanUpload 58, 94, 8, 200, 1
    PanUpload 59, 282, 9, 200, 1
    PanUpload 60, 129, 7, 216, 1
    PanUpload 61, 226, 8, 216, 1
    PanUpload 62, 0, 3, 216, 1
    PanUpload 63, 37, 4, 216, 1
    .db $1D
    .db $1D
    ; Field 3740
    .db $74, $10
    .db $1E
    ; Field 3742
    .db $76, $20
    .db $1E
    ; Field 3743
    .db $77, $10
    .db $1F
    ; Field 3747
    .db $7B, $27
    PanUpload 0, 114, 7, 216, 1
    PanUpload 1, 226, 8, 216, 1
    PanUpload 2, 35, 10, 216, 1
    PanUpload 3, 33, 11, 216, 1
    PanUpload 48, 192, 5, 216, 1
    PanUpload 49, 148, 6, 216, 1
    PanUpload 10, 203, 9, 217, 1
    .db $1F
    ; Field 3748
    .db $7C, $3E
    PanUpload 64, 149, 6, 217, 1
    PanUpload 65, 130, 7, 217, 1
    PanUpload 66, 288, 0, 184, 0
    PanUpload 67, 288, 0, 184, 0
    PanUpload 68, 164, 7, 201, 1
    PanUpload 69, 94, 8, 201, 1
    PanUpload 18, 40, 10, 217, 1
    PanUpload 19, 39, 11, 217, 1
    PanUpload 20, 0, 3, 217, 1
    PanUpload 21, 42, 4, 217, 1
    PanUpload 6, 282, 9, 201, 1
    PanUpload 7, 227, 5, 217, 1
    PanUpload 8, 43, 8, 217, 1
    PanUpload 9, 173, 6, 201, 1
    .db $20
    .db $20
    ; Field 3749
    .db $7D, $10
    .db $21
    ; Field 3751
    .db $7F, $20
    .db $21
    ; Field 3752
    .db $80, $10
    .db $22
    ; Field 3755
    .db $83, $02
    PanUpload 16, 282, 9, 202, 1
    PanUpload 17, 228, 5, 218, 1
    ; Field 3756
    .db $84, $2E
    PanUpload 0, 150, 6, 217, 1
    PanUpload 1, 115, 7, 217, 1
    PanUpload 2, 41, 10, 217, 1
    PanUpload 3, 38, 11, 217, 1
    PanUpload 4, 204, 9, 217, 1
    PanUpload 62, 91, 10, 202, 1
    PanUpload 63, 0, 11, 202, 1
    PanUpload 22, 99, 6, 186, 1
    PanUpload 23, 171, 7, 186, 1
    PanUpload 11, 104, 5, 202, 1
    PanUpload 12, 205, 9, 218, 1
    PanUpload 13, 93, 0, 184, 0
    PanUpload 14, 49, 8, 218, 1
    PanUpload 15, 173, 6, 202, 1
    .db $22
    ; Field 3757
    .db $85, $3E
    PanUpload 48, 47, 10, 218, 1
    PanUpload 49, 44, 11, 218, 1
    PanUpload 50, 151, 6, 218, 1
    PanUpload 51, 131, 7, 218, 1
    PanUpload 52, 164, 7, 202, 1
    PanUpload 53, 94, 8, 202, 1
    PanUpload 54, 287, 0, 184, 0
    PanUpload 55, 287, 0, 184, 0
    PanUpload 56, 100, 8, 186, 1
    PanUpload 57, 249, 9, 186, 1
    PanUpload 58, 0, 3, 218, 1
    PanUpload 59, 48, 4, 218, 1
    PanUpload 60, 0, 3, 202, 1
    PanUpload 61, 0, 4, 202, 1
    .db $23
    .db $23
    ; Field 3758
    .db $86, $10
    .db $24
    ; Field 3760
    .db $88, $20
    .db $24
    ; Field 3761
    .db $89, $10
    .db $25
    ; Field 3764
    .db $8C, $06
    PanUpload 6, 173, 6, 203, 1
    PanUpload 7, 55, 8, 219, 1
    PanUpload 8, 229, 5, 219, 1
    PanUpload 9, 104, 5, 203, 1
    PanUpload 10, 207, 9, 219, 1
    PanUpload 46, 282, 9, 203, 1
    ; Field 3765
    .db $8D, $2E
    PanUpload 0, 152, 6, 218, 1
    PanUpload 1, 116, 7, 218, 1
    PanUpload 2, 99, 6, 186, 1
    PanUpload 3, 172, 7, 186, 1
    PanUpload 64, 46, 10, 218, 1
    PanUpload 65, 45, 11, 218, 1
    PanUpload 66, 163, 7, 202, 1
    PanUpload 67, 94, 8, 202, 1
    PanUpload 4, 92, 0, 184, 0
    PanUpload 5, 206, 9, 218, 1
    PanUpload 32, 164, 7, 203, 1
    PanUpload 33, 94, 8, 203, 1
    PanUpload 34, 286, 0, 184, 0
    PanUpload 35, 286, 0, 184, 0
    .db $25
    ; Field 3766
    .db $8E, $3E
    PanUpload 68, 153, 6, 219, 1
    PanUpload 69, 120, 7, 219, 1
    PanUpload 18, 100, 8, 187, 1
    PanUpload 19, 249, 9, 187, 1
    PanUpload 20, 0, 3, 203, 1
    PanUpload 21, 0, 4, 203, 1
    PanUpload 24, 0, 3, 219, 1
    PanUpload 25, 54, 4, 219, 1
    PanUpload 26, 52, 10, 219, 1
    PanUpload 27, 50, 11, 219, 1
    PanUpload 28, 91, 10, 203, 1
    PanUpload 29, 0, 11, 203, 1
    PanUpload 30, 99, 6, 187, 1
    PanUpload 31, 171, 7, 187, 1
    .db $26
    .db $26
    ; Field 3767
    .db $8F, $10
    .db $27
    ; Field 3769
    .db $91, $20
    .db $27
    ; Field 3770
    .db $92, $10
    .db $28
    ; Field 3773
    .db $95, $06
    PanUpload 36, 91, 10, 204, 1
    PanUpload 37, 0, 11, 204, 1
    PanUpload 11, 60, 8, 220, 1
    PanUpload 12, 104, 5, 204, 1
    PanUpload 14, 132, 7, 220, 1
    PanUpload 15, 209, 9, 220, 1
    ; Field 3774
    .db $96, $2E
    PanUpload 0, 163, 7, 203, 1
    PanUpload 1, 94, 8, 203, 1
    PanUpload 2, 53, 10, 219, 1
    PanUpload 3, 51, 11, 219, 1
    PanUpload 48, 154, 6, 219, 1
    PanUpload 49, 105, 7, 219, 1
    PanUpload 50, 99, 6, 187, 1
    PanUpload 51, 172, 7, 187, 1
    PanUpload 4, 92, 0, 184, 0
    PanUpload 5, 208, 9, 219, 1
    PanUpload 66, 0, 3, 204, 1
    PanUpload 67, 0, 4, 204, 1
    PanUpload 22, 193, 6, 204, 1
    PanUpload 23, 164, 7, 204, 1
    .db $28
    ; Field 3775
    .db $97, $3E
    PanUpload 52, 94, 8, 204, 1
    PanUpload 53, 282, 9, 204, 1
    PanUpload 54, 182, 5, 220, 1
    PanUpload 55, 136, 6, 220, 1
    PanUpload 56, 100, 8, 188, 1
    PanUpload 57, 249, 9, 188, 1
    PanUpload 58, 0, 3, 220, 1
    PanUpload 59, 59, 4, 220, 1
    PanUpload 60, 58, 10, 220, 1
    PanUpload 61, 57, 11, 220, 1
    PanUpload 62, 285, 0, 184, 0
    PanUpload 63, 285, 0, 184, 0
    PanUpload 64, 99, 6, 188, 1
    PanUpload 65, 171, 7, 188, 1
    .db $29
    .db $29
    ; Field 3776
    .db $98, $10
    .db $2A
    ; Field 3778
    .db $9A, $20
    .db $2A
    ; Field 3779
    .db $9B, $10
    .db $2B
    ; Field 3782
    .db $9E, $05
    PanUpload 34, 0, 3, 205, 1
    PanUpload 35, 0, 4, 205, 1
    PanUpload 8, 104, 5, 205, 1
    PanUpload 9, 183, 5, 221, 1
    PanUpload 10, 133, 7, 221, 1
    ; Field 3783
    .db $9F, $2E
    PanUpload 0, 99, 6, 188, 1
    PanUpload 1, 172, 7, 188, 1
    PanUpload 2, 56, 10, 220, 1
    PanUpload 3, 51, 11, 220, 1
    PanUpload 48, 182, 5, 220, 1
    PanUpload 49, 137, 6, 220, 1
    PanUpload 4, 210, 9, 220, 1
    PanUpload 5, 117, 7, 220, 1
    PanUpload 6, 92, 0, 184, 0
    PanUpload 30, 99, 6, 189, 1
    PanUpload 31, 171, 7, 189, 1
    PanUpload 32, 61, 10, 221, 1
    PanUpload 33, 57, 11, 221, 1
    PanUpload 7, 156, 6, 221, 1
    .db $2B
    ; Field 3784
    .db $A0, $3E
    PanUpload 50, 0, 3, 221, 1
    PanUpload 51, 64, 4, 221, 1
    PanUpload 68, 193, 6, 205, 1
    PanUpload 69, 164, 7, 205, 1
    PanUpload 18, 100, 8, 189, 1
    PanUpload 19, 249, 9, 189, 1
    PanUpload 20, 91, 10, 205, 1
    PanUpload 21, 0, 11, 205, 1
    PanUpload 24, 94, 8, 205, 1
    PanUpload 25, 282, 9, 205, 1
    PanUpload 26, 65, 8, 221, 1
    PanUpload 27, 165, 9, 221, 1
    PanUpload 28, 284, 0, 184, 0
    PanUpload 29, 284, 0, 184, 0
    .db $2C
    .db $2C
    ; Field 3785
    .db $A1, $10
    .db $2D
    ; Field 3787
    .db $A3, $20
    .db $2D
    ; Field 3788
    .db $A4, $10
    .db $2E
    ; Field 3791
    .db $A7, $05
    PanUpload 12, 134, 7, 222, 1
    PanUpload 14, 158, 6, 222, 1
    PanUpload 15, 282, 9, 206, 1
    PanUpload 16, 104, 5, 206, 1
    PanUpload 17, 73, 5, 222, 1
    ; Field 3792
    .db $A8, $2E
    PanUpload 0, 65, 8, 221, 1
    PanUpload 1, 166, 9, 221, 1
    PanUpload 2, 99, 6, 189, 1
    PanUpload 3, 172, 7, 189, 1
    PanUpload 48, 62, 10, 221, 1
    PanUpload 49, 63, 11, 221, 1
    PanUpload 4, 157, 6, 221, 1
    PanUpload 5, 118, 7, 221, 1
    PanUpload 6, 92, 0, 184, 0
    PanUpload 66, 283, 0, 184, 0
    PanUpload 67, 283, 0, 184, 0
    PanUpload 22, 66, 10, 222, 1
    PanUpload 23, 67, 11, 222, 1
    PanUpload 11, 173, 6, 206, 1
    .db $2E
    ; Field 3793
    .db $A9, $3E
    PanUpload 52, 99, 6, 190, 1
    PanUpload 53, 171, 7, 190, 1
    PanUpload 54, 74, 8, 222, 1
    PanUpload 55, 167, 9, 222, 1
    PanUpload 56, 0, 3, 222, 1
    PanUpload 57, 73, 4, 222, 1
    PanUpload 58, 91, 10, 206, 1
    PanUpload 59, 0, 11, 206, 1
    PanUpload 60, 164, 7, 206, 1
    PanUpload 61, 94, 8, 206, 1
    PanUpload 62, 100, 8, 190, 1
    PanUpload 63, 249, 9, 190, 1
    PanUpload 64, 0, 3, 206, 1
    PanUpload 65, 0, 4, 206, 1
    .db $2F
    .db $2F
    ; Field 3794
    .db $AA, $10
    .db $30
    ; Field 3797
    .db $AD, $20
    .db $30
    ; Field 3798
    .db $AE, $10
    .db $31
    ; Field 3800
    .db $B0, $07
    PanUpload 34, 77, 10, 223, 1
    PanUpload 35, 78, 11, 223, 1
    PanUpload 8, 160, 6, 223, 1
    PanUpload 9, 104, 5, 207, 1
    PanUpload 10, 282, 9, 207, 1
    PanUpload 46, 169, 9, 223, 1
    PanUpload 47, 86, 5, 223, 1
    ; Field 3801
    .db $B1, $2E
    PanUpload 0, 68, 10, 222, 1
    PanUpload 1, 69, 11, 222, 1
    PanUpload 2, 99, 6, 190, 1
    PanUpload 3, 172, 7, 190, 1
    PanUpload 48, 163, 7, 206, 1
    PanUpload 49, 94, 8, 206, 1
    PanUpload 50, 74, 8, 222, 1
    PanUpload 51, 168, 9, 222, 1
    PanUpload 4, 92, 0, 184, 0
    PanUpload 5, 159, 6, 222, 1
    PanUpload 6, 119, 7, 222, 1
    PanUpload 32, 0, 3, 207, 1
    PanUpload 33, 0, 4, 207, 1
    PanUpload 7, 173, 6, 207, 1
    .db $31
    ; Field 3802
    .db $B2, $3E
    PanUpload 68, 164, 7, 207, 1
    PanUpload 69, 94, 8, 207, 1
    PanUpload 18, 100, 8, 191, 1
    PanUpload 19, 249, 9, 191, 1
    PanUpload 20, 102, 7, 223, 1
    PanUpload 21, 87, 8, 223, 1
    PanUpload 24, 0, 3, 223, 1
    PanUpload 25, 86, 4, 223, 1
    PanUpload 26, 91, 10, 207, 1
    PanUpload 27, 0, 11, 207, 1
    PanUpload 28, 99, 6, 191, 1
    PanUpload 29, 171, 7, 191, 1
    PanUpload 30, 281, 0, 184, 0
    PanUpload 31, 281, 0, 184, 0
    .db $32
    .db $32
    ; Field 3803
    .db $B3, $10
    .db $33
    ; Field 3807
    .db $B7, $20
    .db $33
    ; Field 3808
    .db $B8, $10
    .db $34
    ; Field 3809
    .db $B9, $05
    PanUpload 22, 181, 7, 224, 1
    PanUpload 23, 299, 8, 224, 1
    PanUpload 12, 282, 9, 208, 1
    PanUpload 14, 241, 11, 224, 1
    PanUpload 15, 173, 6, 208, 1
    ; Field 3810
    .db $BA, $2E
    PanUpload 0, 101, 7, 223, 1
    PanUpload 1, 87, 8, 223, 1
    PanUpload 2, 76, 10, 223, 1
    PanUpload 3, 81, 11, 223, 1
    PanUpload 48, 163, 7, 207, 1
    PanUpload 49, 94, 8, 207, 1
    PanUpload 50, 99, 6, 191, 1
    PanUpload 51, 172, 7, 191, 1
    PanUpload 4, 170, 9, 223, 1
    PanUpload 5, 161, 6, 223, 1
    PanUpload 6, 92, 0, 184, 0
    PanUpload 66, 296, 9, 224, 1
    PanUpload 67, 162, 10, 224, 1
    PanUpload 11, 104, 5, 208, 1
    .db $34
    ; Field 3811
    .db $BB, $3E
    PanUpload 52, 91, 10, 208, 1
    PanUpload 53, 0, 11, 208, 1
    PanUpload 54, 299, 5, 224, 1
    PanUpload 55, 289, 6, 224, 1
    PanUpload 56, 164, 7, 208, 1
    PanUpload 57, 94, 8, 208, 1
    PanUpload 58, 100, 8, 192, 1
    PanUpload 59, 249, 9, 192, 1
    PanUpload 60, 0, 3, 208, 1
    PanUpload 61, 0, 4, 208, 1
    PanUpload 62, 0, 3, 224, 1
    PanUpload 63, 299, 4, 224, 1
    PanUpload 64, 99, 6, 192, 1
    PanUpload 65, 171, 7, 192, 1
    .db $35
    .db $35
Pan25_EndCommands:
    .db $FF
Pan25_Tail:
    .db $01
    .dsb 55, 0
Pan25_TailCount:
    .db $1C
    .dw $6000, $6040, $6080, $60C0, $6100, $6140, $6180, $61C0
    .dw $6200, $6240, $6280, $62C0, $6300, $6340, $6380, $63C0
    .dw $6400, $6440, $6480, $64C0, $6500, $6540, $6580, $65C0
    .dw $6600, $6640, $6680, $66C0
Pan26_PlaneCount:
    .dw $0282
    ; Plane modes: 0 clear, 1 fill, 2 literal, 3 copy parent, 4 shift parent down, 5 shift parent up.
    ; Replace the words selected by the row mask in ascending row order.
Pan26_Plane000:
    .db $00
    .dw $0000
Pan26_Plane001:
    .db $01
    .dw $0000
Pan26_Plane002:
    .db $00
    .dw $0001, $003F
Pan26_Plane003:
    .db $00
    .dw $0001, $0040
Pan26_Plane004:
    .db $00
    .dw $0001, $0060
Pan26_Plane005:
    .db $00
    .dw $0001, $007F
Pan26_Plane006:
    .db $00
    .dw $0001, $0100
Pan26_Plane007:
    .db $00
    .dw $0001, $0178
Pan26_Plane008:
    .db $00
    .dw $0001, $1FFF
Pan26_Plane009:
    .db $00
    .dw $0001, $8000
Pan26_Plane010:
    .db $00
    .dw $0001, $80F3
Pan26_Plane011:
    .db $00
    .dw $0001, $C000
Pan26_Plane012:
    .db $00
    .dw $0001, $DFFF
Pan26_Plane013:
    .db $00
    .dw $0001, $FFFC
Pan26_Plane014:
    .db $00
    .dw $0001, $FFFE
Pan26_Plane015:
    .db $00
    .dw $0001, $FFFF
Pan26_Plane016:
    .db $01
    .dw $8000, $0000
Pan26_Plane017:
    .db $05
    .dw $0010
    .dw $0000
Pan26_Plane018:
    .db $05
    .dw $0011
    .dw $0000
Pan26_Plane019:
    .db $05
    .dw $0012
    .dw $0000
Pan26_Plane020:
    .db $05
    .dw $0013
    .dw $0000
Pan26_Plane021:
    .db $05
    .dw $0014
    .dw $0000
Pan26_Plane022:
    .db $05
    .dw $0015
    .dw $0000
Pan26_Plane023:
    .db $05
    .dw $0016
    .dw $0000
Pan26_Plane024:
    .db $05
    .dw $0017
    .dw $0000
Pan26_Plane025:
    .db $05
    .dw $0018
    .dw $0000
Pan26_Plane026:
    .db $05
    .dw $0019
    .dw $0000
Pan26_Plane027:
    .db $05
    .dw $001A
    .dw $0000
Pan26_Plane028:
    .db $05
    .dw $001B
    .dw $0000
Pan26_Plane029:
    .db $05
    .dw $001C
    .dw $0000
Pan26_Plane030:
    .db $00
    .dw $8000, $FFFF
Pan26_Plane031:
    .db $01
    .dw $0001, $0000
Pan26_Plane032:
    .db $04
    .dw $001F
    .dw $0000
Pan26_Plane033:
    .db $04
    .dw $0020
    .dw $0000
Pan26_Plane034:
    .db $04
    .dw $0021
    .dw $0000
Pan26_Plane035:
    .db $04
    .dw $0022
    .dw $0000
Pan26_Plane036:
    .db $04
    .dw $0023
    .dw $0000
Pan26_Plane037:
    .db $04
    .dw $0024
    .dw $0000
Pan26_Plane038:
    .db $04
    .dw $0025
    .dw $0000
Pan26_Plane039:
    .db $04
    .dw $0026
    .dw $0000
Pan26_Plane040:
    .db $04
    .dw $0027
    .dw $0000
Pan26_Plane041:
    .db $04
    .dw $0028
    .dw $0000
Pan26_Plane042:
    .db $04
    .dw $0029
    .dw $0000
Pan26_Plane043:
    .db $04
    .dw $002A
    .dw $0000
Pan26_Plane044:
    .db $04
    .dw $002B
    .dw $0000
Pan26_Plane045:
    .db $01
    .dw $0001, $87FC
Pan26_Plane046:
    .db $01
    .dw $0001, $C00C
Pan26_Plane047:
    .db $01
    .dw $0001, $FFFC
Pan26_Plane048:
    .db $00
    .dw $0003, $8000, $000C
Pan26_Plane049:
    .db $00
    .dw $0003, $003F, $003F
Pan26_Plane050:
    .db $00
    .dw $0003, $0040, $0040
Pan26_Plane051:
    .db $00
    .dw $0003, $0060, $0040
Pan26_Plane052:
    .db $00
    .dw $0003, $007F, $007F
Pan26_Plane053:
    .db $00
    .dw $0003, $80F3, $00ED
Pan26_Plane054:
    .db $00
    .dw $0003, $0040, $0330
Pan26_Plane055:
    .db $00
    .dw $0003, $0100, $0480
Pan26_Plane056:
    .db $00
    .dw $0003, $0178, $04B0
Pan26_Plane057:
    .db $00
    .dw $0003, $1FFF, $1FFF
Pan26_Plane058:
    .db $00
    .dw $0003, $C000, $8000
Pan26_Plane059:
    .db $00
    .dw $0003, $C000, $C000
Pan26_Plane060:
    .db $00
    .dw $0003, $DFFF, $DFFF
Pan26_Plane061:
    .db $00
    .dw $0003, $FFFE, $FFFC
Pan26_Plane062:
    .db $00
    .dw $0003, $FFFC, $FFFE
Pan26_Plane063:
    .db $00
    .dw $0003, $FFFE, $FFFE
Pan26_Plane064:
    .db $04
    .dw $0032
    .dw $0001, $0060
Pan26_Plane065:
    .db $03
    .dw $0031
    .dw $0004, $007F
Pan26_Plane066:
    .db $03
    .dw $0034
    .dw $0004, $007F
Pan26_Plane067:
    .db $03
    .dw $0030
    .dw $0004, $1012
Pan26_Plane068:
    .db $03
    .dw $0035
    .dw $0004, $10D2
Pan26_Plane069:
    .db $03
    .dw $0039
    .dw $0004, $1FFF
Pan26_Plane070:
    .db $03
    .dw $0036
    .dw $0004, $4F80
Pan26_Plane071:
    .db $03
    .dw $0037
    .dw $0004, $8040
Pan26_Plane072:
    .db $03
    .dw $003B
    .dw $0004, $C000
Pan26_Plane073:
    .db $03
    .dw $0038
    .dw $0004, $C040
Pan26_Plane074:
    .db $03
    .dw $003C
    .dw $0004, $DFFF
Pan26_Plane075:
    .db $03
    .dw $003D
    .dw $0004, $FFFE
Pan26_Plane076:
    .db $03
    .dw $003E
    .dw $0004, $FFFE
Pan26_Plane077:
    .db $03
    .dw $003F
    .dw $0004, $FFFE
Pan26_Plane078:
    .db $03
    .dw $0041
    .dw $0008, $007F
Pan26_Plane079:
    .db $03
    .dw $0042
    .dw $0008, $007F
Pan26_Plane080:
    .db $03
    .dw $0043
    .dw $0008, $0100
Pan26_Plane081:
    .db $03
    .dw $0044
    .dw $0008, $01C0
Pan26_Plane082:
    .db $03
    .dw $0045
    .dw $0008, $1FFF
Pan26_Plane083:
    .db $00
    .dw $0009, $0038, $2000
Pan26_Plane084:
    .db $03
    .dw $004B
    .dw $0008, $7FFE
Pan26_Plane085:
    .db $03
    .dw $0048
    .dw $0008, $C000
Pan26_Plane086:
    .db $03
    .dw $004A
    .dw $0008, $DFFF
Pan26_Plane087:
    .db $03
    .dw $004C
    .dw $0008, $FFFC
Pan26_Plane088:
    .db $03
    .dw $004D
    .dw $0008, $FFFE
Pan26_Plane089:
    .db $03
    .dw $004E
    .dw $0010, $007F
Pan26_Plane090:
    .db $03
    .dw $004F
    .dw $0010, $007F
Pan26_Plane091:
    .db $03
    .dw $0050
    .dw $0010, $021A
Pan26_Plane092:
    .db $03
    .dw $0051
    .dw $0010, $02DA
Pan26_Plane093:
    .db $03
    .dw $0052
    .dw $0010, $1FFF
Pan26_Plane094:
    .db $03
    .dw $0053
    .dw $0010, $4000
Pan26_Plane095:
    .db $03
    .dw $0054
    .dw $0010, $7FFC
Pan26_Plane096:
    .db $03
    .dw $0055
    .dw $0010, $C000
Pan26_Plane097:
    .db $03
    .dw $0056
    .dw $0010, $DFFF
Pan26_Plane098:
    .db $03
    .dw $0057
    .dw $0010, $FFF8
Pan26_Plane099:
    .db $03
    .dw $0058
    .dw $0010, $FFFC
Pan26_Plane100:
    .db $03
    .dw $005B
    .dw $0020, $000D
Pan26_Plane101:
    .db $03
    .dw $005C
    .dw $0020, $002C
Pan26_Plane102:
    .db $03
    .dw $0059
    .dw $0020, $007F
Pan26_Plane103:
    .db $03
    .dw $005A
    .dw $0020, $007F
Pan26_Plane104:
    .db $03
    .dw $005D
    .dw $0020, $1FFF
Pan26_Plane105:
    .db $03
    .dw $005F
    .dw $0020, $7FC8
Pan26_Plane106:
    .db $03
    .dw $0060
    .dw $0020, $C000
Pan26_Plane107:
    .db $03
    .dw $0061
    .dw $0020, $DFFF
Pan26_Plane108:
    .db $03
    .dw $0062
    .dw $0020, $FFF0
Pan26_Plane109:
    .db $03
    .dw $0063
    .dw $0020, $FFF8
Pan26_Plane110:
    .db $03
    .dw $0066
    .dw $0040, $007F
Pan26_Plane111:
    .db $03
    .dw $0032
    .dw $0040, $0080
Pan26_Plane112:
    .db $03
    .dw $0067
    .dw $0040, $00FF
Pan26_Plane113:
    .db $03
    .dw $0068
    .dw $0040, $1FFF
Pan26_Plane114:
    .db $03
    .dw $0069
    .dw $0040, $3E80
Pan26_Plane115:
    .db $03
    .dw $006A
    .dw $0040, $C000
Pan26_Plane116:
    .db $03
    .dw $006B
    .dw $0040, $DFFF
Pan26_Plane117:
    .db $03
    .dw $006C
    .dw $0040, $FF00
Pan26_Plane118:
    .db $03
    .dw $006D
    .dw $0040, $FF80
Pan26_Plane119:
    .db $03
    .dw $005E
    .dw $0080, $0040
Pan26_Plane120:
    .db $03
    .dw $006E
    .dw $0080, $007F
Pan26_Plane121:
    .db $03
    .dw $0070
    .dw $0080, $007F
Pan26_Plane122:
    .db $03
    .dw $0074
    .dw $0080, $DFFF
Pan26_Plane123:
    .db $03
    .dw $0076
    .dw $0080, $F020
Pan26_Plane124:
    .db $03
    .dw $006F
    .dw $0100, $0001
Pan26_Plane125:
    .db $03
    .dw $0078
    .dw $0100, $003E
Pan26_Plane126:
    .db $03
    .dw $0079
    .dw $0100, $003F
Pan26_Plane127:
    .db $03
    .dw $0077
    .dw $0100, $0080
Pan26_Plane128:
    .db $03
    .dw $007B
    .dw $0100, $C5C0
Pan26_Plane129:
    .db $03
    .dw $007A
    .dw $0100, $DFFF
Pan26_Plane130:
    .db $03
    .dw $0080
    .dw $0200, $0B40
Pan26_Plane131:
    .db $03
    .dw $0081
    .dw $0200, $1FFF
Pan26_Plane132:
    .db $05
    .dw $0014
    .dw $0200, $3FFF
Pan26_Plane133:
    .db $03
    .dw $007F
    .dw $0200, $4100
Pan26_Plane134:
    .db $03
    .dw $0085
    .dw $0400, $0200
Pan26_Plane135:
    .db $03
    .dw $0084
    .dw $0400, $1FFC
Pan26_Plane136:
    .db $03
    .dw $0082
    .dw $0400, $6660
Pan26_Plane137:
    .db $03
    .dw $0083
    .dw $0400, $DFF8
Pan26_Plane138:
    .db $03
    .dw $0089
    .dw $0800, $5FC3
Pan26_Plane139:
    .db $03
    .dw $0087
    .dw $0800, $9FE0
Pan26_Plane140:
    .db $03
    .dw $0088
    .dw $0800, $A440
Pan26_Plane141:
    .db $03
    .dw $008A
    .dw $1000, $2016
Pan26_Plane142:
    .db $03
    .dw $008C
    .dw $1000, $2440
Pan26_Plane143:
    .db $03
    .dw $008B
    .dw $1000, $C008
Pan26_Plane144:
    .db $00
    .dw $C000, $0001, $0001
Pan26_Plane145:
    .db $00
    .dw $A000, $4000, $4000
Pan26_Plane146:
    .db $00
    .dw $C000, $8000, $E000
Pan26_Plane147:
    .db $04
    .dw $001F
    .dw $0004, $BFFF
Pan26_Plane148:
    .db $03
    .dw $0093
    .dw $0002, $3FFF
Pan26_Plane149:
    .db $01
    .dw $0006, $3FFF, $BFFF
Pan26_Plane150:
    .db $03
    .dw $0095
    .dw $8000, $0000
Pan26_Plane151:
    .db $03
    .dw $0096
    .dw $4000, $0000
Pan26_Plane152:
    .db $03
    .dw $0097
    .dw $2000, $0000
Pan26_Plane153:
    .db $03
    .dw $0098
    .dw $1000, $0000
Pan26_Plane154:
    .db $03
    .dw $0099
    .dw $0800, $0000
Pan26_Plane155:
    .db $04
    .dw $009A
    .dw $0001, $FFFF
Pan26_Plane156:
    .db $03
    .dw $009B
    .dw $0800, $0000
Pan26_Plane157:
    .db $04
    .dw $0099
    .dw $0001, $FFFF
Pan26_Plane158:
    .db $04
    .dw $0098
    .dw $0001, $FFFF
Pan26_Plane159:
    .db $01
    .dw $0003, $C00C, $301E
Pan26_Plane160:
    .db $03
    .dw $009F
    .dw $0004, $1833
Pan26_Plane161:
    .db $03
    .dw $00A0
    .dw $0008, $0721
Pan26_Plane162:
    .db $03
    .dw $00A1
    .dw $0010, $033B
Pan26_Plane163:
    .db $03
    .dw $00A2
    .dw $0020, $00DE
Pan26_Plane164:
    .db $01
    .dw $0003, $87FC, $CCFC
Pan26_Plane165:
    .db $03
    .dw $00A4
    .dw $0004, $F078
Pan26_Plane166:
    .db $01
    .dw $0003, $FFFC, $FFFC
Pan26_Plane167:
    .db $03
    .dw $00A6
    .dw $0004, $FFFE
Pan26_Plane168:
    .db $03
    .dw $00A7
    .dw $0008, $7FFD
Pan26_Plane169:
    .db $03
    .dw $00A8
    .dw $0010, $7FFA
Pan26_Plane170:
    .db $03
    .dw $00A9
    .dw $0020, $7FC2
Pan26_Plane171:
    .db $03
    .dw $00AA
    .dw $0040, $3E3C
Pan26_Plane172:
    .db $03
    .dw $0049
    .dw $0009, $0140, $8020
Pan26_Plane173:
    .db $03
    .dw $00AC
    .dw $0010, $0020
Pan26_Plane174:
    .db $03
    .dw $00AD
    .dw $0020, $0020
Pan26_Plane175:
    .db $03
    .dw $00AE
    .dw $0200, $2040
Pan26_Plane176:
    .db $03
    .dw $00AF
    .dw $0400, $00F0
Pan26_Plane177:
    .db $03
    .dw $00B0
    .dw $0800, $11D8
Pan26_Plane178:
    .db $03
    .dw $00B1
    .dw $1000, $418E
Pan26_Plane179:
    .db $03
    .dw $0086
    .dw $0801, $0000, $8020
Pan26_Plane180:
    .db $03
    .dw $00B3
    .dw $1000, $A070
Pan26_Plane181:
    .db $00
    .dw $E000, $4000, $C000, $C000
Pan26_Plane182:
    .db $00
    .dw $E000, $4000, $8000, $C800
Pan26_Plane183:
    .db $03
    .dw $00B6
    .dw $8000, $E800
Pan26_Plane184:
    .db $00
    .dw $E000, $C000, $6000, $D800
Pan26_Plane185:
    .db $00
    .dw $E000, $FFFD, $FFF9, $FFF3
Pan26_Plane186:
    .db $03
    .dw $00B9
    .dw $1000, $FFFE
Pan26_Plane187:
    .db $04
    .dw $00BA
    .dw $0000
Pan26_Plane188:
    .db $03
    .dw $00BA
    .dw $0800, $FFFE
Pan26_Plane189:
    .db $04
    .dw $00BC
    .dw $0000
Pan26_Plane190:
    .db $03
    .dw $00BC
    .dw $0200, $FE3F
Pan26_Plane191:
    .db $04
    .dw $00BE
    .dw $0000
Pan26_Plane192:
    .db $03
    .dw $00BE
    .dw $0100, $FF9F
Pan26_Plane193:
    .db $04
    .dw $00C0
    .dw $0000
Pan26_Plane194:
    .db $03
    .dw $00C0
    .dw $0080, $FFCF
Pan26_Plane195:
    .db $04
    .dw $00C2
    .dw $0000
Pan26_Plane196:
    .db $03
    .dw $00C2
    .dw $0040, $FFF3
Pan26_Plane197:
    .db $04
    .dw $00C4
    .dw $0000
Pan26_Plane198:
    .db $03
    .dw $00C4
    .dw $0020, $FFF9
Pan26_Plane199:
    .db $04
    .dw $00C6
    .dw $0000
Pan26_Plane200:
    .db $03
    .dw $00C6
    .dw $0010, $FFF9
Pan26_Plane201:
    .db $04
    .dw $00C8
    .dw $0000
Pan26_Plane202:
    .db $03
    .dw $00C8
    .dw $0008, $8001
Pan26_Plane203:
    .db $04
    .dw $00CA
    .dw $0000
Pan26_Plane204:
    .db $03
    .dw $00CA
    .dw $0004, $FFFF
Pan26_Plane205:
    .db $04
    .dw $00CC
    .dw $0000
Pan26_Plane206:
    .db $03
    .dw $00CC
    .dw $0002, $FFFF
Pan26_Plane207:
    .db $04
    .dw $00CE
    .dw $0000
Pan26_Plane208:
    .db $05
    .dw $00CF
    .dw $0001, $FFFF
Pan26_Plane209:
    .db $04
    .dw $00D0
    .dw $0000
Pan26_Plane210:
    .db $03
    .dw $00D0
    .dw $4000, $0000
Pan26_Plane211:
    .db $03
    .dw $00D2
    .dw $2000, $0000
Pan26_Plane212:
    .db $03
    .dw $00D3
    .dw $1000, $0000
Pan26_Plane213:
    .db $03
    .dw $00D4
    .dw $0800, $0000
Pan26_Plane214:
    .db $04
    .dw $00D5
    .dw $0001, $FFFF
Pan26_Plane215:
    .db $04
    .dw $00D4
    .dw $0001, $FFFF
Pan26_Plane216:
    .db $04
    .dw $00D3
    .dw $0001, $FFFF
Pan26_Plane217:
    .db $04
    .dw $00D2
    .dw $0001, $FFFF
Pan26_Plane218:
    .db $03
    .dw $00CE
    .dw $0001, $FFFF
Pan26_Plane219:
    .db $04
    .dw $00D0
    .dw $0001, $FFFF
Pan26_Plane220:
    .db $00
    .dw $000F, $0100, $0780, $8FC0, $1FE0
Pan26_Plane221:
    .db $03
    .dw $00DC
    .dw $0010, $3FE0
Pan26_Plane222:
    .db $03
    .dw $00DD
    .dw $0020, $FFE0
Pan26_Plane223:
    .db $03
    .dw $00DE
    .dw $0040, $FFC0
Pan26_Plane224:
    .db $03
    .dw $00DF
    .dw $0080, $FF80
Pan26_Plane225:
    .db $03
    .dw $00E0
    .dw $0100, $FF00
Pan26_Plane226:
    .db $03
    .dw $00E1
    .dw $0200, $BE40
Pan26_Plane227:
    .db $03
    .dw $00E2
    .dw $0400, $BCE0
Pan26_Plane228:
    .db $03
    .dw $00E3
    .dw $0800, $3DF8
Pan26_Plane229:
    .db $03
    .dw $00E4
    .dw $1000, $4DFC
Pan26_Plane230:
    .db $00
    .dw $01A8, $0001, $0002, $0001, $0001
Pan26_Plane231:
    .db $03
    .dw $00E6
    .dw $0200, $0002
Pan26_Plane232:
    .db $03
    .dw $00E7
    .dw $0400, $0007
Pan26_Plane233:
    .db $03
    .dw $00E8
    .dw $0800, $000F
Pan26_Plane234:
    .db $03
    .dw $00E9
    .dw $1000, $001B
Pan26_Plane235:
    .db $03
    .dw $00EA
    .dw $2000, $0036
Pan26_Plane236:
    .db $03
    .dw $00EB
    .dw $4000, $00E4
Pan26_Plane237:
    .db $03
    .dw $00EC
    .dw $8000, $0078
Pan26_Plane238:
    .db $05
    .dw $0013
    .dw $0700, $FFFE, $FFFE, $FFFD
Pan26_Plane239:
    .db $05
    .dw $00EE
    .dw $0400, $FFFD
Pan26_Plane240:
    .db $03
    .dw $00EF
    .dw $0800, $FFFB
Pan26_Plane241:
    .db $03
    .dw $00EE
    .dw $0800, $FFFD
Pan26_Plane242:
    .db $03
    .dw $00F0
    .dw $1000, $FFFB
Pan26_Plane243:
    .db $04
    .dw $00F0
    .dw $0001, $FFFF
Pan26_Plane244:
    .db $00
    .dw $F000, $4000, $A000, $2000, $2000
Pan26_Plane245:
    .db $03
    .dw $00F4
    .dw $A000, $E000, $6000
Pan26_Plane246:
    .db $03
    .dw $006A
    .dw $8180, $2000, $8000, $8000
Pan26_Plane247:
    .db $00
    .dw $8700, $4000, $C000, $8000, $8000
Pan26_Plane248:
    .db $01
    .dw $000F, $87BC, $CFCC, $BFF8, $5FF0
Pan26_Plane249:
    .db $03
    .dw $00F8
    .dw $0010, $BFF0
Pan26_Plane250:
    .db $03
    .dw $00F9
    .dw $0020, $FFF0
Pan26_Plane251:
    .db $03
    .dw $00FA
    .dw $0040, $FFE0
Pan26_Plane252:
    .db $03
    .dw $00FB
    .dw $0080, $FFA0
Pan26_Plane253:
    .db $03
    .dw $00FC
    .dw $0100, $FF40
Pan26_Plane254:
    .db $03
    .dw $00FD
    .dw $0200, $BEF0
Pan26_Plane255:
    .db $03
    .dw $00FE
    .dw $0400, $FD88
Pan26_Plane256:
    .db $03
    .dw $00FF
    .dw $0801, $8784, $7F26
Pan26_Plane257:
    .db $03
    .dw $0100
    .dw $1000, $5F71
Pan26_Plane258:
    .db $00
    .dw $004F, $3F60, $0F40, $0748, $0004, $0001
Pan26_Plane259:
    .db $03
    .dw $0102
    .dw $0080, $0021
Pan26_Plane260:
    .db $03
    .dw $0103
    .dw $0100, $0073
Pan26_Plane261:
    .db $03
    .dw $0104
    .dw $0200, $0032
Pan26_Plane262:
    .db $03
    .dw $0105
    .dw $0400, $0090
Pan26_Plane263:
    .db $03
    .dw $0106
    .dw $0800, $0021
Pan26_Plane264:
    .db $03
    .dw $0107
    .dw $1000, $0043
Pan26_Plane265:
    .db $05
    .dw $0015
    .dw $01E0, $DFFF, $9FFF, $9FFF, $9FFF
Pan26_Plane266:
    .db $03
    .dw $0109
    .dw $0200, $9FFF
Pan26_Plane267:
    .db $03
    .dw $010A
    .dw $0400, $9FFF
Pan26_Plane268:
    .db $03
    .dw $010B
    .dw $0800, $1FFF
Pan26_Plane269:
    .db $03
    .dw $0109
    .dw $01C0, $DFFF, $DFFF, $DFFF
Pan26_Plane270:
    .db $03
    .dw $010D
    .dw $0200, $DFFF
Pan26_Plane271:
    .db $03
    .dw $010E
    .dw $0400, $DFFF
Pan26_Plane272:
    .db $03
    .dw $010F
    .dw $0800, $DFFF
Pan26_Plane273:
    .db $03
    .dw $0110
    .dw $1000, $DFFF
Pan26_Plane274:
    .db $03
    .dw $0111
    .dw $2000, $DFFF
Pan26_Plane275:
    .db $03
    .dw $0112
    .dw $4000, $DFFF
Pan26_Plane276:
    .db $03
    .dw $0113
    .dw $8000, $DFFF
Pan26_Plane277:
    .db $03
    .dw $0064
    .dw $004F, $BF00, $0F0C, $171A, $0104, $0002
Pan26_Plane278:
    .db $03
    .dw $0115
    .dw $0080, $0002
Pan26_Plane279:
    .db $03
    .dw $0116
    .dw $0200, $0040
Pan26_Plane280:
    .db $03
    .dw $0117
    .dw $0400, $0062
Pan26_Plane281:
    .db $03
    .dw $0118
    .dw $0800, $00C2
Pan26_Plane282:
    .db $03
    .dw $0119
    .dw $1000, $0080
Pan26_Plane283:
    .db $05
    .dw $0016
    .dw $00F8, $FFFE, $FFFC, $FFFC, $FFC0, $F800
Pan26_Plane284:
    .db $03
    .dw $011B
    .dw $0100, $E220
Pan26_Plane285:
    .db $03
    .dw $011C
    .dw $0200, $8420
Pan26_Plane286:
    .db $03
    .dw $011D
    .dw $0400, $0800
Pan26_Plane287:
    .db $03
    .dw $011E
    .dw $0800, $0800
Pan26_Plane288:
    .db $03
    .dw $011F
    .dw $1000, $0800
Pan26_Plane289:
    .db $00
    .dw $01DC, $0002, $0002, $0002, $0004, $0004, $A004
Pan26_Plane290:
    .db $03
    .dw $0121
    .dw $0200, $C004
Pan26_Plane291:
    .db $03
    .dw $0122
    .dw $0400, $F404
Pan26_Plane292:
    .db $03
    .dw $0123
    .dw $0800, $F804
Pan26_Plane293:
    .db $03
    .dw $0124
    .dw $1000, $FE88
Pan26_Plane294:
    .db $03
    .dw $0125
    .dw $2000, $FF08
Pan26_Plane295:
    .db $03
    .dw $0126
    .dw $4000, $FFC0
Pan26_Plane296:
    .db $03
    .dw $0127
    .dw $8000, $7F00
Pan26_Plane297:
    .db $00
    .dw $01F8, $8000, $6000, $5000, $B800, $AC00, $DC00
Pan26_Plane298:
    .db $00
    .dw $E007, $3000, $4000, $8000, $EFCF, $EF9F, $EE3F
Pan26_Plane299:
    .db $03
    .dw $012A
    .dw $1000, $F7F1
Pan26_Plane300:
    .db $03
    .dw $012B
    .dw $0800, $F7FC
Pan26_Plane301:
    .db $03
    .dw $012C
    .dw $0400, $F000
Pan26_Plane302:
    .db $03
    .dw $012D
    .dw $0200, $F3FF
Pan26_Plane303:
    .db $03
    .dw $012E
    .dw $0100, $F5FF
Pan26_Plane304:
    .db $03
    .dw $012F
    .dw $0080, $FAFF
Pan26_Plane305:
    .db $03
    .dw $0130
    .dw $0040, $FBBF
Pan26_Plane306:
    .db $03
    .dw $0131
    .dw $0020, $FBCF
Pan26_Plane307:
    .db $03
    .dw $0132
    .dw $0010, $FBFB
Pan26_Plane308:
    .db $03
    .dw $0133
    .dw $0008, $FBFF
Pan26_Plane309:
    .db $03
    .dw $0134
    .dw $0004, $FBFF
Pan26_Plane310:
    .db $03
    .dw $0135
    .dw $0002, $FBFF
Pan26_Plane311:
    .db $03
    .dw $0136
    .dw $0001, $FBFF
Pan26_Plane312:
    .db $03
    .dw $0137
    .dw $8000, $0000
Pan26_Plane313:
    .db $03
    .dw $0138
    .dw $4000, $0000
Pan26_Plane314:
    .db $03
    .dw $0139
    .dw $2000, $0000
Pan26_Plane315:
    .db $03
    .dw $013A
    .dw $1000, $0000
Pan26_Plane316:
    .db $03
    .dw $013B
    .dw $0800, $0000
Pan26_Plane317:
    .db $04
    .dw $013C
    .dw $0001, $FBFF
Pan26_Plane318:
    .db $03
    .dw $013D
    .dw $0800, $0000
Pan26_Plane319:
    .db $04
    .dw $013B
    .dw $0001, $FBFF
Pan26_Plane320:
    .db $04
    .dw $013A
    .dw $0001, $FBFF
Pan26_Plane321:
    .db $04
    .dw $0139
    .dw $0001, $FBFF
Pan26_Plane322:
    .db $04
    .dw $0137
    .dw $0001, $3000
Pan26_Plane323:
    .db $03
    .dw $0142
    .dw $0002, $4000
Pan26_Plane324:
    .db $03
    .dw $0143
    .dw $0004, $8000
Pan26_Plane325:
    .db $03
    .dw $0144
    .dw $0008, $0000
Pan26_Plane326:
    .db $03
    .dw $0145
    .dw $0010, $0000
Pan26_Plane327:
    .db $03
    .dw $0146
    .dw $0020, $0000
Pan26_Plane328:
    .db $03
    .dw $0147
    .dw $0040, $0000
Pan26_Plane329:
    .db $03
    .dw $0148
    .dw $0080, $0000
Pan26_Plane330:
    .db $03
    .dw $0149
    .dw $0100, $0000
Pan26_Plane331:
    .db $03
    .dw $014A
    .dw $0200, $0000
Pan26_Plane332:
    .db $03
    .dw $014B
    .dw $0400, $0000
Pan26_Plane333:
    .db $04
    .dw $0137
    .dw $0001, $FBFF
Pan26_Plane334:
    .db $01
    .dw $00FA, $FFFD, $7FFF, $7FFE, $7FCE, $3EFC, $1FF0
Pan26_Plane335:
    .db $03
    .dw $014E
    .dw $0100, $7D10
Pan26_Plane336:
    .db $03
    .dw $014F
    .dw $0200, $FA90
Pan26_Plane337:
    .db $03
    .dw $0150
    .dw $0400, $F5B0
Pan26_Plane338:
    .db $03
    .dw $0151
    .dw $0800, $5790
Pan26_Plane339:
    .db $03
    .dw $0152
    .dw $1000, $D7E0
Pan26_Plane340:
    .db $00
    .dw $007F, $9CF3, $0EED, $12D6, $01DA, $02DE, $002C, $0030
Pan26_Plane341:
    .db $03
    .dw $0154
    .dw $0080, $0038
Pan26_Plane342:
    .db $03
    .dw $0155
    .dw $0100, $0078
Pan26_Plane343:
    .db $03
    .dw $0156
    .dw $0200, $0078
Pan26_Plane344:
    .db $03
    .dw $0157
    .dw $0400, $00F0
Pan26_Plane345:
    .db $03
    .dw $0158
    .dw $0800, $00A9
Pan26_Plane346:
    .db $03
    .dw $0159
    .dw $1000, $00DB
Pan26_Plane347:
    .db $05
    .dw $0016
    .dw $00F9, $FFFD, $FFFC, $FFF8, $FFF4, $FF40, $E820
Pan26_Plane348:
    .db $03
    .dw $015B
    .dw $0100, $A400
Pan26_Plane349:
    .db $03
    .dw $015C
    .dw $0200, $8880
Pan26_Plane350:
    .db $03
    .dw $015D
    .dw $0400, $01A0
Pan26_Plane351:
    .db $03
    .dw $015E
    .dw $0800, $43A0
Pan26_Plane352:
    .db $03
    .dw $015F
    .dw $1000, $C380
Pan26_Plane353:
    .db $05
    .dw $0129
    .dw $0356, $8000, $C000, $B000, $5C00, $A800, $E000
Pan26_Plane354:
    .db $03
    .dw $0161
    .dw $0400, $C000
Pan26_Plane355:
    .db $03
    .dw $0162
    .dw $0800, $C000
Pan26_Plane356:
    .db $03
    .dw $0163
    .dw $1000, $E000
Pan26_Plane357:
    .db $03
    .dw $0164
    .dw $2000, $6000
Pan26_Plane358:
    .db $03
    .dw $0165
    .dw $4000, $6000
Pan26_Plane359:
    .db $03
    .dw $0161
    .dw $03F0, $3000, $3800, $1C00, $9C00, $8800, $0000
Pan26_Plane360:
    .db $03
    .dw $0167
    .dw $01F8, $E000, $7000, $7800, $BC00, $BC00, $DC00
Pan26_Plane361:
    .db $03
    .dw $0168
    .dw $0200, $D800
Pan26_Plane362:
    .db $03
    .dw $0169
    .dw $0400, $E000
Pan26_Plane363:
    .db $03
    .dw $016A
    .dw $0800, $E000
Pan26_Plane364:
    .db $03
    .dw $016B
    .dw $1000, $E000
Pan26_Plane365:
    .db $03
    .dw $016C
    .dw $2000, $E000
Pan26_Plane366:
    .db $03
    .dw $016D
    .dw $4000, $E000
Pan26_Plane367:
    .db $03
    .dw $016E
    .dw $8000, $E000
Pan26_Plane368:
    .db $03
    .dw $0168
    .dw $03F0, $F000, $F800, $FC00, $FC00, $FC00, $F800
Pan26_Plane369:
    .db $03
    .dw $0170
    .dw $0400, $E000
Pan26_Plane370:
    .db $03
    .dw $0171
    .dw $0800, $E000
Pan26_Plane371:
    .db $03
    .dw $0172
    .dw $1000, $E000
Pan26_Plane372:
    .db $03
    .dw $0173
    .dw $2000, $E000
Pan26_Plane373:
    .db $03
    .dw $0174
    .dw $4000, $E000
Pan26_Plane374:
    .db $03
    .dw $0175
    .dw $8000, $E000
Pan26_Plane375:
    .db $01
    .dw $007F, $C20C, $311E, $1937, $073B, $033F, $00DE, $004D
Pan26_Plane376:
    .db $03
    .dw $0177
    .dw $0080, $0065
Pan26_Plane377:
    .db $03
    .dw $0178
    .dw $0100, $00C7
Pan26_Plane378:
    .db $03
    .dw $0179
    .dw $0200, $0097
Pan26_Plane379:
    .db $03
    .dw $017A
    .dw $0400, $019D
Pan26_Plane380:
    .db $03
    .dw $017B
    .dw $0800, $0175
Pan26_Plane381:
    .db $03
    .dw $017C
    .dw $1000, $0167
Pan26_Plane382:
    .db $00
    .dw $00FF, $3FFF, $3FFF, $3FFF, $3FFF, $3FFF, $3FFF, $3FFF
    .dw $3FFF
Pan26_Plane383:
    .db $03
    .dw $017E
    .dw $0100, $3FFF
Pan26_Plane384:
    .db $03
    .dw $017F
    .dw $0200, $3FFE
Pan26_Plane385:
    .db $03
    .dw $0180
    .dw $0400, $DFF4
Pan26_Plane386:
    .db $03
    .dw $0181
    .dw $0800, $5F22
Pan26_Plane387:
    .db $03
    .dw $0182
    .dw $1000, $2011
Pan26_Plane388:
    .db $05
    .dw $0011
    .dw $1FC0, $BFFF, $BFFF, $BFFF, $BFFF, $BFFF, $3FFF, $3FFF
Pan26_Plane389:
    .db $03
    .dw $0184
    .dw $2000, $3FFF
Pan26_Plane390:
    .db $03
    .dw $0185
    .dw $4000, $3FFF
Pan26_Plane391:
    .db $03
    .dw $0186
    .dw $8000, $3FFF
Pan26_Plane392:
    .db $01
    .dw $01EF, $FEFE, $FDFF, $FFBF, $FEDF, $FF6F, $FFF7, $FFBB
    .dw $FFFD
Pan26_Plane393:
    .db $03
    .dw $0188
    .dw $0200, $FFDF
Pan26_Plane394:
    .db $03
    .dw $0189
    .dw $0400, $FFFE
Pan26_Plane395:
    .db $03
    .dw $018A
    .dw $0800, $FFEF
Pan26_Plane396:
    .db $03
    .dw $018B
    .dw $2000, $FFF7
Pan26_Plane397:
    .db $03
    .dw $018C
    .dw $8000, $FFFB
Pan26_Plane398:
    .db $01
    .dw $00FF, $E000, $E000, $E000, $E000, $E000, $E000, $E000
    .dw $E000
Pan26_Plane399:
    .db $03
    .dw $018E
    .dw $0100, $E000
Pan26_Plane400:
    .db $03
    .dw $018F
    .dw $0200, $E001
Pan26_Plane401:
    .db $03
    .dw $0190
    .dw $0400, $E00F
Pan26_Plane402:
    .db $03
    .dw $0191
    .dw $0800, $60FF
Pan26_Plane403:
    .db $03
    .dw $0192
    .dw $1000, $3FF5
Pan26_Plane404:
    .db $00
    .dw $01FF, $8000, $8000, $8000, $8000, $0001, $0001, $0003
    .dw $0006, $0006
Pan26_Plane405:
    .db $03
    .dw $0194
    .dw $0200, $000D
Pan26_Plane406:
    .db $03
    .dw $0195
    .dw $0400, $0019
Pan26_Plane407:
    .db $03
    .dw $0196
    .dw $0800, $0013
Pan26_Plane408:
    .db $03
    .dw $0197
    .dw $1000, $0026
Pan26_Plane409:
    .db $03
    .dw $0198
    .dw $2000, $000C
Pan26_Plane410:
    .db $03
    .dw $0199
    .dw $4000, $0018
Pan26_Plane411:
    .db $03
    .dw $0194
    .dw $0154, $8001, $0003, $0007, $000E
Pan26_Plane412:
    .db $03
    .dw $019B
    .dw $0200, $001D
Pan26_Plane413:
    .db $03
    .dw $019C
    .dw $0400, $0018
Pan26_Plane414:
    .db $03
    .dw $019D
    .dw $0800, $0030
Pan26_Plane415:
    .db $03
    .dw $019E
    .dw $1000, $0024
Pan26_Plane416:
    .db $03
    .dw $019F
    .dw $2000, $0049
Pan26_Plane417:
    .db $03
    .dw $01A0
    .dw $4000, $001A
Pan26_Plane418:
    .db $03
    .dw $01A1
    .dw $8000, $0004
Pan26_Plane419:
    .db $05
    .dw $019B
    .dw $01C7, $0001, $0001, $0001, $0007, $0003, $2007
Pan26_Plane420:
    .db $03
    .dw $01A3
    .dw $0200, $C007
Pan26_Plane421:
    .db $03
    .dw $01A4
    .dw $0400, $E40B
Pan26_Plane422:
    .db $03
    .dw $01A5
    .dw $0800, $780F
Pan26_Plane423:
    .db $03
    .dw $01A6
    .dw $1000, $3C8F
Pan26_Plane424:
    .db $03
    .dw $01A7
    .dw $2000, $CF0F
Pan26_Plane425:
    .db $03
    .dw $01A8
    .dw $4000, $E78F
Pan26_Plane426:
    .db $03
    .dw $01A9
    .dw $8000, $79F7
Pan26_Plane427:
    .db $03
    .dw $01A3
    .dw $0140, $0003, $8007
Pan26_Plane428:
    .db $03
    .dw $01AB
    .dw $0200, $C007
Pan26_Plane429:
    .db $03
    .dw $01AC
    .dw $0400, $F00B
Pan26_Plane430:
    .db $03
    .dw $01AD
    .dw $0800, $F80B
Pan26_Plane431:
    .db $03
    .dw $01AE
    .dw $1000, $FE07
Pan26_Plane432:
    .db $03
    .dw $01AF
    .dw $2000, $FF07
Pan26_Plane433:
    .db $03
    .dw $01B0
    .dw $4000, $FFCF
Pan26_Plane434:
    .db $03
    .dw $01B1
    .dw $8000, $7F03
Pan26_Plane435:
    .db $05
    .dw $01AB
    .dw $01DB, $0003, $0003, $0003, $0003, $4003, $4003, $4001
Pan26_Plane436:
    .db $03
    .dw $01B3
    .dw $0200, $4001
Pan26_Plane437:
    .db $03
    .dw $01B4
    .dw $0400, $4001
Pan26_Plane438:
    .db $03
    .dw $01B5
    .dw $0800, $C001
Pan26_Plane439:
    .db $00
    .dw $01FF, $F000, $FC00, $FE00, $FF80, $FFC0, $3FF0, $1FF8
    .dw $07FE, $03FF
Pan26_Plane440:
    .db $03
    .dw $01B7
    .dw $0200, $00FF
Pan26_Plane441:
    .db $03
    .dw $01B8
    .dw $0400, $007F
Pan26_Plane442:
    .db $03
    .dw $01B9
    .dw $0800, $001F
Pan26_Plane443:
    .db $03
    .dw $01BA
    .dw $1000, $000F
Pan26_Plane444:
    .db $03
    .dw $01BB
    .dw $2000, $0003
Pan26_Plane445:
    .db $03
    .dw $01BC
    .dw $4000, $0001
Pan26_Plane446:
    .db $03
    .dw $01B7
    .dw $016A, $FD00, $FFA0, $3FF4, $5FF8, $0BFF
Pan26_Plane447:
    .db $03
    .dw $01BE
    .dw $0200, $00FF
Pan26_Plane448:
    .db $03
    .dw $01BF
    .dw $0400, $017F
Pan26_Plane449:
    .db $03
    .dw $01C0
    .dw $0800, $001F
Pan26_Plane450:
    .db $03
    .dw $01C1
    .dw $1000, $002F
Pan26_Plane451:
    .db $03
    .dw $01C2
    .dw $2000, $0003
Pan26_Plane452:
    .db $03
    .dw $01C3
    .dw $4000, $0005
Pan26_Plane453:
    .db $00
    .dw $01FF, $F000, $3900, $9E00, $E720, $73C0, $3CE4, $4E78
    .dw $079C, $09CF
Pan26_Plane454:
    .db $03
    .dw $01C5
    .dw $0200, $00F3
Pan26_Plane455:
    .db $03
    .dw $01C6
    .dw $0400, $0139
Pan26_Plane456:
    .db $03
    .dw $01C7
    .dw $0800, $001E
Pan26_Plane457:
    .db $03
    .dw $01C8
    .dw $1000, $0027
Pan26_Plane458:
    .db $03
    .dw $01C9
    .dw $2000, $0003
Pan26_Plane459:
    .db $03
    .dw $01CA
    .dw $4000, $0004
Pan26_Plane460:
    .db $00
    .dw $01FF, $E4AB, $4957, $D28F, $810F, $A60F, $080F, $541F
    .dw $281F, $101F
Pan26_Plane461:
    .db $03
    .dw $01CC
    .dw $0200, $201F
Pan26_Plane462:
    .db $03
    .dw $01CD
    .dw $0400, $C03F
Pan26_Plane463:
    .db $03
    .dw $01CE
    .dw $0800, $003F
Pan26_Plane464:
    .db $03
    .dw $01CF
    .dw $1000, $803F
Pan26_Plane465:
    .db $03
    .dw $01D0
    .dw $2000, $001F
Pan26_Plane466:
    .db $03
    .dw $01D1
    .dw $4000, $003F
Pan26_Plane467:
    .db $03
    .dw $01D2
    .dw $8000, $007F
Pan26_Plane468:
    .db $00
    .dw $01FF, $2000, $2000, $2000, $2000, $2000, $2000, $C000
    .dw $2000, $8000
Pan26_Plane469:
    .db $00
    .dw $01FF, $6787, $4F0F, $DE1F, $9C1F, $BC1F, $381F, $701F
    .dw $601F, $C01F
Pan26_Plane470:
    .db $03
    .dw $01D5
    .dw $0200, $801F
Pan26_Plane471:
    .db $03
    .dw $01D6
    .dw $0400, $801F
Pan26_Plane472:
    .db $03
    .dw $01D7
    .dw $0800, $001F
Pan26_Plane473:
    .db $03
    .dw $01D8
    .dw $1000, $001F
Pan26_Plane474:
    .db $03
    .dw $01D9
    .dw $2000, $003F
Pan26_Plane475:
    .db $03
    .dw $01DA
    .dw $4000, $003F
Pan26_Plane476:
    .db $03
    .dw $01DB
    .dw $8000, $003F
Pan26_Plane477:
    .db $00
    .dw $01FF, $1B4F, $B69F, $2D1F, $7E1F, $581F, $F41F, $A81F
    .dw $D01F, $E01F
Pan26_Plane478:
    .db $03
    .dw $01DD
    .dw $0200, $C01F
Pan26_Plane479:
    .db $03
    .dw $01DE
    .dw $0400, $003F
Pan26_Plane480:
    .db $03
    .dw $01DF
    .dw $0800, $803F
Pan26_Plane481:
    .db $03
    .dw $01E0
    .dw $1000, $003F
Pan26_Plane482:
    .db $03
    .dw $01E1
    .dw $2000, $003F
Pan26_Plane483:
    .db $03
    .dw $01E2
    .dw $4000, $003F
Pan26_Plane484:
    .db $03
    .dw $01E3
    .dw $8000, $007F
Pan26_Plane485:
    .db $00
    .dw $01FF, $FDFF, $FFFE, $FEFD, $FFBF, $FF5E, $FFDF, $FFAF
    .dw $FFE7, $FFD3
Pan26_Plane486:
    .db $03
    .dw $01E5
    .dw $0200, $FFF1
Pan26_Plane487:
    .db $03
    .dw $01E6
    .dw $0400, $FFE9
Pan26_Plane488:
    .db $03
    .dw $01E7
    .dw $0800, $FFF8
Pan26_Plane489:
    .db $03
    .dw $01E8
    .dw $1000, $FFF4
Pan26_Plane490:
    .db $03
    .dw $01E9
    .dw $2000, $FFFC
Pan26_Plane491:
    .db $03
    .dw $01EA
    .dw $4000, $FFFA
Pan26_Plane492:
    .db $03
    .dw $01EB
    .dw $8000, $FFFE
Pan26_Plane493:
    .db $00
    .dw $01FF, $FFFD, $FEFD, $FF7E, $FF7E, $FFBF, $FFBF, $FFDF
    .dw $FFDF, $FFEF
Pan26_Plane494:
    .db $03
    .dw $01ED
    .dw $0200, $FFEF
Pan26_Plane495:
    .db $03
    .dw $01EE
    .dw $0400, $FFF7
Pan26_Plane496:
    .db $03
    .dw $01EF
    .dw $0800, $FFF7
Pan26_Plane497:
    .db $03
    .dw $01F0
    .dw $1000, $FFFB
Pan26_Plane498:
    .db $03
    .dw $01F1
    .dw $2000, $FFFB
Pan26_Plane499:
    .db $03
    .dw $01F2
    .dw $4000, $FFFD
Pan26_Plane500:
    .db $03
    .dw $01F3
    .dw $8000, $FFFD
Pan26_Plane501:
    .db $05
    .dw $01F0
    .dw $007F, $EF9F, $DFDF, $DFDF, $BFDF, $BFDF, $7FDF, $7FEF
Pan26_Plane502:
    .db $03
    .dw $01F5
    .dw $0800, $FFE7
Pan26_Plane503:
    .db $04
    .dw $01F5
    .dw $0001, $E01F
Pan26_Plane504:
    .db $03
    .dw $01F7
    .dw $0800, $0000
Pan26_Plane505:
    .db $04
    .dw $01F6
    .dw $0001, $E01F
Pan26_Plane506:
    .db $03
    .dw $01F6
    .dw $1000, $FFEB
Pan26_Plane507:
    .db $05
    .dw $0184
    .dw $087F, $EE3F, $E43F, $F87F, $D00F, $D700, $DFFF, $9FFF
    .dw $0000
Pan26_Plane508:
    .db $05
    .dw $01FB
    .dw $0400, $7FFF
Pan26_Plane509:
    .db $03
    .dw $01FB
    .dw $0800, $7FFF
Pan26_Plane510:
    .db $03
    .dw $01FC
    .dw $0800, $7FFF
Pan26_Plane511:
    .db $03
    .dw $01FD
    .dw $1000, $7FFF
Pan26_Plane512:
    .db $03
    .dw $01FE
    .dw $1000, $7FFF
Pan26_Plane513:
    .db $01
    .dw $01FF, $0002, $0002, $0006, $0006, $0007, $0005, $0009
    .dw $800F, $600E
Pan26_Plane514:
    .db $03
    .dw $0201
    .dw $0200, $B00E
Pan26_Plane515:
    .db $03
    .dw $0202
    .dw $0400, $CC0E
Pan26_Plane516:
    .db $03
    .dw $0203
    .dw $0800, $7612
Pan26_Plane517:
    .db $03
    .dw $0204
    .dw $1000, $9992
Pan26_Plane518:
    .db $03
    .dw $0205
    .dw $2000, $0ED2
Pan26_Plane519:
    .db $03
    .dw $0206
    .dw $4000, $1332
Pan26_Plane520:
    .db $03
    .dw $0207
    .dw $8000, $810B
Pan26_Plane521:
    .db $01
    .dw $01FF, $6001, $C001, $C002, $C003, $8004, $8006, $8008
    .dw $8009, $8011
Pan26_Plane522:
    .db $03
    .dw $0209
    .dw $0200, $8022
Pan26_Plane523:
    .db $03
    .dw $020A
    .dw $0400, $8026
Pan26_Plane524:
    .db $03
    .dw $020B
    .dw $0800, $804C
Pan26_Plane525:
    .db $03
    .dw $020C
    .dw $1000, $8059
Pan26_Plane526:
    .db $03
    .dw $020D
    .dw $2000, $80B2
Pan26_Plane527:
    .db $03
    .dw $020E
    .dw $4000, $81E5
Pan26_Plane528:
    .db $03
    .dw $020F
    .dw $8000, $81FA
Pan26_Plane529:
    .db $00
    .dw $07F7, $FFF7, $FFCF, $FE0F, $FF61, $FF4F, $FE3F, $FE7F
    .dw $FCFF, $F8FF, $F1FF
Pan26_Plane530:
    .db $03
    .dw $0211
    .dw $0800, $F1FF
Pan26_Plane531:
    .db $04
    .dw $0211
    .dw $0001, $FFF3
Pan26_Plane532:
    .db $03
    .dw $0213
    .dw $0800, $0000
Pan26_Plane533:
    .db $03
    .dw $0212
    .dw $1000, $E3FF
Pan26_Plane534:
    .db $04
    .dw $0212
    .dw $0001, $FFF3
Pan26_Plane535:
    .db $00
    .dw $07FF, $FC17, $FC1F, $FEBF, $FEBF, $FEBF, $FEBF, $FEBF
    .dw $FDBF, $FDBF, $FDBF, $FBBF
Pan26_Plane536:
    .db $03
    .dw $0217
    .dw $0800, $FBBF
Pan26_Plane537:
    .db $04
    .dw $0217
    .dw $0001, $FE0B
Pan26_Plane538:
    .db $03
    .dw $0219
    .dw $0800, $0000
Pan26_Plane539:
    .db $03
    .dw $0218
    .dw $1000, $F7BF
Pan26_Plane540:
    .db $04
    .dw $0218
    .dw $0001, $FE0B
Pan26_Plane541:
    .db $03
    .dw $021B
    .dw $2000, $F7BF
Pan26_Plane542:
    .db $04
    .dw $021B
    .dw $0001, $FE0B
Pan26_Plane543:
    .db $03
    .dw $021D
    .dw $4000, $F01F
Pan26_Plane544:
    .db $04
    .dw $021F
    .dw $0000
Pan26_Plane545:
    .db $04
    .dw $021D
    .dw $0001, $FE0B
Pan26_Plane546:
    .db $03
    .dw $021F
    .dw $8000, $E01F
Pan26_Plane547:
    .db $03
    .dw $0222
    .dw $0001, $0000
Pan26_Plane548:
    .db $04
    .dw $0223
    .dw $0000
Pan26_Plane549:
    .db $03
    .dw $0223
    .dw $0002, $0000
Pan26_Plane550:
    .db $04
    .dw $0225
    .dw $0000
Pan26_Plane551:
    .db $03
    .dw $0225
    .dw $0004, $0080
Pan26_Plane552:
    .db $04
    .dw $0227
    .dw $0000
Pan26_Plane553:
    .db $03
    .dw $0227
    .dw $0008, $0080
Pan26_Plane554:
    .db $04
    .dw $0229
    .dw $0000
Pan26_Plane555:
    .db $03
    .dw $0229
    .dw $0010, $0080
Pan26_Plane556:
    .db $04
    .dw $022B
    .dw $0000
Pan26_Plane557:
    .db $03
    .dw $022B
    .dw $0020, $0080
Pan26_Plane558:
    .db $03
    .dw $022D
    .dw $0040, $0000
Pan26_Plane559:
    .db $03
    .dw $022E
    .dw $0080, $0100
Pan26_Plane560:
    .db $03
    .dw $022F
    .dw $0100, $0180
Pan26_Plane561:
    .db $03
    .dw $0230
    .dw $0200, $00BF
Pan26_Plane562:
    .db $03
    .dw $0231
    .dw $0400, $0008
Pan26_Plane563:
    .db $03
    .dw $0232
    .dw $0800, $0008
Pan26_Plane564:
    .db $03
    .dw $0233
    .dw $1000, $0008
Pan26_Plane565:
    .db $04
    .dw $022E
    .dw $0040, $0000
Pan26_Plane566:
    .db $03
    .dw $0235
    .dw $0100, $0180
Pan26_Plane567:
    .db $03
    .dw $0236
    .dw $0200, $00BF
Pan26_Plane568:
    .db $03
    .dw $0237
    .dw $0400, $0008
Pan26_Plane569:
    .db $03
    .dw $0238
    .dw $0800, $0008
Pan26_Plane570:
    .db $03
    .dw $0239
    .dw $1000, $0008
Pan26_Plane571:
    .db $04
    .dw $022B
    .dw $0040, $0000
Pan26_Plane572:
    .db $04
    .dw $021F
    .dw $0001, $FE0B
Pan26_Plane573:
    .db $03
    .dw $01B3
    .dw $FFC0, $0003, $0003, $0001, $0001, $0001, $0001, $7FFF
    .dw $FFFF, $FFFF, $FFFF
Pan26_Plane574:
    .db $03
    .dw $023D
    .dw $0800, $1FFF
Pan26_Plane575:
    .db $03
    .dw $023E
    .dw $0400, $0FFF
Pan26_Plane576:
    .db $03
    .dw $023F
    .dw $0200, $0FFF
Pan26_Plane577:
    .db $03
    .dw $023D
    .dw $1FE0, $2003, $6003, $6003, $6001, $6001, $6001, $E001
    .dw $E001
Pan26_Plane578:
    .db $03
    .dw $0241
    .dw $2000, $E001
Pan26_Plane579:
    .db $03
    .dw $0242
    .dw $4000, $E001
Pan26_Plane580:
    .db $03
    .dw $0243
    .dw $8000, $E000
Pan26_Plane581:
    .db $01
    .dw $07FF, $30FF, $301F, $57FF, $E7FF, $EFFF, $AFFF, $5FFF
    .dw $9FFF, $BFFF, $3FFF, $7FFF
Pan26_Plane582:
    .db $04
    .dw $0245
    .dw $03FF, $2000, $2000, $21FF, $43FF, $C7FF, $CFFF, $8FFF
    .dw $1FFF, $1FFF, $3FFF
Pan26_Plane583:
    .db $01
    .dw $07FF, $F83F, $183F, $7C7D, $EEFD, $FF9E, $FF8F, $FFC5
    .dw $FFE1, $FFF0, $FFF0, $FFF9
Pan26_Plane584:
    .db $03
    .dw $0247
    .dw $0040, $FFC6
Pan26_Plane585:
    .db $03
    .dw $0248
    .dw $0002, $383F
Pan26_Plane586:
    .db $03
    .dw $0162
    .dw $C1FF, $F000, $F000, $F000, $D000, $D000, $F000, $F000
    .dw $F000, $6000, $8000, $8000
Pan26_Plane587:
    .db $01
    .dw $1FFF, $C700, $C07F, $E6FF, $95FF, $0BFF, $47FF, $97FF
    .dw $4FFF, $3FFF, $9FFF, $7FFF, $BFFF, $7FFF
Pan26_Plane588:
    .db $03
    .dw $0187
    .dw $57FF, $EC00, $3300, $4D00, $0660, $09B0, $C0CC, $6136
    .dw $0019, $0C26, $0303, $0184, $1FFF, $7FFF
Pan26_Plane589:
    .db $03
    .dw $024C
    .dw $0800, $0060
Pan26_Plane590:
    .db $03
    .dw $024D
    .dw $1000, $0030
Pan26_Plane591:
    .db $03
    .dw $024E
    .dw $2000, $000C
Pan26_Plane592:
    .db $03
    .dw $024F
    .dw $4000, $0006
Pan26_Plane593:
    .db $03
    .dw $0250
    .dw $8000, $0001
Pan26_Plane594:
    .db $03
    .dw $024C
    .dw $0400, $9FFF
Pan26_Plane595:
    .db $03
    .dw $0251
    .dw $0086, $3100, $4C80, $0819
Pan26_Plane596:
    .db $03
    .dw $0253
    .dw $8000, $FFFF
Pan26_Plane597:
    .db $03
    .dw $0254
    .dw $4000, $3FFF
Pan26_Plane598:
    .db $03
    .dw $0255
    .dw $2000, $7FFF
Pan26_Plane599:
    .db $03
    .dw $0256
    .dw $1000, $3FFF
Pan26_Plane600:
    .db $03
    .dw $0257
    .dw $0800, $1FFF
Pan26_Plane601:
    .db $03
    .dw $0258
    .dw $0400, $3FFF
Pan26_Plane602:
    .db $03
    .dw $0259
    .dw $0200, $9FFF
Pan26_Plane603:
    .db $03
    .dw $0145
    .dw $FBF5, $C000, $2000, $2800, $1400, $1A00, $8E00, $8A00
    .dw $F7FF, $FBFF, $FBFF, $FBFF, $FBFF, $FBFF
Pan26_Plane604:
    .db $03
    .dw $025B
    .dw $03F8, $8000, $E800, $D400, $FA00, $EE00, $FE00, $BC00
Pan26_Plane605:
    .db $03
    .dw $025C
    .dw $0400, $F000
Pan26_Plane606:
    .db $03
    .dw $025D
    .dw $0800, $F000
Pan26_Plane607:
    .db $03
    .dw $025E
    .dw $1000, $5000
Pan26_Plane608:
    .db $03
    .dw $025F
    .dw $2000, $F000
Pan26_Plane609:
    .db $03
    .dw $0260
    .dw $4000, $B000
Pan26_Plane610:
    .db $03
    .dw $0261
    .dw $8000, $F000
Pan26_Plane611:
    .db $03
    .dw $0262
    .dw $0005, $8000, $0000
Pan26_Plane612:
    .db $03
    .dw $0263
    .dw $8000, $FBFF
Pan26_Plane613:
    .db $03
    .dw $0264
    .dw $4000, $FBFF
Pan26_Plane614:
    .db $03
    .dw $0265
    .dw $2000, $FBFF
Pan26_Plane615:
    .db $03
    .dw $0266
    .dw $1000, $FBFF
Pan26_Plane616:
    .db $03
    .dw $0267
    .dw $0800, $F3FF
Pan26_Plane617:
    .db $03
    .dw $0268
    .dw $0400, $F7FF
Pan26_Plane618:
    .db $02
    .dw $D8FF, $DF9F, $9F00, $2E00, $3C01, $3801, $7801, $B003
    .dw $E003, $6003, $C003, $C003, $8003, $0003, $0003, $0003
Pan26_Plane619:
    .db $02
    .dw $185C, $B0B8, $2130, $62B0, $4130, $C610, $8A20, $9420
    .dw $2820, $5020, $2060, $C060, $4020, $8020, $0000, $0040
Pan26_Plane620:
    .db $03
    .dw $026B
    .dw $8000, $FE0B
Pan26_Plane621:
    .db $03
    .dw $026C
    .dw $4000, $FE05
Pan26_Plane622:
    .db $03
    .dw $026D
    .dw $2000, $FE02
Pan26_Plane623:
    .db $03
    .dw $026E
    .dw $1000, $FF01
Pan26_Plane624:
    .db $03
    .dw $026F
    .dw $0800, $FF70
Pan26_Plane625:
    .db $03
    .dw $0270
    .dw $0400, $FF48
Pan26_Plane626:
    .db $03
    .dw $0271
    .dw $0200, $FF65
Pan26_Plane627:
    .db $03
    .dw $026B
    .dw $1060, $C630, $8A00, $4060
Pan26_Plane628:
    .db $03
    .dw $0273
    .dw $8000, $FE05
Pan26_Plane629:
    .db $03
    .dw $0274
    .dw $4000, $FE02
Pan26_Plane630:
    .db $03
    .dw $0275
    .dw $2000, $FF01
Pan26_Plane631:
    .db $03
    .dw $0276
    .dw $1000, $FF70
Pan26_Plane632:
    .db $03
    .dw $0277
    .dw $0800, $FF48
Pan26_Plane633:
    .db $03
    .dw $0278
    .dw $0400, $FF65
Pan26_Plane634:
    .db $02
    .dw $00C4, $0081, $0189, $0103, $0013, $0207, $0006, $052C
    .dw $0109, $0B40, $0202, $1685, $0D0A, $2C14, $1A29, $3053
Pan26_Plane635:
    .db $02
    .dw $0007, $0006, $000E, $000C, $001C, $0018, $0019, $0133
    .dw $0137, $037E, $027E, $06FC, $0DF8, $0DF1, $1BE3, $33C7
Pan26_Plane636:
    .db $02
    .dw $003B, $007F, $0076, $00FE, $01EC, $01FD, $03FB, $02DB
    .dw $06FE, $04BF, $0DFD, $097A, $12F4, $13E9, $25D3, $4FA7
Pan26_Plane637:
    .db $02
    .dw $0138, $0178, $0271, $00F1, $01E3, $05E2, $07E4, $0AC4
    .dw $0EC0, $1481, $1D81, $2902, $3205, $520B, $6416, $CC2C
Pan26_Plane638:
    .db $03
    .dw $027D
    .dw $0014, $0071, $03E3
Pan26_Plane639:
    .db $02
    .dw $0003, $C003, $9811, $F449, $FA54, $FD4A, $FEA4, $FF53
    .dw $FFA1, $FFDB, $FFE6, $FFF0, $FFF8, $FFF8, $FFFC, $FFFE
Pan26_Plane640:
    .db $02
    .dw $001C, $001C, $E01E, $F84E, $FC77, $FE7B, $FF3C, $FF9F
    .dw $FFCF, $FFEF, $FFF6, $FFF8, $FFFC, $FFFA, $FFFD, $FFFE
Pan26_Plane641:
    .db $03
    .dw $0280
    .dw $0FFF, $F000, $0000, $F800, $FC00, $FE20, $FF30, $FF98
    .dw $FFCC, $FFEE, $FFF4, $FFF1, $FFFB
Pan26_Tiles:
    PanTile 0, 0, 0, 0
    PanTile 30, 0, 0, 0
    PanTile 144, 0, 0, 0
    PanTile 44, 0, 0, 0
    PanTile 184, 182, 146, 183
    PanTile 185, 0, 0, 0
    PanTile 187, 0, 0, 0
    PanTile 43, 0, 0, 0
    PanTile 244, 0, 0, 0
    PanTile 245, 145, 145, 0
    PanTile 245, 181, 181, 0
    PanTile 186, 0, 0, 0
    PanTile 189, 0, 0, 0
    PanTile 42, 0, 0, 0
    PanTile 188, 0, 0, 0
    PanTile 41, 0, 0, 0
    PanTile 191, 0, 0, 0
    PanTile 40, 0, 0, 0
    PanTile 190, 0, 0, 0
    PanTile 193, 0, 0, 0
    PanTile 39, 0, 0, 0
    PanTile 192, 0, 0, 0
    PanTile 195, 0, 0, 0
    PanTile 38, 0, 0, 0
    PanTile 194, 0, 0, 0
    PanTile 197, 0, 0, 0
    PanTile 37, 0, 0, 0
    PanTile 37, 116, 115, 113
    PanTile 196, 0, 0, 0
    PanTile 199, 0, 0, 0
    PanTile 36, 0, 0, 0
    PanTile 36, 107, 106, 104
    PanTile 198, 0, 0, 0
    PanTile 201, 0, 0, 0
    PanTile 35, 0, 0, 0
    PanTile 35, 97, 96, 93
    PanTile 203, 0, 0, 0
    PanTile 200, 0, 0, 0
    PanTile 34, 0, 0, 0
    PanTile 34, 86, 85, 82
    PanTile 202, 0, 0, 0
    PanTile 570, 126, 124, 125
    PanTile 569, 126, 124, 125
    PanTile 568, 126, 124, 125
    PanTile 567, 126, 124, 125
    PanTile 566, 126, 124, 125
    PanTile 565, 121, 111, 120
    PanTile 571, 112, 111, 110
    PanTile 556, 103, 50, 102
    PanTile 554, 90, 50, 89
    PanTile 552, 79, 50, 78
    PanTile 550, 66, 50, 65
    PanTile 205, 0, 0, 0
    PanTile 33, 0, 0, 0
    PanTile 33, 74, 72, 69
    PanTile 548, 52, 50, 49
    PanTile 564, 126, 124, 125
    PanTile 563, 126, 124, 125
    PanTile 562, 126, 124, 125
    PanTile 561, 126, 124, 125
    PanTile 560, 126, 124, 125
    PanTile 559, 121, 111, 120
    PanTile 558, 112, 111, 110
    PanTile 557, 103, 50, 102
    PanTile 555, 90, 50, 89
    PanTile 553, 79, 50, 78
    PanTile 551, 66, 50, 65
    PanTile 549, 52, 50, 49
    PanTile 147, 0, 0, 0
    PanTile 204, 0, 0, 0
    PanTile 207, 0, 0, 0
    PanTile 32, 60, 59, 57
    PanTile 544, 5, 3, 2
    PanTile 547, 5, 3, 2
    PanTile 148, 0, 0, 0
    PanTile 206, 0, 0, 0
    PanTile 209, 0, 0, 0
    PanTile 31, 12, 11, 8
    PanTile 298, 58, 58, 0
    PanTile 299, 58, 58, 0
    PanTile 332, 58, 58, 0
    PanTile 300, 58, 58, 0
    PanTile 301, 58, 58, 0
    PanTile 331, 58, 58, 0
    PanTile 302, 58, 58, 0
    PanTile 330, 58, 58, 0
    PanTile 303, 58, 58, 0
    PanTile 329, 58, 58, 0
    PanTile 328, 58, 58, 0
    PanTile 304, 58, 58, 0
    PanTile 305, 58, 58, 0
    PanTile 327, 58, 58, 0
    PanTile 306, 58, 58, 0
    PanTile 326, 58, 58, 0
    PanTile 307, 58, 58, 0
    PanTile 325, 58, 58, 0
    PanTile 308, 58, 58, 0
    PanTile 324, 58, 58, 0
    PanTile 309, 58, 58, 0
    PanTile 323, 58, 58, 0
    PanTile 310, 11, 11, 0
    PanTile 322, 11, 11, 0
    PanTile 611, 358, 367, 374
    PanTile 612, 358, 366, 373
    PanTile 613, 357, 365, 372
    PanTile 614, 356, 364, 371
    PanTile 615, 355, 363, 370
    PanTile 616, 354, 362, 369
    PanTile 617, 353, 361, 368
    PanTile 603, 360, 297, 359
    PanTile 610, 358, 367, 374
    PanTile 609, 358, 366, 373
    PanTile 608, 357, 365, 372
    PanTile 607, 356, 364, 371
    PanTile 606, 355, 363, 370
    PanTile 605, 354, 362, 369
    PanTile 604, 353, 361, 368
    PanTile 403, 387, 141, 143
    PanTile 402, 386, 138, 139
    PanTile 401, 385, 137, 135
    PanTile 400, 384, 131, 132
    PanTile 399, 383, 129, 22
    PanTile 398, 382, 122, 23
    PanTile 595, 459, 445, 452
    PanTile 596, 459, 445, 452
    PanTile 597, 458, 444, 451
    PanTile 598, 457, 443, 450
    PanTile 599, 456, 442, 449
    PanTile 600, 455, 441, 448
    PanTile 601, 454, 440, 447
    PanTile 602, 453, 439, 446
    PanTile 593, 459, 445, 452
    PanTile 592, 459, 445, 452
    PanTile 591, 458, 444, 451
    PanTile 590, 457, 443, 450
    PanTile 589, 456, 442, 449
    PanTile 588, 455, 441, 448
    PanTile 594, 454, 440, 447
    PanTile 586, 246, 468, 247
    PanTile 528, 418, 410, 237
    PanTile 527, 417, 410, 236
    PanTile 526, 416, 409, 235
    PanTile 525, 415, 408, 234
    PanTile 524, 414, 407, 233
    PanTile 523, 413, 406, 232
    PanTile 522, 412, 405, 231
    PanTile 521, 411, 404, 230
    PanTile 520, 426, 434, 296
    PanTile 519, 425, 433, 295
    PanTile 518, 424, 432, 294
    PanTile 517, 423, 431, 293
    PanTile 516, 422, 430, 292
    PanTile 515, 421, 429, 291
    PanTile 514, 420, 428, 290
    PanTile 513, 419, 427, 289
    PanTile 573, 272, 438, 268
    PanTile 574, 271, 437, 267
    PanTile 575, 270, 436, 266
    PanTile 576, 269, 435, 265
    PanTile 580, 391, 276, 1
    PanTile 579, 390, 275, 16
    PanTile 578, 389, 274, 17
    PanTile 577, 388, 273, 18
    PanTile 538, 0, 0, 0
    PanTile 537, 0, 0, 0
    PanTile 540, 0, 0, 0
    PanTile 542, 0, 0, 0
    PanTile 545, 0, 0, 0
    PanTile 572, 0, 0, 0
    PanTile 163, 101, 64, 100
    PanTile 162, 92, 64, 91
    PanTile 161, 81, 64, 80
    PanTile 160, 68, 64, 67
    PanTile 159, 53, 51, 48
    PanTile 46, 10, 4, 9
    PanTile 381, 346, 264, 282
    PanTile 380, 345, 263, 281
    PanTile 379, 344, 262, 280
    PanTile 378, 343, 261, 279
    PanTile 377, 342, 260, 278
    PanTile 376, 341, 259, 278
    PanTile 375, 340, 258, 277
    PanTile 535, 0, 0, 0
    PanTile 536, 0, 0, 0
    PanTile 539, 0, 0, 0
    PanTile 541, 0, 0, 0
    PanTile 543, 0, 0, 0
    PanTile 546, 0, 0, 0
    PanTile 504, 0, 0, 0
    PanTile 503, 0, 0, 0
    PanTile 505, 0, 0, 0
    PanTile 638, 634, 635, 636
    PanTile 637, 634, 635, 636
    PanTile 508, 0, 0, 0
    PanTile 510, 0, 0, 0
    PanTile 512, 0, 0, 0
    PanTile 507, 0, 0, 0
    PanTile 509, 0, 0, 0
    PanTile 511, 0, 0, 0
.define Pan26SplitPlane0 583
.define Pan26SplitPlane1 639
.define Pan26SplitPlane2 640
.define Pan26SplitPlane3 641
    .db <Pan26SplitPlane0
    .dsb 512, 0
.ends

.bank 79 slot 0
.org $14A8
.section "M23_03D4A8_0B58" force
M23_3D4A8:
    .db <Pan26SplitPlane1, <Pan26SplitPlane2, <Pan26SplitPlane3
    .db >Pan26SplitPlane0 | ((>Pan26SplitPlane1) << 2) | ((>Pan26SplitPlane2) << 4) | ((>Pan26SplitPlane3) << 6)
    PanTile 584, 639, 640, 641
    PanTile 585, 639, 640, 641
    PanTile 625, 461, 470, 478
    PanTile 623, 463, 472, 480
    PanTile 622, 464, 473, 481
    PanTile 620, 466, 475, 483
    PanTile 619, 467, 476, 484
    PanTile 621, 465, 474, 482
    PanTile 624, 462, 471, 479
    PanTile 626, 460, 469, 477
    PanTile 632, 462, 471, 479
    PanTile 630, 464, 473, 481
    PanTile 628, 466, 475, 483
    PanTile 627, 467, 476, 484
    PanTile 629, 465, 474, 482
    PanTile 631, 463, 472, 480
    PanTile 633, 461, 470, 478
    PanTile 257, 178, 229, 180
    PanTile 256, 177, 228, 179
    PanTile 501, 0, 0, 0
    PanTile 502, 0, 0, 0
    PanTile 506, 0, 0, 0
    PanTile 255, 176, 227, 134
    PanTile 254, 175, 226, 133
    PanTile 253, 174, 225, 127
    PanTile 252, 174, 224, 119
    PanTile 251, 174, 223, 94
    PanTile 250, 174, 222, 94
    PanTile 249, 173, 221, 94
    PanTile 248, 172, 220, 83
    PanTile 532, 0, 0, 0
    PanTile 531, 0, 0, 0
    PanTile 534, 0, 0, 0
    PanTile 529, 0, 0, 0
    PanTile 530, 0, 0, 0
    PanTile 533, 0, 0, 0
    PanTile 165, 71, 73, 70
    PanTile 164, 55, 56, 54
    PanTile 45, 6, 7, 3
    PanTile 171, 118, 114, 117
    PanTile 170, 109, 105, 108
    PanTile 169, 99, 95, 98
    PanTile 168, 88, 84, 87
    PanTile 167, 77, 75, 76
    PanTile 166, 63, 61, 62
    PanTile 47, 14, 14, 13
    PanTile 397, 492, 500, 1
    PanTile 396, 490, 498, 17
    PanTile 396, 491, 499, 16
    PanTile 395, 488, 496, 19
    PanTile 395, 489, 497, 18
    PanTile 394, 487, 495, 20
    PanTile 393, 486, 494, 21
    PanTile 392, 485, 493, 22
    PanTile 618, 587, 582, 581
    PanTile 316, 0, 0, 0
    PanTile 315, 0, 0, 0
    PanTile 314, 0, 0, 0
    PanTile 313, 0, 0, 0
    PanTile 312, 0, 0, 0
    PanTile 311, 0, 0, 0
    PanTile 318, 0, 0, 0
    PanTile 317, 0, 0, 0
    PanTile 319, 0, 0, 0
    PanTile 320, 0, 0, 0
    PanTile 321, 0, 0, 0
    PanTile 333, 0, 0, 0
    PanTile 15, 0, 0, 0
    PanTile 339, 352, 142, 288
    PanTile 338, 351, 140, 287
    PanTile 337, 350, 136, 286
    PanTile 336, 349, 130, 285
    PanTile 335, 348, 128, 284
    PanTile 334, 347, 123, 283
    PanTile 154, 0, 0, 0
    PanTile 153, 0, 0, 0
    PanTile 152, 0, 0, 0
    PanTile 151, 0, 0, 0
    PanTile 150, 0, 0, 0
    PanTile 149, 0, 0, 0
    PanTile 29, 0, 0, 0
    PanTile 156, 0, 0, 0
    PanTile 155, 0, 0, 0
    PanTile 157, 0, 0, 0
    PanTile 158, 0, 0, 0
    PanTile 28, 0, 0, 0
    PanTile 213, 0, 0, 0
    PanTile 212, 0, 0, 0
    PanTile 211, 0, 0, 0
    PanTile 210, 0, 0, 0
    PanTile 208, 0, 0, 0
    PanTile 218, 0, 0, 0
    PanTile 27, 0, 0, 0
    PanTile 214, 0, 0, 0
    PanTile 215, 0, 0, 0
    PanTile 216, 0, 0, 0
    PanTile 217, 0, 0, 0
    PanTile 219, 0, 0, 0
    PanTile 26, 0, 0, 0
    PanTile 25, 0, 0, 0
    PanTile 24, 0, 0, 0
    PanTile 239, 0, 0, 0
    PanTile 240, 0, 0, 0
    PanTile 242, 0, 0, 0
    PanTile 23, 0, 0, 0
    PanTile 238, 0, 0, 0
    PanTile 241, 0, 0, 0
    PanTile 243, 0, 0, 0
    PanTile 22, 0, 0, 0
    PanTile 21, 0, 0, 0
    PanTile 20, 0, 0, 0
    PanTile 19, 0, 0, 0
    PanTile 18, 0, 0, 0
    PanTile 17, 0, 0, 0
    PanTile 16, 0, 0, 0
    PanTile 1, 0, 0, 0
Pan26_MaskColumn00:
    .db $00
    .db $00
    PanMatch 127, 1
Pan26_MaskColumn01:
    .db $00
    .db $00
    PanMatch 127, 1
Pan26_MaskColumn02:
    .db $00
    .db $00
    PanMatch 127, 1
Pan26_MaskColumn03:
    .db $00
    .db $00
    PanMatch 67, 1
    .db $01
    .db $EF, $1F
    PanMatch 4, 4
    .db $07
    .db $C4, $0F, $EF, $1F, $44, $08, $FE, $1C
    PanMatch 4, 4
    .db $02
    .db $5C, $08, $FE
    PanMatch 3, 12
    .db $00
    .db $EE
    PanMatch 3, 20
    .db $0D
    .db $EE, $1F, $04, $00, $0E, $0E, $04, $04, $0F, $0E, $00, $04, $FF, $0F
    PanMatch 4, 4
    .db $03
    .db $FC, $07, $FE, $0F
    PanMatch 10, 60
Pan26_MaskColumn04:
    .db $00
    .db $00
    PanMatch 67, 1
    .db $01
    .db $E0, $FF
    PanMatch 4, 4
    .db $01
    .db $40, $FE
    PanMatch 3, 4
    .db $02
    .db $10, $E0, $38
    PanMatch 3, 4
    .db $00
    .db $7F
    PanMatch 4, 4
    .db $01
    .db $C0, $29
    PanMatch 3, 8
    .db $02
    .db $28, $E0, $FE
    PanMatch 5, 4
    .db $02
    .db $44, $E0, $EF
    PanMatch 5, 4
    .db $05
    .db $82, $E0, $C7, $40, $00, $E0
    PanMatch 11, 60
Pan26_MaskColumn05:
    .db $00
    .db $00
    PanMatch 7, 1
    .db $00
    .db $01
    PanMatch 3, 4
    .db $00
    .db $03
    PanMatch 4, 4
    PanMatch 3, 10
    PanMatch 21, 4
    PanMatch 5, 36
    PanMatch 22, 1
    .db $13
    .db $39, $0E, $00, $00, $FB, $7F, $10, $04, $FF, $7F, $D1, $3F, $FF, $7F, $12, $0F
    .db $FF, $3F, $92, $10
    PanMatch 6, 4
    PanMatch 4, 12
    .db $13
    .db $02, $00, $FF, $3F, $F2, $1F, $FF, $3F, $11, $10, $FB, $3F, $10, $10, $F9, $3F
    .db $F0, $1F, $F8, $3F
    PanMatch 10, 60
Pan26_MaskColumn06:
    .db $00
    .db $00
    PanMatch 3, 1
    .db $01
    .db $F8, $F9
    PanMatch 3, 4
    .db $0C
    .db $FD, $90, $70, $F8, $FF, $90, $88, $F8, $DF, $90, $04, $F8, $8F
    PanMatch 8, 4
    .db $00
    .db $D0
    PanMatch 5, 8
    PanMatch 4, 20
    .db $00
    .db $FF
    PanMatch 3, 28
    .db $0A
    .db $FF, $FD, $9F, $70, $FF, $F9, $80, $00, $C0, $01, $00
    PanMatch 13, 1
    .db $01
    .db $81, $F3
    PanMatch 3, 4
    .db $0C
    .db $FB, $00, $E1, $81, $FF, $00, $11, $81, $BF, $00, $09, $81, $1F
    PanMatch 14, 4
    PanMatch 4, 20
    PanMatch 4, 28
    PanMatch 4, 36
    PanMatch 3, 44
    .db $02
    .db $01, $80, $03
    PanMatch 10, 60
Pan26_MaskColumn07:
    .db $00
    .db $00
    PanMatch 3, 1
    .db $01
    .db $FD, $1F
    PanMatch 4, 4
    .db $08
    .db $F8, $09, $FF, $1F, $08, $09, $9F, $1F, $0B
    PanMatch 3, 4
    .db $00
    .db $08
    PanMatch 3, 12
    .db $02
    .db $0B, $09, $FF
    PanMatch 3, 20
    PanMatch 3, 28
    .db $13
    .db $08, $C1, $1D, $80, $08, $C1, $FD, $80, $08, $FF, $FD, $80, $C8, $FF, $FD, $FF
    .db $08, $FF, $1D, $00
    PanMatch 13, 1
    .db $01
    .db $E7, $FF
    PanMatch 4, 4
    .db $08
    .db $43, $FE, $FF, $FF, $40, $80, $FF, $C0, $4F
    PanMatch 3, 4
    PanMatch 4, 8
    .db $00
    .db $43
    PanMatch 3, 4
    .db $06
    .db $64, $80, $FE, $C0, $44, $80, $EE
    PanMatch 3, 4
    .db $01
    .db $EF, $FF
    PanMatch 3, 4
    PanMatch 3, 36
    .db $04
    .db $E7, $FF, $40, $00, $E0
    PanMatch 11, 60
Pan26_MaskColumn08:
    .db $00
    .db $00
    PanMatch 3, 1
    .db $01
    .db $E1, $C0
    PanMatch 4, 4
    .db $01
    .db $40, $80
    PanMatch 8, 4
    .db $00
    .db $EF
    PanMatch 5, 4
    .db $00
    .db $47
    PanMatch 3, 4
    PanMatch 10, 20
    .db $06
    .db $FF, $C0, $40, $00, $FF, $C0, $7E
    PanMatch 3, 4
    .db $02
    .db $00, $80, $01
    PanMatch 3, 48
    PanMatch 13, 1
    .db $00
    .db $FE
    PanMatch 5, 4
    .db $00
    .db $94
    PanMatch 3, 4
    .db $04
    .db $14, $01, $FE, $00, $F4
    PanMatch 3, 4
    .db $01
    .db $14, $03
    PanMatch 3, 16
    .db $03
    .db $03, $FE, $01, $5C
    PanMatch 3, 4
    .db $00
    .db $54
    PanMatch 3, 12
    .db $01
    .db $54, $07
    PanMatch 5, 4
    .db $01
    .db $03, $94
    PanMatch 3, 8
    .db $02
    .db $14, $00, $3E
    PanMatch 10, 59
Pan26_MaskColumn09:
    .db $00
    .db $00
    PanMatch 3, 1
    .db $01
    .db $F7, $FF
    PanMatch 4, 4
    .db $07
    .db $E2, $A7, $F7, $FF, $22, $A0, $77, $F0
    PanMatch 6, 4
    .db $00
    .db $F7
    PanMatch 5, 4
    .db $18
    .db $43, $A0, $E7, $F1, $42, $A0, $E7, $F3, $82, $A0, $C7, $FF, $02, $A1, $87, $FF
    .db $02, $A6, $07, $FF, $02, $A0, $07, $F0, $00
    PanMatch 13, 1
    .db $01
    .db $7F, $EE
    PanMatch 4, 4
    .db $10
    .db $3F, $44, $7F, $EE, $01, $44, $03, $FF, $01, $44, $7F, $FF, $01, $AA, $FF, $FF
    .db $3F
    PanMatch 3, 4
    .db $03
    .db $20, $11, $F0, $BB
    PanMatch 5, 4
    .db $00
    .db $00
    PanMatch 3, 12
    PanMatch 3, 4
    .db $03
    .db $BF, $FF, $FF, $FF
    PanMatch 14, 60
Pan26_MaskColumn10:
    .db $00
    .db $00
    PanMatch 24, 1
    .db $00
    .db $80
    PanMatch 9, 4
    PanMatch 33, 1
    .db $01
    .db $FF, $BF
    PanMatch 4, 4
    .db $1F
    .db $F9, $13, $FF, $BF, $41, $10, $FB, $BB, $A1, $10, $FF, $FF, $11, $11, $BF, $FF
    .db $09, $72, $FF, $FF, $00, $10, $FF, $3B, $FF, $11, $FF, $3B, $01, $10, $FF, $FB
    PanMatch 3, 8
    .db $02
    .db $FB, $00, $91
    PanMatch 3, 8
    PanMatch 3, 16
    PanMatch 10, 60
Pan26_MaskColumn11:
    .db $00
    .db $00
    PanMatch 67, 1
    .db $01
    .db $F8, $FF
    PanMatch 4, 4
    .db $07
    .db $90, $3F, $F8, $FF, $10, $04, $38, $8E
    PanMatch 3, 4
    .db $0C
    .db $9F, $10, $04, $3F, $9F, $10, $0A, $3F, $9F, $13, $0A, $BF, $BF
    PanMatch 4, 4
    .db $03
    .db $10, $11, $F8, $FB
    PanMatch 4, 4
    .db $07
    .db $90, $20, $F8, $F1, $10, $00, $38, $80
    PanMatch 10, 60
Pan26_MaskColumn12:
    .db $00
    .db $00
    PanMatch 87, 1
    .db $01
    .db $80, $FF
    PanMatch 5, 4
    .db $00
    .db $33
    PanMatch 6, 4
    PanMatch 26, 40
Pan26_MaskColumn13:
    .db $00
    .db $00
    PanMatch 127, 1
Pan26_MaskColumn14:
    .db $00
    .db $00
    PanMatch 127, 1
Pan26_MaskColumn15:
    .db $00
    .db $00
    PanMatch 127, 1
Pan26_PageCount:
    .dw $0039
Pan26_DictionarySizes:
    .db $8A, $13
Pan26_HeightLo:
    .db $00, $01, $02, $03, $04, $05, $06, $09, $0A, $0B, $0D, $0E, $10, $11, $12, $15
    .db $16, $18, $19, $1A, $1B, $1C, $1D, $1E, $20, $21, $22, $24, $25, $26, $27, $28
    .db $29, $2A, $2B, $2C, $2D, $2E, $2F, $30, $31, $32, $33, $34, $35, $36, $40, $50
    .db $57, $58, $59, $5A, $5B, $5C, $5D, $5E, $5F, $60, $61, $62, $63, $64, $65, $66
    .db $70, $B7, $B8, $B9, $BA, $BB, $BC, $BD, $BE, $BF, $C0, $C1, $C2, $C3, $C4, $C5
    .db $C6, $C7, $C8, $C9, $CA, $CB, $CC, $CD, $CE, $CF, $D0, $D1, $D2, $D3, $D4, $D5
    .db $D6, $D7, $D8, $D9, $DA, $DB, $DC, $DD, $DE, $DF, $E0, $E1, $E2, $E3, $E4, $E5
    .db $E6, $E7, $E8, $E9, $EA, $EB, $EC, $ED, $EE, $EF, $F0, $F1, $F2, $F3, $F4, $F5
    .db $F6, $F7, $F8, $F9, $FA, $FB, $FC, $FD, $FE, $FF
Pan26_HeightHiPacked:
    .db $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00
    .db $FC, $FF, $FF, $FF, $FF, $FF, $FF, $FF, $FF, $FF, $FF, $FF, $FF, $FF, $FF, $FF
    .db $FF, $FF, $0F
Pan26_Attributes:
    .dw $0081, $0083, $0084, $0087, $0088, $0089, $008A, $0181
    .dw $0187, $0189, $018A, $018F, $1089, $108A, $1189, $3087
    .dw $3089, $3187, $3189
Pan26_Page00:
    .db $C3, $2D
    .db $40 + 45 - 1
    PanSprite 54, 32, 40, 11
    PanSprite 54, 256, 40, 11
    PanSprite 46, 96, 446, 10
    PanSprite 46, 128, 38, 9
    PanSprite 46, 160, 460, 9
    PanSprite 47, 80, 458, 7
    PanSprite 47, 160, 452, 9
    PanSprite 47, 192, 504, 7
    PanSprite 57, 80, 444, 7
    PanSprite 57, 112, 454, 7
    PanSprite 57, 144, 456, 7
    PanSprite 57, 176, 36, 7
    PanSprite 46, 192, 43, 5
    PanSprite 47, 112, 47, 6
    PanSprite 47, 128, 45, 4
    PanSprite 47, 144, 62, 0
    PanSprite 47, 224, 61, 0
    PanSprite 57, 208, 56, 0
    PanSprite 39, 128, 208, 3
    PanSprite 39, 96, 192, 8
    PanSprite 0, 208, 305, 15
    PanSprite 24, 192, 308, 12
    PanSprite 24, 176, 293, 12
    PanSprite 12, 192, 306, 4
    PanSprite 12, 176, 291, 5
    PanSprite 0, 192, 304, 4
    PanSprite 0, 176, 289, 4
    PanSprite 0, 160, 288, 16
    PanSprite 122, 128, 222, 3
    PanSprite 0, 128, 272, 18
    PanSprite 74, 192, 248, 17
    PanSprite 74, 160, 232, 17
    PanSprite 74, 144, 217, 15
    PanSprite 64, 144, 287, 5
    PanSprite 64, 160, 302, 9
    PanSprite 36, 192, 246, 6
    PanSprite 22, 208, 247, 6
    PanSprite 135, 176, 220, 6
    PanSprite 135, 144, 204, 10
    PanSprite 87, 144, 228, 6
    PanSprite 119, 96, 216, 13
    PanSprite 119, 160, 203, 6
    PanSprite 87, 192, 202, 6
    PanSprite 71, 192, 200, 10
    PanSprite 71, 160, 198, 6
Pan26_Page01:
    .db $C3, $2A
    PanRepeat 35, 0
    .db $40 + 7 - 1
    PanSprite 135, 160, 262, 10
    PanSprite 135, 96, 260, 10
    PanSprite 119, 176, 258, 6
    PanSprite 119, 112, 257, 6
    PanSprite 103, 192, 256, 6
    PanSprite 87, 160, 207, 6
    PanSprite 71, 208, 206, 6
Pan26_Page02:
    .db $C3, $2A
    PanRepeat 2, 0
    .db $40 + 2 - 1
    PanSprite 46, 96, 474, 10
    PanSprite 46, 128, 478, 9
    PanRepeat 3, 4
    .db $40 + 1 - 1
    PanSprite 47, 192, 480, 7
    PanRepeat 1, 8
    .db $40 + 4 - 1
    PanSprite 57, 112, 468, 7
    PanSprite 57, 144, 476, 7
    PanSprite 57, 176, 466, 7
    PanSprite 46, 192, 240, 5
    PanRepeat 2, 13
    .db $40 + 1 - 1
    PanSprite 47, 144, 225, 0
    PanRepeat 1, 16
    .db $40 + 1 - 1
    PanSprite 57, 208, 196, 0
    PanRepeat 24, 18
Pan26_Page03:
    .db $C4, $2A
    .db $40 + 18 - 1
    PanSprite 53, 32, 40, 11
    PanSprite 53, 256, 40, 11
    PanSprite 46, 96, 502, 10
    PanSprite 46, 128, 490, 9
    PanSprite 46, 160, 500, 9
    PanSprite 47, 80, 488, 7
    PanSprite 47, 160, 492, 9
    PanSprite 47, 192, 494, 7
    PanSprite 57, 80, 498, 7
    PanSprite 57, 112, 482, 7
    PanSprite 57, 144, 486, 7
    PanSprite 57, 176, 496, 7
    PanSprite 46, 192, 451, 5
    PanSprite 47, 112, 313, 6
    PanSprite 47, 128, 315, 4
    PanSprite 47, 144, 259, 0
    PanSprite 47, 224, 266, 0
    PanSprite 57, 208, 449, 0
    PanRepeat 17, 18
    .db $40 + 7 - 1
    PanSprite 134, 160, 262, 10
    PanSprite 134, 96, 260, 10
    PanSprite 118, 176, 258, 6
    PanSprite 118, 112, 257, 6
    PanSprite 102, 192, 256, 6
    PanSprite 86, 160, 207, 6
    PanSprite 70, 208, 206, 6
Pan26_Page04:
    .db $C4, $2C
    PanRepeat 35, 0
    .db $40 + 9 - 1
    PanSprite 35, 176, 319, 6
    PanSprite 134, 176, 318, 6
    PanSprite 134, 112, 316, 10
    PanSprite 118, 176, 271, 6
    PanSprite 118, 128, 270, 6
    PanSprite 102, 208, 284, 13
    PanSprite 86, 160, 268, 10
    PanSprite 86, 128, 265, 6
    PanSprite 70, 160, 264, 6
Pan26_Page05:
    .db $C4, $2C
    PanRepeat 2, 0
    .db $40 + 1 - 1
    PanSprite 46, 96, 504, 10
    PanRepeat 4, 3
    .db $40 + 1 - 1
    PanSprite 47, 192, 444, 7
    PanRepeat 1, 8
    .db $40 + 4 - 1
    PanSprite 57, 112, 38, 7
    PanSprite 57, 144, 36, 7
    PanSprite 57, 176, 446, 7
    PanSprite 46, 192, 45, 5
    PanRepeat 2, 13
    .db $40 + 1 - 1
    PanSprite 47, 144, 47, 0
    PanRepeat 1, 16
    .db $40 + 1 - 1
    PanSprite 57, 208, 43, 0
    PanRepeat 26, 18
Pan26_Page06:
    .db $C5, $2C
    .db $40 + 18 - 1
    PanSprite 52, 32, 40, 11
    PanSprite 52, 256, 40, 11
    PanSprite 46, 96, 454, 10
    PanSprite 46, 128, 458, 9
    PanSprite 46, 160, 452, 9
    PanSprite 47, 80, 476, 7
    PanSprite 47, 160, 478, 9
    PanSprite 47, 192, 456, 7
    PanSprite 57, 80, 466, 7
    PanSprite 57, 112, 468, 7
    PanSprite 57, 144, 460, 7
    PanSprite 57, 176, 474, 7
    PanSprite 46, 192, 56, 5
    PanSprite 47, 112, 61, 6
    PanSprite 47, 128, 62, 5
    PanSprite 47, 144, 196, 0
    PanSprite 47, 224, 240, 0
    PanSprite 57, 208, 225, 0
    PanRepeat 17, 18
    .db $40 + 9 - 1
    PanSprite 34, 176, 319, 6
    PanSprite 133, 176, 318, 6
    PanSprite 133, 112, 316, 10
    PanSprite 117, 176, 271, 6
    PanSprite 117, 128, 270, 6
    PanSprite 101, 208, 284, 13
    PanSprite 85, 160, 268, 10
    PanSprite 85, 128, 265, 6
    PanSprite 69, 160, 264, 6
Pan26_Page07:
    .db $C5, $2F
    PanRepeat 2, 0
    .db $40 + 1 - 1
    PanSprite 46, 96, 504, 10
    PanRepeat 4, 3
    .db $40 + 1 - 1
    PanSprite 47, 192, 444, 7
    PanRepeat 1, 8
    .db $40 + 4 - 1
    PanSprite 57, 112, 446, 7
    PanSprite 57, 144, 38, 7
    PanSprite 57, 176, 36, 7
    PanSprite 46, 192, 47, 5
    PanRepeat 2, 13
    .db $40 + 1 - 1
    PanSprite 47, 144, 43, 0
    PanRepeat 1, 16
    .db $40 + 1 - 1
    PanSprite 57, 208, 45, 0
    PanRepeat 17, 18
    .db $40 + 12 - 1
    PanSprite 34, 176, 244, 10
    PanSprite 117, 192, 241, 13
    PanSprite 9, 144, 244, 6
    PanSprite 133, 144, 242, 6
    PanSprite 133, 128, 227, 6
    PanSprite 9, 128, 229, 6
    PanSprite 133, 112, 226, 6
    PanSprite 101, 144, 224, 6
    PanSprite 69, 176, 209, 13
    PanSprite 20, 144, 263, 6
    PanSprite 20, 112, 260, 13
    PanSprite 20, 96, 256, 13
Pan26_Page08:
    .db $C6, $32
    .db $40 + 19 - 1
    PanSprite 51, 32, 40, 11
    PanSprite 51, 256, 40, 11
    PanSprite 46, 96, 488, 10
    PanSprite 46, 128, 490, 9
    PanSprite 46, 160, 492, 9
    PanSprite 47, 80, 480, 7
    PanSprite 47, 160, 494, 9
    PanSprite 47, 192, 486, 7
    PanSprite 46, 192, 449, 5
    PanSprite 47, 112, 313, 6
    PanSprite 47, 128, 266, 5
    PanSprite 47, 144, 259, 0
    PanSprite 47, 224, 315, 0
    PanSprite 57, 64, 482, 11
    PanSprite 57, 96, 482, 11
    PanSprite 57, 128, 482, 11
    PanSprite 57, 160, 482, 11
    PanSprite 57, 192, 482, 11
    PanSprite 57, 224, 482, 11
    PanRepeat 15, 18
    .db $40 + 16 - 1
    PanSprite 57, 128, 214, 10
    PanSprite 57, 144, 285, 12
    PanSprite 57, 112, 199, 6
    PanSprite 57, 160, 300, 14
    PanSprite 33, 176, 244, 10
    PanSprite 116, 192, 241, 13
    PanSprite 8, 144, 244, 6
    PanSprite 132, 144, 242, 6
    PanSprite 132, 128, 227, 6
    PanSprite 8, 128, 229, 6
    PanSprite 132, 112, 226, 6
    PanSprite 100, 144, 224, 6
    PanSprite 68, 176, 209, 13
    PanSprite 19, 144, 263, 6
    PanSprite 19, 112, 260, 13
    PanSprite 19, 96, 256, 13
Pan26_Page09:
    .db $C6, $32
    PanRepeat 2, 0
    .db $40 + 2 - 1
    PanSprite 46, 96, 36, 10
    PanSprite 46, 128, 504, 9
    PanRepeat 3, 4
    .db $40 + 2 - 1
    PanSprite 47, 192, 38, 7
    PanSprite 46, 192, 45, 5
    PanRepeat 2, 9
    .db $40 + 1 - 1
    PanSprite 47, 144, 43, 0
    PanRepeat 38, 12
Pan26_Page10:
    .db $C7, $30
    .db $40 + 19 - 1
    PanSprite 50, 32, 40, 11
    PanSprite 50, 256, 40, 11
    PanSprite 46, 96, 452, 10
    PanSprite 46, 128, 446, 9
    PanSprite 46, 160, 454, 9
    PanSprite 47, 80, 460, 7
    PanSprite 47, 160, 444, 9
    PanSprite 47, 192, 458, 7
    PanSprite 46, 192, 62, 5
    PanSprite 47, 112, 196, 6
    PanSprite 47, 128, 47, 5
    PanSprite 47, 144, 61, 0
    PanSprite 47, 224, 56, 0
    PanSprite 57, 64, 456, 11
    PanSprite 57, 96, 456, 11
    PanSprite 57, 128, 456, 11
    PanSprite 57, 160, 456, 11
    PanSprite 57, 192, 456, 11
    PanSprite 57, 224, 456, 11
    PanRepeat 19, 19
    .db $40 + 10 - 1
    PanSprite 32, 192, 246, 6
    PanSprite 18, 208, 247, 6
    PanSprite 131, 176, 220, 6
    PanSprite 131, 144, 204, 10
    PanSprite 83, 144, 228, 6
    PanSprite 115, 96, 216, 13
    PanSprite 115, 160, 203, 6
    PanSprite 83, 192, 202, 6
    PanSprite 67, 192, 200, 10
    PanSprite 67, 160, 198, 6
Pan26_Page11:
    .db $C7, $30
    PanRepeat 2, 0
    .db $40 + 2 - 1
    PanSprite 46, 96, 504, 10
    PanSprite 46, 128, 36, 9
    PanRepeat 3, 4
    .db $40 + 2 - 1
    PanSprite 47, 192, 38, 7
    PanSprite 46, 192, 45, 5
    PanRepeat 2, 9
    .db $40 + 1 - 1
    PanSprite 47, 144, 43, 0
    PanRepeat 36, 12
Pan26_Page12:
    .db $C8, $30
    .db $40 + 19 - 1
    PanSprite 49, 32, 40, 11
    PanSprite 49, 256, 40, 11
    PanSprite 46, 96, 482, 10
    PanSprite 46, 128, 466, 9
    PanSprite 46, 160, 480, 9
    PanSprite 47, 80, 468, 7
    PanSprite 47, 160, 476, 9
    PanSprite 47, 192, 478, 7
    PanSprite 46, 192, 313, 5
    PanSprite 47, 112, 259, 6
    PanSprite 47, 128, 240, 5
    PanSprite 47, 144, 266, 0
    PanSprite 47, 224, 225, 0
    PanSprite 57, 64, 474, 11
    PanSprite 57, 96, 474, 11
    PanSprite 57, 128, 474, 11
    PanSprite 57, 160, 474, 11
    PanSprite 57, 192, 474, 11
    PanSprite 57, 224, 474, 11
    PanRepeat 19, 19
    .db $40 + 10 - 1
    PanSprite 31, 192, 246, 6
    PanSprite 17, 208, 247, 6
    PanSprite 130, 176, 220, 6
    PanSprite 130, 144, 204, 10
    PanSprite 82, 144, 228, 6
    PanSprite 114, 96, 216, 13
    PanSprite 114, 160, 203, 6
    PanSprite 82, 192, 202, 6
    PanSprite 66, 192, 200, 10
    PanSprite 66, 160, 198, 6
Pan26_Page13:
    .db $C8, $2D
    PanRepeat 38, 0
    .db $40 + 7 - 1
    PanSprite 130, 160, 262, 10
    PanSprite 130, 96, 260, 10
    PanSprite 114, 176, 258, 6
    PanSprite 114, 112, 257, 6
    PanSprite 98, 192, 256, 6
    PanSprite 82, 160, 207, 6
    PanSprite 66, 208, 206, 6
Pan26_Page14:
    .db $C8, $2D
    PanRepeat 2, 0
    .db $40 + 2 - 1
    PanSprite 46, 96, 36, 10
    PanSprite 46, 128, 38, 9
    PanRepeat 3, 4
    .db $40 + 2 - 1
    PanSprite 47, 192, 504, 7
    PanSprite 46, 192, 43, 5
    PanRepeat 2, 9
    .db $40 + 1 - 1
    PanSprite 47, 144, 45, 0
    PanRepeat 33, 12
Pan26_Page15:
    .db $C9, $2C
    .db $40 + 18 - 1
    PanSprite 48, 32, 40, 11
    PanSprite 48, 256, 40, 11
    PanSprite 46, 96, 452, 10
    PanSprite 46, 128, 456, 9
    PanSprite 46, 160, 486, 9
    PanSprite 47, 80, 458, 7
    PanSprite 47, 144, 444, 7
    PanSprite 47, 176, 460, 7
    PanSprite 47, 208, 446, 7
    PanSprite 46, 192, 47, 5
    PanSprite 47, 112, 56, 6
    PanSprite 47, 128, 61, 5
    PanSprite 57, 64, 454, 11
    PanSprite 57, 96, 454, 11
    PanSprite 57, 128, 454, 11
    PanSprite 57, 160, 454, 11
    PanSprite 57, 192, 454, 11
    PanSprite 57, 224, 454, 11
    PanRepeat 19, 19
    .db $40 + 7 - 1
    PanSprite 129, 160, 262, 10
    PanSprite 129, 96, 260, 10
    PanSprite 113, 176, 258, 6
    PanSprite 113, 112, 257, 6
    PanSprite 97, 192, 256, 6
    PanSprite 81, 160, 207, 6
    PanSprite 65, 208, 206, 6
Pan26_Page16:
    .db $C9, $2E
    PanRepeat 37, 0
    .db $40 + 9 - 1
    PanSprite 30, 176, 319, 6
    PanSprite 129, 176, 318, 6
    PanSprite 129, 112, 316, 10
    PanSprite 113, 176, 271, 6
    PanSprite 113, 128, 270, 6
    PanSprite 97, 208, 284, 13
    PanSprite 81, 160, 268, 10
    PanSprite 81, 128, 265, 6
    PanSprite 65, 160, 264, 6
Pan26_Page17:
    .db $C9, $2E
    PanRepeat 2, 0
    .db $40 + 1 - 1
    PanSprite 46, 96, 504, 10
    PanRepeat 3, 3
    .db $40 + 4 - 1
    PanSprite 47, 144, 466, 7
    PanSprite 47, 176, 38, 7
    PanSprite 47, 208, 36, 7
    PanSprite 46, 192, 43, 5
    PanRepeat 36, 10
Pan26_Page18:
    .db $BA, $34
    .db $40 + 52 - 1
    PanSprite 63, 32, 40, 11
    PanSprite 63, 256, 40, 11
    PanSprite 46, 144, 490, 9
    PanSprite 47, 96, 482, 10
    PanSprite 47, 128, 474, 9
.ends

.bank 80 slot 0
.org $0400
.section "M23_03E400_19BB" force
M23_3E400:
    PanSprite 47, 160, 492, 9
    PanSprite 57, 80, 480, 7
    PanSprite 57, 144, 468, 7
    PanSprite 57, 176, 476, 7
    PanSprite 57, 208, 488, 7
    PanSprite 46, 128, 225, 3
    PanSprite 46, 176, 45, 5
    PanSprite 47, 80, 266, 0
    PanSprite 47, 192, 259, 5
    PanSprite 47, 208, 62, 0
    PanSprite 57, 112, 196, 4
    PanSprite 57, 128, 240, 5
    PanSprite 64, 64, 478, 11
    PanSprite 64, 96, 478, 11
    PanSprite 64, 128, 478, 11
    PanSprite 64, 160, 478, 11
    PanSprite 64, 192, 478, 11
    PanSprite 64, 224, 478, 11
    PanSprite 46, 96, 192, 8
    PanSprite 12, 208, 305, 15
    PanSprite 39, 192, 308, 12
    PanSprite 39, 176, 293, 5
    PanSprite 24, 192, 306, 4
    PanSprite 24, 176, 291, 5
    PanSprite 12, 192, 304, 4
    PanSprite 12, 176, 289, 4
    PanSprite 12, 160, 288, 12
    PanSprite 39, 160, 292, 5
    PanSprite 0, 128, 222, 3
    PanSprite 12, 128, 272, 14
    PanSprite 39, 128, 276, 9
    PanSprite 90, 192, 248, 17
    PanSprite 90, 160, 232, 17
    PanSprite 90, 144, 217, 15
    PanSprite 64, 128, 214, 10
    PanSprite 64, 144, 285, 12
    PanSprite 64, 112, 199, 6
    PanSprite 64, 160, 300, 14
    PanSprite 45, 176, 319, 6
    PanSprite 6, 176, 318, 6
    PanSprite 6, 112, 316, 10
    PanSprite 128, 176, 271, 6
    PanSprite 128, 128, 270, 6
    PanSprite 112, 208, 284, 13
    PanSprite 96, 160, 268, 10
    PanSprite 96, 128, 265, 6
    PanSprite 80, 160, 264, 6
Pan26_Page19:
    .db $BA, $37
    PanRepeat 11, 0
    .db $40 + 1 - 1
    PanSprite 46, 176, 43, 5
    PanRepeat 31, 12
    .db $40 + 12 - 1
    PanSprite 45, 176, 244, 10
    PanSprite 128, 192, 241, 13
    PanSprite 16, 144, 244, 6
    PanSprite 6, 144, 242, 6
    PanSprite 6, 128, 227, 6
    PanSprite 16, 128, 229, 6
    PanSprite 6, 112, 226, 6
    PanSprite 112, 144, 224, 6
    PanSprite 80, 176, 209, 13
    PanSprite 29, 144, 263, 6
    PanSprite 29, 112, 260, 13
    PanSprite 29, 96, 256, 13
Pan26_Page20:
    .db $BA, $37
    PanRepeat 2, 0
    .db $40 + 3 - 1
    PanSprite 46, 144, 446, 9
    PanSprite 47, 96, 444, 10
    PanSprite 47, 128, 452, 9
    PanRepeat 2, 5
    .db $40 + 3 - 1
    PanSprite 57, 144, 38, 7
    PanSprite 57, 176, 36, 7
    PanSprite 57, 208, 504, 7
    PanRepeat 1, 10
    .db $40 + 1 - 1
    PanSprite 46, 176, 47, 5
    PanRepeat 1, 12
    .db $40 + 1 - 1
    PanSprite 47, 192, 45, 5
    PanRepeat 41, 14
Pan26_Page21:
    .db $BB, $38
    .db $40 + 25 - 1
    PanSprite 62, 32, 40, 11
    PanSprite 62, 256, 40, 11
    PanSprite 46, 144, 498, 9
    PanSprite 47, 96, 454, 10
    PanSprite 47, 128, 466, 9
    PanSprite 47, 160, 456, 9
    PanSprite 57, 80, 496, 7
    PanSprite 57, 144, 458, 7
    PanSprite 57, 176, 494, 7
    PanSprite 57, 208, 486, 7
    PanSprite 46, 96, 449, 3
    PanSprite 46, 112, 463, 0
    PanSprite 46, 128, 61, 1
    PanSprite 46, 176, 451, 5
    PanSprite 47, 80, 56, 0
    PanSprite 47, 192, 313, 5
    PanSprite 47, 208, 470, 0
    PanSprite 57, 112, 464, 4
    PanSprite 57, 128, 315, 5
    PanSprite 64, 64, 460, 11
    PanSprite 64, 96, 460, 11
    PanSprite 64, 128, 460, 11
    PanSprite 64, 160, 460, 11
    PanSprite 64, 192, 460, 11
    PanSprite 64, 224, 460, 11
    PanRepeat 19, 24
    .db $40 + 12 - 1
    PanSprite 44, 176, 244, 10
    PanSprite 127, 192, 241, 13
    PanSprite 15, 144, 244, 6
    PanSprite 5, 144, 242, 6
    PanSprite 5, 128, 227, 6
    PanSprite 15, 128, 229, 6
    PanSprite 5, 112, 226, 6
    PanSprite 111, 144, 224, 6
    PanSprite 79, 176, 209, 13
    PanSprite 28, 144, 263, 6
    PanSprite 28, 112, 260, 13
    PanSprite 28, 96, 256, 13
Pan26_Page22:
    .db $BB, $36
    PanRepeat 44, 0
    .db $40 + 10 - 1
    PanSprite 44, 192, 246, 6
    PanSprite 28, 208, 247, 6
    PanSprite 5, 176, 220, 6
    PanSprite 5, 144, 204, 10
    PanSprite 95, 144, 228, 6
    PanSprite 127, 96, 216, 13
    PanSprite 127, 160, 203, 6
    PanSprite 95, 192, 202, 6
    PanSprite 79, 192, 200, 10
    PanSprite 79, 160, 198, 6
Pan26_Page23:
    .db $BB, $36
    PanRepeat 2, 0
    .db $40 + 3 - 1
    PanSprite 46, 144, 38, 9
    PanSprite 47, 96, 36, 10
    PanSprite 47, 128, 504, 9
    PanRepeat 2, 5
    .db $40 + 3 - 1
    PanSprite 57, 144, 452, 7
    PanSprite 57, 176, 444, 7
    PanSprite 57, 208, 446, 7
    PanRepeat 3, 10
    .db $40 + 1 - 1
    PanSprite 46, 176, 45, 5
    PanRepeat 1, 14
    .db $40 + 1 - 1
    PanSprite 47, 192, 43, 5
    PanRepeat 38, 16
Pan26_Page24:
    .db $BC, $35
    .db $40 + 11 - 1
    PanSprite 61, 32, 40, 11
    PanSprite 61, 256, 40, 11
    PanSprite 46, 112, 476, 7
    PanSprite 46, 144, 468, 9
    PanSprite 47, 96, 492, 10
    PanSprite 47, 128, 480, 9
    PanSprite 47, 160, 488, 9
    PanSprite 57, 80, 490, 7
    PanSprite 57, 144, 500, 7
    PanSprite 57, 176, 474, 7
    PanSprite 57, 208, 478, 7
    PanRepeat 1, 10
    .db $40 + 12 - 1
    PanSprite 46, 176, 62, 5
    PanSprite 47, 80, 196, 0
    PanSprite 47, 192, 225, 5
    PanSprite 47, 208, 240, 0
    PanSprite 57, 112, 259, 4
    PanSprite 57, 128, 47, 5
    PanSprite 64, 64, 482, 11
    PanSprite 64, 96, 482, 11
    PanSprite 64, 128, 482, 11
    PanSprite 64, 160, 482, 11
    PanSprite 64, 192, 482, 11
    PanSprite 64, 224, 482, 11
    PanRepeat 19, 25
    .db $40 + 10 - 1
    PanSprite 43, 192, 246, 6
    PanSprite 27, 208, 247, 6
    PanSprite 4, 176, 220, 6
    PanSprite 4, 144, 204, 10
    PanSprite 94, 144, 228, 6
    PanSprite 126, 96, 216, 13
    PanSprite 126, 160, 203, 6
    PanSprite 94, 192, 202, 6
    PanSprite 78, 192, 200, 10
    PanSprite 78, 160, 198, 6
Pan26_Page25:
    .db $BC, $32
    PanRepeat 43, 0
    .db $40 + 7 - 1
    PanSprite 4, 160, 262, 10
    PanSprite 4, 96, 260, 10
    PanSprite 126, 176, 258, 6
    PanSprite 126, 112, 257, 6
    PanSprite 110, 192, 256, 6
    PanSprite 94, 160, 207, 6
    PanSprite 78, 208, 206, 6
Pan26_Page26:
    .db $BC, $32
    PanRepeat 3, 0
    .db $40 + 3 - 1
    PanSprite 46, 144, 446, 9
    PanSprite 47, 96, 504, 10
    PanSprite 47, 128, 452, 9
    PanRepeat 2, 6
    .db $40 + 3 - 1
    PanSprite 57, 144, 38, 7
    PanSprite 57, 176, 36, 7
    PanSprite 57, 208, 444, 7
    PanRepeat 1, 11
    .db $40 + 1 - 1
    PanSprite 46, 176, 43, 5
    PanRepeat 1, 13
    .db $40 + 1 - 1
    PanSprite 47, 192, 45, 5
    PanRepeat 35, 15
Pan26_Page27:
    .db $BD, $32
    .db $40 + 11 - 1
    PanSprite 60, 32, 40, 11
    PanSprite 60, 256, 40, 11
    PanSprite 46, 112, 496, 7
    PanSprite 46, 144, 456, 9
    PanSprite 47, 96, 460, 10
    PanSprite 47, 128, 466, 9
    PanSprite 47, 160, 498, 9
    PanSprite 57, 80, 454, 7
    PanSprite 57, 144, 486, 7
    PanSprite 57, 176, 502, 7
    PanSprite 57, 208, 494, 7
    PanRepeat 1, 11
    .db $40 + 12 - 1
    PanSprite 46, 176, 56, 5
    PanSprite 47, 80, 451, 0
    PanSprite 47, 192, 313, 5
    PanSprite 47, 208, 266, 0
    PanSprite 57, 112, 315, 4
    PanSprite 57, 128, 61, 2
    PanSprite 64, 64, 458, 11
    PanSprite 64, 96, 458, 11
    PanSprite 64, 128, 458, 11
    PanSprite 64, 160, 458, 11
    PanSprite 64, 192, 458, 11
    PanSprite 64, 224, 458, 11
    PanRepeat 19, 24
    .db $40 + 7 - 1
    PanSprite 3, 160, 262, 10
    PanSprite 3, 96, 260, 10
    PanSprite 125, 176, 258, 6
    PanSprite 125, 112, 257, 6
    PanSprite 109, 192, 256, 6
    PanSprite 93, 160, 207, 6
    PanSprite 77, 208, 206, 6
Pan26_Page28:
    .db $BD, $34
    PanRepeat 43, 0
    .db $40 + 9 - 1
    PanSprite 42, 176, 319, 6
    PanSprite 3, 176, 318, 6
    PanSprite 3, 112, 316, 10
    PanSprite 125, 176, 271, 6
    PanSprite 125, 128, 270, 6
    PanSprite 109, 208, 284, 13
    PanSprite 93, 160, 268, 10
    PanSprite 93, 128, 265, 6
    PanSprite 77, 160, 264, 6
Pan26_Page29:
    .db $BD, $34
    PanRepeat 3, 0
    .db $40 + 3 - 1
    PanSprite 46, 144, 38, 9
    PanSprite 47, 96, 446, 10
    PanSprite 47, 128, 504, 9
    PanRepeat 2, 6
    .db $40 + 3 - 1
    PanSprite 57, 144, 444, 7
    PanSprite 57, 176, 452, 7
    PanSprite 57, 208, 36, 7
    PanRepeat 1, 11
    .db $40 + 1 - 1
    PanSprite 46, 176, 45, 5
    PanRepeat 1, 13
    .db $40 + 1 - 1
    PanSprite 47, 192, 43, 5
    PanRepeat 37, 15
Pan26_Page30:
    .db $BE, $35
    .db $40 + 10 - 1
    PanSprite 59, 32, 40, 11
    PanSprite 59, 256, 40, 11
    PanSprite 46, 144, 468, 9
    PanSprite 47, 96, 478, 10
    PanSprite 47, 128, 492, 9
    PanSprite 47, 160, 480, 9
    PanSprite 57, 80, 490, 7
    PanSprite 57, 144, 476, 7
    PanSprite 57, 176, 482, 7
    PanSprite 57, 208, 474, 7
    PanRepeat 1, 11
    .db $40 + 14 - 1
    PanSprite 46, 112, 47, 0
    PanSprite 46, 128, 225, 1
    PanSprite 46, 176, 240, 5
    PanSprite 47, 80, 196, 0
    PanSprite 47, 192, 463, 5
    PanSprite 47, 208, 62, 0
    PanSprite 57, 112, 259, 4
    PanSprite 57, 128, 464, 2
    PanSprite 64, 64, 488, 11
    PanSprite 64, 96, 488, 11
    PanSprite 64, 128, 488, 11
    PanSprite 64, 160, 488, 11
    PanSprite 64, 192, 488, 11
    PanSprite 64, 224, 488, 11
    PanRepeat 19, 24
    .db $40 + 9 - 1
    PanSprite 41, 176, 319, 6
    PanSprite 2, 176, 318, 6
    PanSprite 2, 112, 316, 10
    PanSprite 124, 176, 271, 6
    PanSprite 124, 128, 270, 6
    PanSprite 108, 208, 284, 13
    PanSprite 92, 160, 268, 10
    PanSprite 92, 128, 265, 6
    PanSprite 76, 160, 264, 6
Pan26_Page31:
    .db $BE, $38
    PanRepeat 44, 0
    .db $40 + 12 - 1
    PanSprite 41, 176, 244, 10
    PanSprite 124, 192, 241, 13
    PanSprite 14, 144, 244, 6
    PanSprite 2, 144, 242, 6
    PanSprite 2, 128, 227, 6
    PanSprite 14, 128, 229, 6
    PanSprite 2, 112, 226, 6
    PanSprite 108, 144, 224, 6
    PanSprite 76, 176, 209, 13
    PanSprite 26, 144, 263, 6
    PanSprite 26, 112, 260, 13
    PanSprite 26, 96, 256, 13
Pan26_Page32:
    .db $BE, $38
    PanRepeat 2, 0
    .db $40 + 2 - 1
    PanSprite 46, 144, 444, 9
    PanSprite 47, 96, 446, 10
    PanRepeat 3, 4
    .db $40 + 3 - 1
    PanSprite 57, 144, 36, 7
    PanSprite 57, 176, 504, 7
    PanSprite 57, 208, 38, 7
    PanRepeat 3, 10
    .db $40 + 1 - 1
    PanSprite 46, 176, 43, 5
    PanRepeat 1, 14
    .db $40 + 1 - 1
    PanSprite 47, 192, 45, 5
    PanRepeat 40, 16
Pan26_Page33:
    .db $BF, $38
    .db $40 + 12 - 1
    PanSprite 58, 32, 40, 11
    PanSprite 58, 256, 40, 11
    PanSprite 46, 144, 496, 9
    PanSprite 46, 176, 456, 9
    PanSprite 47, 96, 466, 10
    PanSprite 47, 128, 486, 9
    PanSprite 47, 160, 458, 9
    PanSprite 47, 208, 498, 7
    PanSprite 57, 80, 500, 7
    PanSprite 57, 144, 460, 7
    PanSprite 57, 176, 454, 7
    PanSprite 57, 208, 452, 7
    PanRepeat 1, 10
    .db $40 + 12 - 1
    PanSprite 46, 112, 56, 0
    PanSprite 46, 128, 313, 4
    PanSprite 47, 80, 61, 0
    PanSprite 47, 192, 451, 5
    PanSprite 57, 112, 266, 4
    PanSprite 57, 128, 315, 2
    PanSprite 64, 64, 494, 11
    PanSprite 64, 96, 494, 11
    PanSprite 64, 128, 494, 11
    PanSprite 64, 160, 494, 11
    PanSprite 64, 192, 494, 11
    PanSprite 64, 224, 494, 11
    PanRepeat 1, 25
    .db $40 + 1 - 1
    PanSprite 39, 192, 308, 5
    PanRepeat 17, 27
    .db $40 + 12 - 1
    PanSprite 40, 176, 244, 10
    PanSprite 123, 192, 241, 13
    PanSprite 13, 144, 244, 6
    PanSprite 1, 144, 242, 6
    PanSprite 1, 128, 227, 6
    PanSprite 13, 128, 229, 6
    PanSprite 1, 112, 226, 6
    PanSprite 107, 144, 224, 6
    PanSprite 75, 176, 209, 13
    PanSprite 25, 144, 263, 6
    PanSprite 25, 112, 260, 13
    PanSprite 25, 96, 256, 13
Pan26_Page34:
    .db $BF, $36
    PanRepeat 44, 0
    .db $40 + 10 - 1
    PanSprite 40, 192, 246, 6
    PanSprite 25, 208, 247, 6
    PanSprite 1, 176, 220, 6
    PanSprite 1, 144, 204, 10
    PanSprite 91, 144, 228, 6
    PanSprite 123, 96, 216, 13
    PanSprite 123, 160, 203, 6
    PanSprite 91, 192, 202, 6
    PanSprite 75, 192, 200, 10
    PanSprite 75, 160, 198, 6
Pan26_Page35:
    .db $BF, $36
    PanRepeat 2, 0
    .db $40 + 3 - 1
    PanSprite 46, 144, 36, 9
    PanSprite 46, 176, 504, 9
    PanSprite 47, 96, 468, 10
    PanRepeat 4, 5
    .db $40 + 3 - 1
    PanSprite 57, 144, 446, 7
    PanSprite 57, 176, 38, 7
    PanSprite 57, 208, 444, 7
    PanRepeat 4, 12
    .db $40 + 1 - 1
    PanSprite 47, 192, 43, 5
    PanRepeat 37, 17
Pan26_Page36:
    .db $C0, $2D
    .db $40 + 13 - 1
    PanSprite 57, 32, 40, 11
    PanSprite 57, 256, 40, 11
    PanSprite 46, 144, 488, 9
    PanSprite 46, 176, 478, 9
    PanSprite 47, 96, 480, 10
    PanSprite 47, 128, 492, 9
    PanSprite 47, 160, 474, 9
    PanSprite 47, 208, 390, 7
    PanSprite 57, 80, 490, 7
    PanSprite 57, 112, 476, 7
    PanSprite 57, 144, 502, 7
    PanSprite 57, 176, 506, 7
    PanSprite 57, 208, 482, 7
    PanRepeat 1, 12
    .db $40 + 4 - 1
    PanSprite 46, 112, 196, 0
    PanSprite 46, 128, 62, 4
    PanSprite 47, 80, 47, 0
    PanSprite 47, 192, 45, 5
    PanRepeat 15, 25
    PanRepeat 1, 41
    PanRepeat 1, 43
    .db $40 + 10 - 1
    PanSprite 39, 192, 246, 6
    PanSprite 24, 208, 247, 6
    PanSprite 0, 176, 220, 6
    PanSprite 0, 144, 204, 10
    PanSprite 90, 144, 228, 6
    PanSprite 122, 96, 216, 13
    PanSprite 122, 160, 203, 6
    PanSprite 90, 192, 202, 6
    PanSprite 74, 192, 200, 10
    PanSprite 74, 160, 198, 6
Pan26_Page37:
    .db $C0, $2A
    PanRepeat 35, 0
    .db $40 + 7 - 1
    PanSprite 0, 160, 262, 10
    PanSprite 0, 96, 260, 10
    PanSprite 122, 176, 258, 6
    PanSprite 122, 112, 257, 6
    PanSprite 106, 192, 256, 6
    PanSprite 90, 160, 207, 6
    PanSprite 74, 208, 206, 6
Pan26_Page38:
    .db $C0, $2A
    PanRepeat 2, 0
    .db $40 + 4 - 1
    PanSprite 46, 144, 444, 9
    PanSprite 46, 176, 454, 9
    PanSprite 47, 96, 504, 10
    PanSprite 47, 128, 38, 9
    PanRepeat 4, 6
    .db $40 + 3 - 1
    PanSprite 57, 144, 36, 7
    PanSprite 57, 176, 452, 7
    PanSprite 57, 208, 446, 7
    PanRepeat 4, 13
    .db $40 + 1 - 1
    PanSprite 47, 192, 43, 5
    PanRepeat 24, 18
Pan26_Page39:
    .db $C1, $2A
    .db $40 + 13 - 1
    PanSprite 56, 32, 40, 11
    PanSprite 56, 256, 40, 11
    PanSprite 46, 144, 458, 9
    PanSprite 46, 176, 496, 9
    PanSprite 47, 96, 466, 10
    PanSprite 47, 128, 460, 9
    PanSprite 47, 160, 468, 9
    PanSprite 47, 208, 486, 7
    PanSprite 57, 80, 392, 7
    PanSprite 57, 112, 500, 7
    PanSprite 57, 144, 456, 7
    PanSprite 57, 176, 494, 7
    PanSprite 57, 208, 498, 7
    PanRepeat 1, 13
    .db $40 + 4 - 1
    PanSprite 46, 112, 61, 0
    PanSprite 46, 128, 240, 4
    PanSprite 47, 80, 225, 0
    PanSprite 47, 192, 56, 5
    PanRepeat 17, 18
    .db $40 + 7 - 1
    PanSprite 137, 160, 262, 10
    PanSprite 137, 96, 260, 10
    PanSprite 121, 176, 258, 6
    PanSprite 121, 112, 257, 6
    PanSprite 105, 192, 256, 6
    PanSprite 89, 160, 207, 6
    PanSprite 73, 208, 206, 6
Pan26_Page40:
    .db $C1, $2C
    PanRepeat 35, 0
    .db $40 + 9 - 1
    PanSprite 38, 176, 319, 6
    PanSprite 137, 176, 318, 6
    PanSprite 137, 112, 316, 10
    PanSprite 121, 176, 271, 6
    PanSprite 121, 128, 270, 6
    PanSprite 105, 208, 284, 13
    PanSprite 89, 160, 268, 10
    PanSprite 89, 128, 265, 6
    PanSprite 73, 160, 264, 6
Pan26_Page41:
    .db $C1, $2C
    PanRepeat 2, 0
    .db $40 + 4 - 1
    PanSprite 46, 144, 38, 9
    PanSprite 46, 176, 446, 9
    PanSprite 47, 96, 452, 10
    PanSprite 47, 128, 36, 9
    PanRepeat 4, 6
    .db $40 + 3 - 1
    PanSprite 57, 144, 504, 7
    PanSprite 57, 176, 444, 7
    PanSprite 57, 208, 454, 7
    PanRepeat 4, 13
    .db $40 + 1 - 1
    PanSprite 47, 192, 43, 5
    PanRepeat 26, 18
Pan26_Page42:
    .db $C2, $2C
    .db $40 + 12 - 1
    PanSprite 55, 32, 40, 11
    PanSprite 55, 256, 40, 11
    PanSprite 46, 144, 474, 9
    PanSprite 46, 176, 478, 9
    PanSprite 47, 96, 506, 10
    PanSprite 47, 128, 490, 9
    PanSprite 47, 160, 488, 9
    PanSprite 47, 208, 482, 7
    PanSprite 57, 80, 502, 7
    PanSprite 57, 112, 476, 7
    PanSprite 57, 144, 492, 7
    PanSprite 57, 176, 480, 7
    PanRepeat 1, 13
    .db $40 + 5 - 1
    PanSprite 46, 112, 45, 0
    PanSprite 46, 128, 196, 4
    PanSprite 47, 80, 62, 0
    PanSprite 47, 192, 47, 5
    PanSprite 57, 208, 259, 0
    PanRepeat 17, 18
    .db $40 + 9 - 1
    PanSprite 37, 176, 319, 6
    PanSprite 136, 176, 318, 6
    PanSprite 136, 112, 316, 10
    PanSprite 120, 176, 271, 6
    PanSprite 120, 128, 270, 6
    PanSprite 104, 208, 284, 13
    PanSprite 88, 160, 268, 10
    PanSprite 88, 128, 265, 6
    PanSprite 72, 160, 264, 6
Pan26_Page43:
    .db $C2, $2F
    PanRepeat 35, 0
    .db $40 + 12 - 1
    PanSprite 37, 176, 244, 10
    PanSprite 120, 192, 241, 13
    PanSprite 11, 144, 244, 6
    PanSprite 136, 144, 242, 6
    PanSprite 136, 128, 227, 6
    PanSprite 11, 128, 229, 6
    PanSprite 136, 112, 226, 6
    PanSprite 104, 144, 224, 6
    PanSprite 72, 176, 209, 13
    PanSprite 23, 144, 263, 6
    PanSprite 23, 112, 260, 13
    PanSprite 23, 96, 256, 13
Pan26_Page44:
    .db $C2, $2F
    PanRepeat 2, 0
    .db $40 + 4 - 1
    PanSprite 46, 144, 444, 9
    PanSprite 46, 176, 38, 9
    PanSprite 47, 96, 446, 10
    PanSprite 47, 128, 454, 9
    PanRepeat 2, 6
    .db $40 + 1 - 1
    PanSprite 57, 80, 36, 7
    PanRepeat 1, 9
    .db $40 + 2 - 1
    PanSprite 57, 144, 504, 7
    PanSprite 57, 176, 452, 7
    PanRepeat 4, 12
    .db $40 + 2 - 1
    PanSprite 47, 192, 43, 5
    PanSprite 57, 208, 56, 0
    PanRepeat 29, 18
Pan26_Page45:
    .db $C3, $2F
    .db $40 + 12 - 1
    PanSprite 54, 32, 40, 11
    PanSprite 54, 256, 40, 11
    PanSprite 46, 144, 494, 9
    PanSprite 46, 176, 498, 9
    PanSprite 47, 96, 486, 10
    PanSprite 47, 128, 500, 9
    PanSprite 47, 160, 468, 9
    PanSprite 47, 208, 496, 7
    PanSprite 57, 80, 466, 7
    PanSprite 57, 112, 460, 7
    PanSprite 57, 144, 458, 7
    PanSprite 57, 176, 456, 7
    PanRepeat 1, 12
    .db $40 + 5 - 1
    PanSprite 46, 112, 61, 0
    PanSprite 46, 128, 266, 1
    PanSprite 47, 80, 225, 0
    PanSprite 47, 192, 313, 5
    PanSprite 57, 208, 240, 0
    PanRepeat 17, 18
    .db $40 + 12 - 1
    PanSprite 36, 176, 244, 10
    PanSprite 119, 192, 241, 13
    PanSprite 10, 144, 244, 6
    PanSprite 135, 144, 242, 6
    PanSprite 135, 128, 227, 6
    PanSprite 10, 128, 229, 6
    PanSprite 135, 112, 226, 6
    PanSprite 103, 144, 224, 6
    PanSprite 71, 176, 209, 13
    PanSprite 22, 144, 263, 6
    PanSprite 22, 112, 260, 13
    PanSprite 22, 96, 256, 13
Pan26_Page46:
    .db $C3, $2D
    PanRepeat 35, 0
    .db $40 + 10 - 1
    PanSprite 36, 192, 246, 6
    PanSprite 22, 208, 247, 6
    PanSprite 135, 176, 220, 6
    PanSprite 135, 144, 204, 10
    PanSprite 87, 144, 228, 6
    PanSprite 119, 96, 216, 13
    PanSprite 119, 160, 203, 6
    PanSprite 87, 192, 202, 6
    PanSprite 71, 192, 200, 10
    PanSprite 71, 160, 198, 6
Pan26_Page47:
    .db $C3, $2D
    PanRepeat 2, 0
    .db $40 + 1 - 1
    PanSprite 46, 144, 38, 9
    PanRepeat 1, 3
    .db $40 + 2 - 1
    PanSprite 47, 96, 504, 10
    PanSprite 47, 128, 452, 9
    PanRepeat 2, 6
    .db $40 + 1 - 1
    PanSprite 57, 80, 444, 7
    PanRepeat 1, 9
    .db $40 + 2 - 1
    PanSprite 57, 144, 36, 7
    PanSprite 57, 176, 446, 7
    PanRepeat 4, 12
    .db $40 + 2 - 1
    PanSprite 47, 192, 45, 5
    PanSprite 57, 208, 43, 0
    PanRepeat 27, 18
Pan26_Page48:
    .db $C4, $2C
    .db $40 + 13 - 1
    PanSprite 53, 32, 40, 11
    PanSprite 53, 256, 40, 11
    PanSprite 46, 112, 474, 7
    PanSprite 46, 144, 488, 9
    PanSprite 46, 176, 506, 9
    PanSprite 47, 96, 492, 10
    PanSprite 47, 128, 476, 9
    PanSprite 47, 176, 478, 9
    PanSprite 47, 208, 480, 7
    PanSprite 57, 80, 502, 7
    PanSprite 57, 112, 490, 7
    PanSprite 57, 144, 482, 7
    PanSprite 57, 176, 454, 7
    PanRepeat 1, 12
    .db $40 + 3 - 1
    PanSprite 47, 80, 56, 0
    PanSprite 47, 160, 47, 0
    PanSprite 57, 208, 62, 0
    PanRepeat 17, 18
    .db $40 + 10 - 1
    PanSprite 35, 192, 246, 6
    PanSprite 21, 208, 247, 6
    PanSprite 134, 176, 220, 6
    PanSprite 134, 144, 204, 10
    PanSprite 86, 144, 228, 6
    PanSprite 118, 96, 216, 13
    PanSprite 118, 160, 203, 6
    PanSprite 86, 192, 202, 6
    PanSprite 70, 192, 200, 10
    PanSprite 70, 160, 198, 6
Pan26_Page49:
    .db $C4, $29
    PanRepeat 34, 0
    .db $40 + 7 - 1
    PanSprite 134, 160, 262, 10
    PanSprite 134, 96, 260, 10
    PanSprite 118, 176, 258, 6
    PanSprite 118, 112, 257, 6
    PanSprite 102, 192, 256, 6
    PanSprite 86, 160, 207, 6
    PanSprite 70, 208, 206, 6
Pan26_Page50:
    .db $C4, $29
    PanRepeat 3, 0
    .db $40 + 1 - 1
    PanSprite 46, 144, 444, 9
    PanRepeat 1, 4
    .db $40 + 3 - 1
    PanSprite 47, 96, 38, 10
    PanSprite 47, 128, 446, 9
    PanSprite 47, 176, 36, 9
    PanRepeat 1, 8
    .db $40 + 1 - 1
    PanSprite 57, 80, 452, 7
    PanRepeat 1, 10
    .db $40 + 2 - 1
    PanSprite 57, 144, 456, 7
    PanSprite 57, 176, 504, 7
    PanRepeat 3, 13
    .db $40 + 1 - 1
    PanSprite 57, 208, 43, 0
    PanRepeat 24, 17
Pan26_Page51:
    .db $C5, $29
    .db $40 + 13 - 1
    PanSprite 52, 32, 40, 11
    PanSprite 52, 256, 40, 11
    PanSprite 46, 112, 486, 7
    PanSprite 46, 144, 496, 9
    PanSprite 46, 176, 500, 9
    PanSprite 47, 96, 392, 10
    PanSprite 47, 128, 466, 9
    PanSprite 47, 176, 494, 9
    PanSprite 47, 208, 390, 7
    PanSprite 57, 80, 468, 7
    PanSprite 57, 112, 458, 7
    PanSprite 57, 144, 498, 7
    PanSprite 57, 176, 460, 7
    PanRepeat 1, 13
    .db $40 + 3 - 1
    PanSprite 47, 80, 45, 0
    PanSprite 47, 160, 61, 0
    PanSprite 57, 208, 196, 0
    PanRepeat 17, 17
    .db $40 + 7 - 1
    PanSprite 133, 160, 262, 10
    PanSprite 133, 96, 260, 10
    PanSprite 117, 176, 258, 6
    PanSprite 117, 112, 257, 6
    PanSprite 101, 192, 256, 6
    PanSprite 85, 160, 207, 6
    PanSprite 69, 208, 206, 6
Pan26_Page52:
    .db $C5, $2B
    PanRepeat 34, 0
    .db $40 + 9 - 1
    PanSprite 34, 176, 319, 6
    PanSprite 133, 176, 318, 6
    PanSprite 133, 112, 316, 10
    PanSprite 117, 176, 271, 6
    PanSprite 117, 128, 270, 6
    PanSprite 101, 208, 284, 13
    PanSprite 85, 160, 268, 10
    PanSprite 85, 128, 265, 6
    PanSprite 69, 160, 264, 6
Pan26_Page53:
    .db $C5, $2B
    PanRepeat 3, 0
    .db $40 + 1 - 1
    PanSprite 46, 144, 444, 9
    PanRepeat 1, 4
    .db $40 + 3 - 1
    PanSprite 47, 96, 504, 10
    PanSprite 47, 128, 454, 9
    PanSprite 47, 176, 36, 9
    PanRepeat 1, 8
    .db $40 + 1 - 1
    PanSprite 57, 80, 446, 7
    PanRepeat 1, 10
    .db $40 + 2 - 1
    PanSprite 57, 144, 452, 7
    PanSprite 57, 176, 38, 7
    PanRepeat 3, 13
    .db $40 + 1 - 1
    PanSprite 57, 208, 43, 0
    PanRepeat 26, 17
Pan26_Page54:
    .db $C6, $31
    .db $40 + 8 - 1
    PanSprite 51, 32, 40, 11
    PanSprite 51, 256, 40, 11
    PanSprite 46, 144, 488, 9
    PanSprite 46, 176, 474, 9
    PanSprite 47, 96, 476, 10
    PanSprite 47, 128, 456, 9
    PanSprite 47, 176, 482, 9
    PanSprite 47, 208, 480, 7
    PanRepeat 1, 13
    .db $40 + 10 - 1
    PanSprite 46, 112, 62, 0
    PanSprite 46, 128, 47, 4
    PanSprite 47, 80, 56, 0
    PanSprite 47, 160, 225, 0
    PanSprite 57, 64, 478, 11
    PanSprite 57, 96, 478, 11
    PanSprite 57, 128, 478, 11
    PanSprite 57, 160, 478, 11
    PanSprite 57, 192, 478, 11
    PanSprite 57, 224, 478, 11
    PanRepeat 15, 17
    .db $40 + 2 - 1
    PanSprite 57, 128, 282, 5
    PanSprite 57, 144, 283, 5
    PanRepeat 1, 32
    .db $40 + 2 - 1
    PanSprite 57, 192, 314, 5
    PanSprite 57, 160, 298, 9
    PanRepeat 1, 33
    .db $40 + 9 - 1
    PanSprite 33, 176, 319, 6
    PanSprite 132, 176, 318, 6
    PanSprite 132, 112, 316, 10
    PanSprite 116, 176, 271, 6
    PanSprite 116, 128, 270, 6
    PanSprite 100, 208, 284, 13
    PanSprite 84, 160, 268, 10
    PanSprite 84, 128, 265, 6
    PanSprite 68, 160, 264, 6
Pan26_Page55:
    .db $C6, $34
    PanRepeat 2, 0
    .db $40 + 1 - 1
    PanSprite 46, 144, 444, 9
    PanRepeat 1, 3
    .db $40 + 3 - 1
    PanSprite 47, 96, 36, 10
    PanSprite 47, 128, 38, 9
    PanSprite 47, 176, 504, 9
    PanRepeat 33, 7
    .db $40 + 12 - 1
    PanSprite 33, 176, 244, 10
    PanSprite 116, 192, 241, 13
    PanSprite 8, 144, 244, 6
    PanSprite 132, 144, 242, 6
    PanSprite 132, 128, 227, 6
    PanSprite 8, 128, 229, 6
    PanSprite 132, 112, 226, 6
    PanSprite 100, 144, 224, 6
    PanSprite 68, 176, 209, 13
    PanSprite 19, 144, 263, 6
    PanSprite 19, 112, 260, 13
    PanSprite 19, 96, 256, 13
Pan26_Page56:
    .db $C7, $35
    .db $40 + 7 - 1
    PanSprite 50, 32, 40, 11
    PanSprite 50, 256, 40, 11
    PanSprite 46, 144, 458, 9
    PanSprite 46, 176, 466, 9
    PanSprite 47, 96, 454, 10
    PanSprite 47, 128, 452, 9
    PanSprite 47, 192, 460, 7
    PanRepeat 1, 8
    .db $40 + 12 - 1
    PanSprite 46, 112, 259, 0
    PanSprite 46, 128, 61, 4
    PanSprite 47, 80, 196, 0
    PanSprite 47, 160, 240, 0
    PanSprite 47, 176, 43, 5
    PanSprite 47, 224, 45, 0
    PanSprite 57, 64, 446, 11
    PanSprite 57, 96, 446, 11
    PanSprite 57, 128, 446, 11
    PanSprite 57, 160, 446, 11
    PanSprite 57, 192, 446, 11
    PanSprite 57, 224, 446, 11
    PanRepeat 21, 19
    .db $40 + 12 - 1
    PanSprite 32, 176, 244, 10
    PanSprite 115, 192, 241, 13
    PanSprite 7, 144, 244, 6
    PanSprite 131, 144, 242, 6
    PanSprite 131, 128, 227, 6
    PanSprite 7, 128, 229, 6
    PanSprite 131, 112, 226, 6
    PanSprite 99, 144, 224, 6
    PanSprite 67, 176, 209, 13
    PanSprite 18, 144, 263, 6
    PanSprite 18, 112, 260, 13
    PanSprite 18, 96, 256, 13
Pan26_Counts:
    .db $4C, $03
Pan26_Destinations:
    .dw $0900, $0940, $0980, $09C0, $0AC0, $0B40, $0BC0, $0E00
    .dw $0F40, $0F80, $3100, $3840, $7E00, $7E40, $3C00, $40C0
    .dw $4280, $4E40, $4EC0, $6180, $61C0, $6200, $6240, $6F00
    .dw $6F40, $6F80, $6FC0, $7040, $70C0, $7100, $7140, $7180
    .dw $71C0, $7200, $7240, $7280, $72C0, $7300, $7340, $73C0
    .dw $7400, $7480, $74C0, $7500, $7540, $7580, $7680, $76C0
    .dw $7700, $7740, $7780, $77C0, $7800, $7840, $7880, $78C0
    .dw $7980, $79C0, $7A00, $7A40, $7A80, $7AC0, $7B00, $7B40
    .dw $7B80, $7BC0, $7C00, $7C40, $7C80, $7CC0, $7D00, $7D40
    .dw $7D80, $7DC0, $7E80, $7EC0
Pan26_Colors:
    .db $00, $01, $F1
Pan26_OriginField:
    .dw $0EF1
Pan26_Commands:
    ; Field 3825
    .db $00, $10
    .db $00
    ; Field 3826
    .db $01, $0C
    PanUpload 33, 221, 7, 227, 2
    PanUpload 34, 312, 8, 227, 2
    PanUpload 35, 0, 3, 211, 2
    PanUpload 36, 7, 4, 211, 2
    PanUpload 37, 159, 8, 195, 2
    PanUpload 38, 246, 9, 195, 2
    PanUpload 4, 110, 10, 195, 2
    PanUpload 5, 217, 6, 211, 2
    PanUpload 6, 175, 5, 211, 2
    PanUpload 7, 235, 11, 227, 2
    PanUpload 8, 0, 12, 211, 2
    PanUpload 9, 56, 7, 211, 2
    ; Field 3830
    .db $05, $2E
    PanUpload 0, 312, 9, 227, 2
    PanUpload 1, 195, 10, 227, 2
    PanUpload 2, 139, 6, 195, 2
    PanUpload 3, 206, 7, 195, 2
    PanUpload 12, 78, 10, 211, 2
    PanUpload 13, 5, 11, 211, 2
    PanUpload 23, 0, 3, 227, 2
    PanUpload 24, 312, 4, 227, 2
    PanUpload 25, 123, 0, 184, 0
    PanUpload 26, 147, 5, 195, 2
    PanUpload 29, 117, 8, 211, 2
    PanUpload 30, 268, 9, 211, 2
    PanUpload 31, 312, 5, 227, 2
    PanUpload 32, 303, 6, 227, 2
    .db $00
    ; Field 3844
    .db $13, $3D
    PanUpload 14, 102, 10, 195, 2
    PanUpload 68, 0, 3, 228, 2
    PanUpload 69, 311, 4, 228, 2
    PanUpload 70, 159, 8, 196, 2
    PanUpload 71, 246, 9, 196, 2
    PanUpload 72, 123, 0, 184, 0
    PanUpload 73, 147, 5, 196, 2
    PanUpload 15, 57, 7, 212, 2
    PanUpload 16, 0, 12, 212, 2
    PanUpload 17, 176, 5, 212, 2
    PanUpload 18, 218, 6, 212, 2
    PanUpload 27, 234, 11, 228, 2
    PanUpload 28, 110, 10, 196, 2
    .db $01
    .db $01
    ; Field 3845
    .db $14, $3E
    PanUpload 41, 312, 9, 227, 2
    PanUpload 42, 198, 10, 227, 2
    PanUpload 43, 312, 5, 227, 2
    PanUpload 44, 307, 6, 227, 2
    PanUpload 46, 131, 0, 184, 0
    PanUpload 47, 147, 5, 195, 2
    PanUpload 48, 190, 7, 227, 2
    PanUpload 49, 312, 8, 227, 2
    PanUpload 50, 139, 6, 195, 2
    PanUpload 51, 213, 7, 195, 2
    PanUpload 52, 78, 10, 211, 2
    PanUpload 53, 6, 11, 211, 2
    PanUpload 10, 232, 11, 227, 2
    PanUpload 11, 41, 7, 211, 2
    .db $02
    .db $02
    ; Field 3846
    .db $15, $3E
    PanUpload 54, 311, 5, 228, 2
    PanUpload 55, 302, 6, 228, 2
    PanUpload 56, 220, 7, 228, 2
    PanUpload 57, 311, 8, 228, 2
    PanUpload 58, 0, 3, 212, 2
    PanUpload 59, 13, 4, 212, 2
    PanUpload 60, 139, 6, 196, 2
    PanUpload 61, 206, 7, 196, 2
    PanUpload 62, 118, 8, 212, 2
    PanUpload 63, 269, 9, 212, 2
    PanUpload 64, 79, 10, 212, 2
    PanUpload 65, 11, 11, 212, 2
    PanUpload 66, 311, 9, 228, 2
    PanUpload 67, 194, 10, 228, 2
    .db $03
    .db $03
    ; Field 3848
    .db $17, $10
    .db $04
    ; Field 3854
    .db $1D, $2B
    PanUpload 46, 310, 4, 229, 2
    PanUpload 47, 193, 10, 229, 2
    PanUpload 48, 0, 3, 213, 2
    PanUpload 49, 15, 4, 213, 2
    PanUpload 50, 119, 8, 213, 2
    PanUpload 51, 270, 9, 213, 2
    PanUpload 8, 177, 5, 213, 2
    PanUpload 9, 222, 6, 213, 2
    PanUpload 10, 58, 7, 213, 2
    PanUpload 11, 233, 11, 229, 2
    PanUpload 14, 0, 12, 213, 2
    .db $04
    ; Field 3855
    .db $1E, $3E
    PanUpload 0, 189, 7, 228, 2
    PanUpload 1, 311, 8, 228, 2
    PanUpload 2, 311, 5, 228, 2
    PanUpload 3, 306, 6, 228, 2
    PanUpload 12, 131, 0, 184, 0
    PanUpload 13, 147, 5, 196, 2
    PanUpload 23, 79, 10, 212, 2
    PanUpload 24, 12, 11, 212, 2
    PanUpload 25, 311, 9, 228, 2
    PanUpload 26, 197, 10, 228, 2
    PanUpload 4, 231, 11, 228, 2
    PanUpload 5, 102, 10, 196, 2
    PanUpload 6, 42, 7, 212, 2
    PanUpload 7, 110, 10, 197, 2
    .db $05
    .db $05
    ; Field 3856
    .db $1F, $3E
    PanUpload 29, 159, 8, 197, 2
    PanUpload 30, 246, 9, 197, 2
    PanUpload 31, 123, 0, 184, 0
    PanUpload 32, 147, 5, 197, 2
    PanUpload 33, 81, 10, 213, 2
    PanUpload 34, 14, 11, 213, 2
    PanUpload 35, 139, 6, 197, 2
    PanUpload 36, 206, 7, 197, 2
    PanUpload 37, 219, 7, 229, 2
    PanUpload 38, 310, 4, 229, 2
    PanUpload 41, 0, 3, 229, 2
    PanUpload 42, 310, 4, 229, 2
    PanUpload 43, 310, 4, 229, 2
    PanUpload 44, 301, 6, 229, 2
    .db $06
    .db $06
    ; Field 3857
    .db $20, $10
    .db $07
    ; Field 3863
    .db $26, $04
    PanUpload 16, 223, 6, 214, 2
    PanUpload 17, 178, 5, 214, 2
    PanUpload 18, 0, 12, 214, 2
    PanUpload 27, 110, 10, 198, 2
    ; Field 3864
    .db $27, $2E
    PanUpload 0, 310, 4, 229, 2
    PanUpload 1, 196, 10, 229, 2
    PanUpload 2, 188, 7, 229, 2
    PanUpload 3, 310, 4, 229, 2
    PanUpload 12, 131, 0, 184, 0
    PanUpload 13, 147, 5, 197, 2
    PanUpload 23, 80, 10, 213, 2
    PanUpload 24, 12, 11, 213, 2
    PanUpload 25, 310, 4, 229, 2
    PanUpload 26, 305, 6, 229, 2
    PanUpload 4, 43, 7, 213, 2
    PanUpload 5, 230, 11, 229, 2
    PanUpload 6, 102, 10, 197, 2
    PanUpload 15, 59, 7, 214, 2
    .db $07
    ; Field 3865
    .db $28, $3E
    PanUpload 52, 0, 3, 214, 2
    PanUpload 53, 17, 4, 214, 2
    PanUpload 54, 309, 0, 184, 0
    PanUpload 55, 309, 0, 184, 0
    PanUpload 56, 82, 10, 214, 2
    PanUpload 57, 14, 11, 214, 2
    PanUpload 58, 123, 0, 184, 0
    PanUpload 59, 147, 5, 198, 2
    PanUpload 60, 139, 6, 198, 2
    PanUpload 61, 206, 7, 198, 2
    PanUpload 62, 159, 8, 198, 2
    PanUpload 63, 246, 9, 198, 2
    PanUpload 64, 120, 8, 214, 2
    PanUpload 65, 271, 9, 214, 2
    .db $08
    .db $08
    ; Field 3866
    .db $29, $10
    .db $09
    ; Field 3873
    .db $30, $2D
    PanUpload 0, 131, 0, 184, 0
    PanUpload 1, 147, 5, 198, 2
    PanUpload 2, 83, 10, 214, 2
    PanUpload 3, 16, 11, 214, 2
    PanUpload 12, 139, 6, 198, 2
    PanUpload 13, 213, 7, 198, 2
    PanUpload 4, 44, 7, 214, 2
    PanUpload 5, 102, 10, 198, 2
    PanUpload 6, 224, 6, 215, 2
    PanUpload 7, 0, 12, 215, 2
    PanUpload 8, 60, 7, 215, 2
    PanUpload 9, 110, 10, 199, 2
    PanUpload 10, 179, 5, 215, 2
    .db $09
    ; Field 3874
    .db $31, $3E
    PanUpload 23, 121, 8, 215, 2
    PanUpload 24, 272, 9, 215, 2
    PanUpload 25, 139, 6, 199, 2
    PanUpload 26, 206, 7, 199, 2
    PanUpload 29, 123, 0, 184, 0
    PanUpload 30, 147, 5, 199, 2
    PanUpload 31, 159, 8, 199, 2
    PanUpload 32, 246, 9, 199, 2
    PanUpload 33, 308, 0, 184, 0
    PanUpload 34, 308, 0, 184, 0
    PanUpload 35, 84, 10, 215, 2
    PanUpload 36, 18, 11, 215, 2
    PanUpload 37, 0, 3, 215, 2
    PanUpload 38, 20, 4, 215, 2
    .db $0A
    .db $0A
    ; Field 3875
    .db $32, $10
    .db $0B
    ; Field 3882
    .db $39, $2D
    PanUpload 0, 139, 6, 199, 2
    PanUpload 1, 213, 7, 199, 2
    PanUpload 2, 85, 10, 215, 2
    PanUpload 3, 19, 11, 215, 2
    PanUpload 12, 131, 0, 184, 0
    PanUpload 13, 147, 5, 199, 2
    PanUpload 4, 45, 7, 215, 2
    PanUpload 5, 102, 10, 199, 2
    PanUpload 11, 0, 12, 216, 2
    PanUpload 14, 225, 6, 216, 2
    PanUpload 15, 180, 5, 216, 2
    PanUpload 16, 61, 7, 216, 2
    PanUpload 17, 110, 10, 200, 2
    .db $0B
    ; Field 3883
    .db $3A, $3E
    PanUpload 41, 139, 6, 200, 2
    PanUpload 42, 206, 7, 200, 2
    PanUpload 43, 0, 3, 216, 2
    PanUpload 44, 23, 4, 216, 2
    PanUpload 46, 304, 0, 184, 0
    PanUpload 47, 304, 0, 184, 0
    PanUpload 48, 122, 8, 216, 2
    PanUpload 49, 273, 9, 216, 2
    PanUpload 50, 86, 10, 216, 2
    PanUpload 51, 21, 11, 216, 2
    PanUpload 52, 159, 8, 200, 2
    PanUpload 53, 246, 9, 200, 2
    PanUpload 54, 123, 0, 184, 0
    PanUpload 55, 147, 5, 200, 2
    .db $0C
    .db $0C
    ; Field 3884
    .db $3B, $30
    .db $0D
    .db $0D
    ; Field 3885
    .db $3C, $10
    .db $0E
    ; Field 3891
    .db $42, $2D
    PanUpload 0, 131, 0, 184, 0
    PanUpload 1, 147, 5, 200, 2
    PanUpload 2, 139, 6, 200, 2
    PanUpload 3, 213, 7, 200, 2
    PanUpload 12, 87, 10, 216, 2
    PanUpload 13, 22, 11, 216, 2
    PanUpload 4, 102, 10, 200, 2
    PanUpload 5, 46, 7, 216, 2
    PanUpload 56, 159, 8, 201, 2
    PanUpload 57, 246, 9, 201, 2
    PanUpload 6, 110, 10, 201, 2
    PanUpload 7, 181, 5, 217, 2
    PanUpload 8, 226, 6, 217, 2
    .db $0E
    ; Field 3892
    .db $43, $3E
    PanUpload 23, 62, 7, 217, 2
    PanUpload 24, 27, 8, 217, 2
    PanUpload 25, 24, 11, 217, 2
    PanUpload 26, 0, 12, 217, 2
    PanUpload 29, 123, 0, 184, 0
    PanUpload 30, 147, 5, 201, 2
    PanUpload 31, 300, 0, 184, 0
    PanUpload 32, 300, 0, 184, 0
    PanUpload 33, 139, 6, 201, 2
    PanUpload 34, 206, 7, 201, 2
    PanUpload 35, 0, 3, 217, 2
    PanUpload 36, 26, 4, 217, 2
    PanUpload 37, 239, 9, 217, 2
    PanUpload 38, 89, 10, 217, 2
    .db $0F
    .db $0F
    ; Field 3893
    .db $44, $10
    .db $10
    ; Field 3894
    .db $45, $20
    .db $10
    ; Field 3895
    .db $46, $10
    .db $11
    ; Field 3899
    .db $4A, $06
    PanUpload 9, 0, 11, 202, 2
    PanUpload 10, 169, 5, 218, 2
    PanUpload 11, 10, 6, 186, 1
    PanUpload 14, 227, 6, 218, 2
    PanUpload 15, 110, 10, 202, 2
    PanUpload 16, 0, 3, 202, 2
    ; Field 3900
    .db $4B, $2E
    PanUpload 0, 25, 11, 217, 2
    PanUpload 1, 0, 12, 217, 2
    PanUpload 2, 239, 9, 217, 2
    PanUpload 3, 88, 10, 217, 2
    PanUpload 12, 131, 0, 184, 0
    PanUpload 13, 147, 5, 201, 2
    PanUpload 41, 47, 7, 217, 2
    PanUpload 42, 27, 8, 217, 2
    PanUpload 4, 102, 10, 201, 2
    PanUpload 60, 191, 7, 186, 2
    PanUpload 61, 254, 8, 186, 2
    PanUpload 62, 159, 8, 202, 2
    PanUpload 63, 246, 9, 202, 2
    PanUpload 5, 201, 9, 186, 2
    .db $11
    ; Field 3901
    .db $4C, $1E
    PanUpload 43, 63, 7, 218, 2
    PanUpload 44, 31, 8, 218, 2
    PanUpload 46, 139, 6, 202, 2
    PanUpload 47, 206, 7, 202, 2
    PanUpload 48, 240, 9, 218, 2
    PanUpload 49, 90, 10, 218, 2
    PanUpload 50, 299, 0, 184, 0
    PanUpload 51, 299, 0, 184, 0
    PanUpload 52, 0, 3, 218, 2
    PanUpload 53, 30, 4, 218, 2
    PanUpload 54, 123, 4, 202, 2
    PanUpload 55, 147, 5, 202, 2
    PanUpload 58, 28, 11, 218, 2
    PanUpload 59, 0, 12, 218, 2
    .db $12
    ; Publish after the native Y step. Load the next SAT only after publication.
    ; Field 3903
    .db $4E, $20
    .db $12
    .db $4E, $10
    .db $13
    ; Field 3904. Page $11 still uses pattern $56 until the SAT latch.
    .db $4F, $21
    PanUpload 4, 200, 9, 186, 2
    .db $13
    ; Field 3904
    .db $4F, $10
    .db $14
    ; Field 3908
    .db $53, $0D
    PanUpload 66, 0, 3, 219, 2
    PanUpload 67, 34, 4, 219, 2
    PanUpload 68, 191, 7, 187, 2
    PanUpload 69, 254, 8, 187, 2
    PanUpload 7, 0, 3, 203, 2
    PanUpload 8, 9, 6, 187, 2
    PanUpload 17, 110, 10, 203, 2
    PanUpload 18, 228, 6, 219, 2
    PanUpload 27, 4, 0, 184, 0
    PanUpload 28, 200, 9, 187, 2
    PanUpload 39, 2, 5, 187, 2
    PanUpload 40, 170, 5, 219, 2
    PanUpload 45, 0, 11, 203, 2
    ; Field 3909
    .db $54, $2E
    PanUpload 0, 240, 9, 218, 2
    PanUpload 1, 91, 10, 218, 2
    PanUpload 2, 48, 7, 218, 2
    PanUpload 3, 31, 8, 218, 2
    PanUpload 12, 29, 11, 218, 2
    PanUpload 13, 0, 12, 218, 2
    PanUpload 23, 131, 4, 202, 2
    PanUpload 24, 147, 5, 202, 2
    PanUpload 25, 192, 7, 186, 2
    PanUpload 26, 254, 8, 186, 2
    PanUpload 29, 139, 6, 202, 2
    PanUpload 30, 213, 7, 202, 2
    PanUpload 5, 102, 10, 202, 2
    PanUpload 6, 199, 9, 186, 2
    .db $14
    ; Field 3910
    .db $55, $3E
    PanUpload 31, 123, 4, 203, 2
    PanUpload 32, 147, 5, 203, 2
    PanUpload 33, 159, 8, 203, 2
    PanUpload 34, 246, 9, 203, 2
    PanUpload 35, 64, 7, 219, 2
    PanUpload 36, 35, 8, 219, 2
    PanUpload 37, 298, 0, 184, 0
    PanUpload 38, 298, 0, 184, 0
    PanUpload 41, 139, 6, 203, 2
    PanUpload 42, 206, 7, 203, 2
    PanUpload 56, 32, 11, 219, 2
    PanUpload 57, 0, 12, 219, 2
    PanUpload 64, 241, 9, 219, 2
    PanUpload 65, 92, 10, 219, 2
    .db $15
    .db $15
    ; Field 3911
    .db $56, $10
    .db $16
    ; Field 3912
    .db $57, $20
    .db $16
    ; Field 3913
    .db $58, $10
    .db $17
    ; Field 3917
    .db $5C, $0C
    PanUpload 60, 0, 3, 220, 2
    PanUpload 61, 38, 4, 220, 2
    PanUpload 62, 123, 4, 204, 2
    PanUpload 63, 147, 5, 204, 2
    PanUpload 70, 65, 7, 220, 2
    PanUpload 71, 39, 8, 220, 2
    PanUpload 6, 229, 6, 220, 2
    PanUpload 9, 200, 9, 188, 2
    PanUpload 10, 0, 3, 204, 2
    PanUpload 11, 110, 10, 204, 2
    PanUpload 14, 0, 11, 204, 2
    PanUpload 15, 171, 5, 220, 2
    ; Field 3918
    .db $5D, $2E
    PanUpload 0, 131, 4, 203, 2
    PanUpload 1, 147, 5, 203, 2
    PanUpload 2, 192, 7, 187, 2
    PanUpload 3, 254, 8, 187, 2
    PanUpload 12, 139, 6, 203, 2
    PanUpload 13, 213, 7, 203, 2
    PanUpload 23, 241, 9, 219, 2
    PanUpload 24, 93, 10, 219, 2
    PanUpload 25, 33, 11, 219, 2
    PanUpload 26, 0, 12, 219, 2
    PanUpload 29, 49, 7, 219, 2
    PanUpload 30, 35, 8, 219, 2
    PanUpload 4, 102, 10, 203, 2
    PanUpload 5, 199, 9, 187, 2
    .db $17
    ; Field 3919
    .db $5E, $3E
    PanUpload 43, 191, 7, 188, 2
    PanUpload 44, 254, 8, 188, 2
    PanUpload 46, 242, 9, 220, 2
    PanUpload 47, 94, 10, 220, 2
    PanUpload 48, 2, 5, 188, 2
    PanUpload 49, 8, 6, 188, 2
    PanUpload 50, 37, 11, 220, 2
    PanUpload 51, 0, 12, 220, 2
    PanUpload 52, 139, 6, 204, 2
    PanUpload 53, 206, 7, 204, 2
    PanUpload 54, 292, 0, 184, 0
    PanUpload 55, 292, 0, 184, 0
    PanUpload 58, 159, 8, 204, 2
    PanUpload 59, 246, 9, 204, 2
    .db $18
    .db $18
    ; Field 3920
    .db $5F, $10
    .db $19
    ; Field 3921
    .db $60, $20
    .db $19
    ; Field 3922
    .db $61, $10
    .db $1A
    ; Field 3926
    .db $65, $0C
    PanUpload 66, 2, 5, 189, 2
    PanUpload 67, 8, 6, 189, 2
    PanUpload 68, 159, 8, 205, 2
    PanUpload 69, 246, 9, 205, 2
    PanUpload 72, 243, 9, 221, 2
    PanUpload 73, 96, 10, 221, 2
    PanUpload 7, 200, 9, 189, 2
    PanUpload 8, 236, 6, 221, 2
    PanUpload 16, 0, 11, 205, 2
    PanUpload 17, 110, 10, 205, 2
    PanUpload 18, 172, 5, 221, 2
    PanUpload 28, 0, 3, 205, 2
    ; Field 3927
    .db $66, $2E
    PanUpload 0, 242, 9, 220, 2
    PanUpload 1, 95, 10, 220, 2
    PanUpload 2, 50, 7, 220, 2
    PanUpload 3, 39, 8, 220, 2
    PanUpload 12, 131, 4, 204, 2
    PanUpload 13, 147, 5, 204, 2
    PanUpload 23, 36, 11, 220, 2
    PanUpload 24, 0, 12, 220, 2
    PanUpload 25, 192, 7, 188, 2
    PanUpload 26, 254, 8, 188, 2
    PanUpload 29, 139, 6, 204, 2
    PanUpload 30, 213, 7, 204, 2
    PanUpload 4, 199, 9, 188, 2
    PanUpload 5, 102, 10, 204, 2
    .db $1A
    ; Field 3928
    .db $67, $3E
    PanUpload 31, 0, 3, 221, 2
    PanUpload 32, 53, 4, 221, 2
    PanUpload 33, 191, 7, 189, 2
    PanUpload 34, 254, 8, 189, 2
    PanUpload 35, 285, 0, 184, 0
    PanUpload 36, 285, 0, 184, 0
    PanUpload 37, 123, 4, 205, 2
    PanUpload 38, 147, 5, 205, 2
    PanUpload 41, 139, 6, 205, 2
    PanUpload 42, 206, 7, 205, 2
    PanUpload 56, 66, 7, 221, 2
    PanUpload 57, 54, 8, 221, 2
    PanUpload 64, 40, 11, 221, 2
    PanUpload 65, 0, 12, 221, 2
    .db $1B
    .db $1B
    ; Field 3929
    .db $68, $10
    .db $1C
    ; Field 3931
    .db $6A, $20
    .db $1C
    ; Field 3932
    .db $6B, $10
    .db $1D
    ; Field 3935
    .db $6E, $0C
    PanUpload 60, 0, 3, 222, 2
    PanUpload 61, 68, 4, 222, 2
    PanUpload 62, 139, 6, 206, 2
    PanUpload 63, 206, 7, 206, 2
    PanUpload 6, 2, 5, 190, 2
    PanUpload 9, 0, 11, 206, 2
    PanUpload 10, 0, 3, 206, 2
    PanUpload 11, 9, 6, 190, 2
    PanUpload 14, 200, 9, 190, 2
    PanUpload 15, 173, 5, 222, 2
    PanUpload 39, 110, 10, 206, 2
    PanUpload 40, 237, 6, 222, 2
    ; Field 3936
    .db $6F, $2E
    PanUpload 0, 52, 11, 221, 2
    PanUpload 1, 0, 12, 221, 2
    PanUpload 2, 192, 7, 189, 2
    PanUpload 3, 254, 8, 189, 2
    PanUpload 12, 139, 6, 205, 2
    PanUpload 13, 213, 7, 205, 2
    PanUpload 23, 51, 7, 221, 2
    PanUpload 24, 54, 8, 221, 2
    PanUpload 25, 131, 4, 205, 2
    PanUpload 26, 147, 5, 205, 2
    PanUpload 29, 243, 9, 221, 2
    PanUpload 30, 97, 10, 221, 2
    PanUpload 4, 102, 10, 205, 2
    PanUpload 5, 199, 9, 189, 2
    .db $1D
    ; Field 3937
    .db $70, $3E
    PanUpload 43, 191, 7, 190, 2
    PanUpload 44, 254, 8, 190, 2
    PanUpload 46, 69, 11, 222, 2
    PanUpload 47, 0, 12, 222, 2
    PanUpload 48, 67, 7, 222, 2
    PanUpload 49, 71, 8, 222, 2
    PanUpload 50, 123, 4, 206, 2
    PanUpload 51, 147, 5, 206, 2
    PanUpload 52, 159, 8, 206, 2
    PanUpload 53, 246, 9, 206, 2
    PanUpload 54, 244, 9, 222, 2
    PanUpload 55, 98, 10, 222, 2
    PanUpload 58, 280, 0, 184, 0
    PanUpload 59, 280, 0, 184, 0
    .db $1E
    .db $1E
    ; Field 3938
    .db $71, $10
    .db $1F
    ; Field 3941
    .db $74, $20
    .db $1F
    ; Field 3942
    .db $75, $10
    .db $20
    ; Field 3944
    .db $77, $0C
    PanUpload 66, 191, 7, 191, 2
    PanUpload 67, 254, 8, 191, 2
    PanUpload 68, 0, 11, 207, 2
    PanUpload 69, 0, 12, 207, 2
    PanUpload 70, 0, 3, 223, 2
    PanUpload 71, 74, 4, 223, 2
    PanUpload 7, 2, 5, 191, 2
    PanUpload 8, 0, 3, 207, 2
    PanUpload 16, 174, 5, 223, 2
    PanUpload 17, 10, 6, 191, 2
    PanUpload 18, 238, 6, 223, 2
    PanUpload 28, 110, 10, 207, 2
    ; Field 3945
    .db $78, $2E
    PanUpload 0, 55, 7, 222, 2
    PanUpload 1, 71, 8, 222, 2
    PanUpload 2, 70, 11, 222, 2
    PanUpload 3, 0, 12, 222, 2
    PanUpload 12, 244, 9, 222, 2
    PanUpload 13, 99, 10, 222, 2
    PanUpload 23, 192, 7, 190, 2
    PanUpload 24, 254, 8, 190, 2
    PanUpload 25, 131, 4, 206, 2
    PanUpload 26, 147, 5, 206, 2
    PanUpload 4, 199, 9, 190, 2
    PanUpload 5, 102, 10, 206, 2
    PanUpload 64, 267, 0, 184, 0
    PanUpload 65, 267, 0, 184, 0
    .db $20
    ; Field 3946
    .db $79, $3E
    PanUpload 29, 75, 11, 223, 2
    PanUpload 30, 0, 12, 223, 2
    PanUpload 31, 245, 9, 223, 2
    PanUpload 32, 100, 10, 223, 2
    PanUpload 33, 200, 9, 191, 2
    PanUpload 34, 138, 10, 191, 2
    PanUpload 35, 159, 8, 207, 2
    PanUpload 36, 246, 9, 207, 2
    PanUpload 37, 73, 7, 223, 2
    PanUpload 38, 77, 8, 223, 2
    PanUpload 41, 123, 4, 207, 2
    PanUpload 42, 147, 5, 207, 2
    PanUpload 56, 139, 6, 207, 2
    PanUpload 57, 206, 7, 207, 2
    .db $21
    .db $21
    ; Field 3947
    .db $7A, $10
    .db $22
    ; Field 3951
    .db $7E, $20
    .db $22
    ; Field 3952
    .db $7F, $10
    .db $23
    ; Field 3953
    .db $80, $0B
    PanUpload 62, 139, 6, 208, 2
    PanUpload 63, 206, 7, 208, 2
    PanUpload 72, 187, 7, 224, 2
    PanUpload 73, 315, 8, 224, 2
    PanUpload 74, 315, 9, 224, 2
    PanUpload 75, 260, 10, 224, 2
    PanUpload 19, 0, 11, 208, 2
    PanUpload 20, 0, 12, 208, 2
    PanUpload 6, 0, 3, 208, 2
    PanUpload 9, 10, 6, 192, 2
    PanUpload 10, 2, 5, 192, 2
    ; Field 3954
    .db $81, $2E
    PanUpload 0, 192, 7, 191, 2
    PanUpload 1, 254, 8, 191, 2
    PanUpload 2, 245, 9, 223, 2
    PanUpload 3, 101, 10, 223, 2
    PanUpload 12, 199, 9, 191, 2
    PanUpload 13, 138, 10, 191, 2
    PanUpload 23, 76, 11, 223, 2
    PanUpload 24, 0, 12, 223, 2
    PanUpload 25, 72, 7, 223, 2
    PanUpload 26, 77, 8, 223, 2
    PanUpload 43, 131, 4, 207, 2
    PanUpload 44, 147, 5, 207, 2
    PanUpload 4, 102, 10, 207, 2
    PanUpload 5, 110, 10, 208, 2
    .db $23
    ; Field 3955
    .db $82, $3E
    PanUpload 46, 159, 8, 208, 2
    PanUpload 47, 246, 9, 208, 2
    PanUpload 48, 315, 5, 224, 2
    PanUpload 49, 315, 6, 224, 2
    PanUpload 50, 200, 9, 192, 2
    PanUpload 51, 138, 10, 191, 2
    PanUpload 52, 123, 4, 208, 2
    PanUpload 53, 147, 5, 208, 2
    PanUpload 54, 291, 11, 224, 2
    PanUpload 55, 0, 12, 224, 2
    PanUpload 58, 191, 7, 192, 2
    PanUpload 59, 254, 8, 192, 2
    PanUpload 60, 0, 3, 224, 2
    PanUpload 61, 279, 4, 224, 2
    .db $24
    .db $24
    ; Field 3956
    .db $83, $10
    .db $25
    ; Field 3961
    .db $88, $20
    .db $25
    ; Field 3961
    .db $88, $1D
    PanUpload 4, 102, 10, 208, 2
    PanUpload 66, 200, 9, 193, 2
    PanUpload 67, 138, 10, 193, 2
    PanUpload 68, 290, 11, 225, 2
    PanUpload 69, 0, 12, 225, 2
    PanUpload 70, 314, 5, 225, 2
    PanUpload 71, 314, 6, 225, 2
    PanUpload 21, 0, 3, 225, 2
    PanUpload 22, 278, 4, 225, 2
    PanUpload 7, 111, 10, 209, 2
    PanUpload 8, 2, 5, 193, 2
    PanUpload 11, 0, 3, 209, 2
    PanUpload 14, 10, 6, 193, 2
    .db $26
    ; Field 3962
    .db $89, $2E
    PanUpload 0, 168, 7, 224, 2
    PanUpload 1, 315, 8, 224, 2
    PanUpload 2, 139, 6, 208, 2
    PanUpload 3, 213, 7, 208, 2
    PanUpload 12, 131, 4, 208, 2
    PanUpload 13, 147, 5, 208, 2
    PanUpload 23, 192, 7, 192, 2
    PanUpload 24, 254, 8, 192, 2
    PanUpload 25, 297, 11, 224, 2
    PanUpload 26, 0, 12, 224, 2
    PanUpload 29, 315, 9, 224, 2
    PanUpload 30, 266, 10, 224, 2
    PanUpload 31, 199, 9, 192, 2
    PanUpload 32, 138, 10, 191, 2
    .db $26
    ; Field 3963
    .db $8A, $3E
    PanUpload 33, 186, 7, 225, 2
    PanUpload 34, 314, 8, 225, 2
    PanUpload 35, 191, 7, 193, 2
    PanUpload 36, 254, 8, 193, 2
    PanUpload 37, 140, 6, 209, 2
    PanUpload 38, 205, 7, 209, 2
    PanUpload 41, 124, 4, 209, 2
    PanUpload 42, 148, 5, 209, 2
    PanUpload 43, 160, 8, 209, 2
    PanUpload 44, 248, 9, 209, 2
    PanUpload 56, 1, 11, 209, 2
    PanUpload 57, 0, 12, 209, 2
    PanUpload 64, 314, 9, 225, 2
    PanUpload 65, 259, 10, 225, 2
    .db $27
    .db $27
    ; Field 3964
    .db $8B, $10
    .db $28
    ; Field 3969
    .db $90, $20
    .db $28
    ; Field 3970
    .db $91, $1C
    PanUpload 4, 103, 10, 209, 2
    PanUpload 62, 185, 7, 226, 2
    PanUpload 63, 313, 8, 226, 2
    PanUpload 72, 0, 3, 226, 2
    PanUpload 73, 277, 4, 226, 2
    PanUpload 74, 125, 4, 210, 2
    PanUpload 75, 149, 5, 210, 2
    PanUpload 5, 2, 5, 194, 2
    PanUpload 6, 112, 10, 210, 2
    PanUpload 9, 0, 3, 210, 2
    PanUpload 10, 10, 6, 194, 2
    PanUpload 15, 289, 11, 226, 2
    .db $29
    ; Field 3971
    .db $92, $2E
    PanUpload 0, 140, 6, 209, 2
    PanUpload 1, 212, 7, 209, 2
    PanUpload 2, 192, 7, 193, 2
    PanUpload 3, 254, 8, 193, 2
    PanUpload 12, 167, 7, 225, 2
    PanUpload 13, 314, 8, 225, 2
    PanUpload 23, 314, 9, 225, 2
    PanUpload 24, 265, 10, 225, 2
    PanUpload 25, 199, 9, 193, 2
    PanUpload 26, 138, 10, 193, 2
    PanUpload 29, 132, 4, 209, 2
    PanUpload 30, 148, 5, 209, 2
    PanUpload 31, 296, 11, 225, 2
    PanUpload 32, 0, 12, 225, 2
    .db $29
    ; Field 3972
    .db $93, $1E
    PanUpload 46, 191, 7, 194, 2
    PanUpload 47, 254, 8, 194, 2
    PanUpload 48, 313, 5, 226, 2
    PanUpload 49, 313, 6, 226, 2
    PanUpload 50, 200, 9, 194, 2
    PanUpload 51, 138, 10, 194, 2
    PanUpload 52, 313, 9, 226, 2
    PanUpload 53, 258, 10, 226, 2
    PanUpload 54, 3, 11, 210, 2
    PanUpload 55, 0, 12, 210, 2
    PanUpload 58, 161, 8, 210, 2
    PanUpload 59, 247, 9, 210, 2
    PanUpload 60, 141, 6, 210, 2
    PanUpload 61, 207, 7, 210, 2
    .db $2A
    ; Publish after the native Y step. Load the next SAT only after publication.
    ; Field 3974
    .db $95, $20
    .db $2A
    .db $95, $10
    .db $2B
    ; Field 3978
    .db $99, $20
    .db $2B
    ; Field 3979
    .db $9A, $1D
    PanUpload 4, 104, 10, 210, 2
    PanUpload 7, 295, 11, 226, 2
    PanUpload 66, 7, 11, 211, 2
    PanUpload 67, 0, 12, 211, 2
    PanUpload 68, 200, 9, 195, 2
    PanUpload 69, 138, 10, 195, 2
    PanUpload 70, 142, 6, 211, 2
    PanUpload 71, 204, 7, 211, 2
    PanUpload 8, 2, 5, 195, 2
    PanUpload 11, 0, 3, 211, 2
    PanUpload 14, 288, 11, 227, 2
    PanUpload 16, 9, 6, 195, 2
    PanUpload 17, 113, 10, 211, 2
    .db $2C
    ; Field 3980
    .db $9B, $2E
    PanUpload 0, 0, 3, 226, 2
    PanUpload 1, 284, 4, 226, 2
    PanUpload 2, 199, 9, 194, 2
    PanUpload 3, 138, 10, 194, 2
    PanUpload 12, 166, 7, 226, 2
    PanUpload 13, 313, 8, 226, 2
    PanUpload 23, 192, 7, 194, 2
    PanUpload 24, 254, 8, 194, 2
    PanUpload 25, 133, 4, 210, 2
    PanUpload 26, 149, 5, 210, 2
    PanUpload 29, 313, 9, 226, 2
    PanUpload 30, 264, 10, 226, 2
    PanUpload 31, 141, 6, 210, 2
    PanUpload 32, 214, 7, 210, 2
    .db $2C
    ; Field 3981
    .db $9C, $3E
    PanUpload 33, 312, 9, 227, 2
    PanUpload 34, 257, 10, 227, 2
    PanUpload 35, 184, 7, 227, 2
    PanUpload 36, 312, 8, 227, 2
    PanUpload 37, 312, 5, 227, 2
    PanUpload 38, 312, 6, 227, 2
    PanUpload 41, 0, 3, 227, 2
    PanUpload 42, 276, 4, 227, 2
    PanUpload 43, 162, 8, 211, 2
    PanUpload 44, 250, 9, 211, 2
    PanUpload 56, 126, 4, 211, 2
    PanUpload 57, 150, 5, 211, 2
    PanUpload 64, 191, 7, 195, 2
    PanUpload 65, 254, 8, 195, 2
    .db $2D
    .db $2D
    ; Field 3982
    .db $9D, $10
    .db $2E
    ; Field 3987
    .db $A2, $20
    .db $2E
    ; Field 3988
    .db $A3, $1B
    PanUpload 60, 311, 5, 228, 2
    PanUpload 61, 311, 6, 228, 2
    PanUpload 62, 127, 4, 212, 2
    PanUpload 63, 151, 5, 212, 2
    PanUpload 72, 0, 3, 228, 2
    PanUpload 73, 275, 4, 228, 2
    PanUpload 74, 200, 9, 196, 2
    PanUpload 75, 138, 10, 196, 2
    PanUpload 6, 155, 8, 212, 2
    PanUpload 7, 0, 3, 212, 2
    PanUpload 9, 287, 11, 228, 2
    .db $2F
    ; Field 3989
    .db $A4, $2E
    PanUpload 0, 165, 7, 227, 2
    PanUpload 1, 312, 8, 227, 2
    PanUpload 2, 192, 7, 195, 2
    PanUpload 3, 254, 8, 195, 2
    PanUpload 12, 134, 4, 211, 2
    PanUpload 13, 150, 5, 211, 2
    PanUpload 23, 0, 3, 227, 2
    PanUpload 24, 283, 4, 227, 2
    PanUpload 25, 312, 9, 227, 2
    PanUpload 26, 263, 10, 227, 2
    PanUpload 29, 142, 6, 211, 2
    PanUpload 30, 211, 7, 211, 2
    PanUpload 4, 294, 11, 227, 2
    PanUpload 5, 105, 10, 211, 2
    .db $2F
    ; Field 3990
    .db $A5, $1E
    PanUpload 31, 311, 9, 228, 2
    PanUpload 32, 256, 10, 228, 2
    PanUpload 46, 2, 5, 196, 2
    PanUpload 47, 8, 6, 196, 2
    PanUpload 48, 143, 6, 212, 2
    PanUpload 49, 203, 7, 212, 2
    PanUpload 50, 249, 9, 212, 2
    PanUpload 51, 114, 10, 212, 2
    PanUpload 52, 13, 11, 212, 2
    PanUpload 53, 0, 12, 212, 2
    PanUpload 54, 183, 7, 228, 2
    PanUpload 55, 311, 8, 228, 2
    PanUpload 58, 191, 7, 196, 2
    PanUpload 59, 254, 8, 196, 2
    .db $30
    ; Publish after the native Y step. Load the next SAT only after publication.
    ; Field 3992
    .db $A7, $20
    .db $30
    .db $A7, $10
    .db $31
    ; Field 3996
    .db $AB, $20
    .db $31
    ; Field 3997
    .db $AC, $1C
    PanUpload 4, 293, 11, 228, 2
    PanUpload 68, 182, 7, 229, 2
    PanUpload 69, 310, 4, 229, 2
    PanUpload 70, 200, 9, 197, 2
    PanUpload 71, 138, 10, 197, 2
    PanUpload 19, 15, 11, 213, 2
    PanUpload 20, 0, 12, 213, 2
    PanUpload 21, 128, 4, 213, 2
    PanUpload 22, 152, 5, 213, 2
    PanUpload 5, 0, 3, 213, 2
    PanUpload 8, 156, 8, 213, 2
    PanUpload 10, 286, 11, 229, 2
    .db $32
    ; Field 3998
    .db $AD, $2E
    PanUpload 0, 249, 9, 212, 2
    PanUpload 1, 106, 10, 212, 2
    PanUpload 2, 135, 4, 212, 2
    PanUpload 3, 151, 5, 212, 2
    PanUpload 12, 311, 9, 228, 2
    PanUpload 13, 262, 10, 228, 2
    PanUpload 23, 192, 7, 196, 2
    PanUpload 24, 254, 8, 196, 2
    PanUpload 25, 143, 6, 212, 2
    PanUpload 26, 215, 7, 212, 2
    PanUpload 29, 0, 3, 228, 2
    PanUpload 30, 282, 4, 228, 2
    PanUpload 33, 164, 7, 228, 2
    PanUpload 34, 311, 8, 228, 2
    .db $32
    ; Field 3999
    .db $AE, $1E
    PanUpload 35, 310, 4, 229, 2
    PanUpload 36, 310, 4, 229, 2
    PanUpload 37, 310, 4, 229, 2
    PanUpload 38, 255, 10, 229, 2
    PanUpload 41, 144, 6, 213, 2
    PanUpload 42, 208, 7, 213, 2
    PanUpload 43, 0, 3, 229, 2
    PanUpload 44, 274, 4, 229, 2
    PanUpload 56, 2, 5, 197, 2
    PanUpload 57, 8, 6, 197, 2
    PanUpload 64, 251, 9, 213, 2
    PanUpload 65, 115, 10, 213, 2
    PanUpload 66, 191, 7, 197, 2
    PanUpload 67, 254, 8, 197, 2
    .db $33
    ; Publish after the native Y step. Load the next SAT only after publication.
    ; Field 4001
    .db $B0, $20
    .db $33
    .db $B0, $10
    .db $34
    ; Field 4006
    .db $B5, $25
    PanUpload 4, 293, 11, 229, 2
    PanUpload 6, 10, 6, 198, 2
    PanUpload 7, 0, 3, 214, 2
    PanUpload 9, 2, 5, 198, 2
    PanUpload 11, 157, 8, 214, 2
    .db $34
    ; Field 4007
    .db $B6, $3E
    PanUpload 0, 251, 9, 213, 2
    PanUpload 1, 107, 10, 213, 2
    PanUpload 2, 310, 4, 229, 2
    PanUpload 3, 261, 10, 229, 2
    PanUpload 12, 136, 4, 213, 2
    PanUpload 13, 152, 5, 213, 2
    PanUpload 23, 192, 7, 197, 2
    PanUpload 24, 254, 8, 197, 2
    PanUpload 25, 0, 3, 229, 2
    PanUpload 26, 281, 4, 229, 2
    PanUpload 29, 163, 7, 229, 2
    PanUpload 30, 310, 4, 229, 2
    PanUpload 31, 144, 6, 213, 2
    PanUpload 32, 210, 7, 213, 2
    .db $35
    .db $35
    ; Field 4008
    .db $B7, $3E
    PanUpload 33, 145, 6, 214, 2
    PanUpload 34, 202, 7, 214, 2
    PanUpload 46, 200, 9, 198, 2
    PanUpload 47, 138, 10, 198, 2
    PanUpload 48, 129, 4, 214, 2
    PanUpload 49, 153, 5, 214, 2
    PanUpload 50, 309, 0, 184, 0
    PanUpload 51, 309, 0, 184, 0
    PanUpload 52, 17, 11, 214, 2
    PanUpload 53, 0, 12, 214, 2
    PanUpload 54, 252, 9, 214, 2
    PanUpload 55, 116, 10, 214, 2
    PanUpload 58, 191, 7, 198, 2
    PanUpload 59, 254, 8, 198, 2
    .db $36
    .db $36
    ; Field 4009
    .db $B8, $10
    .db $37
    ; Field 4016
    .db $BF, $2C
    PanUpload 0, 137, 4, 214, 2
    PanUpload 1, 153, 5, 214, 2
    PanUpload 2, 145, 6, 214, 2
    PanUpload 3, 216, 7, 214, 2
    PanUpload 12, 252, 9, 214, 2
    PanUpload 13, 108, 10, 214, 2
    PanUpload 23, 192, 7, 198, 2
    PanUpload 24, 254, 8, 198, 2
    PanUpload 8, 10, 6, 199, 2
    PanUpload 10, 0, 3, 215, 2
    PanUpload 14, 158, 8, 215, 2
    PanUpload 15, 2, 5, 199, 2
    .db $37
    ; Field 4018
    .db $C1, $3E
    PanUpload 25, 308, 0, 184, 0
    PanUpload 26, 308, 0, 184, 0
    PanUpload 29, 146, 6, 215, 2
    PanUpload 30, 209, 7, 215, 2
    PanUpload 31, 130, 4, 215, 2
    PanUpload 32, 154, 5, 215, 2
    PanUpload 35, 191, 7, 199, 2
    PanUpload 36, 254, 8, 199, 2
    PanUpload 37, 109, 10, 215, 2
    PanUpload 38, 20, 11, 215, 2
    PanUpload 41, 200, 9, 199, 2
    PanUpload 42, 138, 10, 199, 2
    PanUpload 4, 253, 9, 215, 2
    PanUpload 5, 0, 12, 215, 2
    .db $38
    .db $38
Pan26_EndCommands:
    .db $FF
Pan26_Tail:
    .db $01
    .dsb 50, 0
Pan26_TailCount:
    .db $04
    .dw $6180, $61C0, $6200, $6240
.ends
