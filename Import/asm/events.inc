; Valis Korean v1.0.2 | Event modules in source order: 19-21, 26, 27, 25, 24
; patch.EVENT_SECTORS maps each module to disc space independently of include order.
; subtitles.py reads the reserved VRAM words and cell counts. Keep .dsb padding to preserve later offsets.


; ===== Module 19 / sector 2562 =====

.bank 13 slot 0
.org $0001
.section "M19_000001_0015" force
M19_00001:
    jsr $E084
    phx
    phy
    tma #$20
    pha
    lda #$86
    tam #$20
    jsr $A000
    pla
    tam #$20
    ply
    plx
    rts
.ends

.bank 13 slot 0
.org $108E
.section "M19_00108E_0035" force
M19_0108E:
    jmp $7AF7
    lda.w $0000
    sta.b $01
    lda.b $01
    and #$20
    bne M19_0109F
    jmp $51B3
M19_0109F:
    lda #$07
    sta.w $0000
    jsr $7997
    jmp $50B7
    .db $00
M19_010AB:
    lda #$08
    sta.w $0000
    tia $2433,$0002,$0002
    st0 #$05
    jsr $5BE9
    nop
    sta.w $0002
    jsr $5BD8
.ends

.bank 13 slot 0
.org $1BD2
.section "M19_001BD2_0023" force
M19_01BD2:
    jsr $7989
    jmp $5BF6
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $D038
    pla
    tam #$40
    lda $2066
    rts
    lda $5BF4
    bpl M19_01BF2
    lda.b $F3
    and.b $24
M19_01BF2:
    rts
    .db $00, $80
.ends

.bank 13 slot 0
.org $1C46
.section "M19_001C46_0004" force
M19_01C46:
    jsr $7AD5
    nop
.ends

.bank 13 slot 0
.org $1C66
.section "M19_001C66_0006" force
M19_01C66:
    jsr $79A5
    jmp $5C77
.ends

.bank 13 slot 0
.org $1CB9
.section "M19_001CB9_0004" force
M19_01CB9:
    jsr $7AE6
    nop
.ends

.bank 14 slot 0
.org $045B
.section "M19_00245B_0056" force
M19_0245B:
    beq M19_02460
    ora #$00
    rts
M19_02460:
    inc.b $D3
    pha
    lda.b $D3
    cmp #$A0
    bne M19_0247A
    lda #$80
    sta.b $D3
    inc $2ADA
    phy
    ldy $2ADA
    lda $2401,y
    tam #$10
    ply
M19_0247A:
    pla
    rts
    rts
    .db $00
    ldx #$01
    stx $2272
    ldx $2AD8
    beq <($24B3-$2488)
    pha
    sei
    st0 #$00
    lda $2444
    sta.w $0002
    lda $2445
    sta.w $0003
    st0 #$02
    lda $647D
    sta.w $0002
    pla
    sta.w $0003
    cli
    inc $2444
    bne M19_024AD
    inc $2445
M19_024AD:
    stz $2AD8
    rts
.ends

.bank 14 slot 0
.org $0F43
.section "M19_002F43_0003" force
M19_02F43:
    jsr $7C4D
.ends

.bank 14 slot 0
.org $14F9
.section "M19_0034F9_0006" force
M19_034F9:
    .db $04, $0C, $02, $0F, $0D, $EF
.ends

.bank 14 slot 0
.org $196E
.section "M19_00396E_0113" force
M19_0396E:
    lda #$00
    jmp $7973
M19_03973_CaptionBankBridge:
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
    jsr $C07C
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
    lda.b $D2
    sta $2444
    lda.b $D3
    sta $2445
    stz $647D
    lda #$D1
    sta.b $D6
    lda #$79
    sta.b $D7
    stz $2AD8
    stz $7A13
    jmp $6383
    ldx #$01
    stx $2272
    ldx $2AD8
    beq M19_03A0C
    pha
    sei
    lda $7A13
    bne M19_039F5
    st0 #$00
    lda $2444
    sta.w $0002
    lda $2445
    sta.w $0003
    st0 #$02
    inc $7A13
M19_039F5:
    lda $647D
    sta.w $0002
    pla
    sta.w $0003
    cli
    inc $2444
    bne M19_03A08
    inc $2445
M19_03A08:
    stz $2AD8
    rts
M19_03A0C:
    sta $647D
    dec $2AD8
    rts
    .db $00
    lda #$01
    sta $22D2
M19_03A19:
    lda $22D2
    bne M19_03A19
    jmp $6EF6
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $CEA8
    pla
    tam #$40
    rts
    sta.w $0000
    lda #$7F
    sta.w $0002
    lda #$00
    sta.w $0003
    rts
    php
    sei
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $C5BE
    pla
    tam #$40
    plp
    cli
    rts
    jsr $E087
    tma #$40
    pha
    lda $2408
    tam #$40
    lda.b $07
    and #$02
    bne M19_03A69
    tii $C000,$244B,$0200
    bra M19_03A70
M19_03A69:
    tii $C2A0,$264B,$0200
M19_03A70:
    inc.b $05
    inc.b $05
    inc.b $07
    inc.b $07
    clx
    cly
    pla
    tam #$40
    jsr $E084
    rts
.ends

.bank 14 slot 0
.org $1AD0
.section "M19_003AD0_0041" force
M19_03AD0:
    lda #$03
    jmp $7973
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $C0B0
    pla
    tam #$40
    st0 #$00
    cla
    rts
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $C0D6
    pla
    tam #$40
    st0 #$13
    cla
    rts
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $C186
    pla
    tam #$40
    lda.b $01
    beq M19_03B0E
    stz $22D2
    jmp $5096
M19_03B0E:
    jmp $51BC
.ends

.bank 14 slot 0
.org $1C72
.section "M19_003C72_0003" force
M19_03C72:
    jsr $4001
.ends

.bank 14 slot 0
.org $1C8F
.section "M19_003C8F_0018" force
M19_03C8F:
    jsr $7A4F
    lda #$A0
    sta.b $04
    lda #$C2
    sta.b $05
    lda #$4B
    sta.b $06
    lda #$26
    sta.b $07
    jsr $7A4F
    lda #$08
.ends

.bank 14 slot 0
.org $1CBA
.section "M19_003CBA_0002" force
M19_03CBA:
    lda #$22
.ends

.bank 14 slot 0
.org $1DC8
.section "M19_003DC8_000C" force
M19_03DC8:
    ldx #$0B
    jsr $523B
    lda #$C0
    trb.b $F3
    jsr $7C27
.ends

.bank 14 slot 0
.org $1EA4
.section "M19_003EA4_0002" force
M19_03EA4:
    lda #$08
.ends

.bank 14 slot 0
.org $1F6E
.section "M19_003F6E_001F" force
M19_03F6E:
    inc $7C1A
    lda #$01
    sta $22D2
M19_03F76:
    lda $22D2
    bne M19_03F76
    lda #$C0
    trb.b $F3
    jsr $796E
    stz.b $35
    stz.b $38
    stz.b $56
    stz.b $57
    jsr $7A14
.ends

.bank 14 slot 0
.org $1FA6
.section "M19_003FA6_001F" force
M19_03FA6:
    jsr $79B3
    lda #$80
    sta.b $F8
    lda #$88
    sta.b $F9
    jsr $7509
    inc $204B
    lda #$C0
    tsb.b $F3
    lda #$01
    sta $22D2
M19_03FC0:
    lda $22D2
    bne M19_03FC0
.ends

.bank 15 slot 0
.org $005C
.section "M19_00405C_0002" force
M19_0405C:
    lda #$08
.ends

.bank 15 slot 0
.org $0082
.section "M19_004082_0003" force
M19_04082:
    jsr $7A3D
.ends

.bank 15 slot 0
.org $00B5
.section "M19_0040B5_0004" force
M19_040B5:
    jsr $7A3D
    nop
.ends

.bank 15 slot 0
.org $00DF
.section "M19_0040DF_0007" force
M19_040DF:
    lda #$08
    sta $243D
    lda #$00
.ends

.bank 15 slot 0
.org $010D
.section "M19_00410D_0015" force
M19_0410D:
    jsr $7A3D
    ldy #$06
    ldx #$00
    jsr $523B
    ldy #$0A
    ldx #$32
    jsr $523B
    jsr $7A3D
    nop
.ends

.bank 15 slot 0
.org $0184
.section "M19_004184_0002" force
M19_04184:
    lda #$08
.ends

.bank 15 slot 0
.org $01AA
.section "M19_0041AA_0003" force
M19_041AA:
    jsr $7A3D
.ends

.bank 15 slot 0
.org $0257
.section "M19_004257_0007" force
M19_04257:
    lda #$08
    sta $243D
    lda #$20
.ends

.bank 15 slot 0
.org $02B6
.section "M19_0042B6_0005" force
M19_042B6:
    jsr $7C1B
    nop
    nop
.ends

.bank 15 slot 0
.org $0305
.section "M19_004305_0002" force
M19_04305:
    ldx #$13
.ends

.bank 15 slot 0
.org $035A
.section "M19_00435A_0020" force
M19_0435A:
    lda #$02
    sta $28B0
    stz $298E
    lda #$01
    sta $298F
    lda #$0F
    sta $298C
    sta $2990
    stz $2991
    lda #$01
    sta $2992
    lda #$01
    nop
.ends

.bank 15 slot 0
.org $03AC
.section "M19_0043AC_0002" force
M19_043AC:
    lda #$28
.ends

.bank 15 slot 0
.org $03DA
.section "M19_0043DA_0003" force
M19_043DA:
    jsr $3F40
.ends

.bank 15 slot 0
.org $03FB
.section "M19_0043FB_0002" force
M19_043FB:
    ldx #$37
.ends

.bank 15 slot 0
.org $044F
.section "M19_00444F_000E" force
M19_0444F:
    jsr $7A3D
    nop
    lda #$01
    sta $22D2
M19_04458:
    lda $22D2
    bne M19_04458
.ends

.bank 15 slot 0
.org $049A
.section "M19_00449A_0002" force
M19_0449A:
    lda #$08
.ends

.bank 15 slot 0
.org $04C0
.section "M19_0044C0_0003" force
M19_044C0:
    jsr $7A3D
.ends

.bank 15 slot 0
.org $0518
.section "M19_004518_0003" force
M19_04518:
    jsr $79B3
.ends

.bank 15 slot 0
.org $0534
.section "M19_004534_0003" force
M19_04534:
    jsr $79B3
.ends

.bank 15 slot 0
.org $0550
.section "M19_004550_0003" force
M19_04550:
    jsr $79B3
.ends

.bank 15 slot 0
.org $056C
.section "M19_00456C_0003" force
M19_0456C:
    jsr $79B3
.ends

.bank 15 slot 0
.org $0588
.section "M19_004588_001C" force
M19_04588:
    jsr $79B3
    lda #$22
    sta $243D
    lda #$00
    sta $243E
    lda #$38
    sta.b $04
    lda #$D5
    sta.b $05
    jsr $7A21
    ldy #$03
    ldx #$13
.ends

.bank 15 slot 0
.org $05BF
.section "M19_0045BF_0004" force
M19_045BF:
    jsr $7C32
    nop
.ends

.bank 15 slot 0
.org $065B
.section "M19_00465B_0003" force
M19_0465B:
    jsr $79B3
.ends

.bank 15 slot 0
.org $0677
.section "M19_004677_0011" force
M19_04677:
    jsr $79B3
    lda #$01
    sta $22D2
M19_0467F:
    lda $22D2
    bne M19_0467F
    jsr $7C2C
    nop
.ends

.bank 15 slot 0
.org $07B7
.section "M19_0047B7_0003" force
M19_047B7:
    jmp $3EBB
.ends

.bank 16 slot 0
.org $0000
.section "M19_008000_1FEB" force
M19_08000:
T19_Cue12_Packet:
    .dw $7D80, $7DC0, $7D00, $7D40, $7E00, $7C80, $7CC0, $7C00, $7C40, $7B80, $7BC0, $7B00, $7B40, $7A80, $7AC0, $79C0, $7A00, $7A40, $7980, $7940, $7900, $78C0
    .dsb 1146,0
T19_Cue20_Packet:
    .dw $7F00, $7F40, $7E80, $7EC0, $7E00, $7E40, $7D80, $7DC0, $7F80, $7D40, $7D00, $7CC0, $7C80, $7C40, $7C00, $7BC0, $7B80, $7B40
    .dsb 843,0
T19_Cue27_Packet:
    .dw $5000, $5040, $4F80, $4FC0, $4F00, $4F40, $5080, $4EC0, $4E80, $4E40, $4E00, $3FC0, $3F80, $3F40, $3F00, $3EC0, $3E80
    .dsb 836,0
T19_Cue24_Packet:
    .dw $7F00, $7F40, $7E80, $7EC0, $7F80, $7E40, $7E00, $7DC0, $7D80, $7D40, $7D00, $7CC0, $7C80, $7940, $7900, $78C0
    .dsb 823,0
T19_Cue22_Packet:
    .dw $7F80, $7F40, $7F00, $7EC0, $7E80, $7E40, $7E00, $7DC0, $7D80, $7D40, $7D00, $7CC0, $7C80
    .dsb 677,0
T19_Cue10_Packet:
    .dw $7D80, $7D40, $7D00, $7C40, $7C00, $7BC0, $7B80, $7B40, $7B00, $7AC0, $7A80, $7A40, $7A00
    .dsb 662,0
T19_Cue23_Packet:
    .dw $7C40, $7C00, $7BC0, $7B80, $7B40, $7B00, $7AC0, $7A80, $7A40, $7A00, $79C0, $7980
    .dsb 632,0
T19_Cue32_Packet:
    .dw $7DC0, $7D40, $7CC0, $7C80, $7C40, $5340, $5300, $52C0, $5280, $5200, $5180, $5100
    .dsb 625,0
T19_Cue09_Packet:
    .dw $7F80, $7F40, $7F00, $7EC0, $7E80, $7E40, $7E00, $7DC0, $7CC0, $7C80
    .dsb 523,0
T19_Cue16_Packet:
    .dw $3FC0, $3F80, $3F40, $3F00, $3EC0, $3E80, $3E40, $3E00, $3DC0, $3D80
    .dsb 521,0
T19_Cue06_Packet:
    .dw $6E00, $6DC0, $6D80, $6D40, $6D00, $6CC0, $6C80, $6C40, $6C00
    .dsb 468,0
T19_Cue01_Packet:
    .dw $7F40, $7EC0
    .dsb 101,0
T19_UnusedAfterCue01: ; Outside the cell count, preserve bank contents.
    .db $80, $80, $81, $80, $01, $84
.ends

.bank 17 slot 0
.org $0000
.section "M19_00A000_2000" force
M19_0A000_CaptionDispatch:
    jsr $C2E1
    tax
    lda $C2DB,x
    sta $C114
    lda $C2DC,x
    sta $C115
    lda $C2DD,x
    sta $C116
    jsr $C063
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
    sta $C114
    cmp #$10
    bne M19_0A03C
    inc $C585
    lda $C585
    cmp #$02
    bne M19_0A03C
    jsr $C44E
M19_0A03C:
    lda $2AD3
    sec
    sbc #$0F
    sta $C115
    clc
    adc $2AD4
    ina
    sta $C116
    lda $C115
    cmp #$38
    bne M19_0A057
    jsr $C4A1
M19_0A057:
    lda $2AD4
    cmp #$EF
    bcc M19_0A063
    lda #$F0
    sta $C116
M19_0A063:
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
    jsr $C532
    bcs M19_0A0AF
    jsr $C4F6
    sta $C587
    st0 #$07
    sec
    lda $2431
    sbc $C587
    sta.w $0002
    lda $2432
    sbc #$00
    sta.w $0003
    st0 #$08
    sec
    lda $2433
    sbc $C115
    sta.w $0002
    lda $2434
    sbc #$00
    sta.w $0003
M19_0A0AF:
    rts
    tii $2052,$C117,$0004
    sec
    lda.b $52
    sbc $C114
    sta.b $52
    lda.b $53
    sbc #$00
    sta.b $53
    sec
    lda.b $54
    sbc $C114
    sta.b $54
    lda.b $55
    sbc #$00
    sta.b $55
    rts
    nop
    nop
    tii $C117,$2052,$0004
    jsr $CF7F
    rts
    lda ($14),y
    sec
    sbc.b $56,x
    sta $C11B
    iny
    lda ($14),y
    sbc.b $57,x
    and #$03
    sta $C11C
    ora $C11B
    beq M19_0A10C
    lda $C11B
    clc
    adc $C115
    sta.w $0002
    lda $C11C
    adc #$00
    sta.w $0003
    iny
    rts
M19_0A10C:
    stz.w $0002
    stz.w $0003
    iny
    rts
    .db $00, $00, $F0, $00, $00, $00, $00, $00, $00
    lda $5BF3
    bne M19_0A175
    lda $29C0
    bne M19_0A170
    lda.b $F3
    and.b $24
    bit #$C0
    bne M19_0A13B
    lda $C116
    cmp #$F0
    bcs M19_0A170
    jsr $C26C
    bra M19_0A16A
M19_0A13B:
    lda $C115
    bne M19_0A15B
    lda $C116
    cmp #$F0
    bcs M19_0A170
    lda #$02
    sta $C2DA
    lda $C116
    dea
    jsr $C176
    lda.b $F3
    and.b $24
    ora #$04
    bra M19_0A16A
M19_0A15B:
    stz $C2DA
    cla
    jsr $C176
    lda.b $F3
    and.b $24
    and #$3F
    ora #$44
M19_0A16A:
    st0 #$05
    sta.w $0002
    rts
M19_0A170:
    lda #$04
    sta $C2DA
M19_0A175:
    rts
    clc
    adc #$40
    st0 #$06
    sta.w $0002
    lda #$00
    adc #$00
    sta.w $0003
    rts
    stz $7A13
    lda.w $0000
    sta $C2D9
    jsr $C295
    lda $C2D9
    and #$04
    bne M19_0A19C
    jmp $C217
M19_0A19C:
    lda $C2DA
    cmp #$04
    bcs M19_0A217
    inc $C2DA
    cmp #$03
    bcs M19_0A1E5
    cmp #$01
    beq M19_0A1C3
    cmp #$02
    beq M19_0A1D5
    lda $C115
    dea
    jsr $C176
    lda.b $F3
    and.b $24
    and #$3F
    ora #$04
    bra M19_0A20C
M19_0A1C3:
    lda $C116
    dea
    jsr $C176
    lda.b $F3
    and.b $24
    jsr $C598
    ora #$04
    bra M19_0A20C
M19_0A1D5:
    lda $C116
    jsr $C176
    lda.b $F3
    and.b $24
    and #$3F
    ora #$04
    bra M19_0A20C
M19_0A1E5:
    lda #$04
    sta $C2DA
    lda $C2D9
    and #$20
    bne M19_0A206
    lda #$80
    sta $5BF3
    jsr $CF2C
    lda $C2D9
    ora #$20
    sta $C2D9
    jsr $C23C
    bra M19_0A20C
M19_0A206:
    lda.b $F3
    and.b $24
    and #$3B
M19_0A20C:
    jsr $C16A
    lda $C2D9
    and #$FB
    sta.b $01
    rts
M19_0A217:
    lda $C2D9
    and #$20
    beq M19_0A236
    lda $5BF3
    beq M19_0A236
    stz $5BF3
    lda #$80
    sta $5BF4
    jsr $C11D
    lda $C2D9
    and #$DF
    sta.b $01
    rts
M19_0A236:
    lda $C2D9
    sta.b $01
    rts
    lda.b $F3
    and.b $24
    bit #$C0
    beq M19_0A25B
    tst #$FF,$C115
    beq M19_0A291
    stz $C2DA
    lda #$01
    sta $C2D8
    cla
    jsr $C176
    jsr $C280
    bra M19_0A289
M19_0A25B:
    lda $C116
    cmp #$F0
    bcs M19_0A28D
    lda #$02
    sta $C2D8
    jsr $C26C
    bra M19_0A289
    lda #$03
    sta $C2DA
    lda $C116
    jsr $C176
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
M19_0A289:
    sta $5BF4
    rts
M19_0A28D:
    lda.b $F3
    and.b $24
M19_0A291:
    and #$3B
    bra M19_0A289
    lda $C2D8
    beq M19_0A2D7
    lda $C2D9
    and #$20
    beq M19_0A2D7
    lda $C2D8
    cmp #$02
    bne M19_0A2C4
    lda.b $F3
    and.b $24
    bit #$C0
    beq M19_0A2C4
    lda $C115
    beq M19_0A2C4
    dea
    jsr $C176
    lda #$01
    sta $C2DA
    jsr $C280
    jsr $C16A
M19_0A2C4:
    stz $C2D8
    stz $5BF3
    lda #$80
    sta $5BF4
    lda $C2D9
    and #$DF
    sta $C2D9
M19_0A2D7:
    rts
    .db $00, $00, $04, $40, $37, $B7, $00, $00
T19_ClockTail: .db $F0
T19_ClockReturnEntry:
    pha
    tsx
    lda $210A,x
    cmp #$84
    bne M19_0A2ED
    jmp $C39E
M19_0A2ED:
    cmp #$7C
    bne M19_0A2F8
    lda $2109,x
    cmp #$7E
    beq M19_0A2FA
M19_0A2F8:
    pla
    rts
M19_0A2FA:
    phy
    ldx #$00
    ldy #$30
    stz $C586
M19_0A302:
    st0 #$00
    stx.w $0002
    lda $C586
    sta.w $0003
    st0 #$02
    tia $C588,$0002,$0010
    txa
    clc
    adc #$40
    tax
    bcc M19_0A320
    inc $C586
M19_0A320:
    dey
    bne M19_0A302
    ldx #$18
    ldy #$30
    stz $C586
M19_0A32A:
    st0 #$00
    stx.w $0002
    lda $C586
    sta.w $0003
    st0 #$02
    tia $C588,$0002,$0010
    txa
    clc
    adc #$40
    tax
    bcc M19_0A348
    inc $C586
M19_0A348:
    dey
    bne M19_0A32A
    ldx #$20
    ldy #$30
    stz $C586
M19_0A352:
    st0 #$00
    stx.w $0002
    lda $C586
    sta.w $0003
    st0 #$02
    tia $C588,$0002,$0004
    txa
    clc
    adc #$40
    tax
    bcc M19_0A370
    inc $C586
M19_0A370:
    dey
    bne M19_0A352
    ldx #$3E
    ldy #$30
    stz $C586
M19_0A37A:
    st0 #$00
    stx.w $0002
    lda $C586
    sta.w $0003
    st0 #$02
    tia $C588,$0002,$0004
    txa
    clc
    adc #$40
    tax
    bcc M19_0A398
    inc $C586
M19_0A398:
    dey
    bne M19_0A37A
    ply
    pla
    rts
    lda $2109,x
    cmp #$13
    beq M19_0A3A7
    pla
    rts
M19_0A3A7:
    phy
    ldx #$00
    ldy #$10
    stz $C586
M19_0A3AF:
    st0 #$00
    stx.w $0002
    lda $C586
    sta.w $0003
    st0 #$02
    tia $C588,$0002,$0010
    txa
    clc
    adc #$40
    tax
    bcc M19_0A3CD
    inc $C586
M19_0A3CD:
    dey
    bne M19_0A3AF
    ldx #$18
    ldy #$10
    stz $C586
M19_0A3D7:
    st0 #$00
    stx.w $0002
    lda $C586
    sta.w $0003
    st0 #$02
    tia $C588,$0002,$0010
    txa
    clc
    adc #$40
    tax
    bcc M19_0A3F5
    inc $C586
M19_0A3F5:
    dey
    bne M19_0A3D7
    ldx #$20
    ldy #$10
    stz $C586
M19_0A3FF:
    st0 #$00
    stx.w $0002
    lda $C586
    sta.w $0003
    st0 #$02
    tia $C588,$0002,$0010
    txa
    clc
    adc #$40
    tax
    bcc M19_0A41D
    inc $C586
M19_0A41D:
    dey
    bne M19_0A3FF
    ldx #$38
    ldy #$10
    stz $C586
M19_0A427:
    st0 #$00
    stx.w $0002
    lda $C586
    sta.w $0003
    st0 #$02
    tia $C588,$0002,$0010
    txa
    clc
    adc #$40
    tax
    bcc M19_0A445
    inc $C586
M19_0A445:
    dey
    bne M19_0A427
    inc $C584
    ply
    pla
    rts
    phy
    ldx #$20
    ldy #$20
    stz $C586
M19_0A456:
    st0 #$00
    stx.w $0002
    lda $C586
    sta.w $0003
    st0 #$02
    tia $C588,$0002,$0004
    txa
    clc
    adc #$40
    tax
    bcc M19_0A474
    inc $C586
M19_0A474:
    dey
    bne M19_0A456
    ldx #$3E
    ldy #$20
    stz $C586
M19_0A47E:
    st0 #$00
    stx.w $0002
    lda $C586
    sta.w $0003
    st0 #$02
    tia $C588,$0002,$0004
    txa
    clc
    adc #$40
    tax
    bcc M19_0A49C
    inc $C586
M19_0A49C:
    dey
    bne M19_0A47E
    ply
    rts
    phx
    phy
    ldx #$3A
    ldy #$14
    stz $C586
M19_0A4AA:
    st0 #$00
    stx.w $0002
    lda $C586
    sta.w $0003
    st0 #$02
    tia $C588,$0002,$000C
    txa
    clc
    adc #$40
    tax
    bcc M19_0A4C8
    inc $C586
M19_0A4C8:
    dey
    bne M19_0A4AA
    ldx #$14
    ldy #$14
    stz $C586
M19_0A4D2:
    st0 #$00
    stx.w $0002
    lda $C586
    sta.w $0003
    st0 #$02
    tia $C588,$0002,$000C
    txa
    clc
    adc #$40
    tax
    bcc M19_0A4F0
    inc $C586
M19_0A4F0:
    dey
    bne M19_0A4D2
    ply
    plx
    rts
    lda $C584
    beq M19_0A502
    lda $C114
    cmp #$40
    beq M19_0A530
M19_0A502:
    lda $C585
    bne M19_0A518
    lda $C114
    cmp #$40
    bne M19_0A52C
    lda $2431
    ora $2432
    bne M19_0A52C
    cla
    rts
M19_0A518:
    lda $C114
    cmp #$10
    bne M19_0A52C
    lda $2432
    cmp #$01
    bne M19_0A52C
    lda $2431
    bne M19_0A52C
    rts
M19_0A52C:
    lda $C114
    rts
M19_0A530:
    cla
    rts
    lda $C114
    cmp #$40
    bne M19_0A582
    lda $7C1A
    cmp #$03
    bcc M19_0A582
    cmp #$09
    bcs M19_0A582
    lda $2432
    bne M19_0A55D
    lda $2431
    bne M19_0A557
    phx
    ldx $2434
    lda $2433
    bra M19_0A568
M19_0A557:
    phx
    ldx #$00
    cla
    bra M19_0A568
M19_0A55D:
    lda $7C1A
    cmp #$07
    bcc M19_0A582
    phx
    ldx #$01
    cla
M19_0A568:
    pha
    st0 #$07
    st1 #$00
    st2 #$00
    st0 #$08
    pla
    sec
    sbc $C115
    sta.w $0002
    txa
    sbc #$00
    sta.w $0003
    plx
    sec
    rts
M19_0A582:
    clc
    rts
    .db $00, $00, $00, $00, $FF, $00, $FF, $00, $FF, $00, $FF, $00, $FF, $00, $FF, $00
    .db $FF, $00, $FF, $00
    pha
    lda $7C1A
    cmp #$05
    bne M19_0A5BC
    lda.b $02
    cmp #$0A
    bne M19_0A5AE
    lda.b $03
    cmp #$33
    beq M19_0A5B8
    bra M19_0A5BC
M19_0A5AE:
    cmp #$06
    bne M19_0A5BC
    lda.b $03
    cmp #$31
    bne M19_0A5BC
M19_0A5B8:
    pla
    and #$3F
    rts
M19_0A5BC:
    pla
    rts
    tsx
    lda $2105,x
    cmp #$51
    beq M19_0A5E8
    cmp #$84
    beq M19_0A5FB
    cmp #$0F
    beq M19_0A5FF
    cmp #$AC
    beq M19_0A5E4
    cmp #$B7
    bne M19_0A5D9
    jmp $CF9E
M19_0A5D9:
    cmp #$20
    bne M19_0A5E0
    jmp $CFB8
M19_0A5E0:
    ldx #$06
    bra M19_0A601
M19_0A5E4:
    ldx #$04
    bra M19_0A601
M19_0A5E8:
    tii $2034,$2431,$0002
    tii $2038,$2433,$0002
    lda #$C0
    tsb.b $F3
    rts
M19_0A5FB:
    ldx #$00
    bra M19_0A601
M19_0A5FF:
    ldx #$02
M19_0A601:
    lda $C692,x
    sta $C690
    lda $C699,x
    sta $C691
    lda $C6A0,x
    sta $C648
    lda $C6A1,x
    sta $C649
    jsr $708F
    lda $2444
    sta $C68E
    lda $2445
    sta $C68F
    ldy #$10
    cli
M19_0A62B:
    lda $C2DA
    cmp #$01
    beq M19_0A62B
M19_0A632:
    sei
    st0 #$00
    lda $C68E
    sta.w $0002
    lda $C68F
    sta.w $0003
    lda #$02
    sta.b $33
    st0 #$02
    tia $C6A8,$0002,$0020
    cli
    clc
    lda $C68E
    adc #$40
    sta $C68E
    bcc M19_0A65D
    inc $C68F
M19_0A65D:
    clc
    lda $C648
    adc #$20
    sta $C648
    bcc M19_0A66B
    inc $C649
M19_0A66B:
    dey
    bne M19_0A632
    lda $C68E
    sta.b $04
    lda $C68F
    sta.b $05
    stz.b $0C
    lda #$01
    sta.b $0D
    lda #$FF
    sta.b $0E
    lda $C690
    sta.b $0F
    lda $C691
    sta.b $10
    clx
    rts
track19GridPosition: .dw 0
track19GridFinalHigh: .db 0
track19GridFinalPaletteByte: .db 0
track19GridFinalWordHigh:
  .db $34,0,$65,0,$86,0,$56
track19GridFinalPalette:
  .db $33,0,$66,0,$88,0,$55
track19GridSource:
    .dw $C6A8,$C8A8,$CAA8,$CCA8
track19Grid8082Data:
    BatRow16 $400, $33, $33, $33, $33, $33, $33, $33, $33
    BatRow16 $410, $33, $33, $33, $33, $33, $33, $33, $33
    BatRow16 $420, $33, $33, $33, $33, $33, $33, $33, $33
    BatRow16 $430, $33, $33, $33, $33, $33, $33, $33, $33
    BatRow16 $440, $33, $33, $33, $33, $33, $33, $33, $33
    BatRow16 $450, $33, $33, $33, $33, $33, $33, $33, $33
    BatRow16 $460, $33, $33, $33, $33, $33, $33, $33, $33
    BatRow16 $470, $33, $33, $33, $33, $33, $33, $33, $33
    BatRow16 $480, $33, $33, $33, $33, $33, $33, $33, $33
    BatRow16 $490, $33, $33, $33, $33, $33, $33, $33, $33
    BatRow16 $4A0, $33, $33, $33, $33, $33, $33, $33, $33
    BatRow16 $4B0, $33, $33, $33, $33, $33, $33, $33, $33
    BatRow16 $4C0, $33, $33, $33, $33, $33, $33, $33, $33
    BatRow16 $4D0, $33, $33, $33, $33, $33, $33, $33, $33
    BatRow16 $4E0, $33, $33, $33, $33, $33, $33, $33, $33
    BatRow16 $4F0, $33, $33, $33, $33, $33, $33, $33, $33
track19Grid810DData:
    BatRow16 $500, $45, $54, $55, $55, $75, $77, $55, $54
    BatRow16 $510, $45, $54, $55, $55, $77, $77, $55, $55
    BatRow16 $520, $44, $44, $55, $55, $77, $77, $55, $55
    BatRow16 $530, $44, $44, $54, $55, $77, $77, $57, $45
    BatRow16 $540, $44, $44, $44, $45, $77, $77, $54, $64
    BatRow16 $550, $44, $44, $44, $44, $77, $47, $44, $66
    BatRow16 $560, $44, $44, $44, $44, $55, $44, $64, $66
    BatRow16 $570, $44, $44, $55, $44, $44, $44, $64, $66
    BatRow16 $580, $44, $54, $55, $44, $44, $44, $66, $66
    BatRow16 $590, $44, $54, $55, $45, $44, $44, $66, $66
    BatRow16 $5A0, $44, $54, $55, $45, $64, $66, $66, $66
    BatRow16 $5B0, $44, $54, $55, $44, $64, $66, $66, $66
    BatRow16 $5C0, $44, $54, $55, $44, $64, $66, $66, $66
    BatRow16 $5D0, $44, $54, $55, $44, $64, $66, $66, $66
    BatRow16 $5E0, $44, $54, $55, $44, $64, $66, $66, $66
    BatRow16 $5F0, $44, $44, $45, $44, $66, $66, $66, $66
track19Grid81AAData:
    BatRow16 $600, $88, $88, $88, $88, $88, $88, $88, $88
    BatRow16 $610, $88, $88, $88, $88, $88, $88, $88, $88
    BatRow16 $620, $88, $88, $88, $88, $88, $88, $88, $88
    BatRow16 $630, $88, $88, $88, $88, $88, $88, $88, $88
    BatRow16 $640, $88, $88, $88, $88, $88, $88, $88, $88
    BatRow16 $650, $88, $88, $88, $88, $88, $88, $88, $88
    BatRow16 $660, $88, $88, $88, $88, $88, $88, $88, $88
    BatRow16 $670, $88, $88, $88, $88, $88, $88, $88, $88
    BatRow16 $680, $88, $88, $88, $88, $88, $88, $88, $88
    BatRow16 $690, $88, $88, $88, $88, $88, $88, $88, $88
    BatRow16 $6A0, $88, $88, $88, $88, $88, $88, $88, $88
    BatRow16 $6B0, $88, $88, $88, $88, $88, $88, $88, $88
    BatRow16 $6C0, $88, $88, $88, $88, $88, $88, $88, $88
    BatRow16 $6D0, $88, $88, $88, $88, $88, $88, $88, $88
    BatRow16 $6E0, $88, $88, $88, $88, $88, $88, $88, $88
    BatRow16 $6F0, $88, $88, $88, $88, $88, $88, $88, $88
track19Grid84C0Data:
    BatRow16 $600, $55, $55, $55, $55, $55, $55, $55, $55
    BatRow16 $610, $55, $55, $55, $55, $55, $55, $55, $55
    BatRow16 $620, $55, $55, $55, $55, $55, $55, $55, $55
    BatRow16 $630, $55, $55, $55, $55, $55, $55, $55, $55
    BatRow16 $640, $55, $55, $55, $55, $55, $55, $55, $55
    BatRow16 $650, $55, $55, $55, $55, $55, $55, $55, $55
    BatRow16 $660, $55, $55, $55, $55, $55, $55, $55, $55
    BatRow16 $670, $55, $55, $55, $55, $55, $55, $55, $55
    BatRow16 $680, $55, $55, $55, $55, $55, $55, $55, $55
    BatRow16 $690, $55, $55, $55, $55, $55, $55, $55, $55
    BatRow16 $6A0, $55, $55, $55, $55, $55, $55, $55, $55
    BatRow16 $6B0, $55, $55, $55, $55, $55, $55, $55, $55
    BatRow16 $6C0, $55, $55, $55, $55, $55, $55, $55, $55
    BatRow16 $6D0, $55, $55, $55, $55, $55, $55, $55, $55
    BatRow16 $6E0, $55, $55, $55, $55, $55, $55, $55, $55
    BatRow16 $6F0, $55, $55, $55, $55, $55, $55, $55, $55
    jsr $708F
    tma #$20
    pha
    lda $241F
    tam #$20
    lda $B538
    sta $5604
    asl
    sta $CEEA
    lda $B539
    sta $5605
    tay
    lda #$3A
    sta $CEE6
    lda #$B5
    sta $CEE7
M19_0AECE:
    sei
    st0 #$00
    stz.b $33
    lda $2444
    sta.w $0002
    lda $2445
    sta.w $0003
    st0 #$02
    lda #$02
    sta.b $33
    tia $B53A,$0002,$0038
    cli
    clc
    lda $CEE6
    adc $CEEA
    sta $CEE6
    bcc M19_0AEFC
    inc $CEE7
M19_0AEFC:
    clc
    lda $2444
    adc $2870
    sta $2444
    bcc M19_0AF0B
    inc $2445
M19_0AF0B:
    dey
    bne M19_0AECE
    lda $CEE6
    sta.b $04
    lda $CEE7
    clc
    adc #$20
    sta.b $05
    sei
    st0 #$0F
    lda #$0F
    sta.b $33
    st1 #$11
    st2 #$00
    pla
    tam #$20
    clx
    cli
    rts
    lda $C114
    cmp #$40
    bne M19_0AF7E
    lda $7C1A
    cmp #$03
    beq M19_0AF3E
    cmp #$06
    bne M19_0AF7E
M19_0AF3E:
    lda.b $66
    beq M19_0AF7E
    lda.b $64
    beq M19_0AF7E
    lda.b $65
    beq M19_0AF7E
    lda $2439
    ora $243A
    ora $29A8
    ora $29B7
    ora $2083
    ora $2992
    ora $5D53
    ora $2070
    ora $207A
    ora $207D
    ora $286F
    ora $7A82
    ora.b $69
    bne M19_0AF7E
    lda #$01
    sta $CF9D
    tii $CF96,$50CB,$0007
M19_0AF7E:
    rts
    lda $CF9D
    beq M19_0AF7E
    stz $CF9D
    tii $CF8E,$50CB,$0007
    tia $244B,$0404,$0400
    rts
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    .db $00
    tii $D022,$C1CA,$0004
    tii $D026,$C0D3,$0003
    tii $D029,$C18C,$0003
    lda #$C0
    tsb.b $F3
    rts
    tii $D030,$C0D3,$0003
    lda #$0C
    sta $5C4E
    inc $D037
    lda #$C0
    trb.b $F3
    rts
    tii $D02C,$C1CA,$0004
    lda.b $F3
    and.b $24
    and #$3F
    rts
    lda #$0C
    ldx $5BF3
    beq M19_0AFE6
    lda #$0D
    sta $D036
M19_0AFE6:
    sta $5C4E
    rts
    sta $C2D9
    bit #$20
    beq M19_0B021
    lda $D036
    beq M19_0B011
    stz $D036
    st0 #$10
    st1 #$00
    sta.w $0003
    st0 #$11
    st1 #$00
    st2 #$0C
    st0 #$12
    st1 #$FF
    st2 #$00
    lda.b $33
    sta.w $0000
M19_0B011:
    tst #$FF,$D037
    beq M19_0B021
    stz $D037
    tii $D033,$C18C,$0003
M19_0B021:
    rts
; Copy four bytes to $C1CA and three each to $C0D3 and $C18C. Restore the same lengths below.
; Exclude $D036 and $D037 from the last STA copy. The IRQ reads those bytes as state.
M19_0B022_installC1CA:
    jsr $CFCC
    nop
M19_0B026_installC0D3:
    jmp $CFDA
M19_0B029_installC18C:
    jsr $CFEA
M19_0B02C_restoreC1CA:
    lda.b $F3
    and.b $24
M19_0B030_restoreC0D3:
    rts
    nop
    nop
M19_0B033_restoreC18C:
    sta $C2D9
M19_0B036_savedControl: .db $00
M19_0B037_restorePending: .db $00
    jsr $C11D
    lda $2066
    beq M19_0B050
    stz $278D
    stz $278E
    lda #$FF
    sta $27A9
    lda #$01
    sta $27AA
M19_0B050:
    rts
    lda.w $0000
    bit #$20
    beq M19_0B089
    sta $5023
    cmp #$2C
    bne M19_0B086
    phx
    tsx
    lda $210C,x
    cmp #$7E
    bne M19_0B074
    lda $210B,x
    cmp #$5D
    bne M19_0B082
    jsr $D08A
    bra M19_0B07F
M19_0B074:
    cmp #$7F
    bne M19_0B082
    lda $210B,x
    cmp #$8D
    bne M19_0B082
M19_0B07F:
    jsr $D08A
M19_0B082:
    plx
    lda $5023
M19_0B086:
    jmp $D08A
M19_0B089:
    rts
    inc $5024
    bne M19_0B092
    inc $5025
M19_0B092:
    rts
    lda #$01
    sta $22D2
    tma #$20
    pha
    lda #$86
    tam #$20
    lda $A3AA
    tax
    pla
    tam #$20
    cpx #$00
    beq M19_0B0C1
    tii $D0C7,$C189,$0003
    lda $C116
    dea
    jsr $C176
    lda.b $F3
    and.b $24
    ora #$04
    jsr $C16A
M19_0B0C1:
    pla
    plp
    pha
    jmp $571D
    jsr $D0CD
    jsr $D051
    lda.w $0000
    bit #$20
    bne M19_0B0E7
    bit #$04
    beq M19_0B0F1
    pha
    lda.b $F3
    and.b $24
    and #$3F
    ora #$40
    jsr $C16A
    pla
    and #$FB
M19_0B0E7:
    tii $D0CA,$C189,$0003
    jmp $D054
M19_0B0F1:
    rts
    tii $D102,$C16A,$0003
    rts
    tii $D105,$C16A,$0003
    rts
T19_C16AJump:
    jmp $D108
T19_C16ARestore:
    st0 #$05
    .db $8D ; leave the STA operand at $C16D
M19_0B108:
    ora #$40
    st0 #$05
    sta.w $0002
    rts
    php
    pha
    sty $C1E2
    cpy #$44
    bne M19_0B129
    tii $D14F,$C26C,$0005
    tii $D154,$C206,$0004
    bra M19_0B14C
M19_0B129:
    tii $D158,$C26C,$0005
    tii $D15D,$C206,$0004
    lda $D1E1
    beq M19_0B145
    stz $D1E1
    lda $D1E2
    jsr $C176
M19_0B145:
    tii $D19D,$D051,$0003
M19_0B14C:
    pla
    plp
    rts
    jmp $D161
    nop
    nop
    jmp $D18F
    nop
    lda #$03
    sta $C2DA
    lda.b $F3
    and.b $24
    lda $C115
    beq M19_0B187
    lda $C116
    sta $D1E2
    lda #$01
    sta $D1E1
    tii $D19A,$D051,$0003
    lda #$03
    sta $C2DA
    lda $C115
    dea
    jsr $C176
    jmp $C280
M19_0B187:
    lda #$03
    sta $C2DA
    jmp $C271
    lda.b $F3
    and.b $24
    and #$3B
    ora #$40
    jmp $C20C
    jsr $D1A0
    lda.w $0000
    lda.w $0000
    pha
    lda $D1E1
    beq M19_0B1DF
    lda $C2DA
    cmp #$03
    bne M19_0B1D5
    pla
    pha
    bit #$04
    beq M19_0B1DF
    stz $D1E1
    tii $D19D,$D051,$0003
    lda $D1E2
    jsr $C176
    lda.b $F3
    and.b $24
    and #$3F
    ora #$04
    jsr $C16A
    pla
    and #$FB
    rts
M19_0B1D5:
    stz $D1E1
    tii $D19D,$D051,$0003
M19_0B1DF:
    pla
    rts
T19_PendingC176: .db 0
T19_SavedC116: .db 0
    .dsb $D400-$D1E3,0 ; space up to cue 14
T19_Cue14_Packet:
    .dw $3D80, $3D40, $3D00, $3CC0, $3C80, $3C40, $3C00, $2D80, $2D40
    .dsb 465,0
T19_Cue21_Packet:
    .dw $5E80, $5E40, $5DC0, $5D80, $5C40, $5C00, $5BC0, $5B80, $5B40
    .dsb 464,0
T19_Cue30_Packet:
    .dw $7DC0, $7D40, $7CC0, $7C80, $7C40, $5340, $5300, $52C0, $5280
    .dsb 443,0
T19_Cue17_Packet:
    .dw $4FC0, $4F80, $4F40, $4F00, $4EC0, $4E80, $4E40, $4E00
    .dsb 420,0
T19_Cue02_Packet:
    .dw $7E40, $7E00, $7C40, $7640, $7180, $7100, $70C0, $7080
    .dsb 418,0
T19_Cue26_Packet:
    .dw $7DC0, $7D40, $7CC0, $7C80, $7C40, $7C00, $7080, $7000
    .dsb 415,0
T19_Cue19_Packet:
    .dw $71C0, $7140, $5E80, $5E40, $5DC0, $5D80, $5C40
    .dsb 327,0
T19_UnusedAfterCue19: ; Outside the cell count, preserve bank contents.
    .db $81, $01, $66, $8E
.ends

.bank 18 slot 0
.org $0000
.section "M19_00C000_0550" force
M19_0C000:
    php
    sei
    tii $A5C0,$5000,$0042
    tii $A057,$51BC,$0005
    tii $A05C,$5C46,$0003
    tii $A05F,$5C62,$0004
    tii $A063,$5CB9,$0003
    tii $A604,$7C1B,$004D
    tma #$40
    pha
    lda #$85
    tam #$40
    tii $A066,$C189,$0003
    pla
    tam #$40
    stz $A3A9
    stz $A3AA
    stz $A3AB
    stz $A3AE
    stz $A3AD
    stz $5024
    stz $5025
    jsr $BF50
    plp
    rts
    jsr $5000
    nop
    nop
    jsr $5013
    jsr $5019
    nop
    jmp $5027
    jsr $D051
    lda $5023
    beq M19_0C080
    sta $A3BB
    stz $5023
    jsr $A08C
    jsr $A32C
    jsr $BF61
    jsr $A104
M19_0C080:
    lda $A3A9
    ora $A3AA
    beq M19_0C08B
    jsr $A384
M19_0C08B:
    rts
    lda $A3A9
    cmp $A3AA
    beq M19_0C0AE
    sta $A3AA
    cmp #$00
    beq M19_0C09F
    ldy #$44
    bra M19_0C0A1
M19_0C09F:
    ldy #$04
M19_0C0A1:
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $D110
    pla
    tam #$40
M19_0C0AE:
    rts
M19_0C0AF:
    ldx $A3AB
    cpx #$22
    bcs M19_0C0F8
    lda $3EF3
    cmp $A6BA,x
    bcc M19_0C0CD
    bne M19_0C0C8
    lda $3EF2
    cmp $A698,x
    bcc M19_0C0CD
M19_0C0C8:
    inc $A3AB
    bra M19_0C0AF
M19_0C0CD:
    lda $3EF3
    cmp $A676,x
    bcc M19_0C0F8
    bne M19_0C0DF
    lda $3EF2
    cmp $A654,x
    bcc M19_0C0F8
M19_0C0DF:
    txa
    ina
    cmp $A3A9
    beq M19_0C103
    cmp $A3AD
    bne M19_0C103
    sta $A3A9
    tii $A470,$A400,$0070
    jmp $A2A5
M19_0C0F8:
    lda $A3A9
    beq M19_0C103
    stz $A3A9
    jmp $A2A5
M19_0C103:
    rts
    ldx $A3AB
    txa
    ina
    cmp $A3A9
    bne M19_0C10F
    inx
M19_0C10F:
    cpx #$22
    bcs M19_0C188
    txa
    ina
    cmp $A3AD
    beq M19_0C188
    cmp $A3AC
    beq M19_0C158
    sta $A3AC
    lda $A720,x
    sta $A3AF
    lda $A742,x
    sta $A3B0
    lda $A764,x
    sta $A3B1
    lda $A786,x
    sta $A3B2
    stz $A3B3
    stz $A3AE
    stz $A3B9
    lda #$08
    sta $A3B7
    lda $A7A8,x
    sta $A3B8
    stz $A470
    tii $A470,$A471,$006F
M19_0C158:
    lda $3EF1
    cmp $A6FE,x
    bcc M19_0C188
    bne M19_0C16A
    lda $3EF0
    cmp $A6DC,x
    bcc M19_0C188
M19_0C16A:
    lda $A3AE
    cmp $A7CA,x
    bcs M19_0C182
    phx
    jsr $A189
    plx
    inc $A3AE
    lda $A3AE
    cmp $A7CA,x
    bcc M19_0C188
M19_0C182:
    lda $A3AC
    sta $A3AD
M19_0C188:
    rts
    tii $20E8,$A3BC,$0004
    tma #$40
    pha
    lda $A3B1
    tam #$40
    lda $A3AF
    sta.b $E8
    lda $A3B0
    sta.b $E9
    cly
    jsr $A1D8
    tya
    clc
    adc $A3AF
    sta $A3AF
    bcc M19_0C1B3
    inc $A3B0
M19_0C1B3:
    pla
    tam #$40
    st0 #$00
    lda $A3B4
    sta.w $0002
    lda $A3B5
    sta.w $0003
    st0 #$02
    lda #$C0
    ldy #$A3
    jsr $BF00
    jsr $A23D
    tii $A3BC,$20E8,$0004
    rts
    lda ($E8),y
    pha
    sta $A3B6
    and #$04
    beq M19_0C1F0
    lda #$18
    sta $A3B7
    lda $A3B8
    sta $A3B2
    stz $A3B3
M19_0C1F0:
    lda $A3B6
    and #$38
    lsr
    lsr
    lsr
    clc
    adc $A3B2
    sta $A3B2
    bcc M19_0C204
    inc $A3B3
M19_0C204:
    pla
    and #$C0
    sta $A3B4
    iny
    lda ($E8),y
    sta $A3B5
    iny
    clx
M19_0C212:
    lda ($E8),y
    bmi M19_0C228
    iny
    sta $A3BA
M19_0C21A:
    lda ($E8),y
    iny
    sta $A3C0,x
    inx
    dec $A3BA
    bne M19_0C21A
    bra M19_0C238
M19_0C228:
    iny
    and #$7F
    sta $A3BA
    cla
M19_0C22F:
    sta $A3C0,x
    inx
    dec $A3BA
    bne M19_0C22F
M19_0C238:
    cpx #$40
    bcc M19_0C212
    rts
    tst #$02,$A3B6
    bne M19_0C296
    ldx $A3B9
    lda $A3B7
    sta $A470,x
    lda #$01
    sta $A471,x
    lda $A3B2
    sta $A472,x
    clc
    adc #$10
    sta $A3B2
    lda $A3B3
    sta $A473,x
    adc #$00
    sta $A3B3
    ldy #$05
M19_0C26A:
    lsr $A3B5
    ror $A3B4
    dey
    bne M19_0C26A
    lda $A3B4
    sta $A474,x
    lda $A3B5
    sta $A475,x
    lda #$8A
    sta $A476,x
    lda $A3B6
    and #$01
    beq M19_0C28E
    inc $A477,x
M19_0C28E:
    txa
    clc
    adc #$08
    sta $A3B9
    rts
M19_0C296:
    lda $A3B2
    clc
    adc #$10
    sta $A3B2
    bcc M19_0C2A4
    inc $A3B3
M19_0C2A4:
    rts
    jsr $A2B4
    lda $7C1A
    cmp #$04
    bne M19_0C2B9
    jsr $A2B4
    bra M19_0C2B9
    clx
M19_0C2B5:
    dex
    bne M19_0C2B5
    rts
M19_0C2B9:
    lda #$0C
    jsr $A2CB
    lda #$0D
    jsr $A2CB
    tst #$FF,$5026
    beq M19_0C2E6
    lda #$0E
    st0 #$00
    st1 #$00
    sta.w $0003
    st0 #$02
    ldx #$00
    ldy #$A4
    lda $A3A9
    bne M19_0C2E1
    ldx #$E0
    ldy #$A4
M19_0C2E1:
    lda #$70
    jmp $BF2E
M19_0C2E6:
    rts
    lda.b $F3
    and #$C0
    cmp #$C0
    bne M19_0C2F8
    tst #$FF,$5026
    beq M19_0C2E6
    jmp $A343
M19_0C2F8:
    lda $A3AA
    beq M19_0C2E6
    lda #$01
    sta $5026
    lda #$0E
    jsr $A2CB
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $D0F2
    pla
    tam #$40
    tii $A326,$50B9,$0003
    lda #$0E
    sta $5CC1
    jsr $A376
    jmp $A37E
    jsr $7C47
    jsr $5BE9
    tst #$FF,$5026
    beq M19_0C2E6
    lda.b $F3
    and #$C0
    cmp #$C0
    bne M19_0C2E6
    tst #$08,$A3BB
    bne M19_0C343
    jsr $A2B4
M19_0C343:
    stz $5026
    tii $A329,$50B9,$0003
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $D0FA
    pla
    tam #$40
    lda #$0C
    sta $5CC1
    jsr $A376
    st0 #$00
    st1 #$00
    st2 #$0E
    st0 #$02
    lda #$70
    ldx #$50
    ldy #$A5
    jsr $BF2E
    jmp $A37E
    st0 #$13
    st1 #$00
    sta.w $0003
    rts
    lda.b $33
    sta.w $0000
    rts
    lda #$A1
    sta $0402
    lda #$01
    sta $0403
    stz $0404
    stz $0405
    lda #$AF
    sta $0402
    lda #$01
    sta $0403
    lda #$FF
    sta $0404
    lda #$01
    sta $0405
    rts
T19_visibleCaption: .db 0
T19_latchedCaption: .db 0
T19_nextCaption: .db 0
T19_preparingCue: .db 0
T19_preparedCue: .db 0
T19_preparedTiles: .db 0
T19_dataPointer: .dw 0
T19_dataBank: .db 0
T19_tileX: .dw 0
T19_tilePattern: .dw 0
T19_groupFlags: .db 0
T19_groupY: .db 0
T19_secondLineX: .db 0
T19_queuedRecordOffset: .db 0
T19_runLength: .db 0
T19_lastPhysicalStatus: .db 0
T19_previousPointers: .dsb 4,0
T19_tilePlanes: .dsb 64,0
T19_captionSat: .dsb 14*8,0
T19_queuedSat: .dsb 14*8,0
T19_blankSat: .dsb 14*8,0
.ends

.bank 18 slot 0
.org $05C0
.section "M19_00C5C0_19B1" force
M19_0C5C0:
    tma #$20
    pha
    lda #$86
    tam #$20
    jsr $A069
    pla
    tam #$20
    lda.b $33
    sta.w $0000
    rts
    jsr $7AD5
    lda #$38
    rts
    lda #$20
    bbr0 $1F,M19_0C5E0
    lda #$12
M19_0C5E0:
    sta.b $1E
    rts
    .db $00, $00, $00, $00, $C0, $90
    bne M19_0C5FC
    tma #$40
    pha
    lda #$87
    tam #$40
    jsr $CA60
    pla
    tam #$40
    jmp $503C
    nop
M19_0C5FC:
    jsr $7AE6
    jmp $5CBC
    .db $00, $00
    php
    sei
    tma #$40
    pha
    lda #$85
    tam #$40
    jmp $D093
    stz $204B
    bra M19_0C61F
    lda #$C0
    tsb.b $F3
    bra M19_0C61F
    lda #$C0
    trb.b $F3
M19_0C61F:
    jmp $3F29
    jsr $A948
    stx.b $53
    jsr $E720
    ldx #$68
    tam #$20
    plp
    rts
    jsr $5BE9
    ora #$40
    rts
    tst #$FF,$5026
    beq M19_0C64E
    phx
    phy
    ldy #$03
M19_0C640:
    clx
M19_0C641:
    dex
    bne M19_0C641
    dey
    bne M19_0C640
    ldx #$5E
M19_0C649:
    dex
    bne M19_0C649
    ply
    plx
M19_0C64E:
    jmp $5044
T19_BeforeShowTimes: .dsb 3,0
T19_ShowTimeLo:
    .db $F3, $99, $6C, $F4, $28, $09, $B7, $58, $AC, $4C, $15, $89, $75, $1B, $D2, $50
    .db $4F, $F5, $3A, $C4, $C5, $D1, $A6, $60, $A6, $39, $32, $26, $8D, $00, $01, $6C
    .db $44, $27
T19_ShowTimeHi:
    .db $01, $02, $03, $03, $05, $06, $06, $07, $07, $08, $09, $09, $0A, $0B, $0B, $0C
    .db $0D, $0D, $0E, $0E, $0F, $10, $11, $12, $13, $14, $15, $16, $16, $17, $18, $18
    .db $19, $1B
T19_HideTimeLo:
    .db $1C, $29, $CE, $69, $CC, $A8, $45, $9C, $43, $F9, $76, $33, $F2, $9C, $3E, $03
    .db $B9, $32, $9B, $8C, $4D, $78, $41, $43, $2A, $F2, $F2, $70, $F6, $BC, $42, $32
    .db $15, $61
T19_HideTimeHi:
    .db $02, $03, $03, $04, $05, $06, $07, $07, $08, $08, $09, $0A, $0A, $0B, $0C, $0D
    .db $0D, $0E, $0E, $0F, $10, $11, $12, $13, $14, $14, $15, $16, $16, $17, $18, $19
    .db $1A, $1B
; Use one cue index across the split preparation times, pointer bytes, bank and capacity tables.
T19_PrepareTimeLo:
    .db $CD, $72, $45, $CC, $00, $E2, $8F, $31, $85, $24, $EE, $61, $4E, $F4, $AB, $28
    .db $28, $CD, $12, $9D, $9D, $A9, $7E, $39, $7E, $12, $0A, $FF, $65, $D9, $DA, $45
    .db $1D, $00
T19_PrepareTimeHi:
    .db $01, $02, $03, $03, $05, $05, $06, $07, $07, $08, $08, $09, $0A, $0A, $0B, $0C
    .db $0D, $0D, $0E, $0E, $0F, $10, $11, $12, $13, $14, $15, $15, $16, $16, $17, $18
    .db $19, $1B
T19_CaptionPtrLo:
    .db $7C, $46, $56, $DD, $42, $96, $00, $0D, $5A, $91, $A4, $00, $ED, $00, $DF, $79
    .db $92, $63, $A7, $A6, $E3, $D2, $41, $7B, $AC, $F8, $15, $77, $88, $C5, $34, $D1
    .db $98, $6B
T19_CaptionPtrHi:
    .db $DF, $DB, $AB, $AC, $B1, $DD, $A8, $BA, $D9, $D1, $B2, $C0, $B3, $D4, $AF, $DB
    .db $D9, $AE, $DE, $C4, $D5, $CE, $D4, $CB, $A9, $DC, $C8, $B6, $B7, $D7, $B5, $D6
    .db $B8, $B9
T19_CaptionBank:
    .db $84, $85, $86, $86, $86, $84, $86, $86, $84, $84, $86, $84, $86, $85, $86, $84
    .db $85, $86, $85, $84, $85, $84, $84, $84, $86, $85, $84, $86, $86, $85, $86, $84
    .db $86, $86
T19_CaptionFirstX:
    .db $92, $5C, $62, $62, $67, $56, $5F, $86, $54, $5C, $72, $48, $6B, $53, $69, $4D
    .db $5F, $6B, $68, $54, $59, $3B, $3F, $72, $5F, $59, $57, $7E, $78, $56, $72, $78
    .db $80, $86
T19_CaptionLastX:
    .db $92, $5C, $62, $62, $67, $56, $5F, $86, $54, $7A, $72, $41, $6B, $53, $69, $4D
    .db $5F, $6B, $68, $62, $59, $3B, $3F, $4D, $5F, $59, $6B, $7E, $78, $56, $72, $65
    .db $80, $86
T19_CaptionCapacity:
    .db $02, $08, $08, $08, $07, $09, $08, $03, $0A, $0D, $06, $16, $06, $09, $07, $0A
    .db $08, $07, $07, $12, $09, $0D, $0C, $10, $08, $08, $11, $05, $05, $09, $06, $0C
    .db $04, $03
    .dsb 20, $00
T19_Cue07_Packet:
    .dw $7F80, $7F40, $7F00, $7EC0, $7E80, $7E40, $7E00, $7DC0
    .dsb 412,0
T19_Cue25_Packet:
    .dw $5DC0, $5D80, $57C0, $5780, $5740, $5700, $56C0, $5680
    .dsb 410,0
T19_Cue03_Packet:
    .dw $7F40, $7EC0, $6FC0, $6F80, $6F40, $6F00, $6EC0, $6E80
    .dsb 375,0
T19_Cue04_Packet:
    .dw $7F80, $7F00, $7E40, $7E00, $7DC0, $7D80, $7D40, $7D00
    .dsb 374,0
T19_Cue18_Packet:
    .dw $4DC0, $4D80, $4D40, $4D00, $4CC0, $4C80, $4C40
    .dsb 366,0
T19_Cue15_Packet:
    .dw $4FC0, $4F80, $4F40, $4F00, $4EC0, $4E80, $4E40
    .dsb 341,0
T19_Cue05_Packet:
    .dw $6FC0, $6F80, $6F40, $6F00, $6EC0, $6E80, $6E40
    .dsb 340,0
T19_Cue11_Packet:
    .dw $7F80, $7F40, $7F00, $7EC0, $7E80, $7E40
    .dsb 317,0
T19_Cue13_Packet:
    .dw $7F80, $7F40, $7F00, $7EC0, $7E80, $7E40
    .dsb 315,0
T19_Cue31_Packet:
    .dw $7C00, $7080, $7000, $53C0, $5380, $5240
    .dsb 311,0
T19_Cue28_Packet:
    .dw $7DC0, $7D40, $7CC0, $7C80, $7C40
    .dsb 263,0
T19_Cue29_Packet:
    .dw $7C00, $7080, $7000, $53C0, $5380
    .dsb 262,0
T19_Cue33_Packet:
    .dw $7C00, $7080, $7000, $53C0
    .dsb 203,0
T19_Cue34_Packet:
    .dw $5380, $5340, $5300
    .dsb 156,0
T19_Cue08_Packet:
    .dw $7D80, $7D40, $7D00
    .dsb 155,0
    .dsb 1106, 0
M19_0DF00_sharedSubtitleTile:
    EmitSharedSubtitleOutput
    .dsb 13,$FF ; gap before the next entry
M19_0DF50:
    jsr $A2B9
    tma #$40
    pha
    lda #$87
    tam #$40
    jsr $C600
    pla
    tam #$40
    rts
    tma #$40
    pha
    lda #$87
    tam #$40
    jsr $C697
    pla
    tam #$40
    jmp $A0AF
.ends

.bank 19 slot 0
.org $0600
.section "M19_00E600_0978" force
; Install the two RAM fragments and the three-byte hook before enabling clock state.
M19_0E600_CddaClock:
    tii $CF08,$3E90,$0066
    tii $CA3B,$3F29,$0025
    tii $CA32,$523B,$0003
    lda #$01
    sta $3EF4
    sta $C9D1
    stz $C9AC
    stz $C9AA
    rts
    jsr $C858
    tii $CA35,$523B,$0003
    tii $CA38,$7C36,$0003
    stz $3EF4
    rts
    lda $3EF4
    cmp #$01
    bne M19_0E68B
    php
    sei
    lda.b $02
    sta $C9D7
    lda.b $03
    sta $C9D8
    plp
    tya
    sec
    sbc $C9D7
    beq M19_0E65E
    cmp #$01
    bne M19_0E669
    txa
    clc
    adc #$3C
    bra M19_0E65F
M19_0E65E:
    txa
M19_0E65F:
    sec
    sbc $C9D8
    bcc M19_0E684
    cmp #$10
    bcc M19_0E684
M19_0E669:
    lda #$80
    sta $3EF4
    lda $5024
    sta $C9AB
    lda #$01
    sta $C9AA
    jsr $C8B8
    bcc M19_0E685
    inc $C9DB
    stz $3EF4
M19_0E684:
    rts
M19_0E685:
    lda #$01
    sta $3EF4
    rts
M19_0E68B:
    php
    sei
    lda $3EF5
    bne M19_0E694
    plp
    rts
M19_0E694:
    jmp $C79B
    lda $C9AA
    bne M19_0E6AC
    lda $C9DF
    cmp #$0A
    bne M19_0E6AC
    lda $5024
    sta $C9AB
    inc $C9AA
M19_0E6AC:
    lda $C9DB
    beq M19_0E6F3
    cmp #$02
    bne M19_0E6BA
    jsr $C867
    bcc M19_0E6ED
M19_0E6BA:
    stz $C9DB
    lda #$00
    ldx $C9AA
    beq M19_0E6CD
    lda $5024
    sec
    sbc $C9AB
    and #$0F
M19_0E6CD:
    tax
    lda $C9AE,x
    sta $C9AD
    lda $C9CE
    clc
    adc $C9BE,x
    sta $3EF0
    lda $C9CF
    adc #$00
    sta $3EF1
    lda #$01
    sta $C9AC
    bra M19_0E70E
M19_0E6ED:
    stz $C9DB
    stz $C9D9
M19_0E6F3:
    lda $C9AC
    beq M19_0E70E
    lda $C9AD
    clc
    adc #$41
    sta $C9AD
    lda $3EF0
    adc #$01
    sta $3EF0
    bcc M19_0E70E
    inc $3EF1
M19_0E70E:
    lda $3EF5
    beq M19_0E71E
    dec $C9DA
    bne M19_0E734
    jsr $C858
    stz $C9D9
M19_0E71E:
    lda $C9D9
    cmp #$01
    beq M19_0E731
    lda $3EF4
    bne M19_0E734
    lda #$01
    sta $3EF4
    bra M19_0E734
M19_0E731:
    jsr $C74A
M19_0E734:
    lda $3EF0
    clc
    adc #$03
    sta $3EF2
    lda $3EF1
    adc #$00
    sta $3EF3
    rts
    ply
    plx
    plp
    rts
    lda $C9D9
    bmi M19_0E794
    lda $3EF5
    bne M19_0E794
    lda $22A4
    bne M19_0E794
    lda $1800
    bmi M19_0E795
    stz $C9AA
    lda $1802
    and #$1F
    sta $C9DC
    sta $1802
    lda #$81
    sta $1801
    sta $1800
    stz $C9DE
    stz $C9DF
    stz $C9E0
    lda #$FF
    sta $C9E1
    lda #$40
    sta $C9DD
    lda #$08
    sta $C9DA
    inc $3EF5
    lda #$18
    jmp $C857
M19_0E794:
    rts
M19_0E795:
    lda #$FF
    sta $C9D9
    rts
    phx
    phy
    lda #$08
    sta $C9D6
    lda $3EF5
    bne M19_0E7AA
    jmp $C854
M19_0E7AA:
    lda $1800
    and #$F8
    tax
    lda $C9E0
    beq M19_0E7C4
    txa
    and #$40
    bne M19_0E828
M19_0E7BA:
    lda #$80
    trb $1802
    stz $C9E0
    bra M19_0E819
M19_0E7C4:
    txa
    bmi M19_0E7D2
    lda $C9DF
    bne M19_0E7CF
    jmp $C828
M19_0E7CF:
    jmp $C838
M19_0E7D2:
    txa
    and #$40
    beq M19_0E828
    cpx #$D0
    bne M19_0E7ED
    ldx $C9DF
    cpx #$0A
    bcs M19_0E84E
    lda $C9E2,x
    sta $1801
    inc $C9DF
    bra M19_0E80A
M19_0E7ED:
    lda $1801
    cpx #$C8
    bne M19_0E803
    ldx $C9DE
    cpx #$0A
    bcs M19_0E84E
    sta $C9EC,x
    inc $C9DE
    bra M19_0E80A
M19_0E803:
    cpx #$D8
    bne M19_0E80A
    sta $C9E1
M19_0E80A:
    lda #$80
    tsb $1802
    inc $C9E0
    lda $1800
    and #$40
    beq M19_0E7BA
M19_0E819:
    lda #$40
    sta $C9DD
    dec $C9D6
    beq M19_0E832
    jmp $C7AA
    bra M19_0E832
M19_0E828:
    dec $C9D6
    beq M19_0E830
    jmp $C7AA
M19_0E830:
    bra M19_0E832
M19_0E832:
    cla
    jsr $C857
    bra M19_0E854
    lda $C9DE
    cmp #$0A
    bne M19_0E84E
    lda $C9E1
    bne M19_0E84E
    jsr $C867
    bcc M19_0E84E
    inc $C9DB
    bra M19_0E851
M19_0E84E:
    jsr $C795
M19_0E851:
    jsr $C858
M19_0E854:
    jmp $C746
    rts
    lda $3EF5
    beq M19_0E866
    lda $C9DC
    sta $1802
    stz $3EF5
M19_0E866:
    rts
    lda $C9EC
    bne M19_0E8B6
    lda $C9EE
    cmp #$19
    bne M19_0E8B6
    lda $C9F2
    jsr $C90C
    cmp #$4B
    bcs M19_0E8B6
    sta $C9D5
    lda $C9F1
    jsr $C90C
    cmp #$3C
    bcs M19_0E8B6
    tay
    lda $C9F0
    cmp #$04
    bcs M19_0E8B6
    tax
    lda $C92A,y
    clc
    adc $C9D5
    sta $C9D5
    lda $C966,y
    adc #$00
    tay
    lda $C9D5
    clc
    adc $C9A2,x
    sta $C9CE
    tya
    adc $C9A6,x
    sta $C9CF
    sec
    rts
M19_0E8B6:
    clc
    rts
    lda $22A4
    bne M19_0E8B6
    lda $1802
    pha
    lda $229B
    pha
    tii $20F8,$C9F6,$0008
    tii $224C,$C9FE,$0034
    lda #$EC
    sta.b $FA
    lda #$C9
    sta.b $FB
    jsr $E01E
    pha
    tii $C9FE,$224C,$0034
    tii $C9F6,$20F8,$0008
    pla
    tax
    pla
    sta $229B
    pla
    and #$1F
    sta $1802
    cpx #$00
    bne M19_0E8B6
    jsr $C867
    bcc M19_0E8B6
    lda $C9D9
    nop
    lda #$01
    sta $C9D9
    rts
    pha
    lsr
    lsr
    lsr
    lsr
    tax
    pla
    and #$0F
    clc
    adc $C91A,x
    rts
T19_ClockData:
    EventClockData
    jmp $3E90
; Restore three bytes per record. Leave any trailing instruction bytes in destination RAM.
M19_0EA35_nativeCounter: .db $64,$03,$64 ; $523B
M19_0EA38_nativeBlankEntry: .db $08,$78,$43 ; $7C36
M19_0EA3B_blankSatBridge: ; copied to $3F29
    php
    sei
    pha
    phx
    phy
    tma #$20
    pha
    lda #$86
    tam #$20
    jsr $A2E7
    pla
    tam #$20
    ply
    plx
    pla
    plp
    rts
    tma #$40
    pha
    lda #$87
    tam #$40
    jsr $CB8C
    pla
    tam #$40
    rts
    phx
    phy
    ldy #$11
M19_0EA64:
    jsr $CA7C
    dey
    bne M19_0EA64
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    ply
    plx
    stz.b $1E
    stz.b $1F
    ldy #$D8
    rts
    lda $3EF5
    bne M19_0EA88
    ldx #$0F
M19_0EA83:
    dex
    bne M19_0EA83
    nop
    rts
M19_0EA88:
    lda $1800
    and #$F8
    tax
    lda $C9E0
    beq M19_0EAAF
    txa
    and #$40
    beq M19_0EA9F
    ldx #$0B
M19_0EA9A:
    dex
    bne M19_0EA9A
    nop
    rts
M19_0EA9F:
    lda #$80
    trb $1802
    stz $C9E0
    ldx #$08
M19_0EAA9:
    dex
    bne M19_0EAA9
    nop
    nop
    rts
M19_0EAAF:
    txa
    bmi M19_0EB13
    lda $C9DF
    bne M19_0EAC1
    lda $C9D6
    ldx #$09
M19_0EABC:
    dex
    bne M19_0EABC
    nop
    rts
M19_0EAC1:
    lda $C9DE
    cmp #$0A
    bne M19_0EADA
    lda $C9E1
    bne M19_0EAE9
    lda #$02
    sta $C9DB
    ldx #$01
M19_0EAD4:
    dex
    bne M19_0EAD4
    nop
    bra M19_0EB04
M19_0EADA:
    stz $C9D9
    lda $C9D6
    ldx #$01
M19_0EAE2:
    dex
    bne M19_0EAE2
    nop
    nop
    bra M19_0EB04
M19_0EAE9:
    stz $C9D9
    ldx #$01
M19_0EAEE:
    dex
    bne M19_0EAEE
    nop
    bra M19_0EB04
M19_0EAF4:
    stz $C9D9
    ldx #$02
M19_0EAF9:
    dex
    bne M19_0EAF9
    bra M19_0EB04
M19_0EAFE:
    stz $C9D9
    lda $C9D6
M19_0EB04:
    lda $C9DC
    sta $1802
    stz $3EF5
    lda $C9D6
    nop
    nop
    rts
M19_0EB13:
    and #$40
    bne M19_0EB1E
    ldx #$0A
M19_0EB19:
    dex
    bne M19_0EB19
    nop
    rts
M19_0EB1E:
    cpx #$D0
    bne M19_0EB41
    ldx $C9DF
    cpx #$0A
    bcs M19_0EAF4
    lda $C9E2,x
    sta $1801
    inc $C9DF
    lda #$80
    tsb $1802
    inc $C9E0
    ldx #$02
M19_0EB3C:
    dex
    bne M19_0EB3C
    nop
    rts
M19_0EB41:
    lda $1801
    cpx #$C8
    bne M19_0EB64
    ldx $C9DE
    cpx #$0A
    bcs M19_0EAFE
    sta $C9EC,x
    inc $C9DE
    lda #$80
    tsb $1802
    inc $C9E0
    ldx #$01
M19_0EB5F:
    dex
    bne M19_0EB5F
    nop
    rts
M19_0EB64:
    cpx #$D8
    bne M19_0EB79
    sta $C9E1
    lda #$80
    tsb $1802
    inc $C9E0
    ldx #$03
M19_0EB75:
    dex
    bne M19_0EB75
    rts
M19_0EB79:
    lda #$80
    tsb $1802
    inc $C9E0
    lda $C9D6
    ldx #$02
M19_0EB86:
    dex
    bne M19_0EB86
    nop
    nop
    rts
    jsr $708F
    lda $2444
    sta $CC33
    lda $2445
    sta $CC34
    lda #$36
    sta $CBBD
    lda #$CC
    sta $CBBE
    ldy #$10
M19_0EBA7:
    sei
    st0 #$00
    lda $CC33
    sta.w $0002
    lda $CC34
    sta.w $0003
    lda #$02
    sta.b $33
    st0 #$02
    tia $CC36,$0002,$0020
    cli
    clc
    lda $CC33
    adc $2870
    sta $CC33
    bcc M19_0EBD3
    inc $CC34
M19_0EBD3:
    clc
    lda $CBBD
    adc #$20
    sta $CBBD
    bcc M19_0EBE1
    inc $CBBE
M19_0EBE1:
    dey
    bne M19_0EBA7
    lda $CC33
    sta.b $04
    lda $CC34
    sta.b $05
    stz.b $0C
    lda #$01
    sta.b $0D
    lda $CE34
    sta.b $0E
    lda $CE35
    sta.b $0F
    and #$F0
    lsr
    lsr
    lsr
    lsr
    sta $CC35
    lda $CE33
    and #$F0
    ora $CC35
    sta.b $10
    clc
    lda.b $08
    adc #$80
    sta.b $08
    bcc M19_0EC1C
    inc.b $09
M19_0EC1C:
    ldy #$1C
M19_0EC1E:
    clx
M19_0EC1F:
    dex
    bne M19_0EC1F
    dey
    bne M19_0EC1E
    ldx #$29
M19_0EC27:
    dex
    bne M19_0EC27
    lda $CC35
    clc
    lda.b $05
    clx
    cli
    rts
T19_Grid83daPosition: .dw 0
T19_Grid83daLastPalette: .db 0
T19_Grid83daData:
    BatRow16 $400, $44, $04, $00, $00, $00, $00, $00, $00
    BatRow16 $410, $44, $04, $00, $00, $00, $00, $00, $00
    BatRow16 $420, $44, $04, $00, $00, $00, $00, $00, $00
    BatRow16 $430, $44, $04, $00, $00, $00, $00, $00, $00
    BatRow16 $440, $44, $04, $00, $00, $00, $00, $00, $00
    BatRow16 $450, $44, $44, $04, $00, $00, $00, $00, $00
    BatRow16 $460, $44, $44, $24, $00, $00, $00, $00, $00
    BatRow16 $470, $44, $44, $44, $02, $00, $00, $00, $00
    BatRow16 $480, $44, $44, $44, $02, $00, $00, $00, $00
    BatRow16 $490, $44, $44, $44, $22, $00, $00, $00, $00
    BatRow16 $4A0, $44, $44, $44, $22, $00, $00, $00, $00
    BatRow16 $4B0, $44, $44, $44, $24, $02, $00, $13, $11
    BatRow16 $4C0, $44, $44, $44, $44, $34, $33, $33, $13
    BatRow16 $4D0, $44, $44, $44, $44, $34, $33, $33, $13
    BatRow16 $4E0, $44, $44, $44, $44, $34, $33, $33, $13
    BatRow16 $4F0, $22, $33, $33, $33, $33, $33, $33, $13
T19_ShowLoMirror:
    .db $F3, $99, $6C, $F4, $28, $09, $B7, $58, $AC, $4C, $15, $89, $75, $1B, $D2, $50
    .db $4F, $F5, $3A, $C4, $C5, $D1, $A6, $60, $A6, $39, $32, $26, $8D, $00, $01, $6C
    .db $44, $27, $FF
T19_ShowHiMirror:
    .db $01, $02, $03, $03, $05, $06, $06, $07, $07, $08, $09, $09, $0A, $0B, $0B, $0C
    .db $0D, $0D, $0E, $0E, $0F, $10, $11, $12, $13, $14, $15, $16, $16, $17, $18, $18
    .db $19, $1B, $FF
T19_HideLoMirror:
    .db $1C, $29, $CE, $69, $CC, $A8, $45, $9C, $43, $F9, $76, $33, $F2, $9C, $3E, $03
    .db $B9, $32, $9B, $8C, $4D, $78, $41, $43, $2A, $F2, $F2, $70, $F6, $BC, $42, $32
    .db $15, $61, $FF
T19_HideHiMirror:
    .db $02, $03, $03, $04, $05, $06, $07, $07, $08, $08, $09, $0A, $0A, $0B, $0C, $0D
    .db $0D, $0E, $0E, $0F, $10, $11, $12, $13, $14, $14, $15, $16, $16, $17, $18, $19
    .db $1A, $1B, $FF
T19_PrepareLoMirror:
    .db $CD, $72, $45, $CC, $00, $E2, $8F, $31, $85, $24, $EE, $61, $4E, $F4, $AB, $28
    .db $28, $CD, $12, $9D, $9D, $A9, $7E, $39, $7E, $12, $0A, $FF, $65, $D9, $DA, $45
    .db $1D, $00, $FF
T19_PrepareHiMirror:
    .db $01, $02, $03, $03, $05, $05, $06, $07, $07, $08, $08, $09, $0A, $0A, $0B, $0C
    .db $0D, $0D, $0E, $0E, $0F, $10, $11, $12, $13, $14, $15, $15, $16, $16, $17, $18
    .db $19, $1B, $FF
T19_CounterWait:
    stz.b $03
    stz.b $02
T19_CounterAgain:
    txa
    cmp.b $03
    bne T19_CounterService
    tya
    cmp.b $02
    beq M19_0EF32
T19_CounterService:
    lda $3EF4
    cmp #$01
    beq M19_0EF1F
    bra T19_CounterAgain
M19_0EF1F:
    phx
    phy
    tma #$40
    pha
    lda #$87
    tam #$40
    jsr $C639
    pla
    tam #$40
    ply
    plx
    bra <($EF0C-$EF32)
M19_0EF32:
    rts
    php
    sei
    pha
    phx
    phy
    tma #$40
    pha
    lda #$87
    tam #$40
    jsr $C624
    pla
    tam #$40
    ply
    plx
    pla
    plp
    jmp $3F00
    .db $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00
    .db $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00
    .db $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00
.ends

; ===== Module 20 / sector 3202 =====

.bank 20 slot 0
.org $0001
.section "M20_000001_0016" force
M20_00001:
    phx
    phy
    tma #$20
    pha
    lda #$86
    tam #$20
    jsr $A000
    pla
    tam #$20
    ply
    plx
    lda #$00
    sta.b $04
    rts
.ends

.bank 20 slot 0
.org $108E
.section "M20_00108E_0035" force
M20_0108E:
    jmp $7AA4
    lda.w $0000
    sta.b $01
    lda.b $01
    and #$20
    bne M20_0109F
    jmp $51B3
M20_0109F:
    lda #$07
    sta.w $0000
    jsr $7944
    jmp $50B7
    .db $00
M20_010AB:
    lda #$08
    sta.w $0000
    tia $2433,$0002,$0002
    st0 #$05
    jsr $5BE9
    nop
    sta.w $0002
    jsr $5BD8
.ends

.bank 20 slot 0
.org $1BD2
.section "M20_001BD2_0023" force
M20_01BD2:
    jsr $7936
    jmp $5BF6
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $C170
    pla
    tam #$40
    lda $2066
    rts
    lda $5BF4
    bpl M20_01BF2
    lda.b $F3
    and.b $24
M20_01BF2:
    rts
    .db $00, $80
.ends

.bank 20 slot 0
.org $1C46
.section "M20_001C46_0004" force
M20_01C46:
    jsr $7A82
    nop
.ends

.bank 20 slot 0
.org $1CB9
.section "M20_001CB9_0004" force
M20_01CB9:
    jsr $7A93
    nop
.ends

.bank 21 slot 0
.org $14A6
.section "M20_0034A6_0006" force
M20_034A6:
    .db $04, $0C, $02, $0F, $0D, $EF
.ends

.bank 21 slot 0
.org $191B
.section "M20_00391B_0107" force
M20_0391B:
    lda #$00
    jmp $7920
M20_03920_CaptionBankBridge:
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
    jsr $C070
    pla
    tam #$40
    rts
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $C0D1
    pla
    tam #$40
    rts
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $C134
    pla
    tam #$40
    rts
    php
    sei
    sta $22D2
    sta $797D
    plp
    rts
    tst #$FF,$797D
    beq M20_03977
    bit #$20
    beq M20_0397A
    stz $797D
M20_03977:
    stz $22D2
M20_0397A:
    jmp $5096
    .db $00
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $CD27
    pla
    tam #$40
    rts
    tma #$40
    pha
    lda $241F
    tam #$40
    jsr $703C
    lda ($04)
    sta $5604
    sta $79EC
    inc.b $04
    jmp $79B3
    rts
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $D1C7
    pla
    tam #$40
    rts
    lda ($04)
    sta $5605
    asl
    tax
    inc.b $04
    tii $2004,$79E8,$0002
    lda $5604
    lsr
    sta $7A03
    asl
    eor #$08
    sta $7A10
M20_039D0:
    sei
    stz.b $33
    st0 #$00
    lda $2444
    sta.w $0002
    lda $2445
    sta.w $0003
    lda #$02
    sta.b $33
    st0 #$02
    tia $FFFF,$0002,$0016
    cli
    clc
    lda $79E8
    adc $5604
    sta $79E8
    bcc M20_039FE
    inc $79E9
M20_039FE:
    clc
    lda $2444
    adc #$0B
    sta $2444
    bcc M20_03A0C
    inc $2445
M20_03A0C:
    lda $7A03
    eor #$1E
    sta $7A03
    dex
    bne M20_039D0
    tii $79E8,$2004,$0002
    cly
    jmp $5677
.ends

.bank 21 slot 0
.org $1A7D
.section "M20_003A7D_003E" force
M20_03A7D:
    lda #$03
    jmp $7920
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $C0FF
    pla
    tam #$40
    st0 #$00
    cla
    rts
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $C126
    pla
    tam #$40
    st0 #$13
    cla
    rts
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $C1D9
    pla
    tam #$40
    lda.b $01
    beq M20_03AB8
    jmp $796A
M20_03AB8:
    jmp $51BC
.ends

.bank 21 slot 0
.org $1C19
.section "M20_003C19_0004" force
M20_03C19:
    jsr $4001
    nop
.ends

.bank 21 slot 0
.org $1CA2
.section "M20_003CA2_0004" force
M20_03CA2:
    jsr $3F79
    nop
.ends

.bank 21 slot 0
.org $1CD4
.section "M20_003CD4_0011" force
M20_03CD4:
    jsr $3F44
M20_03CD7:
    lda $297A
    and #$80
    beq M20_03CD7
    stz $204B
    jsr $3F72
    nop
.ends

.bank 21 slot 0
.org $1D35
.section "M20_003D35_0004" force
M20_03D35:
    jsr $3F79
    nop
.ends

.bank 21 slot 0
.org $1D9F
.section "M20_003D9F_001D" force
M20_03D9F:
    jsr $798C
M20_03DA2:
    lda $297A
    and #$80
    beq M20_03DA2
    stz $204B
    ldy #$00
    ldx #$32
    jsr $523B
    jsr $3F72
    nop
    lda #$01
    jsr $7960
.ends

.bank 21 slot 0
.org $1E33
.section "M20_003E33_0004" force
M20_03E33:
    jsr $3F79
    nop
.ends

.bank 21 slot 0
.org $1E81
.section "M20_003E81_0011" force
M20_03E81:
    jsr $798C
M20_03E84:
    lda $297A
    and #$80
    beq M20_03E84
    stz $204B
    jsr $3F72
    nop
.ends

.bank 21 slot 0
.org $1F0E
.section "M20_003F0E_0004" force
M20_03F0E:
    jsr $3F79
    nop
.ends

.bank 21 slot 0
.org $1F78
.section "M20_003F78_0011" force
M20_03F78:
    jsr $797E
M20_03F7B:
    lda $297A
    and #$80
    beq M20_03F7B
    stz $204B
    jsr $3F72
    nop
.ends

.bank 21 slot 0
.org $1FD9
.section "M20_003FD9_0004" force
M20_03FD9:
    jsr $3F79
    nop
.ends

.bank 22 slot 0
.org $007B
.section "M20_00407B_0016" force
M20_0407B:
    jsr $797E
M20_0407E:
    lda $297A
    and #$80
    beq M20_0407E
    stz $204B
    jsr $3F72
    nop
    lda #$01
    jsr $7960
.ends

.bank 22 slot 0
.org $00D4
.section "M20_0040D4_0018" force
M20_040D4:
    jsr $7BE4
    nop
    nop
M20_040D9:
    lda $22D2
    bne M20_040D9
    lda #$01
    sta $22D2
M20_040E3:
    lda $22D2
    bne M20_040E3
    jsr $3F79
    nop
.ends

.bank 22 slot 0
.org $016E
.section "M20_00416E_0003" force
M20_0416E:
    jsr $79A5
.ends

.bank 22 slot 0
.org $019F
.section "M20_00419F_0023" force
M20_0419F:
    jsr $79A5
M20_041A2:
    lda $297A
    and #$80
    beq M20_041A2
    stz $204B
    jsr $3F72
    nop
    lda #$01
    jsr $7960
M20_041B5:
    lda $22D2
    bne M20_041B5
    jsr $791B
    stz.b $39
    jsr $7BF0
.ends

.bank 22 slot 0
.org $01F6
.section "M20_0041F6_000E" force
M20_041F6:
    jsr $7BE4
    nop
    nop
M20_041FB:
    lda $22D2
    bne M20_041FB
    jsr $3F79
    nop
.ends

.bank 22 slot 0
.org $0284
.section "M20_004284_0003" force
M20_04284:
    jsr $7960
.ends

.bank 22 slot 0
.org $02EB
.section "M20_0042EB_0016" force
M20_042EB:
    jsr $798C
M20_042EE:
    lda $297A
    and #$80
    beq M20_042EE
    stz $204B
    jsr $3F72
    nop
    lda #$01
    jsr $7960
.ends

.bank 22 slot 0
.org $0359
.section "M20_004359_000F" force
M20_04359:
    jsr $3F79
    nop
    ldy #$08
    ldx #$00
    jsr $523B
    jsr $3F72
    nop
.ends

.bank 22 slot 0
.org $038A
.section "M20_00438A_0003" force
M20_0438A:
    jmp $3EBB
.ends

.bank 23 slot 0
.org $0000
.section "M20_008000_2000" force
M20_08000:
T20_Cue05_Packet:
    .dw $7440, $7480, $74C0, $7500, $7540, $7580, $75C0, $7600, $7640, $7680, $76C0, $7700, $7780, $7800, $7A00, $7A80
    .dsb 858,0
T20_Cue10_Packet:
    .dw $3FC0, $4800, $48C0, $4CC0, $5040, $5240, $5280, $52C0, $5340, $5380, $53C0, $57C0, $5840, $5940
    .dsb 737,0
T20_Cue11_Packet:
    .dw $5DC0, $5E40, $5E80, $5EC0, $5F40, $5F80, $5FC0, $7000, $7040, $7080, $70C0
    .dsb 570,0
T20_Cue08_Packet:
    .dw $5CC0, $5D00, $5D40, $5D80, $5DC0, $5E40, $5E80, $5EC0, $5F40, $5F80, $5FC0
    .dsb 569,0
T20_Cue12_Packet:
    .dw $7D80, $7E00, $7E40, $7E80, $7EC0, $7F00, $7F40, $7F80, $7FC0
    .dsb 507,0
T20_Cue07_Packet:
    .dw $76C0, $7700, $7780, $7800, $7840, $7880, $78C0, $7A00, $7A80
    .dsb 501,0
T20_Cue24_Packet:
    .dw $5940, $59C0, $5C00, $5C40, $5C80, $5CC0, $5D40, $5D80, $5EC0
    .dsb 459,0
T20_Cue15_Packet:
    .dw $3E80, $3EC0, $3F00, $3F40, $3F80, $3FC0, $4800, $48C0, $4CC0
    .dsb 450,0
T20_Cue21_Packet:
    .dw $5940, $59C0, $5C00, $5C40, $5C80, $5DC0, $5E40, $5E80
    .dsb 403,0
T20_Cue14_Packet:
    .dw $14C0, $1500, $1540, $1580, $15C0, $1600, $1640
    .dsb 374,0
T20_Cue17_Packet:
    .dw $7E40, $7E80, $7EC0, $7F00, $7F40, $7F80, $7FC0
    .dsb 373,0
T20_Cue25_Packet:
    .dw $5880, $58C0, $5900, $5D00, $5DC0, $5E40, $5E80
    .dsb 352,0
T20_Cue13_Packet:
    .dw $7A40, $7AC0, $7B00, $7B40, $7B80, $7BC0, $7D00
    .dsb 338,0
T20_Cue04_Packet:
    .dw $7840, $7880, $78C0, $7900, $7940, $7980
    .dsb 303,0
T20_Cue20_Packet:
    .dw $5CC0, $5D00, $5D40, $5D80, $5EC0
    .dsb 266,0
T20_Cue23_Packet:
    .dw $5D00, $5DC0, $5E40, $5E80
    .dsb 222,0
T20_Cue16_Packet:
    .dw $5240, $5280, $52C0, $5340
    .dsb 192,0
T20_Cue27_Packet:
    .dw $5DC0, $5E40, $5E80, $5EC0
    .dsb 172,0
T20_Cue26_Packet:
    .dw $3A00, $3A80, $3B00, $3B80
    .dsb 164,0
T20_Cue03_Packet:
    .dw $7A00, $7A80
    .dsb 74,0
T20_UnusedAfterCue03: ; Outside the cell count, preserve bank contents.
    .db $8E, $FF
.ends

.bank 24 slot 0
.org $0000
.section "M20_00A000_17D5" force
M20_0A000_CaptionDispatch:
    jsr $C022
    tax
    lda $C334,x
    sta $C167
    lda $C335,x
    sta $C168
    lda $C336,x
    sta $C169
    jsr $CD01
    jsr $C0B8
    lda #$0D
    sta.b $33
    cla
    rts
    pha
    tsx
    lda $210A,x
    cmp #$7F
    bne M20_0A03A
    lda $2109,x
    cmp #$95
    bne M20_0A06E
    inc $CCDA
    jsr $C33A
    bra M20_0A06E
M20_0A03A:
    cmp #$80
    bne M20_0A04A
    lda $2109,x
    cmp #$98
    bne M20_0A06E
    jsr $C373
    bra M20_0A06E
M20_0A04A:
    cmp #$81
    bne M20_0A05A
    lda $2109,x
    cmp #$BC
    bne M20_0A06E
    jsr $C41E
    bra M20_0A06E
M20_0A05A:
    cmp #$7C
    bne M20_0A06E
    lda $2109,x
    cmp #$F1
    bne M20_0A06E
    inc $CCDA
    jsr $C373
    jsr $CCDD
M20_0A06E:
    pla
    rts
    jsr $CD12
    lda $2ACF
    sec
    sbc #$02
    asl
    asl
    asl
    sta $C167
    lda $2AD3
    sec
    sbc #$0F
    sta $C168
    clc
    adc $2AD4
    ina
    sta $C169
    lda $C168
    stz $CD10
    cmp #$38
    bne M20_0A0A2
    stz $CCDA
    jsr $C3AC
    bra M20_0A0A9
M20_0A0A2:
    cmp #$20
    bne M20_0A0A9
    jsr $C3E5
M20_0A0A9:
    jsr $CD01
    lda $2AD4
    cmp #$EF
    bcc M20_0A0B8
    lda #$F0
    sta $C169
M20_0A0B8:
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
    jsr $C448
    bcs M20_0A0FE
    st0 #$07
    sec
    lda $2431
    sbc $C167
    sta.w $0002
    lda $2432
    sbc #$00
    sta.w $0003
    st0 #$08
    sec
    lda $2433
    sbc $C168
    sta.w $0002
    lda $2434
    sbc #$00
    sta.w $0003
M20_0A0FE:
    rts
    tii $2052,$C16A,$0004
    sec
    lda.b $52
    sbc $C167
    sta.b $52
    lda.b $53
    sbc #$00
    sta.b $53
    sec
    lda.b $54
    sbc $C167
    sta.b $54
    lda.b $55
    sbc #$00
    sta.b $55
    jsr $CCC0
    rts
    tii $C16A,$2052,$0004
    lda $5C4E
    sta $CCDB
    rts
    lda ($14),y
    sec
    sbc.b $56,x
    sta $C16E
    iny
    lda ($14),y
    sbc.b $57,x
    and #$03
    sta $C16F
    ora $C16E
    beq M20_0A15F
    lda $C16E
    clc
    adc $C168
    sta.w $0002
    lda $C16F
    adc #$00
    sta.w $0003
    iny
    rts
M20_0A15F:
    stz.w $0002
    stz.w $0003
    iny
    rts
    .db $00, $00, $F0, $00, $00, $00, $00, $00, $00
    lda $5BF3
    bne M20_0A1C8
    lda $29C0
    bne M20_0A1C3
    lda.b $F3
    and.b $24
    bit #$C0
    bne M20_0A18E
    lda $C169
    cmp #$F0
    bcs M20_0A1C3
    jsr $C2C3
    bra M20_0A1BD
M20_0A18E:
    lda $C168
    bne M20_0A1AE
    lda $C169
    cmp #$F0
    bcs M20_0A1C3
    lda #$02
    sta $C333
    lda $C169
    dea
    jsr $C1C9
    lda.b $F3
    and.b $24
    ora #$04
    bra M20_0A1BD
M20_0A1AE:
    stz $C333
    cla
    jsr $C1C9
    lda.b $F3
    and.b $24
    and #$3F
    ora #$44
M20_0A1BD:
    st0 #$05
    sta.w $0002
    rts
M20_0A1C3:
    lda #$04
    sta $C333
M20_0A1C8:
    rts
    clc
    adc #$40
    st0 #$06
    sta.w $0002
    lda #$00
    adc #$00
    sta.w $0003
    rts
    lda.w $0000
    sta $C332
    lda $C332
    jsr $C2EC
    lda $C332
    and #$04
    bne M20_0A1EF
    jmp $C26B
M20_0A1EF:
    lda $C333
    cmp #$04
    bcs M20_0A26B
    inc $C333
    cmp #$03
    bcs M20_0A239
    cmp #$01
    beq M20_0A215
    cmp #$02
    beq M20_0A229
    lda $CD11
    jsr $C1C9
    lda.b $F3
    and.b $24
    and #$3F
    ora #$04
    bra M20_0A260
M20_0A215:
    lda $C169
    dea
    jsr $C1C9
    jsr $DF01
    bra M20_0A225
    lda.b $F3
    and.b $24
M20_0A225:
    ora #$04
    bra M20_0A260
M20_0A229:
    lda $C169
    jsr $C1C9
    lda.b $F3
    and.b $24
    and #$3F
    ora #$04
    bra M20_0A260
M20_0A239:
    lda #$04
    sta $C333
    lda $C332
    and #$20
    bne M20_0A25A
    lda #$80
    sta $5BF3
    jsr $CCA7
    lda $C332
    ora #$20
    sta $C332
    jsr $C290
    bra M20_0A260
M20_0A25A:
    lda.b $F3
    and.b $24
    and #$3B
M20_0A260:
    jsr $C1BD
    lda $C332
    and #$FB
    sta.b $01
    rts
M20_0A26B:
    lda $C332
    and #$20
    beq M20_0A28A
    lda $5BF3
    beq M20_0A28A
    stz $5BF3
    lda #$80
    sta $5BF4
    jsr $C170
    lda $C332
    and #$DF
    sta.b $01
    rts
M20_0A28A:
    lda $C332
    sta.b $01
    rts
    lda.b $F3
    and.b $24
    sta $CCDC
    bit #$C0
    beq M20_0A2B2
    tst #$FF,$C168
    beq M20_0A2E8
    stz $C333
    lda #$01
    sta $C331
    cla
    jsr $C1C9
    jsr $C2D7
    bra M20_0A2E0
M20_0A2B2:
    lda $C169
    cmp #$F0
    bcs M20_0A2E4
    lda #$02
    sta $C331
    jsr $C2C3
    bra M20_0A2E0
    lda #$03
    sta $C333
    lda $C169
    jsr $C1C9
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
M20_0A2E0:
    sta $5BF4
    rts
M20_0A2E4:
    lda.b $F3
    and.b $24
M20_0A2E8:
    and #$3B
    bra M20_0A2E0
    lda $C331
    beq M20_0A330
    lda $C332
    and #$20
    beq M20_0A330
    lda $C331
    cmp #$02
    bne M20_0A31D
    lda.b $F3
    and.b $24
    bit #$C0
    beq M20_0A31D
    lda $C168
    beq M20_0A31D
    lda $CD11
    jsr $C1C9
    lda #$01
    sta $C333
    jsr $C2D7
    jsr $C1BD
M20_0A31D:
    stz $C331
    stz $5BF3
    lda #$80
    sta $5BF4
    lda $C332
    and #$DF
    sta $C332
M20_0A330:
    rts
    .db $00, $00, $04, $40, $37, $B7, $00, $00
T20_ClockTail: .db $F0
T20_ClockReturnEntry:
    php
    sei
    pha
    phx
    phy
    lda #$00
    sta $CC86
    ldx #$10
    ldy #$10
M20_0A348:
    st0 #$00
    stx.w $0002
    lda $CC86
    sta.w $0003
    st0 #$02
    tia $CC87,$0002,$0020
    txa
    clc
    adc #$20
    tax
    bcc M20_0A366
    inc $CC86
M20_0A366:
    dey
    bne M20_0A348
    lda.b $33
    sta.w $0000
    ply
    plx
    pla
    plp
    rts
    php
    sei
    pha
    phx
    phy
    lda #$04
    sta $CC86
    ldx #$10
    ldy #$10
M20_0A381:
    st0 #$00
    stx.w $0002
    lda $CC86
    sta.w $0003
    st0 #$02
    tia $CC87,$0002,$0020
    txa
    clc
    adc #$20
    tax
    bcc M20_0A39F
    inc $CC86
M20_0A39F:
    dey
    bne M20_0A381
    lda.b $33
    sta.w $0000
    ply
    plx
    pla
    plp
    rts
    php
    sei
    pha
    phx
    phy
    lda #$04
    sta $CC86
    ldx #$14
    ldy #$12
M20_0A3BA:
    st0 #$00
    stx.w $0002
    lda $CC86
    sta.w $0003
    st0 #$02
    tia $CC87,$0002,$0018
    txa
    clc
    adc #$20
    tax
    bcc M20_0A3D8
    inc $CC86
M20_0A3D8:
    dey
    bne M20_0A3BA
    lda.b $33
    sta.w $0000
    ply
    plx
    pla
    plp
    rts
    php
    sei
    pha
    phx
    phy
    lda #$04
    sta $CC86
    ldx #$16
    ldy #$18
M20_0A3F3:
    st0 #$00
    stx.w $0002
    lda $CC86
    sta.w $0003
    st0 #$02
    tia $CC87,$0002,$0014
    txa
    clc
    adc #$20
    tax
    bcc M20_0A411
    inc $CC86
M20_0A411:
    dey
    bne M20_0A3F3
    lda.b $33
    sta.w $0000
    ply
    plx
    pla
    plp
    rts
    php
    sei
    st0 #$00
    st1 #$00
    st2 #$06
    st0 #$02
    tia $C486,$0002,$0400
    st0 #$00
    st1 #$00
    st2 #$02
    st0 #$02
    tia $C886,$0002,$0400
    lda.b $33
    sta.w $0000
    inc $C485
    plp
    rts
    lda $C485
    beq M20_0A483
    lda $C167
    cmp #$40
    bne M20_0A483
    lda $C168
    cmp #$37
    bne M20_0A483
    lda $2432
    ora $2433
    ora $2434
    bne M20_0A483
    lda $2431
    beq M20_0A472
    cmp #$80
    bne M20_0A483
    cla
    bra M20_0A474
M20_0A472:
    lda #$01
M20_0A474:
    st0 #$07
    st1 #$00
    st2 #$00
    st0 #$08
    st1 #$49
    sta.w $0003
    sec
    rts
M20_0A483:
    clc
    rts
T20_GridEnabled: .db 0
T20_FirstWindow:
    .dsw 8,$00FF
    BatRow16 $600, $00, $00, $00, $00, $00, $00, $35, $33
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $610, $00, $00, $00, $00, $00, $00, $35, $33
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $620, $00, $00, $00, $00, $00, $40, $35, $33
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $630, $00, $00, $00, $00, $00, $40, $35, $33
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $640, $00, $00, $00, $00, $30, $33, $11, $31
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $650, $00, $00, $00, $00, $30, $33, $11, $31
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $660, $00, $00, $00, $00, $30, $33, $11, $33
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $670, $00, $00, $00, $00, $30, $13, $31, $33
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $680, $00, $00, $00, $00, $44, $33, $33, $33
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $690, $20, $22, $22, $22, $32, $33, $33, $33
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $6A0, $20, $22, $22, $22, $32, $33, $33, $33
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $6B0, $20, $22, $22, $22, $12, $33, $33, $33
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $6C0, $20, $22, $22, $22, $62, $06, $44, $26
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $6D0, $20, $22, $22, $22, $62, $00, $55, $26
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $6E0, $20, $22, $22, $22, $62, $20, $66, $26
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $6F0, $20, $22, $22, $22, $02, $20, $66, $26
    .dsw 8,$00FF
T20_SecondWindow:
    .dsw 8,$00FF
    BatRow16 $100, $00, $00, $00, $00, $00, $00, $35, $33
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $110, $00, $00, $00, $00, $00, $00, $35, $33
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $120, $00, $00, $00, $00, $00, $40, $35, $33
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $130, $00, $00, $00, $00, $00, $40, $35, $33
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $140, $00, $00, $00, $00, $30, $33, $11, $31
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $150, $00, $00, $00, $00, $30, $33, $11, $31
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $160, $00, $00, $00, $00, $30, $33, $11, $33
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $170, $00, $00, $00, $00, $30, $13, $31, $33
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $180, $00, $00, $00, $00, $44, $33, $33, $33
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $190, $20, $22, $22, $22, $32, $33, $33, $33
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $1A0, $20, $22, $22, $22, $32, $33, $33, $33
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $1B0, $20, $22, $22, $22, $12, $33, $33, $33
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $1C0, $20, $22, $22, $22, $62, $06, $44, $26
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $1D0, $20, $22, $22, $22, $62, $00, $55, $26
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $1E0, $20, $22, $22, $22, $62, $20, $66, $26
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $1F0, $20, $22, $22, $22, $02, $20, $66, $26
    .dsw 8,$00FF
T20_BorderState: .db 0
T20_Blank16: .dsw 16,$00FF
    tst #$FF,$CCDA
    beq M20_0ACBF
    lda $CCDB
    jsr $DEE9
    st0 #$13
    st1 #$00
    sta.w $0003
    lda.b $33
    sta.w $0000
M20_0ACBF:
    rts
    lda #$0C
    ldx $CCDA
    beq M20_0ACD3
    ldx $5BF3
    beq M20_0ACD3
    lda $CCDB
    eor #$01
    bra M20_0ACD6
M20_0ACD3:
    jsr $DEF9
M20_0ACD6:
    sta $5C4E
    rts
    .db $00, $0C, $00
    php
    sei
    st0 #$00
    st1 #$E0
    st2 #$03
    st0 #$02
    tia $CC87,$0002,$0020
    tia $CC87,$0002,$0020
    lda.b $33
    sta.w $0000
    lda #$01
    sta $CD10
    plp
    rts
    lda $C168
    dea
    tst #$FF,$CD10
    beq M20_0AD0C
    dea
M20_0AD0C:
    sta $CD11
    rts
    .db $00, $00
    lda $5C66
    cmp #$B1
    bne M20_0AD20
    tii $CD21,$5C66,$0006
M20_0AD20:
    rts
    jsr $7952
    jmp $5C77
    jsr $703C
    lda $2444
    sta $CDC4
    lda $2445
    sta $CDC5
    lda $243E
    bne M20_0AD43
    lda #$C7
    ldx #$CD
    ldy #$36
    bra M20_0AD49
M20_0AD43:
    lda #$C7
    ldx #$CF
    ldy #$24
M20_0AD49:
    sta $CD6A
    stx $CD6B
    sty $CDC6
    ldy #$10
M20_0AD54:
    sei
    st0 #$00
    lda $CDC4
    sta.w $0002
    lda $CDC5
    sta.w $0003
    lda #$02
    sta.b $33
    st0 #$02
    tia $CDC7,$0002,$0020
    cli
    clc
    lda $CDC4
    adc #$20
    sta $CDC4
    bcc M20_0AD7F
    inc $CDC5
M20_0AD7F:
    clc
    lda $CD6A
    adc #$20
    sta $CD6A
    bcc M20_0AD8D
    inc $CD6B
M20_0AD8D:
    dey
    bne M20_0AD54
    lda $CDC4
    sta.b $04
    lda $CDC5
    sta.b $05
    clc
    lda.b $08
    adc #$80
    sta.b $08
    lda.b $09
    adc #$00
    sta.b $09
    stz.b $0C
    lda #$01
    sta.b $0D
    lda #$FF
    sta.b $0E
    lda $CDC6
    sta.b $0F
    cmp #$36
    bne M20_0ADBE
    lda #$33
    bra M20_0ADC0
M20_0ADBE:
    lda #$22
M20_0ADC0:
    sta.b $10
    clx
    rts
T20_GridPosition: .dw 0
T20_GridFinalHigh: .db 0
T20_UpperGrid:
    BatRow16 $600, $22, $22, $00, $00, $00, $00, $00, $00
    BatRow16 $610, $22, $22, $00, $00, $00, $00, $00, $00
    BatRow16 $620, $22, $22, $00, $00, $00, $00, $00, $00
    BatRow16 $630, $22, $22, $00, $00, $00, $00, $00, $00
    BatRow16 $640, $22, $22, $02, $00, $00, $00, $00, $00
    BatRow16 $650, $22, $22, $22, $00, $00, $00, $00, $00
    BatRow16 $660, $22, $22, $22, $00, $00, $00, $00, $00
    BatRow16 $670, $22, $22, $22, $02, $00, $00, $00, $00
    BatRow16 $680, $22, $22, $22, $02, $00, $00, $00, $00
    BatRow16 $690, $24, $22, $22, $02, $00, $00, $00, $00
    BatRow16 $6A0, $44, $44, $22, $02, $00, $00, $00, $00
    BatRow16 $6B0, $44, $44, $44, $12, $01, $00, $11, $00
    BatRow16 $6C0, $44, $44, $44, $11, $11, $11, $11, $00
    BatRow16 $6D0, $44, $44, $44, $11, $11, $11, $11, $31
    BatRow16 $6E0, $44, $44, $44, $11, $11, $11, $11, $33
    BatRow16 $6F0, $44, $44, $44, $11, $11, $11, $31, $33
T20_LowerGrid:
    BatRow16 $400, $11, $11, $11, $11, $11, $11, $11, $11
    BatRow16 $410, $11, $11, $11, $11, $11, $11, $11, $11
    BatRow16 $420, $11, $11, $11, $11, $11, $11, $11, $11
    BatRow16 $430, $11, $11, $11, $11, $11, $11, $11, $11
    BatRow16 $440, $11, $01, $00, $11, $11, $11, $11, $22
    BatRow16 $450, $11, $01, $00, $11, $01, $10, $11, $22
    BatRow16 $460, $11, $01, $00, $11, $01, $11, $21, $22
    BatRow16 $470, $11, $11, $11, $11, $11, $11, $22, $22
    BatRow16 $480, $11, $11, $11, $11, $11, $21, $22, $22
    BatRow16 $490, $11, $11, $11, $11, $11, $21, $22, $22
    BatRow16 $4A0, $11, $11, $11, $11, $11, $21, $22, $22
    BatRow16 $4B0, $11, $11, $11, $11, $11, $21, $22, $22
    BatRow16 $4C0, $11, $11, $11, $11, $11, $22, $22, $22
    BatRow16 $4D0, $11, $11, $11, $11, $11, $22, $22, $22
    BatRow16 $4E0, $11, $11, $11, $11, $11, $22, $22, $22
    BatRow16 $4F0, $11, $11, $11, $11, $11, $01, $22, $22
    sei
    jsr $703C
    tii $2444,$2004,$0002
    tsx
    lda $2104,x
    cmp #$70
    bne M20_0B1E0
    lda #$4A
    ldx #$D2
    bra M20_0B1E4
M20_0B1E0:
    lda #$4A
    ldx #$D4
M20_0B1E4:
    sta $D202
    stx $D203
    ldy #$10
M20_0B1EC:
    sei
    stz.b $33
    st0 #$00
    lda.b $04
    sta.w $0002
    lda.b $05
    sta.w $0003
    st0 #$02
    lda #$02
    sta.b $33
    tia $FFFF,$0002,$0020
    cli
    clc
    lda $D202
    adc #$20
    sta $D202
    bcc M20_0B217
    inc $D203
M20_0B217:
    clc
    lda.b $04
    adc $2870
    sta.b $04
    bcc M20_0B223
    inc.b $05
M20_0B223:
    dey
    bne M20_0B1EC
    stz.b $0C
    lda #$01
    sta.b $0D
    clc
    lda.b $08
    adc #$80
    sta.b $08
    bcc M20_0B237
    inc.b $09
M20_0B237:
    lda #$FF
    sta.b $0E
    lda #$26
    sta.b $10
    ldx $243D
    beq M20_0B246
    lda #$21
M20_0B246:
    sta.b $0F
    clx
    rts
T20_TwinLeft:
    BatRow16 $600, $00, $00, $00, $00, $00, $00, $35, $33
    BatRow16 $610, $00, $00, $00, $00, $00, $00, $35, $33
    BatRow16 $620, $00, $00, $00, $00, $00, $40, $35, $33
    BatRow16 $630, $00, $00, $00, $00, $00, $40, $35, $33
    BatRow16 $640, $00, $00, $00, $00, $30, $33, $11, $31
    BatRow16 $650, $00, $00, $00, $00, $30, $33, $11, $31
    BatRow16 $660, $00, $00, $00, $00, $30, $33, $11, $33
    BatRow16 $670, $00, $00, $00, $00, $30, $13, $31, $33
    BatRow16 $680, $00, $00, $00, $00, $44, $33, $33, $33
    BatRow16 $690, $20, $22, $22, $22, $32, $33, $33, $33
    BatRow16 $6A0, $20, $22, $22, $22, $32, $33, $33, $33
    BatRow16 $6B0, $20, $22, $22, $22, $12, $33, $33, $33
    BatRow16 $6C0, $20, $22, $22, $22, $62, $06, $44, $26
    BatRow16 $6D0, $20, $22, $22, $22, $62, $00, $55, $26
    BatRow16 $6E0, $20, $22, $22, $22, $62, $20, $66, $26
    BatRow16 $6F0, $20, $22, $22, $22, $02, $20, $66, $26
T20_TwinRight:
    BatRow16 $100, $00, $00, $00, $00, $00, $00, $35, $33
    BatRow16 $110, $00, $00, $00, $00, $00, $00, $35, $33
    BatRow16 $120, $00, $00, $00, $00, $00, $40, $35, $33
    BatRow16 $130, $00, $00, $00, $00, $00, $40, $35, $33
    BatRow16 $140, $00, $00, $00, $00, $30, $33, $11, $31
    BatRow16 $150, $00, $00, $00, $00, $30, $33, $11, $31
    BatRow16 $160, $00, $00, $00, $00, $30, $33, $11, $33
    BatRow16 $170, $00, $00, $00, $00, $30, $13, $31, $33
    BatRow16 $180, $00, $00, $00, $00, $44, $33, $33, $33
    BatRow16 $190, $20, $22, $22, $22, $32, $33, $33, $33
    BatRow16 $1A0, $20, $22, $22, $22, $32, $33, $33, $33
    BatRow16 $1B0, $20, $22, $22, $22, $12, $33, $33, $33
    BatRow16 $1C0, $20, $22, $22, $22, $62, $06, $44, $26
    BatRow16 $1D0, $20, $22, $22, $22, $62, $00, $55, $26
    BatRow16 $1E0, $20, $22, $22, $22, $62, $20, $66, $26
    BatRow16 $1F0, $20, $22, $22, $22, $02, $20, $66, $26
M20_0B64A_prepareCaptionPalette:
    jsr $C170
    lda $2066
    beq M20_0B662_captionPaletteReady
    stz $278D
    stz $278E
    lda #$FF
    sta $27A9
    lda #$01
    sta $27AA
M20_0B662_captionPaletteReady:
    rts
M20_0B663_readNativeStatusPort:
    lda.w $0000
M20_0B666_finishPhysicalStatus:
    bit #$20
    beq M20_0B675_physicalStatusReady
    sta $5023
    inc $5024
    bne M20_0B675_physicalStatusReady
    inc $5025
M20_0B675_physicalStatusReady:
    rts
M20_0B676_armBiosCaptionMargin:
    lda #$01
    sta $22D2
    tma #$20
    pha
    lda #$86
    tam #$20
    lda $A28F
    tax
    pla
    tam #$20
    cpx #$00
    beq M20_0B6A4_resumeNativeBiosWait
    tii $D6AA,$C1D9,$0003
    lda $C169
    dea
    jsr $C1C9
    lda.b $F3
    and.b $24
    ora #$04
    jsr $C1BD
M20_0B6A4_resumeNativeBiosWait:
    pla
    plp
    pha
    jmp $571D
M20_0B6AA_biosMarginStatusCall:
    jsr $D6B0
M20_0B6AD_biosMarginRestoreCall:
    jsr $D663
M20_0B6B0_biosMarginStatus:
    lda.w $0000
    bit #$20
    bne M20_0B6CA_retireBiosMarginRead
    bit #$04
    beq M20_0B6D4_biosMarginReadDone
    pha
    lda.b $F3
    and.b $24
    and #$3F
    ora #$40
    jsr $C1BD
    pla
    and #$FB
M20_0B6CA_retireBiosMarginRead:
    tii $D6AD,$C1D9,$0003
    jmp $D666
M20_0B6D4_biosMarginReadDone:
    rts
M20_0B6D5_setCaptionBandGuard:
    php
    pha
    sty $C236
    cpy #$44
    bne M20_0B6EE_retireCaptionBandGuard
    tii $D714,$C2C3,$0005
    tii $D719,$C25A,$0004
    bra M20_0B711_captionBandGuardReady
M20_0B6EE_retireCaptionBandGuard:
    tii $D71D,$C2C3,$0005
    tii $D722,$C25A,$0004
    lda $D7A6
    beq M20_0B70A_restoreOrdinaryStatusRead
    stz $D7A6
    lda $D7A7
    jsr $C1C9
M20_0B70A_restoreOrdinaryStatusRead:
    tii $D762,$D663,$0003
M20_0B711_captionBandGuardReady:
    pla
    plp
    rts
M20_0B714_captionClockJump:
    jmp $D726
    nop
    nop
M20_0B719_captionCloseJump:
    jmp $D754
    nop
M20_0B71D_originalClockLoad:
    lda #$03
    sta $C333
M20_0B722_originalCloseLoad:
    lda.b $F3
    and.b $24
M20_0B726_armCaptionClockBand:
    lda $C168
    beq M20_0B74C_originalCaptionClockBand
    lda $C169
    sta $D7A7
    lda #$01
    sta $D7A6
    tii $D75F,$D663,$0003
    lda #$03
    sta $C333
    lda $C168
    dea
    jsr $C1C9
    jmp $C2D7
M20_0B74C_originalCaptionClockBand:
    lda #$03
    sta $C333
    jmp $C2C8
M20_0B754_closeCaptionPhysicalBand:
    lda.b $F3
    and.b $24
    and #$3B
    ora #$40
    jmp $C260
M20_0B75F_auxiliaryStatusRead:
    jsr $D765
M20_0B762_originalStatusRead:
    lda.w $0000
M20_0B765_consumeAuxiliaryTop:
    lda.w $0000
    pha
    lda $D7A6
    beq M20_0B7A4_auxiliaryStatusUnchanged
    lda $C333
    cmp #$03
    bne M20_0B79A_cancelAuxiliaryTop
    pla
    pha
    bit #$04
    beq M20_0B7A4_auxiliaryStatusUnchanged
    stz $D7A6
    tii $D762,$D663,$0003
    lda $D7A7
    jsr $C1C9
    lda.b $F3
    and.b $24
    and #$3F
    ora #$04
    jsr $C1BD
    pla
    and #$FB
    rts
M20_0B79A_cancelAuxiliaryTop:
    stz $D7A6
    tii $D762,$D663,$0003
M20_0B7A4_auxiliaryStatusUnchanged:
    pla
    rts
M20_0B7A6_auxiliaryTopArmed:
    .db $00
M20_0B7A7_originalClockBottom:
    .db $00
M20_0B7A8_closeCaptionTopBeforeTransfer:
    tst #$FF,$D7A6
    beq M20_0B7D4
    lda.b $F3
    bit #$C0
    bne M20_0B7D4
    stz $D7A6
    tii $D762,$D663,$0003
    lda $D7A7
    jsr $C1C9
    lda.b $F3
    and.b $24
    and #$3F
    ora #$04
    jsr $C1BD
    lda.b $33
    sta.w $0000
M20_0B7D4:
    rts
.ends

.bank 24 slot 0
.org $1800
.section "M20_00B800_0785" force
M20_0B800_CddaClock:
    tii $DF15,$3E90,$0066
    tii $DC69,$3F29,$0057
    tii $DC5D,$523B,$0003
    tii $DC63,$7CD7,$0003
    jsr $DE95
    lda #$01
    sta $3EF4
    sta $DBFC
    stz $DBD7
    stz $DBD5
    rts
    jsr $DA7B
    tii $DC60,$523B,$0003
    tii $DC66,$7CD7,$0003
    stz $3EF4
    stz $DBFC
    rts
    lda $3EF4
    cmp #$01
    bne M20_0B891
    php
    sei
    lda.b $02
    sta $DC02
    lda.b $03
    sta $DC03
    plp
    tya
    sec
    sbc $DC02
    beq M20_0B86B
    cmp #$01
    bne M20_0B876
    txa
    clc
    adc #$3C
    bra M20_0B86C
M20_0B86B:
    txa
M20_0B86C:
    sec
    sbc $DC03
    bcc M20_0B891
    cmp #$10
    bcc M20_0B891
M20_0B876:
    lda #$80
    sta $3EF4
    lda $5024
    sta $DBD6
    lda #$01
    sta $DBD5
    jsr $DADB
    bcc M20_0B892
    inc $DC06
    stz $3EF4
M20_0B891:
    rts
M20_0B892:
    lda #$01
    sta $3EF4
    rts
    lda #$80
    sta $3EF4
    lda $5024
    sta $DBD6
    lda #$01
    sta $DBD5
    jsr $DADB
    bcc M20_0B892
    inc $DC06
    stz $3EF4
    rts
    lda $DBFC
    bne M20_0B8BA
    rts
M20_0B8BA:
    lda $DBD5
    bne M20_0B8CF
    lda $DC0A
    cmp #$0A
    bne M20_0B8CF
    lda $5024
    sta $DBD6
    inc $DBD5
M20_0B8CF:
    lda $DC06
    beq M20_0B916
    cmp #$02
    bne M20_0B8DD
    jsr $DA8A
    bcc M20_0B910
M20_0B8DD:
    stz $DC06
    lda #$00
    ldx $DBD5
    beq M20_0B8F0
    lda $5024
    sec
    sbc $DBD6
    and #$0F
M20_0B8F0:
    tax
    lda $DBD9,x
    sta $DBD8
    lda $DBF9
    clc
    adc $DBE9,x
    sta $3EF0
    lda $DBFA
    adc #$00
    sta $3EF1
    lda #$01
    sta $DBD7
    bra M20_0B931
M20_0B910:
    stz $DC06
    stz $DC04
M20_0B916:
    lda $DBD7
    beq M20_0B931
    lda $DBD8
    clc
    adc #$41
    sta $DBD8
    lda $3EF0
    adc #$01
    sta $3EF0
    bcc M20_0B931
    inc $3EF1
M20_0B931:
    lda $3EF5
    beq M20_0B941
    dec $DC05
    bne M20_0B957
    jsr $DA7B
    stz $DC04
M20_0B941:
    lda $DC04
    cmp #$01
    beq M20_0B954
    lda $3EF4
    bne M20_0B957
    lda #$01
    sta $3EF4
    bra M20_0B957
M20_0B954:
    jsr $D96D
M20_0B957:
    lda $3EF0
    clc
    adc #$03
    sta $3EF2
    lda $3EF1
    adc #$00
    sta $3EF3
    rts
    ply
    plx
    plp
    rts
    lda $DC04
    bmi M20_0B9B7
    lda $3EF5
    bne M20_0B9B7
    lda $22A4
    bne M20_0B9B7
    lda $1800
    bmi M20_0B9B8
    stz $DBD5
    lda $1802
    and #$1F
    sta $DC07
    sta $1802
    lda #$81
    sta $1801
    sta $1800
    stz $DC09
    stz $DC0A
    stz $DC0B
    lda #$FF
    sta $DC0C
    lda #$40
    sta $DC08
    lda #$08
    sta $DC05
    inc $3EF5
    lda #$18
    jmp $DA7A
M20_0B9B7:
    rts
M20_0B9B8:
    lda #$FF
    sta $DC04
    rts
    phx
    phy
    lda #$08
    sta $DC01
    lda $3EF5
    bne M20_0B9CD
    jmp $DA77
M20_0B9CD:
    lda $1800
    and #$F8
    tax
    lda $DC0B
    beq M20_0B9E7
    txa
    and #$40
    bne M20_0BA4B
M20_0B9DD:
    lda #$80
    trb $1802
    stz $DC0B
    bra M20_0BA3C
M20_0B9E7:
    txa
    bmi M20_0B9F5
    lda $DC0A
    bne M20_0B9F2
    jmp $DA4B
M20_0B9F2:
    jmp $DA5B
M20_0B9F5:
    txa
    and #$40
    beq M20_0BA4B
    cpx #$D0
    bne M20_0BA10
    ldx $DC0A
    cpx #$0A
    bcs M20_0BA71
    lda $DC0D,x
    sta $1801
    inc $DC0A
    bra M20_0BA2D
M20_0BA10:
    lda $1801
    cpx #$C8
    bne M20_0BA26
    ldx $DC09
    cpx #$0A
    bcs M20_0BA71
    sta $DC17,x
    inc $DC09
    bra M20_0BA2D
M20_0BA26:
    cpx #$D8
    bne M20_0BA2D
    sta $DC0C
M20_0BA2D:
    lda #$80
    tsb $1802
    inc $DC0B
    lda $1800
    and #$40
    beq M20_0B9DD
M20_0BA3C:
    lda #$40
    sta $DC08
    dec $DC01
    beq M20_0BA55
    jmp $D9CD
    bra M20_0BA55
M20_0BA4B:
    dec $DC01
    beq M20_0BA53
    jmp $D9CD
M20_0BA53:
    bra M20_0BA55
M20_0BA55:
    cla
    jsr $DA7A
    bra M20_0BA77
    lda $DC09
    cmp #$0A
    bne M20_0BA71
    lda $DC0C
    bne M20_0BA71
    jsr $DA8A
    bcc M20_0BA71
    inc $DC06
    bra M20_0BA74
M20_0BA71:
    jsr $D9B8
M20_0BA74:
    jsr $DA7B
M20_0BA77:
    jmp $D969
    rts
    lda $3EF5
    beq M20_0BA89
    lda $DC07
    sta $1802
    stz $3EF5
M20_0BA89:
    rts
    lda $DC17
    bne M20_0BAD9
    lda $DC19
    cmp #$20
    bne M20_0BAD9
    lda $DC1D
    jsr $DB37
    cmp #$4B
    bcs M20_0BAD9
    sta $DC00
    lda $DC1C
    jsr $DB37
    cmp #$3C
    bcs M20_0BAD9
    tay
    lda $DC1B
    cmp #$04
    bcs M20_0BAD9
    tax
    lda $DB55,y
    clc
    adc $DC00
    sta $DC00
    lda $DB91,y
    adc #$00
    tay
    lda $DC00
    clc
    adc $DBCD,x
    sta $DBF9
    tya
    adc $DBD1,x
    sta $DBFA
    sec
    rts
M20_0BAD9:
    clc
    rts
    lda $22A4
    bne M20_0BAD9
    lda $1802
    pha
    lda $229B
    pha
    tii $20F8,$DC21,$0008
    ldx #$33
M20_0BAF1:
    lda $224C,x
    sta $DC29,x
    dex
    bpl M20_0BAF1
    lda #$17
    sta.b $FA
    lda #$DC
    sta.b $FB
    jsr $E01E
    pha
    ldx #$33
M20_0BB08:
    lda $DC29,x
    sta $224C,x
    dex
    bpl M20_0BB08
    tii $DC21,$20F8,$0008
    pla
    tax
    pla
    sta $229B
    pla
    and #$1F
    sta $1802
    cpx #$00
    bne M20_0BAD9
    jsr $DA8A
    bcc M20_0BAD9
    lda $DC04
    nop
    lda #$01
    sta $DC04
    rts
    pha
    lsr
    lsr
    lsr
    lsr
    tax
    pla
    and #$0F
    clc
    adc $DB45,x
    rts
T20_ClockData:
    EventClockData
    jmp $3E90
M20_0BC60_nativeCounter: .db $64,$03,$64 ; restore prefix at $523B
; Alternate these three-byte instructions at $7CD7.
M20_0BC63_primePollHook:
    jsr $3F29
M20_0BC66_nativePrimePoll:
    lda $297A
M20_0BC69_primePollBridge: ; copied to $3F29
    lda $3EF4
    dea
    bne M20_0BC80
    phx
    phy
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $D898
    pla
    tam #$40
    ply
    plx
M20_0BC80:
    lda $297A
    rts
    tma #$40
    pha
    tma #$20
    pha
    lda #$86
    tam #$20
    lda #$85
    tam #$40
    jsr $DDEC
    pla
    tam #$20
    pla
    tam #$40
    rts
    php
    pha
    phx
    phy
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $DEBA
    pla
    tam #$40
    ply
    plx
    pla
    plp
    rts
    lda #$C0
    trb.b $F3
    jmp $3F5C
    lda #$C0
    tsb.b $F3
    jmp $3F5C
    phx
    phy
    ldy #$1E
M20_0BCC4:
    jsr $DCDC
    dey
    bne M20_0BCC4
    lda $DC01
    ldx #$0A
M20_0BCCF:
    dex
    bne M20_0BCCF
    nop
    ply
    plx
    stz.b $1E
    stz.b $1F
    ldy #$00
    rts
    lda $3EF5
    bne M20_0BCE8
    ldx #$0F
M20_0BCE3:
    dex
    bne M20_0BCE3
    nop
    rts
M20_0BCE8:
    lda $1800
    and #$F8
    tax
    lda $DC0B
    beq M20_0BD0F
    txa
    and #$40
    beq M20_0BCFF
    ldx #$0B
M20_0BCFA:
    dex
    bne M20_0BCFA
    nop
    rts
M20_0BCFF:
    lda #$80
    trb $1802
    stz $DC0B
    ldx #$08
M20_0BD09:
    dex
    bne M20_0BD09
    nop
    nop
    rts
M20_0BD0F:
    txa
    bmi M20_0BD73
    lda $DC0A
    bne M20_0BD21
    lda $DC01
    ldx #$09
M20_0BD1C:
    dex
    bne M20_0BD1C
    nop
    rts
M20_0BD21:
    lda $DC09
    cmp #$0A
    bne M20_0BD3A
    lda $DC0C
    bne M20_0BD49
    lda #$02
    sta $DC06
    ldx #$01
M20_0BD34:
    dex
    bne M20_0BD34
    nop
    bra M20_0BD64
M20_0BD3A:
    stz $DC04
    lda $DC01
    ldx #$01
M20_0BD42:
    dex
    bne M20_0BD42
    nop
    nop
    bra M20_0BD64
M20_0BD49:
    stz $DC04
    ldx #$01
M20_0BD4E:
    dex
    bne M20_0BD4E
    nop
    bra M20_0BD64
M20_0BD54:
    stz $DC04
    ldx #$02
M20_0BD59:
    dex
    bne M20_0BD59
    bra M20_0BD64
M20_0BD5E:
    stz $DC04
    lda $DC01
M20_0BD64:
    lda $DC07
    sta $1802
    stz $3EF5
    lda $DC01
    nop
    nop
    rts
M20_0BD73:
    and #$40
    bne M20_0BD7E
    ldx #$0A
M20_0BD79:
    dex
    bne M20_0BD79
    nop
    rts
M20_0BD7E:
    cpx #$D0
    bne M20_0BDA1
    ldx $DC0A
    cpx #$0A
    bcs M20_0BD54
    lda $DC0D,x
    sta $1801
    inc $DC0A
    lda #$80
    tsb $1802
    inc $DC0B
    ldx #$02
M20_0BD9C:
    dex
    bne M20_0BD9C
    nop
    rts
M20_0BDA1:
    lda $1801
    cpx #$C8
    bne M20_0BDC4
    ldx $DC09
    cpx #$0A
    bcs M20_0BD5E
    sta $DC17,x
    inc $DC09
    lda #$80
    tsb $1802
    inc $DC0B
    ldx #$01
M20_0BDBF:
    dex
    bne M20_0BDBF
    nop
    rts
M20_0BDC4:
    cpx #$D8
    bne M20_0BDD9
    sta $DC0C
    lda #$80
    tsb $1802
    inc $DC0B
    ldx #$03
M20_0BDD5:
    dex
    bne M20_0BDD5
    rts
M20_0BDD9:
    lda #$80
    tsb $1802
    inc $DC0B
    lda $DC01
    ldx #$02
M20_0BDE6:
    dex
    bne M20_0BDE6
    nop
    nop
    rts
    jsr $703C
    lda $2444
    sta $DE92
    lda $2445
    sta $DE93
    lda #$00
    sta $DE1D
    lda #$A6
    sta $DE1E
    ldy #$10
M20_0BE07:
    sei
    st0 #$00
    lda $DE92
    sta.w $0002
    lda $DE93
    sta.w $0003
    lda #$02
    sta.b $33
    st0 #$02
    tia $A600,$0002,$0020
    cli
    clc
    lda $DE92
    adc $2870
    sta $DE92
    bcc M20_0BE33
    inc $DE93
M20_0BE33:
    clc
    lda $DE1D
    adc #$20
    sta $DE1D
    bcc M20_0BE41
    inc $DE1E
M20_0BE41:
    dey
    bne M20_0BE07
    lda $DE92
    sta.b $04
    lda $DE93
    sta.b $05
    stz.b $0C
    lda #$01
    sta.b $0D
    lda $A7FE
    sta.b $0E
    lda $A7FF
    sta.b $0F
    and #$F0
    lsr
    lsr
    lsr
    lsr
    sta $DE94
    lda $A7FD
    and #$F0
    ora $DE94
    sta.b $10
    clc
    lda.b $08
    adc #$80
    sta.b $08
    bcc M20_0BE7C
    inc.b $09
M20_0BE7C:
    ldy #$1C
M20_0BE7E:
    clx
M20_0BE7F:
    dex
    bne M20_0BE7F
    dey
    bne M20_0BE7E
    ldx #$27
M20_0BE87:
    dex
    bne M20_0BE87
    nop
    nop
    clc
    lda.b $05
    clx
    cli
    rts
    .db $00, $00, $00
    st0 #$00
    st1 #$00
    st2 #$0E
    st0 #$02
    tia $A3E2,$0002,$0080
    tia $A3E2,$0002,$0080
    tia $A3E2,$0002,$0080
    tia $A3E2,$0002,$0080
    rts
    tma #$20
    pha
    lda #$86
    tam #$20
    jsr $A241
    lda #$0C
    jsr $A24D
    lda #$0D
    jsr $A24D
    lda #$0E
    jsr $A24D
    lda $DF14
    jsr $DEE9
    st0 #$13
    st1 #$00
    sta.w $0003
    lda.b $33
    sta.w $0000
    pla
    tam #$20
    rts
    php
    sta $DF14
    tst #$C0,$F3
    bne M20_0BEF4
    lda #$0E
M20_0BEF4:
    sta $5CC1
    plp
    rts
    php
    pha
    jsr $DEE9
    pla
    plp
    rts
    tst #$FF,$DF13
    bne M20_0BF0F
    inc $DF13
    lda.b $F3
    and.b $24
    rts
M20_0BF0F:
    lda $CCDC
    rts
    .db $00, $0C
    stz.b $03
    stz.b $02
M20_0BF19:
    txa
    cmp.b $03
    bne M20_0BF23
    tya
    cmp.b $02
    beq M20_0BF3F
M20_0BF23:
    lda $3EF4
    cmp #$01
    beq M20_0BF2C
    bra M20_0BF19
M20_0BF2C:
    phx
    phy
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $D846
    pla
    tam #$40
    ply
    plx
    bra M20_0BF19
M20_0BF3F:
    rts
    php
    sei
    pha
    phx
    phy
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $D82E
    pla
    tam #$40
    ply
    plx
    pla
    plp
    jmp $3F00
    .db $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00
    .db $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00
    .db $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00
.ends

.bank 25 slot 0
.org $0000
.section "M20_00C000_1F90" force
M20_0C000_beginTrack20Captions:
    php
    sei
    tii $A462,$5000,$0041
    tii $A049,$51BC,$0005
    tii $A04E,$5C46,$0003
    tii $A051,$5C62,$0004
    tii $A055,$5CB9,$0003
    tii $A05B,$5BDF,$0003
    tii $A4A6,$7BE4,$0021
    tma #$40
    pha
    lda #$85
    tam #$40
    tii $A058,$C1D9,$0003
    pla
    tam #$40
    jsr $BF50
    plp
    rts
M20_0C049_frameHook:
    jsr $5000
    nop
    nop
M20_0C04E_satPrepareHook:
    jsr $5013
M20_0C051_satGroupHook:
    jsr $5019
    nop
M20_0C055_satFinishHook:
    jmp $5026
M20_0C058_rasterHook:
    jsr $D663
    jsr $D64A
    lda $5023
    beq M20_0C06F_updatePalette
    stz $5023
    jsr $A07B
    jsr $BF60
    jsr $A0F3
M20_0C06F_updatePalette:
    lda $A28E
    ora $A28F
    beq M20_0C07A_captionIrqDone
    jsr $A269
M20_0C07A_captionIrqDone:
    rts
M20_0C07B_readCaptionRaster:
    lda $A28E
    cmp $A28F
    beq M20_0C09D
    sta $A28F
    cmp #$00
    beq M20_0C08E_hideCaptionInMargin
    ldy #$44
    bra M20_0C090_commitMarginControl
M20_0C08E_hideCaptionInMargin:
    ldy #$04
M20_0C090_commitMarginControl:
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $D6D5
    pla
    tam #$40
M20_0C09D:
    rts
M20_0C09E:
    ldx $A290
    cpx #$1B
    bcs M20_0C0E7_hideCue
    lda $3EF3
    cmp $A537,x
    bcc M20_0C0BC
    bne M20_0C0B7
    lda $3EF2
    cmp $A51C,x
    bcc M20_0C0BC
M20_0C0B7:
    inc $A290
    bra M20_0C09E
M20_0C0BC:
    lda $3EF3
    cmp $A501,x
    bcc M20_0C0E7_hideCue
    bne M20_0C0CE_cueIsDue
    lda $3EF2
    cmp $A4E6,x
    bcc M20_0C0E7_hideCue
M20_0C0CE_cueIsDue:
    txa
    ina
    cmp $A28E
    beq M20_0C0F2_cueApplied
    cmp $A292
    bne M20_0C0F2_cueApplied
    sta $A28E
    tii $A362,$A2E2,$0080
    jmp $A23C
M20_0C0E7_hideCue:
    lda $A28E
    beq M20_0C0F2_cueApplied
    stz $A28E
    jmp $A23C
M20_0C0F2_cueApplied:
    rts
M20_0C0F3_prepareCue:
    ldx $A290
    txa
    ina
    cmp $A28E
    bne M20_0C0FE_pendingCueSelected
    inx
M20_0C0FE_pendingCueSelected:
    cpx #$1B
    bcs M20_0C160_cuePreparationDone
    txa
    ina
    cmp $A292
    beq M20_0C160_cuePreparationDone
    cmp $A291
    beq M20_0C130
    sta $A291
    lda $A588,x
    sta $A294
    lda $A5A3,x
    sta $A295
    lda $A5BE,x
    sta $A296
    stz $A293
    stz $A362
    tii $A362,$A363,$007F
M20_0C130:
    lda $3EF1
    cmp $A56D,x
    bcc M20_0C160_cuePreparationDone
    bne M20_0C142_prepTimeReached
    lda $3EF0
    cmp $A552,x
    bcc M20_0C160_cuePreparationDone
M20_0C142_prepTimeReached:
    lda $A293
    cmp $A5D9,x
    bcs M20_0C15A_finishPreparingCue
    phx
    jsr $A161
    plx
    inc $A293
    lda $A293
    cmp $A5D9,x
    bcc M20_0C160_cuePreparationDone
M20_0C15A_finishPreparingCue:
    lda $A291
    sta $A292
M20_0C160_cuePreparationDone:
    rts
M20_0C161_uploadCueTile:
    tii $20E8,$A29E,$0004
    tma #$40
    pha
    lda $A296
    tam #$40
    lda $A294
    sta.b $E8
    lda $A295
    sta.b $E9
    cly
    jsr $A1B0
    tya
    clc
    adc $A294
    sta $A294
    bcc M20_0C18B_nextTileSourceReady
    inc $A295
M20_0C18B_nextTileSourceReady:
    pla
    tam #$40
    st0 #$00
    lda $A29B
    sta.w $0002
    lda $A29C
    sta.w $0003
    st0 #$02
    lda #$A2
    ldy #$A2
    jsr $BF00
    jsr $A200
    tii $A29E,$20E8,$0004
    rts
M20_0C1B0_unpackCueTile:
    lda ($E8),y
    sta $A29B
    iny
    lda ($E8),y
    sta $A29C
    iny
    lda ($E8),y
    sta $A297
    iny
    lda ($E8),y
    sta $A298
    iny
    lda ($E8),y
    sta $A299
    iny
    lda ($E8),y
    sta $A29A
    iny
M20_0C1D4_unpackCaptionPlanes:
    clx
M20_0C1D5_unpackToken:
    lda ($E8),y
    bmi M20_0C1EB_unpackZeros
    iny
    sta $A29D
M20_0C1DD_unpackLiteral:
    lda ($E8),y
    iny
    sta $A2A2,x
    inx
    dec $A29D
    bne M20_0C1DD_unpackLiteral
    bra M20_0C1FB_endUnpackRun
M20_0C1EB_unpackZeros:
    iny
    and #$7F
    sta $A29D
    cla
M20_0C1F2_unpackZero:
    sta $A2A2,x
    inx
    dec $A29D
    bne M20_0C1F2_unpackZero
M20_0C1FB_endUnpackRun:
    cpx #$40
    bcc M20_0C1D5_unpackToken
    rts
M20_0C200_recordCueTile:
    lda $A293
    asl
    asl
    asl
    tax
    lda $A299
    sta $A362,x
    lda $A29A
    sta $A363,x
    lda $A297
    sta $A364,x
    lda $A298
    sta $A365,x
    ldy #$05
M20_0C221_shiftPatternAddress:
    lsr $A29C
    ror $A29B
    dey
    bne M20_0C221_shiftPatternAddress
    lda $A29B
    sta $A366,x
    lda $A29C
    sta $A367,x
    lda #$8A
    sta $A368,x
    rts
    jsr $A241
    bra M20_0C246
    clx
M20_0C242:
    dex
    bne M20_0C242
    rts
M20_0C246:
    jmp $3F5C
    .db $4D, $A2
    lda #$0D
; Enter here with the VRAM write address high byte in A. Enter one LDA earlier to select $0D.
M20_0C24D_publishCaptionPage:
    st0 #$00
    st1 #$00
    sta.w $0003
    st0 #$02
    ldx #$E2
    ldy #$A2
    lda $A28E
    bne M20_0C263_captionRecordsReady
    ldx #$E2
    ldy #$A3
M20_0C263_captionRecordsReady:
    lda #$80
    jmp $BF2E
M20_0C268_captionPageWritten:
    rts
M20_0C269_setCaptionColors:
    lda #$A1
    sta $0402
    lda #$01
    sta $0403
    stz $0404
    stz $0405
    lda #$AF
    sta $0402
    lda #$01
    sta $0403
    lda #$FF
    sta $0404
    lda #$01
    sta $0405
    rts
T20_visibleCaption: .db 0
T20_latchedCaption: .db 0
T20_nextCaption: .db 0
T20_preparingCue: .db 0
T20_preparedCue: .db 0
T20_preparedTiles: .db 0
T20_dataPointer: .dw 0
T20_dataBank: .db 0
T20_tileX: .dw 0
T20_tileY: .dw 0
T20_tilePattern: .dw 0
T20_runLength: .db 0
T20_previousPointers: .dsb 4,0
T20_tilePlanes: .dsb 64,0
T20_captionSat: .dsb 16*8,0
T20_queuedSat: .dsb 16*8,0
T20_blankSat: .dsb 16*8,0
M20_0C462_track20CaptionIrq:
    tma #$20
    pha
    lda #$86
    tam #$20
    jsr $A05E
    pla
    tam #$20
    lda.b $33
    sta.w $0000
    rts
M20_0C475_track20CaptionSatPrepare:
    jsr $7A82
    lda #$40
    rts
M20_0C47B_track20CaptionSatCount:
    lda #$20
    bbr0 $1F,M20_0C482
    lda #$10
M20_0C482:
    sta.b $1E
    rts
M20_0C485_pendingStatus: .db 0
M20_0C486_physicalCaptionField: .dw 0
; Enter the image copied to $5000 at $5026.
M20_0C488_captionSatFinish:
    cpy #$80
    bne M20_0C49D
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $DCC0
    pla
    tam #$40
    jmp $503B
    nop
M20_0C49D:
    jsr $7A93
    jmp $5CBC
    .db $00, $00, $00
M20_0C4A6_biosCaptionWaitBridge:
    php
    sei
    tma #$40
    pha
    lda #$85
    tam #$40
    jmp $D676
M20_0C4B2_captionTopBeforeTransferBridge:
    php
    sei
    pha
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $D7A8
    pla
    tam #$40
    pla
    plp
    jmp $72BB
T20_BeforeShowTimes: .dsb 31,0
T20_ShowTimeLo:
    .db $57, $E6, $98, $E7, $97, $B4, $21, $EA, $22, $9D, $B4, $8D, $41, $24, $E2, $70
    .db $0A, $8C, $5E, $E3, $59, $3B, $BB, $42, $84, $45, $A3
T20_ShowTimeHi:
    .db $01, $01, $02, $02, $03, $04, $05, $05, $07, $07, $08, $09, $0A, $0B, $0B, $0C
    .db $0D, $0D, $0E, $0E, $0F, $10, $10, $11, $12, $13, $13
T20_HideTimeLo:
    .db $8C, $32, $DB, $56, $7C, $E8, $BD, $9A, $6D, $7F, $37, $25, $B0, $BA, $36, $C6
    .db $74, $F5, $B7, $46, $D6, $92, $2A, $3A, $1B, $8E, $1F
T20_HideTimeHi:
    .db $01, $02, $02, $03, $04, $04, $05, $06, $07, $08, $09, $0A, $0A, $0B, $0C, $0C
    .db $0D, $0D, $0E, $0F, $0F, $10, $11, $12, $13, $13, $14
T20_PrepareTimeLo:
    .db $30, $BE, $71, $C0, $70, $8C, $F9, $C2, $FA, $75, $8D, $65, $1A, $FD, $BA, $49
    .db $E3, $64, $36, $BC, $32, $13, $93, $1B, $5D, $1E, $7C
T20_PrepareTimeHi:
    .db $01, $01, $02, $02, $03, $04, $04, $05, $06, $07, $08, $09, $0A, $0A, $0B, $0C
    .db $0C, $0D, $0E, $0E, $0F, $10, $10, $11, $12, $13, $13
T20_CaptionPtrLo:
    .db $7E, $86, $B0, $53, $00, $03, $23, $C7, $EF, $7A, $77, $16, $F3, $7E, $07, $88
    .db $02, $AB, $4E, $8E, $DB, $00, $A2, $2A, $85, $04, $50
T20_CaptionPtrHi:
    .db $AB, $AA, $DF, $DA, $C0, $AB, $CD, $C8, $A9, $C3, $C6, $CB, $D8, $D4, $D1, $DD
    .db $D6, $A8, $A9, $DB, $D2, $A8, $DC, $CF, $D7, $DF, $DE
T20_CaptionBank:
    .db $86, $86, $84, $84, $84, $86, $84, $84, $86, $84, $84, $84, $84, $84, $84, $84
    .db $84, $86, $86, $84, $84, $86, $84, $84, $84, $84, $84
T20_CaptionCapacity:
    .db $03, $03, $02, $06, $10, $03, $09, $0B, $03, $0E, $0B, $09, $07, $07, $09, $04
    .db $07, $04, $03, $05, $08, $03, $04, $09, $07, $04, $04, $00, $00, $00, $00, $00
    .db $00, $00, $00, $00, $00, $00, $00, $00, $14, $01, $14, $02, $14, $03, $14, $04
    .db $14, $05, $14, $06, $14, $07, $14, $08, $14, $09, $14, $0A, $14, $0B, $14, $0C
    .db $14, $0D, $14, $0E, $14, $0F, $14, $10, $14, $11, $14, $12, $14, $13, $14, $14
    .db $14, $15, $14, $16, $14, $17, $14, $18, $14, $19, $14, $1A, $14, $1B, $14, $1C
    .db $14, $1D, $14, $1E, $14, $1F, $14, $20, $14, $21, $14, $22, $14, $23, $14, $24
    .db $14, $25, $14, $26, $14, $27, $14, $28, $14, $29, $14, $2A, $14, $2B, $14, $2C
    .db $14, $2D, $14, $2E, $14, $2F, $14, $30, $14, $31, $14, $32, $14, $33, $14, $34
    .db $14, $35, $14, $36, $14, $37, $14, $38, $14, $39, $14, $3A, $14, $3B, $14, $3C
    .db $14, $3D, $14, $3E, $14, $3F, $14, $40, $14, $41, $14, $42, $14, $43, $04, $44
    .db $04, $45, $04, $46, $14, $47, $14, $48, $14, $49, $14, $4A, $14, $4B, $14, $4C
    .db $14, $4D, $14, $4E, $24, $4F, $24, $50, $14, $51, $14, $52, $14, $53, $04, $54
    .db $04, $55, $04, $56, $14, $57, $14, $58, $14, $59, $04, $5A, $04, $5B, $14, $5C
    .db $14, $5D, $14, $5E, $24, $5F, $24, $60, $14, $61, $14, $62, $14, $63, $04, $64
    .db $04, $65, $04, $66, $14, $67, $14, $68, $14, $69, $04, $6A, $14, $6B, $14, $6C
    .db $14, $6D, $24, $6E, $24, $6F, $24, $70, $14, $71, $14, $72, $14, $73, $14, $74
    .db $14, $75, $14, $76, $14, $77, $14, $78, $14, $79, $14, $7A, $14, $7B, $14, $7C
    .db $24, $7D, $24, $7E, $24, $7F, $24, $80, $14, $81, $14, $82, $14, $83, $14, $84
    .db $14, $85, $14, $86, $14, $87, $14, $88, $14, $89, $14, $8A, $14, $8B, $24, $8C
    .db $24, $8D, $24, $8E, $24, $8F, $24, $90, $14, $91, $14, $92, $14, $93, $14, $94
    .db $14, $95, $14, $96, $14, $97, $14, $98, $14, $99, $14, $9A, $14, $9B, $24, $9C
    .db $24, $9D, $24, $9E, $24, $9F, $24, $A0, $14, $A1, $14, $A2, $14, $A3, $14, $A4
    .db $14, $A5, $14, $A6, $14, $A7, $14, $A8, $14, $A9, $14, $AA, $14, $AB, $24, $AC
    .db $24, $AD, $24, $AE, $24, $AF, $24, $B0, $14, $B1, $14, $B2, $14, $B3, $14, $B4
    .db $14, $B5, $14, $B6, $14, $B7, $14, $B8, $14, $B9, $14, $BA, $14, $BB, $24, $BC
    .db $24, $BD, $24, $BE, $24, $BF, $24, $C0, $14, $C1, $14, $C2, $14, $C3, $14, $C4
    .db $14, $C5, $14, $C6, $14, $C7, $14, $C8, $14, $C9, $14, $CA, $24, $CB, $24, $CC
    .db $24, $CD, $24, $CE, $24, $CF, $24, $D0, $14, $D1, $14, $D2, $14, $D3, $14, $D4
    .db $14, $D5, $14, $D6, $14, $D7, $14, $D8, $14, $D9, $14, $DA, $24, $DB, $24, $DC
    .db $24, $DD, $24, $DE, $24, $DF, $24, $E0, $14, $E1, $14, $E2, $14, $E3, $14, $E4
    .db $14, $E5, $14, $E6, $14, $E7, $14, $E8, $14, $E9, $14, $EA, $24, $EB, $24, $EC
    .db $24, $ED, $24, $EE, $24, $EF, $24, $F0, $14, $F1, $14, $F2, $14, $F3, $14, $F4
    .db $14, $F5, $14, $F6, $14, $F7, $14, $F8, $14, $F9, $14, $FA, $14, $FB, $04, $FC
    .db $24, $FD, $24, $FE, $24, $FF, $24
T20_Cue22_Packet:
    .dw $5D40, $5D80, $5EC0
    .dsb 165,0
T20_Cue18_Packet:
    .dw $3940, $3980, $3A00, $3A80
    .dsb 155,0
T20_Cue19_Packet:
    .dw $5DC0, $5E40, $5E80
    .dsb 155,0
T20_Cue09_Packet:
    .dw $7980, $7A00, $7A80
    .dsb 145,0
T20_Cue02_Packet:
    .dw $6B80, $7780, $7880
    .dsb 119,0
T20_Cue06_Packet:
    .dw $7900, $7940, $7980
    .dsb 117,0
T20_Cue01_Packet:
    .dw $35C0, $3EC0, $3FC0
    .dsb 114,0
    .dsb 4874, 0
M20_0DF00_sharedSubtitleTile:
    EmitSharedSubtitleOutput
    .dsb 13,$FF ; gap before the next entry
M20_0DF50:
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $D800
    pla
    tam #$40
    jmp $A246
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $D8B4
    pla
    tam #$40
    jmp $BF70
    ldx $A290
    txa
    ina
    cmp $A28E
    bne M20_0DF8D
    lda $3EF3
    cmp $A501,x
    bcc M20_0DF8C
    bne M20_0DF8D
    lda $3EF2
    cmp $A4E6,x
    bcs M20_0DF8D
M20_0DF8C:
    rts
M20_0DF8D:
    jmp $A09E
.ends

; ===== Module 21 / sector 2690 =====

.bank 26 slot 0
.org $0001
.section "M21_000001_0016" force
M21_00001:
    phx
    phy
    tma #$20
    pha
    lda #$86
    tam #$20
    jsr $BF50
    pla
    tam #$20
    ply
    plx
    lda #$00
    sta.b $04
    rts
.ends

.bank 26 slot 0
.org $108E
.section "M21_00108E_0035" force
M21_0108E:
    jmp $7AA9
    lda.w $0000
    sta.b $01
    lda.b $01
    and #$20
    bne M21_0109F
    jmp $51B3
M21_0109F:
    lda #$07
    sta.w $0000
    jsr $794E
    jmp $50B7
    .db $00
M21_010AB:
    lda #$08
    sta.w $0000
    tia $2433,$0002,$0002
    st0 #$05
    jsr $5BE9
    nop
    sta.w $0002
    jsr $5BD8
.ends

.bank 26 slot 0
.org $1BD2
.section "M21_001BD2_0023" force
M21_01BD2:
    jsr $7940
    jmp $5BF6
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $C139
    pla
    tam #$40
    lda $2066
    rts
    lda $5BF4
    bpl M21_01BF2
    lda.b $F3
    and.b $24
M21_01BF2:
    rts
    .db $00, $80
.ends

.bank 26 slot 0
.org $1C46
.section "M21_001C46_0004" force
M21_01C46:
    jsr $7A8C
    nop
.ends

.bank 26 slot 0
.org $1C62
.section "M21_001C62_0004" force
M21_01C62:
    jsr $C9CB
    nop
.ends

.bank 26 slot 0
.org $1CB9
.section "M21_001CB9_0004" force
M21_01CB9:
    jsr $7A9D
    nop
.ends

.bank 27 slot 0
.org $14B0
.section "M21_0034B0_0006" force
M21_034B0:
    .db $04, $0C, $02, $0F, $0D, $EF
.ends

.bank 27 slot 0
.org $1925
.section "M21_003925_0112" force
M21_03925:
    lda #$00
    jmp $792A
M21_0392A_CaptionBankBridge:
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
    jsr $C044
    pla
    tam #$40
    rts
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $C096
    pla
    tam #$40
    rts
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $C0FD
    pla
    tam #$40
    rts
    php
    sei
    sta $22D2
    sta $7987
    plp
    rts
    tst #$FF,$7987
    beq M21_03981
    bit #$20
    beq M21_03984
    stz $7987
M21_03981:
    stz $22D2
M21_03984:
    jmp $5096
    .db $00
    lda.b $D2
    sta $2444
    lda.b $D3
    sta $2445
    stz $647D
    lda #$F4
    sta.b $D6
    lda #$79
    sta.b $D7
    stz $2AD8
    stz $7A36
    jmp $6383
    sta.w $0002
    lda #$00
    sta.w $0003
    rts
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $C40D
    pla
    tam #$40
    rts
    tii $79CF,$5648,$0003
    jsr $5606
    tii $79D2,$5648,$0003
    rts
T21_RowHook:
    jmp $79D5
T21_RestoreRow:
    RestoreRowPrefix
T21_WriteRow:
    tii $2004,$79DD,$0002
    tia $FFFF,$0002,$0028
    clc
    lda.b $04
    adc #$28
    sta.b $04
    bcc M21_039EE
    inc.b $05
M21_039EE:
    clx
    jmp $5661
    .db $00
    rts
    ldx #$01
    stx $2272
    ldx $2AD8
    beq M21_03A2F
    pha
    sei
    lda $7A36
    bne M21_03A18
    st0 #$00
    lda $2444
    sta.w $0002
    lda $2445
    sta.w $0003
    st0 #$02
    inc $7A36
M21_03A18:
    lda $647D
    sta.w $0002
    pla
    sta.w $0003
    cli
    inc $2444
    bne M21_03A2B
    inc $2445
M21_03A2B:
    stz $2AD8
    rts
M21_03A2F:
    sta $647D
    dec $2AD8
    rts
    .db $00
.ends

.bank 27 slot 0
.org $1A87
.section "M21_003A87_0039" force
M21_03A87:
    lda #$03
    jmp $792A
    tma #$40
    sta $7AC0
    lda #$85
    tam #$40
    jsr $C0BF
    st0 #$00
    lda.b $1E
    rts
    jsr $C0EC
    lda $7AC0
    tam #$40
    st0 #$13
    cla
    rts
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $C1A2
    pla
    tam #$40
    lda.b $01
    beq M21_03ABD
    jmp $7974
M21_03ABD:
    jmp $51BC
.ends

.bank 27 slot 0
.org $1C23
.section "M21_003C23_0004" force
M21_03C23:
    jsr $4001
    nop
.ends

.bank 27 slot 0
.org $1D10
.section "M21_003D10_0003" force
M21_03D10:
    jsr $79AF
.ends

.bank 27 slot 0
.org $1DD7
.section "M21_003DD7_0016" force
M21_03DD7:
    jsr $79BD
M21_03DDA:
    lda $297A
    and #$80
    beq M21_03DDA
    stz $204B
    lda #$C0
    trb.b $F3
    lda #$01
    jsr $796A
.ends

.bank 27 slot 0
.org $1ED9
.section "M21_003ED9_0003" force
M21_03ED9:
    jsr $79AF
.ends

.bank 27 slot 0
.org $1FB9
.section "M21_003FB9_0003" force
M21_03FB9:
    jsr $796A
.ends

.bank 28 slot 0
.org $0008
.section "M21_004008_0005" force
M21_04008:
    jsr $5019
    nop
    nop
.ends

.bank 28 slot 0
.org $0093
.section "M21_004093_0003" force
M21_04093:
    jsr $7BE4
.ends

.bank 28 slot 0
.org $00AF
.section "M21_0040AF_0003" force
M21_040AF:
    jsr $7988
.ends

.bank 28 slot 0
.org $00CB
.section "M21_0040CB_0003" force
M21_040CB:
    jsr $7988
.ends

.bank 28 slot 0
.org $0163
.section "M21_004163_0005" force
M21_04163:
    jsr $5019
    nop
    nop
.ends

.bank 28 slot 0
.org $01F3
.section "M21_0041F3_0016" force
M21_041F3:
    jsr $93BB
M21_041F6:
    lda $297A
    and #$80
    beq M21_041F6
    stz $204B
    lda #$C0
    trb.b $F3
    lda #$01
    jsr $796A
.ends

.bank 28 slot 0
.org $027F
.section "M21_00427F_0005" force
M21_0427F:
    jsr $5019
    nop
    nop
.ends

.bank 28 slot 0
.org $02A4
.section "M21_0042A4_0003" force
M21_042A4:
    jsr $796A
.ends

.bank 28 slot 0
.org $02C4
.section "M21_0042C4_0003" force
M21_042C4:
    jmp $3EB9
.ends

.bank 28 slot 0
.org $13BB
.section "M21_0053BB_0018" force
M21_053BB:
    php
    pha
    tma #$40
    pha
    lda #$85
    tam #$40
M21_053C4:
    lda $C2FB
    cmp #$01
    beq M21_053C4
    pla
    tam #$40
    pla
    plp
    jmp $5606
.ends

.bank 29 slot 0
.org $0000
.section "M21_008000_2000" force
M21_08000:
T21_Cue19_Packet:
    .dw $77C0, $7800, $7840, $7880, $78C0, $7C40, $7C80, $7CC0, $7D00, $7D40, $7D80, $7DC0, $7E00, $7E40, $7E80, $7EC0
    .dsb 846,0
T21_Cue07_Packet:
    .dw $6C40, $6F00, $6F40, $7800, $7840, $7880, $78C0, $7900, $7940, $7980, $79C0, $7A00, $7A40, $7E00, $7E80
    .dsb 791,0
T21_Cue05_Packet:
    .dw $6F00, $6F40, $7800, $7840, $7880, $78C0, $7900, $7940, $7980, $79C0, $7A00, $7A40, $7E00, $7E80
    .dsb 743,0
T21_Cue21_Packet:
    .dw $7840, $7880, $78C0, $7C40, $7C80, $7CC0, $7D00, $7D40, $7D80, $7DC0, $7E00, $7E40, $7E80, $7EC0
    .dsb 727,0
T21_Cue20_Packet:
    .dw $7900, $7940, $7980, $79C0, $7A00, $7A40, $7A80, $7AC0, $7B00, $7B40, $7B80, $7BC0, $7C00
    .dsb 721,0
T21_Cue08_Packet:
    .dw $6740, $6800, $6840, $6900, $6940, $6A00, $6A40, $6B00, $6B40, $6C00, $6D00, $6D40, $6E00, $6E40
    .dsb 717,0
T21_Cue18_Packet:
    .dw $7900, $7940, $7980, $79C0, $7A00, $7A40, $7A80, $7AC0, $7B00, $7B40, $7B80, $7BC0, $7C00
    .dsb 666,0
T21_Cue17_Packet:
    .dw $7C40, $7C80, $7CC0, $7D00, $7D40, $7D80, $7DC0, $7E00, $7E40, $7E80, $7EC0
    .dsb 608,0
T21_Cue16_Packet:
    .dw $6A40, $6B00, $6B40, $6C00, $6C40, $6D00, $6D40, $6E00, $6E40, $6F00, $6F40
    .dsb 572,0
T21_Cue24_Packet:
    .dw $7B80, $7BC0, $7C00, $7C40, $7C80, $7CC0, $7D00, $7D40, $7D80, $7DC0
    .dsb 511,0
T21_Cue13_Packet:
    .dw $6E00, $6E40, $6F00, $7980, $79C0, $7A00, $7A40, $7E00, $7E80
    .dsb 449,0
T21_Cue14_Packet:
    .dw $6D40, $6F40, $7800, $7840, $7880, $78C0, $7900, $7940
    .dsb 447,0
T21_UnusedAfterCue14: ; Outside the cell count, preserve bank contents.
    .db $F7, $7F, $82, $06, $C1, $1F, $22, $20, $C1, $1F, $82, $08, $F7, $7F, $00, $02
    .db $00, $02, $00, $02, $86, $C0, $7B, $9C, $00, $08, $01, $83, $19, $70, $80, $FF
    .db $80, $FF, $80, $FF, $00, $FF, $FF, $FF, $FF, $FF, $FF, $FF, $FF, $FF, $80, $FF
    .db $00, $70, $00, $70, $00, $70, $89, $03, $20, $00, $FF, $83, $06, $FC, $00, $02
    .db $66, $FC, $66, $82, $07, $FF, $00, $20, $00, $20, $00, $20, $86, $00, $7C, $AC
    .db $00, $08, $01, $8D, $07, $F0, $00, $F0, $00, $F0, $00, $F0, $9B, $03, $60, $00
    .db $60, $8E
.ends

.bank 30 slot 0
.org $0000
.section "M21_00A000_09AB" force
M21_0A000_CaptionDispatch:
    jsr $C01F
    tax
    lda $C2FC,x
    sta $C130
    lda $C2FD,x
    sta $C131
    lda $C2FE,x
    sta $C132
    jsr $C07D
    lda #$0D
    sta.b $33
    cla
    rts
    pha
    tsx
    lda $210A,x
    cmp #$7E
    bne M21_0A034
    lda $2109,x
    cmp #$F6
    bne M21_0A042
    jsr $C374
    bra M21_0A042
M21_0A034:
    cmp #$7D
    bne M21_0A042
    lda $2109,x
    cmp #$37
    bne M21_0A042
    jsr $C33B
M21_0A042:
    pla
    rts
    jsr $C3F6
    lda $2ACF
    sec
    sbc #$02
    asl
    asl
    asl
    sta $C130
    lda $2AD3
    sec
    sbc #$0F
    sta $C131
    clc
    adc $2AD4
    ina
    sta $C132
    lda $C131
    cmp #$30
    bne M21_0A071
    jsr $C302
    jsr $C8DA
M21_0A071:
    lda $2AD4
    cmp #$EF
    bcc M21_0A07D
    lda #$F0
    sta $C132
M21_0A07D:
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
    st0 #$07
    sec
    lda $2431
    sbc $C130
    sta.w $0002
    lda $2432
    sbc #$00
    sta.w $0003
    st0 #$08
    sec
    lda $2433
    sbc $C131
    sta.w $0002
    lda $2434
    sbc #$00
    sta.w $0003
    rts
    tii $2052,$C133,$0004
    sec
    lda.b $52
    sbc $C130
    sta.b $52
    lda.b $53
    sbc #$00
    sta.b $53
    sec
    lda.b $54
    sbc $C130
    sta.b $54
    lda.b $55
    sbc #$00
    sta.b $55
    jsr $C3E1
    jsr $C8F6
    jsr $C892
    rts
    tii $C133,$2052,$0004
    lda $5C4E
    sta $C40C
    jsr $C8C7
    rts
    lda ($14),y
    sec
    sbc.b $56,x
    sta $C137
    iny
    lda ($14),y
    sbc.b $57,x
    and #$03
    sta $C138
    ora $C137
    beq M21_0A128
    lda $C137
    clc
    adc $C131
    sta.w $0002
    lda $C138
    adc #$00
    sta.w $0003
    iny
    rts
M21_0A128:
    stz.w $0002
    stz.w $0003
    iny
    rts
    .db $00, $00, $F0, $00, $00, $00, $00, $00, $00
    lda $5BF3
    bne M21_0A191
    lda $29C0
    bne M21_0A18C
    lda.b $F3
    and.b $24
    bit #$C0
    bne M21_0A157
    lda $C132
    cmp #$F0
    bcs M21_0A18C
    jsr $C28D
    bra M21_0A186
M21_0A157:
    lda $C131
    bne M21_0A177
    lda $C132
    cmp #$F0
    bcs M21_0A18C
    lda #$02
    sta $C2FB
    lda $C132
    dea
    jsr $C192
    lda.b $F3
    and.b $24
    ora #$04
    bra M21_0A186
M21_0A177:
    stz $C2FB
    cla
    jsr $C192
    lda.b $F3
    and.b $24
    and #$3F
    ora #$44
M21_0A186:
    st0 #$05
    sta.w $0002
    rts
M21_0A18C:
    lda #$04
    sta $C2FB
M21_0A191:
    rts
    clc
    adc #$40
    st0 #$06
    sta.w $0002
    lda #$00
    adc #$00
    sta.w $0003
    rts
    stz $7A36
    lda.w $0000
    sta $C2FA
    jsr $C2B6
    lda $C2FA
    and #$04
    bne M21_0A1B8
    jmp $C235
M21_0A1B8:
    lda $C2FB
    cmp #$04
    bcs M21_0A235
    inc $C2FB
    cmp #$03
    bcs M21_0A203
    cmp #$01
    beq M21_0A1DF
    cmp #$02
    beq M21_0A1F3
    lda $C131
    dea
    jsr $C192
    lda.b $F3
    and.b $24
    and #$3F
    ora #$04
    bra M21_0A22A
M21_0A1DF:
    lda $C132
    dea
    jsr $C192
    lda $C40B
    bra M21_0A1EF
    lda.b $F3
    and.b $24
M21_0A1EF:
    ora #$04
    bra M21_0A22A
M21_0A1F3:
    lda $C132
    jsr $C192
    lda.b $F3
    and.b $24
    and #$3F
    ora #$04
    bra M21_0A22A
M21_0A203:
    lda #$04
    sta $C2FB
    lda $C2FA
    and #$20
    bne M21_0A224
    lda #$80
    sta $5BF3
    jsr $C3CE
    lda $C2FA
    ora #$20
    sta $C2FA
    jsr $C25A
    bra M21_0A22A
M21_0A224:
    lda.b $F3
    and.b $24
    and #$3B
M21_0A22A:
    jsr $C186
    lda $C2FA
    and #$FB
    sta.b $01
    rts
M21_0A235:
    lda $C2FA
    and #$20
    beq M21_0A254
    lda $5BF3
    beq M21_0A254
    stz $5BF3
    lda #$80
    sta $5BF4
    jsr $C139
    lda $C2FA
    and #$DF
    sta.b $01
    rts
M21_0A254:
    lda $C2FA
    sta.b $01
    rts
    lda.b $F3
    and.b $24
    sta $C40B
    bit #$C0
    beq M21_0A27C
    tst #$FF,$C131
    beq M21_0A2B2
    stz $C2FB
    lda #$01
    sta $C2F9
    cla
    jsr $C192
    jsr $C2A1
    bra M21_0A2AA
M21_0A27C:
    lda $C132
    cmp #$F0
    bcs M21_0A2AE
    lda #$02
    sta $C2F9
    jsr $C28D
    bra M21_0A2AA
    lda #$03
    sta $C2FB
    lda $C132
    jsr $C192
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
M21_0A2AA:
    sta $5BF4
    rts
M21_0A2AE:
    lda.b $F3
    and.b $24
M21_0A2B2:
    and #$3B
    bra M21_0A2AA
    lda $C2F9
    beq M21_0A2F8
    lda $C2FA
    and #$20
    beq M21_0A2F8
    lda $C2F9
    cmp #$02
    bne M21_0A2E5
    lda.b $F3
    and.b $24
    bit #$C0
    beq M21_0A2E5
    lda $C131
    beq M21_0A2E5
    dea
    jsr $C192
    lda #$01
    sta $C2FB
    jsr $C2A1
    jsr $C186
M21_0A2E5:
    stz $C2F9
    stz $5BF3
    lda #$80
    sta $5BF4
    lda $C2FA
    and #$DF
    sta $C2FA
M21_0A2F8:
    rts
    .db $00, $00, $04, $40, $37, $B7, $00, $00
T21_ClockTail: .db $F0
T21_ClockReturnEntry:
    php
    sei
    pha
    phx
    phy
    lda #$04
    sta $C3AD
    ldx #$14
    ldy #$10
M21_0A310:
    st0 #$00
    stx.w $0002
    lda $C3AD
    sta.w $0003
    st0 #$02
    tia $C3AE,$0002,$0018
    txa
    clc
    adc #$20
    tax
    bcc M21_0A32E
    inc $C3AD
M21_0A32E:
    dey
    bne M21_0A310
    lda.b $33
    sta.w $0000
    ply
    plx
    pla
    plp
    rts
    php
    sei
    pha
    phx
    phy
    lda #$06
    sta $C3AD
    ldx #$10
    ldy #$10
M21_0A349:
    st0 #$00
    stx.w $0002
    lda $C3AD
    sta.w $0003
    st0 #$02
    tia $C3AE,$0002,$0020
    txa
    clc
    adc #$20
    tax
    bcc M21_0A367
    inc $C3AD
M21_0A367:
    dey
    bne M21_0A349
    lda.b $33
    sta.w $0000
    ply
    plx
    pla
    plp
    rts
    php
    sei
    pha
    phx
    phy
    lda #$04
    sta $C3AD
    ldx #$10
    ldy #$10
M21_0A382:
    st0 #$00
    stx.w $0002
    lda $C3AD
    sta.w $0003
    st0 #$02
    tia $C3AE,$0002,$0008
    txa
    clc
    adc #$20
    tax
    bcc M21_0A3A0
    inc $C3AD
M21_0A3A0:
    dey
    bne M21_0A382
    lda.b $33
    sta.w $0000
    ply
    plx
    pla
    plp
    rts
    .db $00, $FF, $00, $FF, $00, $FF, $00, $FF, $00, $FF, $00, $FF, $00, $FF, $00, $FF
    .db $00, $FF, $00, $FF, $00, $FF, $00, $FF, $00, $FF, $00, $FF, $00, $FF, $00, $FF
    .db $00
M21_0A3CE_selectPendingSat:
    lda $C40C
    sta $5CC1
    st0 #$13
    st1 #$00
    sta.w $0003
    lda.b $33
    sta.w $0000
    rts
    lda #$0C
    ldx $5BF3
    beq M21_0A3EF
    lda $C40C
    eor #$01
    bra M21_0A3F2
M21_0A3EF:
    sta $5CC1
M21_0A3F2:
    sta $5C4E
    rts
    lda $5C66
    cmp #$B1
    bne M21_0A404
    tii $C405,$5C66,$0006
M21_0A404:
    rts
    jsr $C0FD
    jmp $5C77
    .db $00, $0C
    jsr $7046
    tii $2444,$2004,$0002
    lda $243E
    cmp #$30
    bne M21_0A426
    lda #$92
    ldx #$C4
    ldy #$17
    bra M21_0A42C
M21_0A426:
    lda #$92
    ldx #$C6
    ldy #$13
M21_0A42C:
    sta $C44D
    stx $C44E
    sty $C491
    ldy #$10
M21_0A437:
    sei
    stz.b $33
    st0 #$00
    lda.b $04
    sta.w $0002
    lda.b $05
    sta.w $0003
    lda #$02
    sta.b $33
    st0 #$02
    tia $FFFF,$0002,$0020
    cli
    clc
    lda.b $04
    adc $2870
    sta.b $04
    bcc M21_0A460
    inc.b $05
M21_0A460:
    clc
    lda $C44D
    adc #$20
    sta $C44D
    bcc M21_0A46E
    inc $C44E
M21_0A46E:
    dey
    bne M21_0A437
    stz.b $0C
    lda #$01
    sta.b $0D
    clc
    lda.b $08
    adc #$80
    sta.b $08
    bcc M21_0A482
    inc.b $09
M21_0A482:
    lda #$FF
    sta.b $0E
    lda $C491
    sta.b $0F
    lda #$11
    sta.b $10
    clx
    rts
T21_PackedBatState: .db 0
T21_FirstPackedData:
    BatRow16 $700, $33, $33, $00, $00, $00, $00, $00, $00
    BatRow16 $710, $33, $33, $00, $00, $00, $00, $00, $00
    BatRow16 $720, $33, $33, $00, $00, $00, $00, $00, $00
    BatRow16 $730, $33, $33, $00, $00, $00, $00, $00, $00
    BatRow16 $740, $32, $33, $03, $00, $00, $00, $00, $00
    BatRow16 $750, $22, $22, $03, $00, $00, $00, $00, $00
    BatRow16 $760, $22, $22, $33, $33, $00, $00, $00, $00
    BatRow16 $770, $22, $22, $33, $33, $00, $00, $00, $00
    BatRow16 $780, $22, $22, $22, $33, $03, $00, $00, $00
    BatRow16 $790, $22, $22, $22, $32, $33, $00, $00, $00
    BatRow16 $7A0, $22, $22, $22, $32, $33, $00, $00, $00
    BatRow16 $7B0, $22, $22, $22, $32, $33, $03, $00, $00
    BatRow16 $7C0, $22, $22, $22, $22, $32, $03, $00, $00
    BatRow16 $7D0, $22, $22, $22, $22, $22, $32, $03, $00
    BatRow16 $7E0, $22, $22, $22, $22, $22, $22, $33, $11
    BatRow16 $7F0, $22, $22, $22, $22, $22, $22, $32, $11
T21_SecondPackedData:
    BatRow16 $300, $33, $33, $00, $00, $00, $00, $00, $00
    BatRow16 $310, $33, $33, $00, $00, $00, $00, $00, $00
    BatRow16 $320, $33, $33, $00, $00, $00, $00, $00, $00
    BatRow16 $330, $33, $33, $00, $00, $00, $00, $00, $00
    BatRow16 $340, $32, $33, $03, $00, $00, $00, $00, $00
    BatRow16 $350, $22, $22, $03, $00, $00, $00, $00, $00
    BatRow16 $360, $22, $22, $33, $33, $00, $00, $00, $00
    BatRow16 $370, $22, $22, $33, $33, $00, $00, $00, $00
    BatRow16 $380, $22, $22, $22, $33, $03, $00, $00, $00
    BatRow16 $390, $22, $22, $22, $32, $33, $00, $00, $00
    BatRow16 $3A0, $22, $22, $22, $32, $33, $00, $00, $00
    BatRow16 $3B0, $22, $22, $22, $32, $33, $03, $00, $00
    BatRow16 $3C0, $22, $22, $22, $22, $32, $03, $00, $00
    BatRow16 $3D0, $22, $22, $22, $22, $22, $32, $03, $00
    BatRow16 $3E0, $22, $22, $22, $22, $22, $22, $33, $11
    BatRow16 $3F0, $22, $22, $22, $22, $22, $22, $32, $11
    lda $C130
    cmp #$28
    bne M21_0A8C6
    lda $C131
    cmp #$38
    bne M21_0A8C6
    lda $3843
    cmp $C134
    bne M21_0A8C6
    lda $3842
    sec
    sbc $C133
    bcc M21_0A8C6
    cmp #$C0
    bcc M21_0A8C6
    tii $3840,$C8D7,$0002
    tii $2056,$3840,$0002
    inc $C8D9
M21_0A8C6:
    rts
    lda $C8D9
    beq M21_0A8C6
    stz $C8D9
    tii $C8D7,$3840,$0002
    rts
    .db $00, $00, $00
    st0 #$00
    st1 #$00
    st2 #$0A
    st0 #$02
    tia $C94B,$0002,$0080
    tia $C94B,$0002,$0080
    lda.b $33
    sta.w $0000
    rts
    stz.b $1E
    stz $C9DE
    lda $C131
    cmp #$30
    bne M21_0A922
    tst #$02,$2069
    beq M21_0A922
    st0 #$00
    st1 #$00
    lda $5C4E
    sta.w $0003
    st0 #$02
    tia $C923,$0002,$0028
    inc $C9DE
    lda #$14
    sta.b $1E
M21_0A922:
    rts
T21_UpperMaskSat:
    .dw $0040, $0050, $0050, $0181
    .dw $0040, $0070, $0050, $0181
    .dw $0040, $0090, $0050, $0181
    .dw $0040, $00B0, $0050, $0181
    .dw $0040, $00D0, $0050, $0181
    .dsb 96,0
.ends

.bank 30 slot 0
.org $09CB
.section "M21_00A9CB_01B0" force
M21_0A9CB:
    lda #$20
    tst #$01,$201F
    beq M21_0A9DB
    tst #$FF,$C9DE
    beq M21_0A9DB
    lda #$1B
M21_0A9DB:
    sta.b $1E
    rts
    .db $00
    jsr $C139
    lda $2066
    beq M21_0A9F7
    stz $278D
    stz $278E
    lda #$FF
    sta $27A9
    lda #$01
    sta $27AA
M21_0A9F7:
    rts
    lda.w $0000
    bit #$20
    beq M21_0AA0A
    sta $502C
    inc $502D
    bne M21_0AA0A
    inc $502E
M21_0AA0A:
    rts
    lda #$01
    sta $22D2
    tma #$20
    pha
    lda #$86
    tam #$20
    lda $A28F
    tax
    pla
    tam #$20
    cpx #$00
    beq M21_0AA39
    tii $CA3F,$C1A5,$0003
    lda $C132
    dea
    jsr $C192
    lda.b $F3
    and.b $24
    ora #$04
    jsr $C186
M21_0AA39:
    pla
    plp
    pha
    jmp $571D
    jsr $CA45
    jsr $C9F8
    lda.w $0000
    bit #$20
    bne M21_0AA5F
    bit #$04
    beq M21_0AA69
    pha
    lda.b $F3
    and.b $24
    and #$3F
    ora #$40
    jsr $C186
    pla
    and #$FB
M21_0AA5F:
    tii $CA42,$C1A5,$0003
    jmp $C9FB
M21_0AA69:
    rts
    php
    pha
    sty $C200
    cpy #$44
    bne M21_0AA83
    tii $CAA9,$C28D,$0005
    tii $CAAE,$C224,$0004
    bra M21_0AAA6
M21_0AA83:
    tii $CAB2,$C28D,$0005
    tii $CAB7,$C224,$0004
    lda $CB3B
    beq M21_0AA9F
    stz $CB3B
    lda $CB3C
    jsr $C192
M21_0AA9F:
    tii $CAF7,$C9F8,$0003
M21_0AAA6:
    pla
    plp
    rts
    jmp $CABB
    nop
    nop
    jmp $CAE9
    nop
    lda #$03
    sta $C2FB
    lda.b $F3
    and.b $24
    lda $C131
    beq M21_0AAE1
    lda $C132
    sta $CB3C
    lda #$01
    sta $CB3B
    tii $CAF4,$C9F8,$0003
    lda #$03
    sta $C2FB
    lda $C131
    dea
    jsr $C192
    jmp $C2A1
M21_0AAE1:
    lda #$03
    sta $C2FB
    jmp $C292
    lda.b $F3
    and.b $24
    and #$3B
    ora #$40
    jmp $C22A
    jsr $CAFA
    lda.w $0000
    lda.w $0000
    pha
    lda $CB3B
    beq M21_0AB39
    lda $C2FB
    cmp #$03
    bne M21_0AB2F
    pla
    pha
    bit #$04
    beq M21_0AB39
    stz $CB3B
    tii $CAF7,$C9F8,$0003
    lda $CB3C
    jsr $C192
    lda.b $F3
    and.b $24
    and #$3F
    ora #$04
    jsr $C186
    pla
    and #$FB
    rts
M21_0AB2F:
    stz $CB3B
    tii $CAF7,$C9F8,$0003
M21_0AB39:
    pla
    rts
    .db $00, $00
    lda #$20
    bbr0 $1F,M21_0AB4C
    lda #$0D
    tst #$FF,$C9DE
    beq M21_0AB4C
    lda #$08
M21_0AB4C:
    sta.b $1E
    rts
    lda #$0D
    tst #$FF,$C9DE
    beq M21_0AB59
    lda #$08
M21_0AB59:
    asl
    asl
    asl
    sta $CB7A
    cpy $CB7A
    bne M21_0AB77
    lda #$0B
    jmp $DC2F
    .db $1F
    st0 #$00
    st1 #$00
    st2 #$80
    st0 #$02
    pla
    pla
    jmp $5C66
M21_0AB77:
    jmp $7A9D
    .db $00
.ends

.bank 30 slot 0
.org $1800
.section "M21_00B800_06D9" force
M21_0B800_CddaClock:
    tii $DE69,$3E90,$0066
    tii $DC29,$523B,$0003
    lda #$01
    sta $3EF4
    sta $DBC8
    stz $DBA3
    stz $DBA1
    rts
    jsr $DA47
    tii $DC2C,$523B,$0003
    stz $3EF4
    stz $DBC8
    rts
    lda $3EF4
    cmp #$01
    bne M21_0B879
    php
    sei
    lda.b $02
    sta $DBCE
    lda.b $03
    sta $DBCF
    plp
    tya
    sec
    sbc $DBCE
    beq M21_0B853
    cmp #$01
    bne M21_0B85E
    txa
    clc
    adc #$3C
    bra M21_0B854
M21_0B853:
    txa
M21_0B854:
    sec
    sbc $DBCF
    bcc M21_0B879
    cmp #$10
    bcc M21_0B879
M21_0B85E:
    lda #$80
    sta $3EF4
    lda $502D
    sta $DBA2
    lda #$01
    sta $DBA1
    jsr $DAA7
    bcc M21_0B87A
    inc $DBD2
    stz $3EF4
M21_0B879:
    rts
M21_0B87A:
    lda #$01
    sta $3EF4
    rts
    lda $DBC8
    bne M21_0B886
    rts
M21_0B886:
    lda $DBA1
    bne M21_0B89B
    lda $DBD6
    cmp #$0A
    bne M21_0B89B
    lda $502D
    sta $DBA2
    inc $DBA1
M21_0B89B:
    lda $DBD2
    beq M21_0B8E2
    cmp #$02
    bne M21_0B8A9
    jsr $DA56
    bcc M21_0B8DC
M21_0B8A9:
    stz $DBD2
    lda #$00
    ldx $DBA1
    beq M21_0B8BC
    lda $502D
    sec
    sbc $DBA2
    and #$0F
M21_0B8BC:
    tax
    lda $DBA5,x
    sta $DBA4
    lda $DBC5
    clc
    adc $DBB5,x
    sta $3EF0
    lda $DBC6
    adc #$00
    sta $3EF1
    lda #$01
    sta $DBA3
    bra M21_0B8FD
M21_0B8DC:
    stz $DBD2
    stz $DBD0
M21_0B8E2:
    lda $DBA3
    beq M21_0B8FD
    lda $DBA4
    clc
    adc #$41
    sta $DBA4
    lda $3EF0
    adc #$01
    sta $3EF0
    bcc M21_0B8FD
    inc $3EF1
M21_0B8FD:
    lda $3EF5
    beq M21_0B90D
    dec $DBD1
    bne M21_0B923
    jsr $DA47
    stz $DBD0
M21_0B90D:
    lda $DBD0
    cmp #$01
    beq M21_0B920
    lda $3EF4
    bne M21_0B923
    lda #$01
    sta $3EF4
    bra M21_0B923
M21_0B920:
    jsr $D939
M21_0B923:
    lda $3EF0
    clc
    adc #$03
    sta $3EF2
    lda $3EF1
    adc #$00
    sta $3EF3
    rts
    ply
    plx
    plp
    rts
    lda $DBD0
    bmi M21_0B983
    lda $3EF5
    bne M21_0B983
    lda $22A4
    bne M21_0B983
    lda $1800
    bmi M21_0B984
    stz $DBA1
    lda $1802
    and #$1F
    sta $DBD3
    sta $1802
    lda #$81
    sta $1801
    sta $1800
    stz $DBD5
    stz $DBD6
    stz $DBD7
    lda #$FF
    sta $DBD8
    lda #$40
    sta $DBD4
    lda #$08
    sta $DBD1
    inc $3EF5
    lda #$18
    jmp $DA46
M21_0B983:
    rts
M21_0B984:
    lda #$FF
    sta $DBD0
    rts
    phx
    phy
    lda #$08
    sta $DBCD
    lda $3EF5
    bne M21_0B999
    jmp $DA43
M21_0B999:
    lda $1800
    and #$F8
    tax
    lda $DBD7
    beq M21_0B9B3
    txa
    and #$40
    bne M21_0BA17
M21_0B9A9:
    lda #$80
    trb $1802
    stz $DBD7
    bra M21_0BA08
M21_0B9B3:
    txa
    bmi M21_0B9C1
    lda $DBD6
    bne M21_0B9BE
    jmp $DA17
M21_0B9BE:
    jmp $DA27
M21_0B9C1:
    txa
    and #$40
    beq M21_0BA17
    cpx #$D0
    bne M21_0B9DC
    ldx $DBD6
    cpx #$0A
    bcs M21_0BA3D
    lda $DBD9,x
    sta $1801
    inc $DBD6
    bra M21_0B9F9
M21_0B9DC:
    lda $1801
    cpx #$C8
    bne M21_0B9F2
    ldx $DBD5
    cpx #$0A
    bcs M21_0BA3D
    sta $DBE3,x
    inc $DBD5
    bra M21_0B9F9
M21_0B9F2:
    cpx #$D8
    bne M21_0B9F9
    sta $DBD8
M21_0B9F9:
    lda #$80
    tsb $1802
    inc $DBD7
    lda $1800
    and #$40
    beq M21_0B9A9
M21_0BA08:
    lda #$40
    sta $DBD4
    dec $DBCD
    beq M21_0BA21
    jmp $D999
    bra M21_0BA21
M21_0BA17:
    dec $DBCD
    beq M21_0BA1F
    jmp $D999
M21_0BA1F:
    bra M21_0BA21
M21_0BA21:
    cla
    jsr $DA46
    bra M21_0BA43
    lda $DBD5
    cmp #$0A
    bne M21_0BA3D
    lda $DBD8
    bne M21_0BA3D
    jsr $DA56
    bcc M21_0BA3D
    inc $DBD2
    bra M21_0BA40
M21_0BA3D:
    jsr $D984
M21_0BA40:
    jsr $DA47
M21_0BA43:
    jmp $D935
    rts
    lda $3EF5
    beq M21_0BA55
    lda $DBD3
    sta $1802
    stz $3EF5
M21_0BA55:
    rts
    lda $DBE3
    bne M21_0BAA5
    lda $DBE5
    cmp #$21
    bne M21_0BAA5
    lda $DBE9
    jsr $DB03
    cmp #$4B
    bcs M21_0BAA5
    sta $DBCC
    lda $DBE8
    jsr $DB03
    cmp #$3C
    bcs M21_0BAA5
    tay
    lda $DBE7
    cmp #$04
    bcs M21_0BAA5
    tax
    lda $DB21,y
    clc
    adc $DBCC
    sta $DBCC
    lda $DB5D,y
    adc #$00
    tay
    lda $DBCC
    clc
    adc $DB99,x
    sta $DBC5
    tya
    adc $DB9D,x
    sta $DBC6
    sec
    rts
M21_0BAA5:
    clc
    rts
    lda $22A4
    bne M21_0BAA5
    lda $1802
    pha
    lda $229B
    pha
    tii $20F8,$DBED,$0008
    ldx #$33
M21_0BABD:
    lda $224C,x
    sta $DBF5,x
    dex
    bpl M21_0BABD
    lda #$E3
    sta.b $FA
    lda #$DB
    sta.b $FB
    jsr $E01E
    pha
    ldx #$33
M21_0BAD4:
    lda $DBF5,x
    sta $224C,x
    dex
    bpl M21_0BAD4
    tii $DBED,$20F8,$0008
    pla
    tax
    pla
    sta $229B
    pla
    and #$1F
    sta $1802
    cpx #$00
    bne M21_0BAA5
    jsr $DA56
    bcc M21_0BAA5
    lda $DBD0
    nop
    lda #$01
    sta $DBD0
    rts
    pha
    lsr
    lsr
    lsr
    lsr
    tax
    pla
    and #$0F
    clc
    adc $DB11,x
    rts
T21_ClockData:
    EventClockData
    jmp $3E90
; Restore only the first three bytes at $523B.
M21_0BC2C_nativeCounter:
    .db $64, $03, $64
M21_0BC2F_satSlackService:
    sta $DD53
M21_0BC32_VdcUpload:
    st0 #$00
    st1 #$00
    st2 #$80
    st0 #$02
    lda $DBCD
    nop
    nop
    nop
    nop
    jsr $C0FD
    nop
    nop
    lda ($14),y
    sec
    sbc.b $52,x
    sta.w $0002
    iny
    lda ($14),y
    sbc.b $53,x
    sta.w $0003
    iny
    lda ($14),y
    sta.w $0002
    iny
    lda ($14),y
    sta.w $0003
    iny
    lda ($14),y
    sta.w $0002
    iny
    lda ($14),y
    sta.w $0003
    iny
    ldx #$02
M21_0BC71:
    dex
    bne M21_0BC71
    jsr $C0FD
    nop
    nop
    lda ($14),y
    sec
    sbc.b $52,x
    sta.w $0002
    iny
    lda ($14),y
    sbc.b $53,x
    sta.w $0003
    iny
    lda ($14),y
    sta.w $0002
    iny
    lda ($14),y
    sta.w $0003
    iny
    lda ($14),y
    sta.w $0002
    iny
    lda ($14),y
    sta.w $0003
    iny
    dey
    dey
    dey
    dey
    dey
    dey
    dey
    dey
    dey
    dey
    dey
    dey
    dey
    dey
    dey
    dey
    lda $DD53
    asl
    asl
    asl
    sta $DD54
    tya
    clc
    adc $DD54
    sta $DD55
    lda.b $57
    and #$03
    ora.b $56
    sta $DD56
    lda $DD53
    cmp #$0C
    beq M21_0BCD7
    lda #$00
    bra M21_0BCD9
M21_0BCD7:
    lda #$02
M21_0BCD9:
    ldx $DD56
    beq M21_0BCDF
    ina
M21_0BCDF:
    sta $DD57
    ldy #$0C
M21_0BCE4:
    jsr $DD59
    dey
    bne M21_0BCE4
    lda $DD57
    beq M21_0BD01
    cmp #$01
    beq M21_0BD0A
    cmp #$02
    beq M21_0BD16
    lda $DBCD
    ldx #$53
M21_0BCFC:
    dex
    bne M21_0BCFC
    bra M21_0BD1F
M21_0BD01:
    ldx #$17
M21_0BD03:
    dex
    bne M21_0BD03
    nop
    nop
    bra M21_0BD1F
M21_0BD0A:
    lda $DBCD
    ldx #$2F
M21_0BD0F:
    dex
    bne M21_0BD0F
    nop
    nop
    bra M21_0BD1F
M21_0BD16:
    lda $DBCD
    ldx #$36
M21_0BD1B:
    dex
    bne M21_0BD1B
    nop
M21_0BD1F:
    stz.b $1E
    stz.b $1F
    sec
    cla
    sbc.b $56
    sta $C137
    cla
    sbc.b $57
    and #$03
    sta $C138
    lda $DD53
    asl
    asl
    sta $DD58
    st0 #$00
    lda $DD58
    sta.w $0002
    st2 #$80
    st0 #$02
    clx
    ldy $DD55
    lda $CB7A
    cpy $CB7A
    jmp $7A9D
    .db $00, $00, $00, $00, $00, $00
    lda $3EF5
    bne M21_0BD65
    ldx #$0F
M21_0BD60:
    dex
    bne M21_0BD60
    nop
    rts
M21_0BD65:
    lda $1800
    and #$F8
    tax
    lda $DBD7
    beq M21_0BD8C
    txa
    and #$40
    beq M21_0BD7C
    ldx #$0B
M21_0BD77:
    dex
    bne M21_0BD77
    nop
    rts
M21_0BD7C:
    lda #$80
    trb $1802
    stz $DBD7
    ldx #$08
M21_0BD86:
    dex
    bne M21_0BD86
    nop
    nop
    rts
M21_0BD8C:
    txa
    bmi M21_0BDF0
    lda $DBD6
    bne M21_0BD9E
    lda $DBCD
    ldx #$09
M21_0BD99:
    dex
    bne M21_0BD99
    nop
    rts
M21_0BD9E:
    lda $DBD5
    cmp #$0A
    bne M21_0BDB7
    lda $DBD8
    bne M21_0BDC6
    lda #$02
    sta $DBD2
    ldx #$01
M21_0BDB1:
    dex
    bne M21_0BDB1
    nop
    bra M21_0BDE1
M21_0BDB7:
    stz $DBD0
    lda $DBCD
    ldx #$01
M21_0BDBF:
    dex
    bne M21_0BDBF
    nop
    nop
    bra M21_0BDE1
M21_0BDC6:
    stz $DBD0
    ldx #$01
M21_0BDCB:
    dex
    bne M21_0BDCB
    nop
    bra M21_0BDE1
M21_0BDD1:
    stz $DBD0
    ldx #$02
M21_0BDD6:
    dex
    bne M21_0BDD6
    bra M21_0BDE1
M21_0BDDB:
    stz $DBD0
    lda $DBCD
M21_0BDE1:
    lda $DBD3
    sta $1802
    stz $3EF5
    lda $DBCD
    nop
    nop
    rts
M21_0BDF0:
    and #$40
    bne M21_0BDFB
    ldx #$0A
M21_0BDF6:
    dex
    bne M21_0BDF6
    nop
    rts
M21_0BDFB:
    cpx #$D0
    bne M21_0BE1E
    ldx $DBD6
    cpx #$0A
    bcs M21_0BDD1
    lda $DBD9,x
    sta $1801
    inc $DBD6
    lda #$80
    tsb $1802
    inc $DBD7
    ldx #$02
M21_0BE19:
    dex
    bne M21_0BE19
    nop
    rts
M21_0BE1E:
    lda $1801
    cpx #$C8
    bne M21_0BE41
    ldx $DBD5
    cpx #$0A
    bcs M21_0BDDB
    sta $DBE3,x
    inc $DBD5
    lda #$80
    tsb $1802
    inc $DBD7
    ldx #$01
M21_0BE3C:
    dex
    bne M21_0BE3C
    nop
    rts
M21_0BE41:
    cpx #$D8
    bne M21_0BE56
    sta $DBD8
    lda #$80
    tsb $1802
    inc $DBD7
    ldx #$03
M21_0BE52:
    dex
    bne M21_0BE52
    rts
M21_0BE56:
    lda #$80
    tsb $1802
    inc $DBD7
    lda $DBCD
    ldx #$02
M21_0BE63:
    dex
    bne M21_0BE63
    nop
    nop
    rts
    stz.b $03
    stz.b $02
M21_0BE6D:
    txa
    cmp.b $03
    bne M21_0BE77
    tya
    cmp.b $02
    beq M21_0BE91
M21_0BE77:
    lda $3EF4
    cmp #$01
    bne M21_0BE6D
    phx
    phy
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $D82E
    pla
    tam #$40
    ply
    plx
    bra M21_0BE6D
M21_0BE91:
    rts
    php
    sei
    pha
    phx
    phy
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $D81D
    pla
    tam #$40
    ply
    plx
    pla
    plp
    jmp $3F00
    .db $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00
    .db $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00
    .db $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00
.ends

.bank 31 slot 0
.org $0000
.section "M21_00C000_1F91" force
M21_0C000:
    php
    sei
    tii $A4AB,$5000,$002F
    tii $A047,$51BC,$0005
    tii $A04C,$5C46,$0003
    tii $A04F,$5C62,$0004
    tii $A053,$5CB9,$0003
    tii $A059,$5BDF,$0003
    tma #$40
    pha
    lda #$85
    tam #$40
    tii $A056,$C1A5,$0003
    lda #$4C
    sta $C90B
    pla
    tam #$40
    jsr $A269
    plp
    rts
    jsr $5000
    nop
    nop
    jsr $5025
    jsr $CB3D
    nop
    jsr $CB4F
    jsr $C9F8
    jsr $C9DF
    stz $502C
    tst #$FF,$A294
    bne M21_0C072
    inc $A294
    jsr $A23C
    tii $A4DE,$7BE4,$0012
M21_0C072:
    jsr $A07B
    jsr $BF61
    jmp $A0F3
    lda $A28E
    cmp $A28F
    beq M21_0C09D
    sta $A28F
    cmp #$00
    beq M21_0C08E
    ldy #$44
    bra M21_0C090
M21_0C08E:
    ldy #$04
M21_0C090:
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $CA6A
    pla
    tam #$40
M21_0C09D:
    rts
M21_0C09E:
    ldx $A290
    cpx #$18
    bcs M21_0C0E7
    lda $3EF3
    cmp $A53E,x
    bcc M21_0C0BC
    bne M21_0C0B7
    lda $3EF2
    cmp $A526,x
    bcc M21_0C0BC
M21_0C0B7:
    inc $A290
    bra M21_0C09E
M21_0C0BC:
    lda $3EF3
    cmp $A50E,x
    bcc M21_0C0E7
    bne M21_0C0CE
    lda $3EF2
    cmp $A4F6,x
    bcc M21_0C0E7
M21_0C0CE:
    txa
    ina
    cmp $A28E
    beq M21_0C0F2
    cmp $A292
    bne M21_0C0F2
    sta $A28E
    tii $A37B,$A2E3,$0098
    jmp $A23C
M21_0C0E7:
    lda $A28E
    beq M21_0C0F2
    stz $A28E
    jmp $A23C
M21_0C0F2:
    rts
    ldx $A290
    txa
    ina
    cmp $A28E
    bne M21_0C0FE
    inx
M21_0C0FE:
    cpx #$18
    bcs M21_0C160
    txa
    ina
    cmp $A292
    beq M21_0C160
    cmp $A291
    beq M21_0C130
    sta $A291
    lda $A586,x
    sta $A295
    lda $A59E,x
    sta $A296
    lda $A5B6,x
    sta $A297
    stz $A293
    stz $A37B
    tii $A37B,$A37C,$0097
M21_0C130:
    lda $3EF1
    cmp $A56E,x
    bcc M21_0C160
    bne M21_0C142
    lda $3EF0
    cmp $A556,x
    bcc M21_0C160
M21_0C142:
    lda $A293
    cmp $A5CE,x
    bcs M21_0C15A
    phx
    jsr $A161
    plx
    inc $A293
    lda $A293
    cmp $A5CE,x
    bcc M21_0C160
M21_0C15A:
    lda $A291
    sta $A292
M21_0C160:
    rts
    tii $20E8,$A29F,$0004
    tma #$40
    pha
    lda $A297
    tam #$40
    lda $A295
    sta.b $E8
    lda $A296
    sta.b $E9
    cly
    jsr $A1B0
    tya
    clc
    adc $A295
    sta $A295
    bcc M21_0C18B
    inc $A296
M21_0C18B:
    pla
    tam #$40
    st0 #$00
    lda $A29C
    sta.w $0002
    lda $A29D
    sta.w $0003
    st0 #$02
    lda #$A3
    ldy #$A2
    jsr $BF00
    jsr $A200
    tii $A29F,$20E8,$0004
    rts
    lda ($E8),y
    sta $A29C
    iny
    lda ($E8),y
    sta $A29D
    iny
    lda ($E8),y
    sta $A298
    iny
    lda ($E8),y
    sta $A299
    iny
    lda ($E8),y
    sta $A29A
    iny
    lda ($E8),y
    sta $A29B
    iny
    clx
M21_0C1D5:
    lda ($E8),y
    bmi M21_0C1EB
    iny
    sta $A29E
M21_0C1DD:
    lda ($E8),y
    iny
    sta $A2A3,x
    inx
    dec $A29E
    bne M21_0C1DD
    bra M21_0C1FB
M21_0C1EB:
    iny
    and #$7F
    sta $A29E
    cla
M21_0C1F2:
    sta $A2A3,x
    inx
    dec $A29E
    bne M21_0C1F2
M21_0C1FB:
    cpx #$40
    bcc M21_0C1D5
    rts
    lda $A293
    asl
    asl
    asl
    tax
    lda $A29A
    sta $A37B,x
    lda $A29B
    sta $A37C,x
    lda $A298
    sta $A37D,x
    lda $A299
    sta $A37E,x
    ldy #$05
M21_0C221:
    lsr $A29D
    ror $A29C
    dey
    bne M21_0C221
    lda $A29C
    sta $A37F,x
    lda $A29D
    sta $A380,x
    lda #$8A
    sta $A381,x
    rts
    jsr $A241
    bra M21_0C246
    clx
M21_0C242:
    dex
    bne M21_0C242
    rts
M21_0C246:
    lda #$0C
    jsr $A24D
    lda #$0D
    st0 #$00
    st1 #$00
    sta.w $0003
    st0 #$02
    ldx #$E3
    ldy #$A2
    lda $A28E
    bne M21_0C263
    ldx #$13
    ldy #$A4
M21_0C263:
    lda #$98
    jmp $BF2E
    rts
    lda #$A1
    sta $0402
    lda #$01
    sta $0403
    stz $0404
    stz $0405
    lda #$AF
    sta $0402
    lda #$01
    sta $0403
    lda #$FF
    sta $0404
    lda #$01
    sta $0405
    rts
T21_visibleCaption: .db 0
T21_latchedCaption: .db 0
T21_nextCaption: .db 0
T21_preparingCue: .db 0
T21_preparedCue: .db 0
; Track tile progress separately from page readiness. Both active and pending SAT lists hold 19 entries.
T21_preparedTiles: .db 0
T21_captionPagesReady: .db 0
T21_dataPointer: .dw 0
T21_dataBank: .db 0
T21_tileX: .dw 0
T21_tileY: .dw 0
T21_tilePattern: .dw 0
T21_runLength: .db 0
T21_previousPointers: .dsb 4,0
T21_tilePlanes: .dsb 64,0
T21_captionSat: .dsb 19*8,0
T21_queuedSat: .dsb 19*8,0
T21_blankSat: .dsb 19*8,0
    tst #$FF,$502C
    beq M21_0C4BE
    tma #$20
    pha
    lda #$86
    tam #$20
    jsr $A05C
    pla
    tam #$20
M21_0C4BE:
    lda.b $33
    sta.w $0000
    rts
    php
    sei
    tma #$40
    pha
    lda #$85
    tam #$40
    jmp $CA0B
    jsr $7A8C
    clc
    adc #$4C
    rts
    .db $00, $00, $00, $00, $00, $00, $00
    tma #$40
    pha
    lda #$85
    tam #$40
    lda #$0C
    sta $CB65
    pla
    tam #$40
    jmp $7988
T21_BeforeShowTimes: .dsb 6,0
T21_ShowTimeLo:
    .db $85, $12, $7B, $B6, $24, $28, $DC, $18, $F3, $6F, $BF, $35, $BC, $3E, $FC, $60
    .db $F7, $D6, $E3, $FC, $01, $12, $8E, $2F
T21_ShowTimeHi:
    .db $02, $03, $03, $03, $04, $05, $05, $07, $07, $08, $08, $09, $09, $0A, $0A, $0B
    .db $0B, $0C, $0D, $0E, $10, $11, $11, $12
T21_HideTimeLo:
    .db $DA, $6B, $AD, $09, $C3, $8B, $EA, $B3, $3F, $B6, $25, $82, $23, $BB, $50, $F1
    .db $AB, $BA, $C3, $D7, $EE, $5E, $FC, $6D
T21_HideTimeHi:
    .db $02, $03, $03, $04, $04, $05, $06, $07, $08, $08, $09, $09, $0A, $0A, $0B, $0B
    .db $0C, $0D, $0E, $0F, $10, $11, $11, $13
T21_PrepareTimeLo:
    .db $5E, $EB, $54, $8F, $FD, $01, $B5, $F1, $CB, $47, $98, $0D, $95, $16, $DF, $39
    .db $CF, $AE, $BC, $D5, $DA, $EB, $67, $07
T21_PrepareTimeHi:
    .db $02, $02, $03, $03, $03, $05, $05, $06, $07, $08, $08, $09, $09, $0A, $0A, $0B
    .db $0B, $0C, $0D, $0E, $0F, $10, $11, $12
T21_CaptionPtrLo:
    .db $FB, $67, $45, $64, $A3, $80, $6E, $84, $AC, $BB, $2A, $C9, $FC, $CF, $00, $97
    .db $21, $6D, $00, $99, $A6, $35, $9B, $E9
T21_CaptionPtrHi:
    .db $B0, $A9, $B0, $AD, $C6, $AF, $C3, $CF, $B1, $B2, $AC, $AA, $DB, $DD, $A8, $D7
    .db $D5, $D2, $C0, $CC, $C9, $B2, $AE, $D9
T21_CaptionBank:
    .db $86, $86, $86, $86, $84, $86, $84, $84, $86, $86, $86, $86, $84, $84, $86, $84
    .db $84, $84, $84, $84, $84, $86, $86, $84
T21_CaptionCapacity:
    .db $04, $07, $04, $06, $0E, $04, $0F, $0E, $03, $02, $06, $07, $09, $08, $07, $0B
    .db $0B, $0D, $10, $0D, $0E, $03, $04, $0A
    .dsb 538, $00
T21_Cue15_Packet:
    .dw $6000, $6040, $6100, $6140, $6200, $6240, $6300
    .dsb 345,0
T21_Cue02_Packet:
    .dw $6840, $6900, $6940, $6A00, $6A40, $6B00, $6B40
    .dsb 340,0
T21_Cue12_Packet:
    .dw $6F40, $7800, $7840, $7880, $78C0, $7900, $7940
    .dsb 339,0
T21_Cue11_Packet:
    .dw $7980, $79C0, $7A00, $7A40, $7E00, $7E80
    .dsb 302,0
T21_Cue04_Packet:
    .dw $6A00, $6A40, $6B00, $6B40, $6C00, $6C40
    .dsb 299,0
T21_Cue23_Packet:
    .dw $7E00, $7E40, $7E80, $7EC0
    .dsb 221,0
T21_Cue06_Packet:
    .dw $6D00, $6D40, $6E00, $6E40
    .dsb 189,0
T21_Cue03_Packet:
    .dw $6640, $6700, $6740, $6800
    .dsb 174,0
T21_Cue01_Packet:
    .dw $6600, $6640, $6700, $6740
    .dsb 169,0
T21_Cue09_Packet:
    .dw $6C40, $6F00, $6F40
    .dsb 131,0
T21_Cue22_Packet:
    .dw $7B80, $7BC0, $7C00
    .dsb 128,0
T21_Cue10_Packet:
    .dw $6E00, $6E40
    .dsb 111,0
    .dsb 3026, 0
M21_0DF00_sharedSubtitleTile:
    EmitSharedSubtitleOutput
    .dsb 13,$FF ; gap before the next entry
M21_0DF50:
    jsr $A000
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $D800
    pla
    tam #$40
    rts
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $D880
    pla
    tam #$40
    jmp $BF71
    ldx $A290
    txa
    ina
    cmp $A28E
    bne M21_0DF8E
    lda $3EF3
    cmp $A50E,x
    bcc M21_0DF8D
    bne M21_0DF8E
    lda $3EF2
    cmp $A4F6,x
    bcs M21_0DF8E
M21_0DF8D:
    rts
M21_0DF8E:
    jmp $A09E
.ends

; ===== Module 26 / sector 2818 =====

.bank 32 slot 0
.org $0001
.section "M26_000001_0014" force
M26_00001:
    phx
    phy
    tma #$20
    pha
    lda #$86
    tam #$20
    jsr $BF50
    pla
    tam #$20
    ply
    plx
    jmp $E084
.ends

.bank 32 slot 0
.org $0060
.section "M26_000060_001E" force
M26_00060:
    jsr $548E
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $D69F
    pla
    tam #$40
    rts
    .db $FF, $FF, $FF
M26_00074:
    st0 #$05
    st1 #$00
    lda.w $0000
    jmp $766A
.ends

.bank 32 slot 0
.org $1021
.section "M26_001021_0003" force
M26_01021:
    jsr $4074
.ends

.bank 32 slot 0
.org $108E
.section "M26_00108E_0035" force
M26_0108E:
    jmp $791A
    lda.w $0000
    sta.b $01
    lda.b $01
    and #$20
    bne M26_0109F
    jmp $51B3
M26_0109F:
    lda #$07
    sta.w $0000
    jsr $78D6
    jmp $50B7
    .db $00
    lda #$08
    sta.w $0000
    tia $2433,$0002,$0002
    st0 #$05
    jsr $5BE9
    nop
    sta.w $0002
    jsr $5BD8
.ends

.bank 32 slot 0
.org $1616
.section "M26_001616_0077" force
M26_01616:
    asl
    sta $5655
    stz $5656
    inc.b $04
    bne M26_01623
    inc.b $05
M26_01623:
    lda ($04)
    sta $5605
    tay
    inc.b $04
    bne M26_0162F
    inc.b $05
M26_0162F:
    sei
    stz.b $33
    st0 #$00
    lda $2444
    sta.w $0002
    lda $2445
    sta.w $0003
    lda #$02
    sta.b $33
    st0 #$02
    lda.b $04
    sta $5651
    lda.b $05
    sta $5652
    tia $FFFF,$0002,$FFFF
    cli
    clc
    lda.b $04
    adc $5655
    sta.b $04
    lda.b $05
    adc $5656
    sta.b $05
    clc
    lda $2444
    adc $2870
    sta $2444
    lda $2445
    adc #$00
    sta $2445
    dey
    bne M26_0162F
    clx
    sei
    lda #$0F
    sta.b $33
    st0 #$0F
    st1 #$11
    st2 #$00
    cli
    pla
    tam #$40
    rts
.ends

.bank 32 slot 0
.org $1BD2
.section "M26_001BD2_0023" force
M26_01BD2:
    jsr $78C8
    jmp $5BF6
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $C118
    pla
    tam #$40
    lda $2066
    rts
    lda $5BF4
    bpl M26_01BF2
    lda.b $F3
    and.b $24
M26_01BF2:
    rts
    .db $00, $80
.ends

.bank 32 slot 0
.org $1C46
.section "M26_001C46_0004" force
M26_01C46:
    jsr $78F7
    nop
.ends

.bank 32 slot 0
.org $1CAF
.section "M26_001CAF_000E" force
M26_01CAF:
    beq M26_01CB3
    inx
    inx
M26_01CB3:
    ldy #$00
    lda #$20
    bra <($1C64-$1CB9)
    jsr $7909
    nop
.ends

.bank 33 slot 0
.org $0488
.section "M26_002488_0027" force
M26_02488:
    pha
    sei
    lda $7A4E
    bne M26_02492
    jsr $7A3A
M26_02492:
    lda $647D
    sta.w $0002
    pla
    sta.w $0003
    cli
    inc $2444
    bne M26_024A5
    inc $2445
M26_024A5:
    stz $2AD8
    rts
    jsr $548E
    jmp $5BD8
.ends

.bank 33 slot 0
.org $1438
.section "M26_003438_0006" force
M26_03438:
    .db $04, $0C, $02, $0F, $0D, $EF
.ends

.bank 33 slot 0
.org $18AD
.section "M26_0038AD_0087" force
M26_038AD:
    lda #$00
    jmp $78B2
M26_038B2_CaptionBankBridge:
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
    jsr $C022
    pla
    tam #$40
    rts
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $C064
    pla
    tam #$40
    rts
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $C0DC
    pla
    tam #$40
    rts
    lda #$03
    jmp $78B2
    tma #$40
    sta $3F65
    lda #$85
    tam #$40
    jsr $C0A1
    st0 #$00
    lda.b $1E
    nop
    rts
    jsr $C0CB
    lda $3F65
    tam #$40
    st0 #$13
    cla
    nop
    nop
    nop
    nop
    nop
    rts
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $C181
    pla
    tam #$40
    lda.b $01
    beq M26_03931
    stz $22D2
    jmp $5096
M26_03931:
    jmp $51BC
.ends

.bank 33 slot 0
.org $1A0F
.section "M26_003A0F_0040" force
M26_03A0F:
    lda #$06
    jmp $78B2
    jsr $5606
    php
    pha
    phx
    ldx #$00
    bra M26_03A23
    php
    pha
    phx
    ldx #$01
M26_03A23:
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $C2E4
    pla
    tam #$40
    plx
    pla
    plp
    rts
    stz $7A4E
    jmp $6346
    st0 #$00
    lda $2444
    sta.w $0002
    lda $2445
    sta.w $0003
    st0 #$02
    inc $7A4E
    rts
    .db $00
.ends

.bank 33 slot 0
.org $1BB9
.section "M26_003BB9_0006" force
M26_03BB9:
    jsr $4001
    jsr $3F68
.ends

.bank 33 slot 0
.org $1BEA
.section "M26_003BEA_0003" force
M26_03BEA:
    jsr $3F44
.ends

.bank 33 slot 0
.org $1C13
.section "M26_003C13_0003" force
M26_03C13:
    jsr $3F44
.ends

.bank 33 slot 0
.org $1C3C
.section "M26_003C3C_0003" force
M26_03C3C:
    jsr $3F44
.ends

.bank 33 slot 0
.org $1C62
.section "M26_003C62_0003" force
M26_03C62:
    jsr $4060
.ends

.bank 33 slot 0
.org $1D6E
.section "M26_003D6E_0017" force
M26_03D6E:
    lda #$64
    lda #$00
    sta $243D
    lda #$00
    sta $243E
    lda #$00
    sta.b $04
    lda #$C0
    sta.b $05
    jsr $7A14
.ends

.bank 33 slot 0
.org $1DAC
.section "M26_003DAC_0003" force
M26_03DAC:
    jsr $7A34
.ends

.bank 33 slot 0
.org $1DC8
.section "M26_003DC8_0003" force
M26_03DC8:
    jsr $7A34
.ends

.bank 33 slot 0
.org $1DF9
.section "M26_003DF9_0023" force
M26_03DF9:
    jsr $7A1E
    ldy #$05
    ldx #$20
    jsr $3E94
    lda #$C0
    nop
    nop
    lda #$01
    sta $22D2
M26_03E0C:
    lda $22D2
    bne M26_03E0C
    lda #$C0
    trb.b $F3
    jsr $78AD
    inc.b $39
    stz.b $04
.ends

.bank 33 slot 0
.org $1E43
.section "M26_003E43_0009" force
M26_03E43:
    stz $221E
    stz.b $2D
    stz $244B
    nop
.ends

.bank 33 slot 0
.org $1E94
.section "M26_003E94_0003" force
M26_03E94:
    jsr $7A34
.ends

.bank 33 slot 0
.org $1EB0
.section "M26_003EB0_0003" force
M26_03EB0:
    jsr $7A34
.ends

.bank 33 slot 0
.org $1ECC
.section "M26_003ECC_0003" force
M26_03ECC:
    jsr $7A34
.ends

.bank 33 slot 0
.org $1EE8
.section "M26_003EE8_0003" force
M26_03EE8:
    jsr $7A34
.ends

.bank 33 slot 0
.org $1F14
.section "M26_003F14_0017" force
M26_03F14:
    jsr $3F87
M26_03F17:
    lda $22D2
    bne M26_03F17
    jsr $3F91
    stz.b $38
    stz.b $39
    jsr $724D
    lda #$01
    jsr $3F87
.ends

.bank 33 slot 0
.org $1F96
.section "M26_003F96_0003" force
M26_03F96:
    jmp $3EB9
.ends

.bank 34 slot 0
.org $0000
.section "M26_008000_0800" force
M26_08000:
    sei
    jsr $6FCE
    lda #$02
    sta.b $33
    tii $2444,$2004,$0002
    lda $2873
    lsr
    lsr
    lsr
    lsr
    sta $C0B3
    asl
    clc
    adc #$C0
    sta $C035
    stz $C034
    ldy #$10
M26_08025:
    st0 #$00
    lda.b $04
    sta.w $0002
    lda.b $05
    sta.w $0003
    st0 #$02
    tia $FFFF,$0002,$0020
    clc
    lda.b $04
    adc $2870
    sta.b $04
    bcc M26_08046
    inc.b $05
M26_08046:
    clc
    lda $C034
    adc #$20
    sta $C034
    bcc M26_08054
    inc $C035
M26_08054:
    dey
    bne M26_08025
    stz.b $0C
    lda #$01
    sta.b $0D
    lda $C0B3
    sta.b $0F
    lda #$FF
    sta.b $0E
    stz.b $10
    lda $C0B3
    cmp #$01
    beq M26_08099
    cmp #$02
    beq M26_08084
    ldy #$1C
M26_08075:
    ldx #$FF
M26_08077:
    dex
    bne M26_08077
    dey
    bne M26_08075
    ldx #$98
M26_0807F:
    dex
    bne M26_0807F
    bra M26_080AB
M26_08084:
    ldy #$19
M26_08086:
    ldx #$FF
M26_08088:
    dex
    bne M26_08088
    dey
    bne M26_08086
    ldx #$94
M26_08090:
    dex
    bne M26_08090
    nop
    nop
    nop
    nop
    bra M26_080AB
M26_08099:
    ldy #$09
M26_0809B:
    ldx #$FF
M26_0809D:
    dex
    bne M26_0809D
    dey
    bne M26_0809B
    lda $DBEE
    ldx #$34
M26_080A8:
    dex
    bne M26_080A8
M26_080AB:
    lda.b $05
    clc
    clx
    ldy #$00
    cli
    rts

T26_FirstMapHigh: .db 0
    .dsb $C200 - $C0B4, 0
T26_FirstMapData:
    .rept 768 index tile
        .dw $0100 + tile
    .endr
.ends

.bank 35 slot 0
.org $0000
.section "M26_00A000_1480" force
M26_0A000_CaptionDispatch:
    jsr $C947
    tax
    lda $C2DB,x
    sta $C10F
    lda $C2DC,x
    sta $C110
    lda $C2DD,x
    sta $C111
    jsr $C9C3
    jsr $C04B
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
    sta $C10F
    lda $2AD3
    sec
    sbc #$0F
    sta $C110
    clc
    adc $2AD4
    ina
    sta $C111
    lda $2AD4
    cmp #$EF
    bcc M26_0A04B
    lda #$F0
    sta $C111
M26_0A04B:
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
    jsr $C9DF
    phx
    jsr $D3CF
    plx
    st0 #$07
    sec
    lda $2431
    sbc $C10F
    sta.w $0002
    lda $2432
    sbc #$00
    sta.w $0003
    st0 #$08
    lda $C110
    cmp #$2F
    bne M26_0A08E
    st1 #$51
    st2 #$00
    rts
M26_0A08E:
    sec
    lda $2433
    sbc $C110
    sta.w $0002
    lda $2434
    sbc #$00
    sta.w $0003
    rts
    jsr $D700
    nop
    nop
    nop
    nop
    sec
    lda.b $52
    sbc $C10F
    sta.b $52
    lda.b $53
    sbc #$00
    sta.b $53
    sec
    lda.b $54
    sbc $C10F
    sta.b $54
    lda.b $55
    sbc #$00
    sta.b $55
    jsr $C979
    jsr $D2B9
    rts
    jsr $D756
    nop
    nop
    nop
    nop
    lda $5C4E
    jsr $D600
    jsr $D3AD
    rts
    lda ($14),y
    sec
    sbc.b $56,x
    sta $C116
    iny
    lda ($14),y
    sbc.b $57,x
    and #$03
    sta $C117
    ora $C116
    beq M26_0A107
    lda $C116
    clc
    adc $C110
    sta.w $0002
    lda $C117
    adc #$00
    sta.w $0003
    iny
    rts
M26_0A107:
    stz.w $0002
    stz.w $0003
    iny
    rts
    .db $00, $00, $F0, $00, $00, $00, $00, $00, $00
    jmp $D68B
    bne M26_0A170
    lda $29C0
    bne M26_0A16B
    lda.b $F3
    and.b $24
    bit #$C0
    bne M26_0A136
    lda $C111
    cmp #$F0
    bcs M26_0A16B
    jsr $C26C
    bra M26_0A165
M26_0A136:
    lda $C110
    bne M26_0A156
    lda $C111
    cmp #$F0
    bcs M26_0A16B
    lda #$02
    sta $C2DA
    lda $C111
    dea
    jsr $C171
    lda.b $F3
    and.b $24
    ora #$04
    bra M26_0A165
M26_0A156:
    stz $C2DA
    cla
    jsr $C171
    lda.b $F3
    and.b $24
    and #$3F
    ora #$44
M26_0A165:
    st0 #$05
    sta.w $0002
    rts
M26_0A16B:
    lda #$04
    sta $C2DA
M26_0A170:
    rts
    clc
    adc #$40
    st0 #$06
    sta.w $0002
    lda #$00
    adc #$00
    sta.w $0003
    rts
    jmp $D665
    lda.w $0000
    sta $C2D9
    jsr $C295
    lda $C2D9
    and #$04
    bne M26_0A197
    jmp $C214
M26_0A197:
    lda $C2DA
    cmp #$04
    bcs M26_0A214
    inc $C2DA
    cmp #$03
    bcs M26_0A1E2
    cmp #$01
    beq M26_0A1BE
    cmp #$02
    beq M26_0A1D2
    lda $C110
    dea
    jsr $C171
    lda.b $F3
    and.b $24
    and #$3F
    ora #$04
    bra M26_0A209
M26_0A1BE:
    lda $C111
    dea
    jsr $C171
    jsr $C9A7
    bra M26_0A1CE
    lda.b $F3
    and.b $24
M26_0A1CE:
    ora #$04
    bra M26_0A209
M26_0A1D2:
    lda $C111
    jsr $C171
    lda.b $F3
    and.b $24
    and #$3F
    ora #$04
    bra M26_0A209
M26_0A1E2:
    lda #$04
    sta $C2DA
    lda $C2D9
    and #$20
    bne M26_0A203
    lda #$80
    sta $5BF3
    jsr $C95F
    lda $C2D9
    ora #$20
    sta $C2D9
    jsr $C239
    bra M26_0A209
M26_0A203:
    lda.b $F3
    and.b $24
    and #$3B
M26_0A209:
    jsr $C165
    lda $C2D9
    and #$FB
    sta.b $01
    rts
M26_0A214:
    lda $C2D9
    and #$20
    beq M26_0A233
    lda $5BF3
    beq M26_0A233
    stz $5BF3
    lda #$80
    sta $5BF4
    jsr $C118
    lda $C2D9
    and #$DF
    sta.b $01
    rts
M26_0A233:
    lda $C2D9
    sta.b $01
    rts
    lda.b $F3
    and.b $24
    sta $C95E
    bit #$C0
    beq M26_0A25B
    tst #$FF,$C110
    beq M26_0A291
    stz $C2DA
    lda #$01
    sta $C2D8
    cla
    jsr $C171
    jsr $C280
    bra M26_0A289
M26_0A25B:
    lda $C111
    cmp #$F0
    bcs M26_0A28D
    lda #$02
    sta $C2D8
    jsr $C26C
    bra M26_0A289
    lda #$03
    sta $C2DA
    lda $C111
    jsr $C171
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
M26_0A289:
    sta $5BF4
    rts
M26_0A28D:
    lda.b $F3
    and.b $24
M26_0A291:
    and #$3B
    bra M26_0A289
    lda $C2D8
    beq M26_0A2D7
    lda $C2D9
    and #$20
    beq M26_0A2D7
    lda $C2D8
    cmp #$02
    bne M26_0A2C4
    lda.b $F3
    and.b $24
    bit #$C0
    beq M26_0A2C4
    lda $C110
    beq M26_0A2C4
    dea
    jsr $C171
    lda #$01
    sta $C2DA
    jsr $C280
    jsr $C165
M26_0A2C4:
    stz $C2D8
    stz $5BF3
    lda #$80
    sta $5BF4
    lda $C2D9
    and #$DF
    sta $C2D9
M26_0A2D7:
    rts
    .db $00, $00, $04, $40, $37, $B7, $28, $2F, $AF, $00, $00
T26_ClockTail: .db $F0
T26_ClockReturnEntry:
    phy
    cpx #$00
    bne M26_0A316
    sei
    lda #$00
    sta $C32E
    ldx #$15
    ldy #$16
M26_0A2F3:
    st0 #$00
    stx.w $0002
    lda $C32E
    sta.w $0003
    st0 #$02
    tia $C32F,$0002,$0016
    txa
    clc
    adc #$20
    tax
    bcc M26_0A311
    inc $C32E
M26_0A311:
    dey
    bne M26_0A2F3
    bra M26_0A327
M26_0A316:
    jsr $C34F
    php
    pha
M26_0A31B:
    lda $C2DA
    cmp #$02
    bcc M26_0A31B
    pla
    plp
    jsr $C36A
M26_0A327:
    lda.b $33
    sta.w $0000
    ply
    rts
    .db $00, $FF, $00, $FF, $00, $FF, $00, $FF, $00, $FF, $00, $FF, $00, $FF, $00, $FF
    .db $00, $FF, $00, $FF, $00, $FF, $00, $FF, $00, $FF, $00, $FF, $00, $FF, $00, $FF
    .db $00
    php
    sei
    pha
    phx
    ldx #$00
    lda.b $02
    cmp #$02
    bne M26_0A362
    lda.b $03
    cmp #$15
    bne M26_0A362
    inx
M26_0A362:
    stx.b $03
    stz.b $02
    plx
    pla
    plp
    rts
    jsr $6FCE
    php
    sei
M26_0A36F_VdcUpload:
    st0 #$00
    st1 #$00
    st2 #$04
    st0 #$02
    lda #$02
    sta.b $33
    tia $C507,$0002,$0040
    plp
    php
    sei
    st0 #$00
    st1 #$20
    st2 #$04
    st0 #$02
    lda #$02
    sta.b $33
    tia $C547,$0002,$0040
    plp
    php
    sei
    st0 #$00
    st1 #$40
    st2 #$04
    st0 #$02
    lda #$02
    sta.b $33
    tia $C587,$0002,$0040
    plp
    php
    sei
    st0 #$00
    st1 #$60
    st2 #$04
    st0 #$02
    lda #$02
    sta.b $33
    tia $C5C7,$0002,$0040
    plp
    php
    sei
    st0 #$00
    st1 #$80
    st2 #$04
    st0 #$02
    lda #$02
    sta.b $33
    tia $C607,$0002,$0040
    plp
    php
    sei
    st0 #$00
    st1 #$A0
    st2 #$04
    st0 #$02
    lda #$02
    sta.b $33
    tia $C647,$0002,$0040
    plp
    php
    sei
    st0 #$00
    st1 #$C0
    st2 #$04
    st0 #$02
    lda #$02
    sta.b $33
    tia $C687,$0002,$0040
    plp
    php
    sei
    st0 #$00
    st1 #$E0
    st2 #$04
    st0 #$02
    lda #$02
    sta.b $33
    tia $C6C7,$0002,$0040
    plp
    php
    sei
    st0 #$00
    st1 #$00
    st2 #$05
    st0 #$02
    lda #$02
    sta.b $33
    tia $C707,$0002,$0040
    plp
    php
    sei
    st0 #$00
    st1 #$20
    st2 #$05
    st0 #$02
    lda #$02
    sta.b $33
    tia $C747,$0002,$0040
    plp
    php
    sei
    st0 #$00
    st1 #$40
    st2 #$05
    st0 #$02
    lda #$02
    sta.b $33
    tia $C787,$0002,$0040
    plp
    php
    sei
    st0 #$00
    st1 #$60
    st2 #$05
    st0 #$02
    lda #$02
    sta.b $33
    tia $C7C7,$0002,$0040
    plp
    php
    sei
    st0 #$00
    st1 #$80
    st2 #$05
    st0 #$02
    lda #$02
    sta.b $33
    tia $C807,$0002,$0040
    plp
    php
    sei
    st0 #$00
    st1 #$A0
    st2 #$05
    st0 #$02
    lda #$02
    sta.b $33
    tia $C847,$0002,$0040
    plp
    php
    sei
    st0 #$00
    st1 #$C0
    st2 #$05
    st0 #$02
    lda #$02
    sta.b $33
    tia $C887,$0002,$0040
    plp
    php
    sei
    st0 #$00
    st1 #$E0
    st2 #$05
    st0 #$02
    lda #$02
    sta.b $33
    tia $C8C7,$0002,$0040
    plp
    php
    sei
    st0 #$00
    st1 #$00
    st2 #$06
    st0 #$02
    lda #$02
    sta.b $33
    tia $C907,$0002,$0040
    plp
    php
    sei
    st0 #$00
    st1 #$F0
    st2 #$05
    st0 #$02
    plp
    stz.b $04
    lda #$06
    sta.b $05
    lda #$80
    sta.b $08
    stz.b $0C
    lda #$01
    sta.b $0D
    sta.b $0F
    lda #$FF
    sta.b $0E
    stz.b $10
    rts
.macro TRACK26_GRID_PAIR args tile, palettes
  .dw (tile+((palettes&$0F)<<12))
  .dw (tile+1+((palettes&$F0)<<8))
.endm

.macro TRACK26_GRID_ROW args firstTile,p0,p1,p2,p3,p4,p5,p6,p7
  TRACK26_GRID_PAIR firstTile,p0
  TRACK26_GRID_PAIR firstTile+2,p1
  TRACK26_GRID_PAIR firstTile+4,p2
  TRACK26_GRID_PAIR firstTile+6,p3
  TRACK26_GRID_PAIR firstTile+8,p4
  TRACK26_GRID_PAIR firstTile+10,p5
  TRACK26_GRID_PAIR firstTile+12,p6
  TRACK26_GRID_PAIR firstTile+14,p7
  .rept 16
    .dw $00FF
  .endr
.endm

track26GridWords:
  TRACK26_GRID_ROW $100,$00,$00,$00,$00,$00,$00,$10,$00
  TRACK26_GRID_ROW $110,$00,$00,$00,$00,$00,$00,$10,$00
  .rept 8 index blankGridRow
    TRACK26_GRID_ROW $120+blankGridRow*16,$00,$00,$00,$00,$00,$00,$00,$00
  .endr
  TRACK26_GRID_ROW $1A0,$00,$00,$01,$00,$00,$00,$00,$00
  TRACK26_GRID_ROW $1B0,$11,$11,$01,$00,$00,$00,$00,$00
  TRACK26_GRID_ROW $1C0,$11,$11,$01,$00,$00,$00,$00,$00
  TRACK26_GRID_ROW $1D0,$11,$11,$01,$00,$00,$00,$00,$00
  TRACK26_GRID_ROW $1E0,$11,$11,$00,$00,$00,$00,$00,$00
  TRACK26_GRID_ROW $1F0,$11,$11,$00,$00,$00,$00,$00,$00
  ; Native Y = $0100 selects rows 32-47. Keep row 48 (BAT word $0600) blank.
  ; The extended display can fetch that row before the lower raster IRQ disables display via CR.
  .rept 32
    .dw $00FF
  .endr
    pha
    lda $5C66
    cmp #$B1
    bne M26_0A956
    tii $C958,$5C66,$0006
M26_0A956:
    pla
    rts
    jsr $C0DC
    jmp $5C77
    .db $00
    lda $C110
    cmp #$2F
    bne M26_0A978
    lda $C9A5
    sta $5CC1
    st0 #$13
    st1 #$00
    sta.w $0003
    lda.b $33
    sta.w $0000
M26_0A978:
    rts
    lda #$0C
    ldx $C110
    cpx #$2F
    bne M26_0A99E
    ldx $5BF3
    beq M26_0A99E
    ldx.b $69
    beq M26_0A99E
    ldx $C9A6
    cpx #$02
    bcs M26_0A997
    inc $C9A6
    bra M26_0A99E
M26_0A997:
    lda $C9A5
    eor #$01
    bra M26_0A9A1
M26_0A99E:
    sta $5CC1
M26_0A9A1:
    sta $5C4E
    rts
    .db $0C, $00
    lda $C95E
    ldx $C9C2
    bne M26_0A9C1
    ldx $C110
    cpx #$2F
    bne M26_0A9C1
    lda.b $F3
    and.b $24
    bit #$C0
    beq M26_0A9C1
    inc $C9C2
M26_0A9C1:
    rts
    .db $00
    lda $C110
    cmp #$2F
    bne M26_0A9DE
    st0 #$00
    st1 #$00
    st2 #$04
    st0 #$02
    tia $CAB9,$0002,$0800
    lda.b $33
    sta.w $0000
M26_0A9DE:
    rts
    lda $C110
    cmp #$2F
    beq M26_0A9E7
    rts
M26_0A9E7:
    phx
    phy
    lda $CA93
    bne M26_0A9FB
    lda $2431
    beq M26_0AA6A
    inc $CA93
    jsr $CA6D
    bra M26_0AA6A
M26_0A9FB:
    lda $2431
    lsr
    lsr
    lsr
    cmp $CA94
    beq M26_0AA6A
    sta $CA95
    clc
    adc #$16
    sta $CA96
    and #$0F
    sta $CA97
    lda $CA96
    lsr
    lsr
    lsr
    lsr
    ina
    sta $CA98
    ldx #$00
    ldy #$00
M26_0AA23:
    st0 #$00
    lda $CA99,x
    ora $CA94
    sta.w $0002
    lda $CAA9,x
    sta.w $0003
    st0 #$02
    st1 #$FF
    st2 #$00
    st0 #$00
    lda $CA99,x
    ora $CA96
    sta.w $0002
    lda $CAA9,x
    sta.w $0003
    st0 #$02
    tya
    ora $CA97
    sta.w $0002
    lda $CA98
    sta.w $0003
    tya
    clc
    adc #$10
    tay
    inx
    cpx #$10
    bcc M26_0AA23
    lda $CA95
    sta $CA94
M26_0AA6A:
    ply
    plx
    rts
track26SeedFirstBatEdge:
  ldx #0
  ldy #$06
track26SeedFirstBatRow:
  st0 #0
  lda $CA99,x
  ora #22
  sta $0002.w
  lda $CAA9,x
  sta $0003.w
  st0 #2
  sty $0002.w
  st2 #$02
  tya
  clc
  adc #16
  tay
  inx
  cpx #16
  bcc track26SeedFirstBatRow
  rts

track26FirstBatOpened: .db 0
track26FirstBatColumn: .db 0
track26FirstBatNextColumn: .db 0
track26FirstBatRightColumn: .db 0
track26FirstBatRightTileLow: .db 0
track26FirstBatRightTileHigh: .db 0
track26FirstBatRowLow:
  .rept 16 index firstBatRow
    .db ((firstBatRow*64)&$FF)
  .endr
track26FirstBatRowHigh:
  .rept 16 index firstBatRow
    .db ($04+(firstBatRow*64>>8))
  .endr
; Keep both edge tiles intact. The 16-pixel masks on either side hide only the pixels
; outside the window, preserving the visible edges of the original CG.
track26FirstBatData:
  .rept 16 index firstBatRow
    .rept 16 index firstBatCol
      .dw ($100+(firstBatRow*16)+firstBatCol)
    .endr
    .rept 6 index firstBatCol
      .dw ($200+(firstBatRow*16)+firstBatCol)
    .endr
    .rept 42
      .dw $00FF
    .endr
  .endr
    stz.b $1E
    stz $D4AB
    lda #$20
    sta $5CB6
    lda $C110
    cmp #$2F
    bne M26_0B331
    lda $D4AA
    cmp #$04
    bne M26_0B331
    inc $D4AB
    tii $3810,$D4AC,$0010
    tii $3830,$D4BC,$0030
    tii $3860,$D4EC,$0008
    tii $3900,$D4F4,$0008
    ldx #$00
    ldy #$00
M26_0B2F4:
    lda $D4A0,y
    tay
    jsr $D336
    lda $D4A8
    ina
    sta $D4A8
    tay
    cpy #$08
    bcc M26_0B2F4
    stz $D4A8
    ldy #$00
    lda.b $68
    beq M26_0B312
    ldx #$02
M26_0B312:
    jsr $D332
    st0 #$00
    st1 #$00
    lda $5C4E
    sta.w $0003
    st0 #$02
    tia $D400,$0002,$0020
    lda #$1C
    sta $5CB6
    lda #$10
    sta.b $1E
M26_0B331:
    rts
    lda #$39
    bra M26_0B338
    lda #$38
M26_0B338:
    sta.b $15
    stz.b $14
    iny
    iny
    sec
    lda ($14),y
    sbc $C112,x
    sta $D4A9
    iny
    lda ($14),y
    sbc $C113,x
    and #$03
    bne M26_0B3A0
    lda $D4A9
    cmp #$D0
    bcs M26_0B3A0
    iny
    iny
    iny
    iny
    lda ($14),y
    and #$01
    beq M26_0B370
    lda $D4A9
    beq M26_0B39C
    cmp #$11
    bcc M26_0B378
    cmp #$C0
    bcs M26_0B395
    rts
M26_0B370:
    lda $D4A9
    cmp #$11
    bcc M26_0B39C
    rts
M26_0B378:
    dey
    dey
    dey
    lda ($14),y
    ora #$02
    sta ($14),y
    dey
    dey
    clc
    lda ($14),y
    adc #$10
    sta ($14),y
    iny
    lda ($14),y
    adc #$00
    sta ($14),y
    iny
    iny
    iny
    iny
M26_0B395:
    lda ($14),y
    and #$FE
    sta ($14),y
    rts
M26_0B39C:
    dey
    dey
    dey
    dey
M26_0B3A0:
    dey
    dey
    dey
    lda.b $56,x
    sta ($14),y
    iny
    lda.b $57,x
    sta ($14),y
    rts
    lda $D4AB
    beq M26_0B3CE
    tii $D4AC,$3810,$0010
    tii $D4BC,$3830,$0030
    tii $D4EC,$3860,$0008
    tii $D4F4,$3900,$0008
M26_0B3CE:
    rts
    lda $C110
    cmp #$2F
    bne M26_0B3F7
    ldx $D4AA
    cpx #$04
    bcs M26_0B3F7
    st0 #$00
    lda $D3F8,x
    sta.w $0002
    lda $D3FC,x
    sta.w $0003
    st0 #$02
    tia $D420,$0002,$0080
    inc $D4AA
M26_0B3F7:
    rts
track26MaskAddressLow:
  .db $00,$80,$00,$80
track26MaskAddressHigh:
  .db $0A,$0A,$0B,$0B
track26SpriteMaskRecords:
  .dw $006F,$0038,$0050,$3080
  .dw $006F,$00F8,$0050,$3080
  .dw $00AF,$0038,$0050,$3080
  .dw $00AF,$00F8,$0050,$3080
track26MaskColorEight:
  .dsb 96,0
.ends

.bank 35 slot 0
.org $14A0
.section "M26_00B4A0_0247" force
M26_0B4A0:
track26FirstSpriteOffsets:
  .db $10,$18,$30,$38,$40,$48,$50,$60
track26FirstSpriteIndex: .db 0
track26NativeSpriteX: .db 0
track26MaskTilesLoaded: .db 0
track26SpriteCropActive: .db 0
track26FirstSpritesLeftUpper: .dsb 16,0
track26FirstSpritesLeftLower: .dsb 48,0
track26FirstSpritesRightLower: .dsb 8,0
track26FirstSpriteGroupTwo: .dsb 8,0
    jsr $C118
    lda $2066
    beq M26_0B514
    stz $278D
    stz $278E
    lda #$FF
    sta $27A9
    lda #$01
    sta $27AA
M26_0B514:
    rts
    lda.w $0000
    bit #$20
    beq M26_0B527
    sta $502B
    inc $502C
    bne M26_0B527
    inc $502D
M26_0B527:
    rts
    php
    pha
    sty $C1DF
    cpy #$44
    bne M26_0B541
    tii $D567,$C26C,$0005
    tii $D56C,$C203,$0004
    bra M26_0B564
M26_0B541:
    tii $D570,$C26C,$0005
    tii $D575,$C203,$0004
    lda $D5F9
    beq M26_0B55D
    stz $D5F9
    lda $D5FA
    jsr $C171
M26_0B55D:
    tii $D5B5,$D515,$0003
M26_0B564:
    pla
    plp
    rts
    jmp $D579
    nop
    nop
    jmp $D5A7
    nop
    lda #$03
    sta $C2DA
    lda.b $F3
    and.b $24
    lda $C110
    beq M26_0B59F
    lda $C111
    sta $D5FA
    lda #$01
    sta $D5F9
    tii $D5B2,$D515,$0003
    lda #$03
    sta $C2DA
    lda $C110
    dea
    jsr $C171
    jmp $C280
M26_0B59F:
    lda #$03
    sta $C2DA
    jmp $C271
    lda.b $F3
    and.b $24
    and #$3B
    ora #$40
    jmp $C209
    jsr $D5B8
    lda.w $0000
    lda.w $0000
    pha
    lda $D5F9
    beq M26_0B5F7
    lda $C2DA
    cmp #$03
    bne M26_0B5ED
    pla
    pha
    bit #$04
    beq M26_0B5F7
    stz $D5F9
    tii $D5B5,$D515,$0003
    lda $D5FA
    jsr $C171
    lda.b $F3
    and.b $24
    and #$3F
    ora #$04
    jsr $C165
    pla
    and #$FB
    rts
M26_0B5ED:
    stz $D5F9
    tii $D5B5,$D515,$0003
M26_0B5F7:
    pla
    rts
    .db $00, $00, $FF, $FF, $FF, $FF, $FF
    sta $C9A5
    php
    pha
    lda $C110
    cmp #$2F
    bne M26_0B612
    pla
    sta $5CC1
    plp
    rts
M26_0B612:
    pla
    plp
    rts
    .db $FF, $FF, $FF, $FF, $FF, $FF, $FF, $FF, $FF, $FF, $FF
    lda #$01
    sta $D6C7
    stz $5BF3
    stz $C2D8
    lda #$04
    sta $C2DA
    lda #$3E
    sta $C05C
    lda #$7F
    sta $C060
    st0 #$0C
    st1 #$02
    st2 #$3E
    st0 #$0D
    st1 #$7F
    st2 #$00
    lda.b $F3
    and.b $24
    and #$FB
    jsr $C165
    rts
    php
    pha
    phx
    phy
    jsr $D3CF
    jsr $D3CF
    jsr $D3CF
    jsr $D3CF
    ply
    plx
    pla
    plp
    rts
    lda $D6C7
    beq M26_0B673
    stz $7A4E
    jsr $D515
    sta.b $01
    rts
M26_0B673:
    stz $7A4E
    jsr $C184
    lda $3EF6
    beq M26_0B68A
    lda.b $01
    bit #$20
    bne M26_0B687
    stz.b $01
    rts
M26_0B687:
    stz $3EF6
M26_0B68A:
    rts
    lda $D6C7
    beq M26_0B699
    lda.b $F3
    and.b $24
    and #$FB
    jmp $C165
M26_0B699:
    lda $5BF3
    jmp $C11B
    stz $D6C7
    lda #$0F
    sta $C05C
    lda #$EF
    sta $C060
    jsr $C04B
    stz $C2DA
    cla
    jsr $C171
    lda.b $F3
    and.b $24
    and #$3F
    ora #$04
    jsr $C165
    lda #$01
    sta $C2D8
    rts
    .db $00
    stz $5BF3
    stz $C2D8
    lda #$80
    sta $5BF4
    lda #$04
    sta $C2DA
    lda.b $F3
    and.b $24
    and #$FB
    jsr $C165
    lda.b $33
    sta.w $0000
    rts
.ends

.bank 35 slot 0
.org $1700
.section "M26_00B700_0095" force
M26_0B700:
    php
    tii $2052,$C112,$0004
    stz $D793
    lda #$DC
    sta $5C67
    lda #$C0
    sta $5C68
    lda $C110
    cmp #$2F
    bne M26_0B74A
    lda $D6C7
    bne M26_0B74A
    inc $D793
    tii $2052,$D78F,$0004
    lda $D794
    bne M26_0B73A
    lda #$7E
    sta $5C67
    lda #$D7
    sta $5C68
M26_0B73A:
    tii $D78B,$2052,$0004
    tii $D78B,$C112,$0004
    plp
    rts
M26_0B74A:
    tii $2052,$D78B,$0004
    stz $D794
    plp
    rts
    php
    lda $D793
    beq M26_0B775
    tii $D78F,$2052,$0004
    tii $D78F,$D78B,$0004
    lda.b $69
    beq M26_0B77C
    lda #$01
    sta $D794
    bra M26_0B77C
M26_0B775:
    tii $C112,$2052,$0004
M26_0B77C:
    plp
    rts
    lda.b $1F
    cmp #$02
    bne M26_0B788
    iny
    jmp $C107
M26_0B788:
    jmp $C0DC
    .db $00, $00, $00, $00, $00, $00, $00, $00, $00, $00
.ends

.bank 35 slot 0
.org $1800
.section "M26_00B800_071B" force
M26_0B800_CddaClock:
    tii $DE27,$3E90,$0067
    tii $DC4A,$523B,$0003
    tii $DE97,$3F29,$0010
    tii $DEB7,$3F44,$0014
    tii $DECB,$3F68,$003E
    lda #$01
    sta $3EF4
    sta $DBE9
    stz $DBC4
    stz $DBC2
    rts
    jsr $DA68
    tii $DC4D,$523B,$0003
    tii $DC50,$7E00,$0003
    stz $3EF4
    stz $DBE9
    rts
    lda $3EF4
    cmp #$01
    bne M26_0B895
    php
    sei
    lda.b $02
    sta $DBEF
    lda.b $03
    sta $DBF0
    plp
    tya
    sec
    sbc $DBEF
    beq M26_0B86F
    cmp #$01
    bne M26_0B87A
    txa
    clc
    adc #$3C
    bra M26_0B870
M26_0B86F:
    txa
M26_0B870:
    sec
    sbc $DBF0
    bcc M26_0B895
    cmp #$10
    bcc M26_0B895
M26_0B87A:
    lda #$80
    sta $3EF4
    lda $502C
    sta $DBC3
    lda #$01
    sta $DBC2
    jsr $DAC8
    bcc M26_0B896
    inc $DBF3
    stz $3EF4
M26_0B895:
    rts
M26_0B896:
    lda #$01
    sta $3EF4
    rts
    lda $DBE9
    bne M26_0B8A2
    rts
M26_0B8A2:
    lda $DBC2
    bne M26_0B8B7
    lda $DBF7
    cmp #$0A
    bne M26_0B8B7
    lda $502C
    sta $DBC3
    inc $DBC2
M26_0B8B7:
    lda $DBF3
    beq M26_0B8FE
    cmp #$02
    bne M26_0B8C5
    jsr $DA77
    bcc M26_0B8F8
M26_0B8C5:
    stz $DBF3
    lda #$00
    ldx $DBC2
    beq M26_0B8D8
    lda $502C
    sec
    sbc $DBC3
    and #$0F
M26_0B8D8:
    tax
    lda $DBC6,x
    sta $DBC5
    lda $DBE6
    clc
    adc $DBD6,x
    sta $3EF0
    lda $DBE7
    adc #$00
    sta $3EF1
    lda #$01
    sta $DBC4
    bra M26_0B919
M26_0B8F8:
    stz $DBF3
    stz $DBF1
M26_0B8FE:
    lda $DBC4
    beq M26_0B919
    lda $DBC5
    clc
    adc #$41
    sta $DBC5
    lda $3EF0
    adc #$01
    sta $3EF0
    bcc M26_0B919
    inc $3EF1
M26_0B919:
    lda $3EF5
    beq M26_0B929
    dec $DBF2
    bne M26_0B944
    jsr $DA68
    stz $DBF1
M26_0B929:
    lda $DBF1
    cmp #$01
    beq M26_0B93C
    lda $3EF4
    bne M26_0B944
    lda #$01
    sta $3EF4
    bra M26_0B944
M26_0B93C:
    lda $A2F1
    beq M26_0B944
    jsr $D95A
M26_0B944:
    lda $3EF0
    clc
    adc #$00
    sta $3EF2
    lda $3EF1
    adc #$00
    sta $3EF3
    rts
    ply
    plx
    plp
    rts
    lda $DBF1
    bmi M26_0B9A4
    lda $3EF5
    bne M26_0B9A4
    lda $22A4
    bne M26_0B9A4
    lda $1800
    bmi M26_0B9A5
    stz $DBC2
    lda $1802
    and #$1F
    sta $DBF4
    sta $1802
    lda #$81
    sta $1801
    sta $1800
    stz $DBF6
    stz $DBF7
    stz $DBF8
    lda #$FF
    sta $DBF9
    lda #$40
    sta $DBF5
    lda #$0C
    sta $DBF2
    inc $3EF5
    lda #$18
    jmp $DA67
M26_0B9A4:
    rts
M26_0B9A5:
    lda #$FF
    sta $DBF1
    rts
    phx
    phy
    lda #$08
    sta $DBEE
    lda $3EF5
    bne M26_0B9BA
    jmp $DA64
M26_0B9BA:
    lda $1800
    and #$F8
    tax
    lda $DBF8
    beq M26_0B9D4
    txa
    and #$40
    bne M26_0BA38
M26_0B9CA:
    lda #$80
    trb $1802
    stz $DBF8
    bra M26_0BA29
M26_0B9D4:
    txa
    bmi M26_0B9E2
    lda $DBF7
    bne M26_0B9DF
    jmp $DA38
M26_0B9DF:
    jmp $DA48
M26_0B9E2:
    txa
    and #$40
    beq M26_0BA38
    cpx #$D0
    bne M26_0B9FD
    ldx $DBF7
    cpx #$0A
    bcs M26_0BA5E
    lda $DBFA,x
    sta $1801
    inc $DBF7
    bra M26_0BA1A
M26_0B9FD:
    lda $1801
    cpx #$C8
    bne M26_0BA13
    ldx $DBF6
    cpx #$0A
    bcs M26_0BA5E
    sta $DC04,x
    inc $DBF6
    bra M26_0BA1A
M26_0BA13:
    cpx #$D8
    bne M26_0BA1A
    sta $DBF9
M26_0BA1A:
    lda #$80
    tsb $1802
    inc $DBF8
    lda $1800
    and #$40
    beq M26_0B9CA
M26_0BA29:
    lda #$40
    sta $DBF5
    dec $DBEE
    beq M26_0BA42
    jmp $D9BA
    bra M26_0BA42
M26_0BA38:
    dec $DBEE
    beq M26_0BA40
    jmp $D9BA
M26_0BA40:
    bra M26_0BA42
M26_0BA42:
    cla
    jsr $DA67
    bra M26_0BA64
    lda $DBF6
    cmp #$0A
    bne M26_0BA5E
    lda $DBF9
    bne M26_0BA5E
    jsr $DA77
    bcc M26_0BA5E
    inc $DBF3
    bra M26_0BA61
M26_0BA5E:
    jsr $D9A5
M26_0BA61:
    jsr $DA68
M26_0BA64:
    jmp $D956
    rts
    lda $3EF5
    beq M26_0BA76
    lda $DBF4
    sta $1802
    stz $3EF5
M26_0BA76:
    rts
    lda $DC04
    bne M26_0BAC6
    lda $DC06
    cmp #$26
    bne M26_0BAC6
    lda $DC0A
    jsr $DB24
    cmp #$4B
    bcs M26_0BAC6
    sta $DBED
    lda $DC09
    jsr $DB24
    cmp #$3C
    bcs M26_0BAC6
    tay
    lda $DC08
    cmp #$04
    bcs M26_0BAC6
    tax
    lda $DB42,y
    clc
    adc $DBED
    sta $DBED
    lda $DB7E,y
    adc #$00
    tay
    lda $DBED
    clc
    adc $DBBA,x
    sta $DBE6
    tya
    adc $DBBE,x
    sta $DBE7
    sec
    rts
M26_0BAC6:
    clc
    rts
    lda $22A4
    bne M26_0BAC6
    lda $1802
    pha
    lda $229B
    pha
    tii $20F8,$DC0E,$0008
    ldx #$33
M26_0BADE:
    lda $224C,x
    sta $DC16,x
    dex
    bpl M26_0BADE
    lda #$04
    sta.b $FA
    lda #$DC
    sta.b $FB
    jsr $E01E
    pha
    ldx #$33
M26_0BAF5:
    lda $DC16,x
    sta $224C,x
    dex
    bpl M26_0BAF5
    tii $DC0E,$20F8,$0008
    pla
    tax
    pla
    sta $229B
    pla
    and #$1F
    sta $1802
    cpx #$00
    bne M26_0BAC6
    jsr $DA77
    bcc M26_0BAC6
    lda $DBF1
    nop
    lda #$01
    sta $DBF1
    rts
    pha
    lsr
    lsr
    lsr
    lsr
    tax
    pla
    and #$0F
    clc
    adc $DB32,x
    rts
T26_ClockData:
    EventClockData
    jmp $3E90
; Restore three bytes at $523B. Copy the following JSR separately to $7E00.
M26_0BC4D_nativeCounter: .db $64,$03,$64
M26_0BC50_nativeCallback:
    jsr $523F
M26_0BC53_VdcUpload:
    st0 #$00
    st1 #$00
    st2 #$80
    st0 #$02
    ldx #$02
M26_0BC5D:
    dex
    bne M26_0BC5D
    jsr $C0DC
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
    lda ($14),y
    sec
    sbc.b $52,x
    sta.w $0002
    iny
    lda ($14),y
    sbc.b $53,x
    sta.w $0003
    iny
    lda ($14),y
    sta.w $0002
    iny
    lda ($14),y
    sta.w $0003
    iny
    lda ($14),y
    sta.w $0002
    iny
    lda ($14),y
    sta.w $0003
    iny
    lda $DBEE
    ldx #$04
M26_0BC9B:
    dex
    bne M26_0BC9B
    nop
    nop
    jsr $C0DC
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
    lda ($14),y
    sec
    sbc.b $52,x
    sta.w $0002
    iny
    lda ($14),y
    sbc.b $53,x
    sta.w $0003
    iny
    lda ($14),y
    sta.w $0002
    iny
    lda ($14),y
    sta.w $0003
    iny
    lda ($14),y
    sta.w $0002
    iny
    lda ($14),y
    sta.w $0003
    iny
    dey
    dey
    dey
    dey
    dey
    dey
    dey
    dey
    dey
    dey
    dey
    dey
    dey
    dey
    dey
    dey
    tya
    clc
    adc #$38
    sta $DD16
    ldy #$06
M26_0BCEF:
    jsr $DD17
    dey
    bne M26_0BCEF
    ldx #$3B
M26_0BCF7:
    dex
    bne M26_0BCF7
    nop
    stz.b $1E
    stz.b $1F
    st0 #$00
    st1 #$1C
    st2 #$80
    st0 #$02
    clx
    ldy $DD16
    lda $5CB6
    asl
    asl
    asl
    sta.b $1E
    cpy.b $1E
    rts
    .db $00
    lda $3EF5
    bne M26_0BD23
    ldx #$0F
M26_0BD1E:
    dex
    bne M26_0BD1E
    nop
    rts
M26_0BD23:
    lda $1800
    and #$F8
    tax
    lda $DBF8
    beq M26_0BD4A
    txa
    and #$40
    beq M26_0BD3A
    ldx #$0B
M26_0BD35:
    dex
    bne M26_0BD35
    nop
    rts
M26_0BD3A:
    lda #$80
    trb $1802
    stz $DBF8
    ldx #$08
M26_0BD44:
    dex
    bne M26_0BD44
    nop
    nop
    rts
M26_0BD4A:
    txa
    bmi M26_0BDAE
    lda $DBF7
    bne M26_0BD5C
    lda $DBEE
    ldx #$09
M26_0BD57:
    dex
    bne M26_0BD57
    nop
    rts
M26_0BD5C:
    lda $DBF6
    cmp #$0A
    bne M26_0BD75
    lda $DBF9
    bne M26_0BD84
    lda #$02
    sta $DBF3
    ldx #$01
M26_0BD6F:
    dex
    bne M26_0BD6F
    nop
    bra M26_0BD9F
M26_0BD75:
    stz $DBF1
    lda $DBEE
    ldx #$01
M26_0BD7D:
    dex
    bne M26_0BD7D
    nop
    nop
    bra M26_0BD9F
M26_0BD84:
    stz $DBF1
    ldx #$01
M26_0BD89:
    dex
    bne M26_0BD89
    nop
    bra M26_0BD9F
M26_0BD8F:
    stz $DBF1
    ldx #$02
M26_0BD94:
    dex
    bne M26_0BD94
    bra M26_0BD9F
M26_0BD99:
    stz $DBF1
    lda $DBEE
M26_0BD9F:
    lda $DBF4
    sta $1802
    stz $3EF5
    lda $DBEE
    nop
    nop
    rts
M26_0BDAE:
    and #$40
    bne M26_0BDB9
    ldx #$0A
M26_0BDB4:
    dex
    bne M26_0BDB4
    nop
    rts
M26_0BDB9:
    cpx #$D0
    bne M26_0BDDC
    ldx $DBF7
    cpx #$0A
    bcs M26_0BD8F
    lda $DBFA,x
    sta $1801
    inc $DBF7
    lda #$80
    tsb $1802
    inc $DBF8
    ldx #$02
M26_0BDD7:
    dex
    bne M26_0BDD7
    nop
    rts
M26_0BDDC:
    lda $1801
    cpx #$C8
    bne M26_0BDFF
    ldx $DBF6
    cpx #$0A
    bcs M26_0BD99
    sta $DC04,x
    inc $DBF6
    lda #$80
    tsb $1802
    inc $DBF8
    ldx #$01
M26_0BDFA:
    dex
    bne M26_0BDFA
    nop
    rts
M26_0BDFF:
    cpx #$D8
    bne M26_0BE14
    sta $DBF9
    lda #$80
    tsb $1802
    inc $DBF8
    ldx #$03
M26_0BE10:
    dex
    bne M26_0BE10
    rts
M26_0BE14:
    lda #$80
    tsb $1802
    inc $DBF8
    lda $DBEE
    ldx #$02
M26_0BE21:
    dex
    bne M26_0BE21
    nop
    nop
    rts
    stz.b $03
    stz.b $02
M26_0BE2B:
    txa
    cmp.b $03
    bne M26_0BE35
    tya
    cmp.b $02
    beq M26_0BE4F
M26_0BE35:
    lda $3EF4
    cmp #$01
    bne M26_0BE2B
    phx
    phy
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $D84A
    pla
    tam #$40
    ply
    plx
    bra M26_0BE2B
M26_0BE4F:
    rts
    php
    sei
    pha
    phx
    phy
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $D832
    pla
    tam #$40
    ply
    plx
    pla
    plp
    jmp $3F00
    .db $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00
    .db $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00
    .db $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $DC53
    pla
    tam #$40
    jmp $7BA4
    .db $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00
    pha
    tma #$40
    tay
    lda #$84
    tam #$40
    pla
    phy
    jsr $C000
    tax
    pla
    tam #$40
    txa
    clx
    rts
    sei
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $D620
    pla
    tam #$40
    jsr $78F2
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $D650
    pla
    tam #$40
    rts
    php
    sei
    sta $3EF6
    sta $22D2
    plp
    rts
    php
    sei
    jsr $7A0F
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $D6C8
    pla
    tam #$40
    cla
    plp
    rts
    .db $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00
    .db $00, $00
.ends

.bank 36 slot 0
.org $0000
.section "M26_00C000_1F91" force
M26_0C000:
    php
    sei
    tii $A44A,$5000,$002E
    tii $A023,$51BC,$0005
    tma #$40
    pha
    lda #$85
    tam #$40
    tii $A02E,$C184,$0003
    pla
    tam #$40
    plp
    rts
    jsr $5000
    nop
    nop
    jsr $5019
    jmp $7B87
    jsr $D515
    jsr $D4FC
    stz $502B
    jsr $A080
    jsr $BF61
    jsr $A0F8
    lda $A2EB
    beq M26_0C07F
    jsr $A080
    tst #$FF,$A2F1
    bne M26_0C07F
    inc $A2F1
    tii $A028,$5C46,$0003
    tii $A02B,$5CB9,$0003
    tii $A031,$5BDF,$0003
    tii $A47D,$7B87,$0023
    tma #$40
    pha
    lda #$85
    tam #$40
    lda #$2C
    sta $D318
    pla
    tam #$40
    jsr $A2C6
M26_0C07F:
    rts
    lda $A2EB
    cmp $A2EC
    beq M26_0C0A2
    sta $A2EC
    cmp #$00
    beq M26_0C093
    ldy #$44
    bra M26_0C095
M26_0C093:
    ldy #$04
M26_0C095:
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $D528
    pla
    tam #$40
M26_0C0A2:
    rts
M26_0C0A3:
    ldx $A2ED
    cpx #$06
    bcs M26_0C0EC
    lda $3EF3
    cmp $A4BA,x
    bcc M26_0C0C1
    bne M26_0C0BC
    lda $3EF2
    cmp $A4B4,x
    bcc M26_0C0C1
M26_0C0BC:
    inc $A2ED
    bra M26_0C0A3
M26_0C0C1:
    lda $3EF3
    cmp $A4AE,x
    bcc M26_0C0EC
    bne M26_0C0D3
    lda $3EF2
    cmp $A4A8,x
    bcc M26_0C0EC
M26_0C0D3:
    txa
    ina
    cmp $A2EB
    beq M26_0C0F7
    cmp $A2EF
    bne M26_0C0F7
    sta $A2EB
    tii $A39A,$A342,$0058
    jmp $A299
M26_0C0EC:
    lda $A2EB
    beq M26_0C0F7
    stz $A2EB
    jmp $A299
M26_0C0F7:
    rts
    ldx $A2ED
    txa
    ina
    cmp $A2EB
    bne M26_0C103
    inx
M26_0C103:
    cpx #$06
    bcs M26_0C17C
    txa
    ina
    cmp $A2EF
    beq M26_0C17C
    cmp $A2EE
    beq M26_0C14C
    sta $A2EE
    lda $A4CC,x
    sta $A2F2
    lda $A4D2,x
    sta $A2F3
    lda $A4D8,x
    sta $A2F4
    lda $A4DE,x
    sta $A2F5
    stz $A2F6
    stz $A2F0
    stz $A2FA
    lda #$08
    sta $A2F8
    lda $A4E4,x
    sta $A2F9
    stz $A39A
    tii $A39A,$A39B,$0057
M26_0C14C:
    lda $3EF1
    cmp $A4C6,x
    bcc M26_0C17C
    bne M26_0C15E
    lda $3EF0
    cmp $A4C0,x
    bcc M26_0C17C
M26_0C15E:
    lda $A2F0
    cmp $A4EA,x
    bcs M26_0C176
    phx
    jsr $A17D
    plx
    inc $A2F0
    lda $A2F0
    cmp $A4EA,x
    bcc M26_0C17C
M26_0C176:
    lda $A2EE
    sta $A2EF
M26_0C17C:
    rts
    tii $20E8,$A2FE,$0004
    tma #$40
    pha
    lda $A2F4
    tam #$40
    lda $A2F2
    sta.b $E8
    lda $A2F3
    sta.b $E9
    cly
    jsr $A1CC
    tya
    clc
    adc $A2F2
    sta $A2F2
    bcc M26_0C1A7
    inc $A2F3
M26_0C1A7:
    pla
    tam #$40
    st0 #$00
    lda $A2FB
    sta.w $0002
    lda $A2FC
    sta.w $0003
    st0 #$02
    lda #$02
    ldy #$A3
    jsr $BF00
    jsr $A231
    tii $A2FE,$20E8,$0004
    rts
    lda ($E8),y
    pha
    sta $A2F7
    and #$04
    beq M26_0C1E4
    lda #$18
    sta $A2F8
    lda $A2F9
    sta $A2F5
    stz $A2F6
M26_0C1E4:
    lda $A2F7
    and #$38
    lsr
    lsr
    lsr
    clc
    adc $A2F5
    sta $A2F5
    bcc M26_0C1F8
    inc $A2F6
M26_0C1F8:
    pla
    and #$C0
    sta $A2FB
    iny
    lda ($E8),y
    sta $A2FC
    iny
    clx
M26_0C206:
    lda ($E8),y
    bmi M26_0C21C
    iny
    sta $A2FD
M26_0C20E:
    lda ($E8),y
    iny
    sta $A302,x
    inx
    dec $A2FD
    bne M26_0C20E
    bra M26_0C22C
M26_0C21C:
    iny
    and #$7F
    sta $A2FD
    cla
M26_0C223:
    sta $A302,x
    inx
    dec $A2FD
    bne M26_0C223
M26_0C22C:
    cpx #$40
    bcc M26_0C206
    rts
    tst #$02,$A2F7
    bne M26_0C28A
    ldx $A2FA
    lda $A2F8
    sta $A39A,x
    lda #$01
    sta $A39B,x
    lda $A2F5
    sta $A39C,x
    clc
    adc #$10
    sta $A2F5
    lda $A2F6
    sta $A39D,x
    adc #$00
    sta $A2F6
    ldy #$05
M26_0C25E:
    lsr $A2FC
    ror $A2FB
    dey
    bne M26_0C25E
    lda $A2FB
    sta $A39E,x
    lda $A2FC
    sta $A39F,x
    lda #$8A
    sta $A3A0,x
    lda $A2F7
    and #$01
    beq M26_0C282
    inc $A3A1,x
M26_0C282:
    txa
    clc
    adc #$08
    sta $A2FA
    rts
M26_0C28A:
    lda $A2F5
    clc
    adc #$10
    sta $A2F5
    bcc M26_0C298
    inc $A2F6
M26_0C298:
    rts
    jsr $A29E
    bra M26_0C2A3
    clx
M26_0C29F:
    dex
    bne M26_0C29F
    rts
M26_0C2A3:
    lda #$0C
    jsr $A2AA
    lda #$0D
    st0 #$00
    st1 #$00
    sta.w $0003
    st0 #$02
    ldx #$42
    ldy #$A3
    lda $A2EB
    bne M26_0C2C0
    ldx #$F2
    ldy #$A3
M26_0C2C0:
    lda #$58
    jmp $BF2E
    rts
    lda #$A1
    sta $0402
    lda #$01
    sta $0403
    stz $0404
    stz $0405
    lda #$AF
    sta $0402
    lda #$01
    sta $0403
    lda #$FF
    sta $0404
    lda #$01
    sta $0405
    rts

T26_CueState:
    .dsb 7,0       ; visible, latched, next, preparing, prepared, tiles, SAT ready
T26_DataPointer: .dw 0
T26_DataBank: .db 0
T26_TileX: .dw 0
T26_GroupFlags: .db 0
T26_GroupY: .db 0
T26_SecondLineX: .db 0
T26_QueuedRecordOffset: .db 0
T26_TilePattern: .dw 0
T26_RunLength: .db 0
T26_PreviousPointers: .dsb 4,0
T26_TilePlanes: .dsb 64,0
; Active, pending and clear SAT lists each contain eleven eight-byte records.
T26_CaptionSat: .dsb 11*8,0
T26_QueuedSat: .dsb 11*8,0
T26_BlankSat: .dsb 11*8,0
    tst #$FF,$502B
    beq M26_0C45D
    tma #$20
    pha
    lda #$86
    tam #$20
    jsr $A034
    pla
    tam #$20
M26_0C45D:
    lda.b $33
    sta.w $0000
    rts
    jsr $78F7
    pha
    lda $5CB6
    sec
    sbc #$0B
    sta $5CB6
    pla
    clc
    adc #$2C
    rts
    .db $00, $00, $00, $00, $00, $00, $00, $00
    lda $5CB6
    asl
    asl
    asl
    sta.b $1E
    cpy.b $1E
    bne M26_0C49A
    jmp $3F29
    .db $1E, $E6, $1F
    st0 #$00
    st1 #$00
    st2 #$80
    st0 #$02
    jmp $5C66
M26_0C49A:
    jsr $7909
    jmp $5CBC
T26_SatFinishTail: .dsb 8,0
T26_ShowTimeLo:
    .db $4E, $AF, $E8, $B4, $7D, $40
T26_ShowTimeHi:
    .db $03, $03, $04, $05, $06, $07
T26_HideTimeLo:
    .db $A5, $3D, $80, $FE, $C3, $DA
T26_HideTimeHi:
    .db $03, $04, $05, $05, $06, $07
T26_PrepareTimeLo:
    .db $27, $87, $C1, $8D, $56, $18
T26_PrepareTimeHi:
    .db $03, $03, $04, $05, $06, $07
T26_CaptionPtrLo:
    .db $AC, $1B, $00, $12, $6C, $A0
T26_CaptionPtrHi:
    .db $AE, $AC, $A8, $AE, $AD, $AA
T26_CaptionBank:
    .db $86, $86, $86, $86, $86, $86
T26_CaptionFirstX:
    .db $93, $68, $66, $86, $86, $65
T26_CaptionLastX:
    .db $93, $68, $71, $86, $86, $65
T26_CaptionCapacity:
    .db $02, $07, $0D, $03, $03, $07
    .dsb 784, $00
T26_Cue03_Packet:
    .dw $3580, $3680, $36C0, $3500, $3540, $34C0, $3480, $3440, $3400, $33C0, $3380, $3340, $3300
    .dsb 646,0
T26_Cue06_Packet:
    .dw $7FC0, $7F80, $7F40, $7F00, $7EC0, $7E80, $7E40
    .dsb 365,0
T26_Cue02_Packet:
    .dw $37C0, $3780, $3740, $3700, $3640, $3600, $35C0
    .dsb 323,0
T26_Cue05_Packet:
    .dw $3FC0, $3F80, $3F40
    .dsb 160,0
T26_Cue04_Packet:
    .dw $37C0, $3780, $3740
    .dsb 148,0
T26_Cue01_Packet:
    .dw $36C0, $3680
    .dsb 79,0
    .dsb 4097, 0
M26_0DF00_sharedSubtitleTile:
    EmitSharedSubtitleOutput
    .dsb 13,$FF ; gap before the next entry
M26_0DF50:
    jsr $A000
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $D800
    pla
    tam #$40
    rts
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $D89C
    pla
    tam #$40
    jmp $BF71
    ldx $A2ED
    txa
    ina
    cmp $A2EB
    bne M26_0DF8E
    lda $3EF3
    cmp $A4AE,x
    bcc M26_0DF8D
    bne M26_0DF8E
    lda $3EF2
    cmp $A4A8,x
    bcs M26_0DF8E
M26_0DF8D:
    rts
M26_0DF8E:
    jmp $A0A3
.ends

; ===== Module 27 / sector 2178 =====

.bank 37 slot 0
.org $0001
.section "M27_000001_0036" force
M27_00001:
    phx
    phy
    tma #$20
    pha
    lda #$85
    tam #$20
    jsr $B600
    pla
    tam #$20
    ply
    plx
    jmp $E084
    tma #$40
    pha
    lda #$83
    tam #$40
    jsr $C000
    pla
    tam #$40
    jmp $4001
    phx
    phy
    tma #$40
    pha
    lda #$83
    tam #$40
    jsr $C01A
    pla
    tam #$40
    ply
    plx
    rts
.ends

.bank 37 slot 0
.org $108E
.section "M27_00108E_0035" force
M27_0108E:
    jmp $79FA
    lda.w $0000
    sta.b $01
    lda.b $01
    and #$20
    bne M27_0109F
    jmp $51B3
M27_0109F:
    lda #$07
    sta.w $0000
    jsr $7971
    jmp $50B7
    .db $00
M27_010AB:
    lda #$08
    sta.w $0000
    tia $2433,$0002,$0002
    st0 #$05
    jsr $5BE9
    nop
    sta.w $0002
    jsr $5BD8
.ends

.bank 37 slot 0
.org $1BD2
.section "M27_001BD2_0023" force
M27_01BD2:
    jsr $7963
    jmp $5BF6
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $C10F
    pla
    tam #$40
    lda $2066
    rts
    lda $5BF4
    bpl M27_01BF2
    lda.b $F3
    and.b $24
M27_01BF2:
    rts
    .db $00, $80
.ends

.bank 37 slot 0
.org $1C46
.section "M27_001C46_0004" force
M27_01C46:
    jsr $79D7
    nop
.ends

.bank 37 slot 0
.org $1CAF
.section "M27_001CAF_000E" force
M27_01CAF:
    beq M27_01CB3
    inx
    inx
M27_01CB3:
    ldy #$00
    lda #$20
    bra <($1C64-$1CB9)
    jsr $79E9
    nop
.ends

.bank 38 slot 0
.org $14D3
.section "M27_0034D3_0006" force
M27_034D3:
    .db $04, $0C, $02, $0F, $0D, $EF
.ends

.bank 38 slot 0
.org $1948
.section "M27_003948_0044" force
M27_03948:
    lda #$00
    jmp $794D
M27_0394D_CaptionBankBridge:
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
    jsr $C01C
    pla
    tam #$40
    rts
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $C061
    pla
    tam #$40
    rts
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $C0D3
    pla
    tam #$40
.ends

.bank 38 slot 0
.org $19D2
.section "M27_0039D2_0042" force
M27_039D2:
    lda #$03
    jmp $794D
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $C092
    pla
    tam #$40
    st0 #$00
    lda.b $1E
    rts
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $C0BF
    pla
    tam #$40
    st0 #$13
    cla
    rts
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $C197
    pla
    tam #$40
    lda.b $01
    beq M27_03A11
    stz $22D2
    jmp $5096
M27_03A11:
    jmp $51BC
.ends

.bank 38 slot 0
.org $1AAA
.section "M27_003AAA_0044" force
M27_03AAA:
    lda #$06
    jmp $794D
    jsr $5712
    php
    pha
    phy
    ldy #$00
M27_03AB7:
    php
    sei
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $C327
    pla
    tam #$40
    plp
    iny
    cpy #$10
    bne M27_03AB7
    ply
    pla
    plp
    rts
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $D03F
    pla
    tam #$40
    rts
    jsr $7AAA
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $C8DF
    pla
    tam #$40
.ends

.bank 38 slot 0
.org $1C46
.section "M27_003C46_0003" force
M27_03C46:
    jsr $4015
.ends

.bank 38 slot 0
.org $1D2C
.section "M27_003D2C_0006" force
M27_03D2C:
    jsr $7AAF
    jsr $3EA0
.ends

.bank 38 slot 0
.org $1E09
.section "M27_003E09_002B" force
M27_03E09:
    jsr $7AD0
    lda #$04
    sta $243D
    lda #$07
    sta $243E
    lda #$02
    sta.b $04
    lda #$C3
    sta.b $05
    jsr $7AD0
M27_03E21:
    jsr $3EA0
    and #$80
    beq M27_03E21
    stz $204B
    lda #$C0
    trb.b $F3
    lda #$01
    jsr $7AD0
.ends

.bank 38 slot 0
.org $1F82
.section "M27_003F82_0003" force
M27_03F82:
    jsr $3EA0
.ends

.bank 38 slot 0
.org $1F9B
.section "M27_003F9B_0005" force
M27_03F9B:
    jsr $7C31
    nop
    nop
.ends

.bank 38 slot 0
.org $1FDA
.section "M27_003FDA_0003" force
M27_03FDA:
    jsr $7C31
.ends

.bank 38 slot 0
.org $1FF6
.section "M27_003FF6_000E" force
M27_03FF6:
    jsr $7AD0
    lda #$00
    sta.b $F8
    lda #$83
    sta.b $F9
    jsr $7AD0
.ends

.bank 39 slot 0
.org $00BE
.section "M27_0040BE_0003" force
M27_040BE:
    jsr $3EA0
.ends

.bank 39 slot 0
.org $00F6
.section "M27_0040F6_0018" force
M27_040F6:
    jsr $7AD0
    lda #$C0
    trb.b $F3
    lda #$01
    sta $22D2
M27_04102:
    lda $22D2
    bne M27_04102
    jsr $79D2
    jsr $7AD0
    nop
.ends

.bank 39 slot 0
.org $0145
.section "M27_004145_0005" force
M27_04145:
    jsr $7C31
    nop
    nop
.ends

.bank 39 slot 0
.org $01C8
.section "M27_0041C8_000B" force
M27_041C8:
    jsr $7AD0
M27_041CB:
    lda $22D2
    bne M27_041CB
    jsr $7ADE
.ends

.bank 39 slot 0
.org $01E8
.section "M27_0041E8_0003" force
M27_041E8:
    jmp $3EDB
.ends

.bank 40 slot 0
.org $0000
.section "M27_006000_0679" force
M27_06000_CddaClock:
    tii $C613,$3E90,$0066
    lda #$01
    sta $3EF4
    sta $C378
    rts
    jsr $C1F7
    stz $C378
    stz $3EF4
    rts
    lda $5025
    sta $C352
    lda #$01
    sta $C351
    jsr $C257
    bcc M27_06031
    inc $C382
    stz $3EF4
    rts
M27_06031:
    stz $3EF4
    rts
    lda $C378
    bne M27_0603B
    rts
M27_0603B:
    lda $C351
    bne M27_06050
    lda $C386
    cmp #$0A
    bne M27_06050
    lda $5025
    sta $C352
    inc $C351
M27_06050:
    lda $C382
    beq M27_06097
    cmp #$02
    bne M27_0605E
    jsr $C206
    bcc M27_06091
M27_0605E:
    stz $C382
    lda #$00
    ldx $C351
    beq M27_06071
    lda $5025
    sec
    sbc $C352
    and #$0F
M27_06071:
    tax
    lda $C355,x
    sta $C354
    lda $C375
    clc
    adc $C365,x
    sta $3EF0
    lda $C376
    adc #$00
    sta $3EF1
    lda #$01
    sta $C353
    bra M27_060B2
M27_06091:
    stz $C382
    stz $C380
M27_06097:
    lda $C353
    beq M27_060B2
    lda $C354
    clc
    adc #$41
    sta $C354
    lda $3EF0
    adc #$01
    sta $3EF0
    bcc M27_060B2
    inc $3EF1
M27_060B2:
    lda $3EF5
    beq M27_060C2
    dec $C381
    bne M27_060D3
    jsr $C1F7
    stz $C380
M27_060C2:
    lda $C380
    cmp #$01
    beq M27_060D0
    lda #$01
    sta $3EF4
    bra M27_060D3
M27_060D0:
    jsr $C0E9
M27_060D3:
    lda $3EF0
    clc
    adc #$03
    sta $3EF2
    lda $3EF1
    adc #$00
    sta $3EF3
    rts
    ply
    plx
    plp
    rts
    lda $C380
    bmi M27_06133
    lda $3EF5
    bne M27_06133
    lda $22A4
    bne M27_06133
    lda $1800
    bmi M27_06134
    stz $C351
    lda $1802
    and #$1F
    sta $C383
    sta $1802
    lda #$81
    sta $1801
    sta $1800
    stz $C385
    stz $C386
    stz $C387
    lda #$FF
    sta $C388
    lda #$40
    sta $C384
    lda #$0C
    sta $C381
    inc $3EF5
    lda #$18
    jmp $C1F6
M27_06133:
    rts
M27_06134:
    lda #$FF
    sta $C380
    rts
    phx
    phy
    lda #$08
    sta $C37D
    lda $3EF5
    bne M27_06149
    jmp $C1F3
M27_06149:
    lda $1800
    and #$F8
    tax
    lda $C387
    beq M27_06163
    txa
    and #$40
    bne M27_061C7
M27_06159:
    lda #$80
    trb $1802
    stz $C387
    bra M27_061B8
M27_06163:
    txa
    bmi M27_06171
    lda $C386
    bne M27_0616E
    jmp $C1C7
M27_0616E:
    jmp $C1D7
M27_06171:
    txa
    and #$40
    beq M27_061C7
    cpx #$D0
    bne M27_0618C
    ldx $C386
    cpx #$0A
    bcs M27_061ED
    lda $C389,x
    sta $1801
    inc $C386
    bra M27_061A9
M27_0618C:
    lda $1801
    cpx #$C8
    bne M27_061A2
    ldx $C385
    cpx #$0A
    bcs M27_061ED
    sta $C393,x
    inc $C385
    bra M27_061A9
M27_061A2:
    cpx #$D8
    bne M27_061A9
    sta $C388
M27_061A9:
    lda #$80
    tsb $1802
    inc $C387
    lda $1800
    and #$40
    beq M27_06159
M27_061B8:
    lda #$40
    sta $C384
    dec $C37D
    beq M27_061D1
    jmp $C149
    bra M27_061D1
M27_061C7:
    dec $C37D
    beq M27_061CF
    jmp $C149
M27_061CF:
    bra M27_061D1
M27_061D1:
    cla
    jsr $C1F6
    bra M27_061F3
    lda $C385
    cmp #$0A
    bne M27_061ED
    lda $C388
    bne M27_061ED
    jsr $C206
    bcc M27_061ED
    inc $C382
    bra M27_061F0
M27_061ED:
    jsr $C134
M27_061F0:
    jsr $C1F7
M27_061F3:
    jmp $C0E5
    rts
    lda $3EF5
    beq M27_06205
    lda $C383
    sta $1802
    stz $3EF5
M27_06205:
    rts
    lda $C393
    bne M27_06255
    lda $C395
    cmp #$27
    bne M27_06255
    lda $C399
    jsr $C2B3
    cmp #$4B
    bcs M27_06255
    sta $C37C
    lda $C398
    jsr $C2B3
    cmp #$3C
    bcs M27_06255
    tay
    lda $C397
    cmp #$04
    bcs M27_06255
    tax
    lda $C2D1,y
    clc
    adc $C37C
    sta $C37C
    lda $C30D,y
    adc #$00
    tay
    lda $C37C
    clc
    adc $C349,x
    sta $C375
    tya
    adc $C34D,x
    sta $C376
    sec
    rts
M27_06255:
    clc
    rts
    lda $22A4
    bne M27_06255
    lda $1802
    pha
    lda $229B
    pha
    tii $20F8,$C39D,$0008
    ldx #$33
M27_0626D:
    lda $224C,x
    sta $C3A5,x
    dex
    bpl M27_0626D
    lda #$93
    sta.b $FA
    lda #$C3
    sta.b $FB
    jsr $E01E
    pha
    ldx #$33
M27_06284:
    lda $C3A5,x
    sta $224C,x
    dex
    bpl M27_06284
    tii $C39D,$20F8,$0008
    pla
    tax
    pla
    sta $229B
    pla
    and #$1F
    sta $1802
    cpx #$00
    bne M27_06255
    jsr $C206
    bcc M27_06255
    lda $C380
    nop
    lda #$01
    sta $C380
    rts
    pha
    lsr
    lsr
    lsr
    lsr
    tax
    pla
    and #$0F
    clc
    adc $C2C1,x
    rts
T27_ClockData:
    EventClockData
M27_063D9_VdcUpload:
    st0 #$00
    st1 #$00
    st2 #$80
    st0 #$02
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
    nop
    nop
    nop
    nop
    iny
    stz.w $0002
    stz.w $0003
    iny
    lda $C37D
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
    lda ($14),y
    sec
    sbc.b $52,x
    sta.w $0002
    iny
    lda ($14),y
    sbc.b $53,x
    sta.w $0003
    iny
    lda ($14),y
    sta.w $0002
    iny
    lda ($14),y
    sta.w $0003
    iny
    lda ($14),y
    sta.w $0002
    iny
    lda ($14),y
    sta.w $0003
    iny
    lda $C37D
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
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    iny
    stz.w $0002
    stz.w $0003
    iny
    lda $C37D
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
    lda ($14),y
    sec
    sbc.b $52,x
    sta.w $0002
    iny
    lda ($14),y
    sbc.b $53,x
    sta.w $0003
    iny
    lda ($14),y
    sta.w $0002
    iny
    lda ($14),y
    sta.w $0003
    iny
    lda ($14),y
    sta.w $0002
    iny
    lda ($14),y
    sta.w $0003
    iny
    dey
    dey
    dey
    dey
    dey
    dey
    dey
    dey
    dey
    dey
    dey
    dey
    dey
    dey
    dey
    dey
    tya
    clc
    adc #$88
    sta $C502
    ldy #$12
M27_064BD:
    jsr $C503
    dey
    bne M27_064BD
    ldx #$BF
M27_064C5:
    dex
    bne M27_064C5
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
    stz.b $1E
    stz.b $1F
    st0 #$00
    st1 #$44
    st2 #$80
    st0 #$02
    ldy $C502
    lda $5CB6
    asl
    asl
    asl
    sta.b $1E
    cpy.b $1E
    rts
    .db $00
    lda $3EF5
    bne M27_0650F
    ldx #$0F
M27_0650A:
    dex
    bne M27_0650A
    nop
    rts
M27_0650F:
    lda $1800
    and #$F8
    tax
    lda $C387
    beq M27_06536
    txa
    and #$40
    beq M27_06526
    ldx #$0B
M27_06521:
    dex
    bne M27_06521
    nop
    rts
M27_06526:
    lda #$80
    trb $1802
    stz $C387
    ldx #$08
M27_06530:
    dex
    bne M27_06530
    nop
    nop
    rts
M27_06536:
    txa
    bmi M27_0659A
    lda $C386
    bne M27_06548
    lda $C37D
    ldx #$09
M27_06543:
    dex
    bne M27_06543
    nop
    rts
M27_06548:
    lda $C385
    cmp #$0A
    bne M27_06561
    lda $C388
    bne M27_06570
    lda #$02
    sta $C382
    ldx #$01
M27_0655B:
    dex
    bne M27_0655B
    nop
    bra M27_0658B
M27_06561:
    stz $C380
    lda $C37D
    ldx #$01
M27_06569:
    dex
    bne M27_06569
    nop
    nop
    bra M27_0658B
M27_06570:
    stz $C380
    ldx #$01
M27_06575:
    dex
    bne M27_06575
    nop
    bra M27_0658B
M27_0657B:
    stz $C380
    ldx #$02
M27_06580:
    dex
    bne M27_06580
    bra M27_0658B
M27_06585:
    stz $C380
    lda $C37D
M27_0658B:
    lda $C383
    sta $1802
    stz $3EF5
    lda $C37D
    nop
    nop
    rts
M27_0659A:
    and #$40
    bne M27_065A5
    ldx #$0A
M27_065A0:
    dex
    bne M27_065A0
    nop
    rts
M27_065A5:
    cpx #$D0
    bne M27_065C8
    ldx $C386
    cpx #$0A
    bcs M27_0657B
    lda $C389,x
    sta $1801
    inc $C386
    lda #$80
    tsb $1802
    inc $C387
    ldx #$02
M27_065C3:
    dex
    bne M27_065C3
    nop
    rts
M27_065C8:
    lda $1801
    cpx #$C8
    bne M27_065EB
    ldx $C385
    cpx #$0A
    bcs M27_06585
    sta $C393,x
    inc $C385
    lda #$80
    tsb $1802
    inc $C387
    ldx #$01
M27_065E6:
    dex
    bne M27_065E6
    nop
    rts
M27_065EB:
    cpx #$D8
    bne M27_06600
    sta $C388
    lda #$80
    tsb $1802
    inc $C387
    ldx #$03
M27_065FC:
    dex
    bne M27_065FC
    rts
M27_06600:
    lda #$80
    tsb $1802
    inc $C387
    lda $C37D
    ldx #$02
M27_0660D:
    dex
    bne M27_0660D
    nop
    nop
    rts
    tma #$40
    pha
    lda #$83
    tam #$40
    jsr $C035
    pla
    tam #$40
    jmp $B7CF
    lda $297A
    bmi M27_06633
    lda $3EF4
    beq M27_06630
    jsr $4025
M27_06630:
    lda $297A
M27_06633:
    rts
    lda $5C66
    cmp #$B1
    beq M27_0664D
    phx
    tma #$40
    pha
    lda #$83
    tam #$40
    jsr $C3D9
    pla
    tam #$40
    plx
    jmp $7C2B
M27_0664D:
    lda #$11
    sta.b $1E
    inc.b $1F
    st0 #$00
    st1 #$00
    st2 #$80
    st0 #$02
    jmp $5C66
    php
    sei
    tma #$40
    pha
    lda #$83
    tam #$40
    jsr $C010
    pla
    tam #$40
    plp
    jmp $3F00
    .db $00, $00, $00, $00, $00, $00, $00, $00
.ends

.bank 41 slot 0
.org $0000
.section "M27_008000_1F48" force
M27_08000:
T27_Cue18_Packet:
    .dw $7AC0, $7B00, $7B40, $7B80, $7BC0, $7C00, $7C40, $7C80, $7CC0, $7D00, $7D40, $7D80, $7DC0, $7E00, $7E40, $7E80
    .dsb 889,0
T27_Cue01_Packet:
    .dw $73C0, $7400, $7440, $7480, $74C0, $7500, $7540, $7580, $75C0, $7600, $7640, $7680, $76C0
    .dsb 682,0
T27_Cue03_Packet:
    .dw $18C0, $7480, $74C0, $7500, $7540, $7580, $75C0, $7600, $7640, $7680, $76C0
    .dsb 558,0
T27_Cue05_Packet:
    .dw $7340, $7480, $74C0, $7500, $7540, $7580, $75C0, $7600, $7640, $7680, $76C0
    .dsb 558,0
T27_Cue07_Packet:
    .dw $1E40, $1E80, $1F00, $1F40, $1F80, $1FC0, $2100, $21C0, $4E00, $4F00
    .dsb 545,0
T27_Cue12_Packet:
    .dw $7200, $7240, $7280, $72C0, $7300, $7340, $7380, $73C0, $75C0, $7600
    .dsb 506,0
T27_Cue10_Packet:
    .dw $7340, $7380, $73C0, $7400, $7440, $7480, $74C0, $7500, $7540
    .dsb 459,0
T27_Cue06_Packet:
    .dw $7280, $72C0, $7300, $7380, $73C0, $7400, $7440
    .dsb 345,0
T27_Cue09_Packet:
    .dw $7580, $75C0, $7600, $7640, $7680, $76C0
    .dsb 288,0
T27_Cue13_Packet:
    .dw $7500, $7540, $7580, $7640, $7680, $76C0
    .dsb 284,0
T27_Cue02_Packet:
    .dw $7280, $72C0, $7300, $7340, $7380
    .dsb 271,0
T27_Cue15_Packet:
    .dw $7580, $75C0, $7600, $7640, $7680
    .dsb 240,0
T27_Cue17_Packet:
    .dw $7EC0, $7F00, $7F40, $7F80, $7FC0
    .dsb 233,0
T27_Cue16_Packet:
    .dw $7B00, $7B40, $7B80, $7BC0
    .dsb 217,0
T27_Cue04_Packet:
    .dw $7380, $73C0, $7400, $7440
    .dsb 177,0
T27_Cue14_Packet:
    .dw $4E00, $4E40, $4F00, $4F40
    .dsb 174,0
T27_Cue11_Packet:
    .dw $7640, $7680, $76C0
    .dsb 167,0
T27_Cue20_Packet:
    .dw $7E80, $7EC0, $7F00
    .dsb 119,0
T27_Cue19_Packet:
    .dw $7F40, $7F80, $7FC0
    .dsb 117,0
T27_Cue08_Packet:
    .dw $7380, $73C0
    .dsb 110,0
T27_UnusedAfterCue08: ; Outside the cell count, preserve bank contents.
    .db $E3, $F7, $E3, $F7, $F7, $FF, $FF, $7F, $7F, $7E, $3E, $70, $89, $15, $20, $1C
    .db $20, $22, $20, $41, $20, $41, $E0, $41, $21, $41, $21, $41, $22, $41, $22, $22
    .db $24, $1C, $20, $87, $C0, $73, $A3, $00, $08, $01, $83, $19, $C7, $00, $C7, $00
    .db $C7, $00, $C7, $00, $DF, $00, $FF, $00, $FF, $00, $F7, $00, $F7, $00, $7F, $00
    .db $7F, $00, $3F, $00, $07, $89, $15, $82, $00, $82, $00, $82, $00, $82, $00, $8E
    .db $00, $42, $00, $42, $00, $22, $00, $22, $00, $12, $00, $02, $86, $81, $01, $78
    .db $81, $01, $78, $81, $01, $38, $9B, $01, $20, $81, $01, $10, $86, $80, $74, $8D
    .db $00, $08, $01, $82, $1C, $F8, $FF, $FF, $FF, $FF, $FF, $F7, $7F, $F0, $7F, $F0
    .db $7F, $FF, $7F, $FF, $7F, $FF, $7F, $F0, $7F, $F8, $7F, $F8, $FF, $F8, $FF, $F8
    .db $FF, $86, $18, $F0, $7F, $A3, $2A, $20, $22, $E0, $3F, $80, $24, $E0, $3F, $A7
    .db $24, $E0, $3F, $80, $28, $E0, $2E, $90, $28, $F0, $5E, $84, $C0, $74, $9D, $00
    .db $08, $01, $85, $01, $FE, $81, $01, $FE, $81, $01, $FE, $81, $01, $7C, $81, $0F
    .db $78, $80, $FF, $80, $FF, $80, $FF, $70, $70, $78, $70, $78, $F0, $38, $F0, $81
    .db $01, $F0, $89, $01, $FC, $81, $01, $08, $81, $01, $10, $81, $01, $20, $81, $01
    .db $20, $81, $01, $FF, $81, $01, $20, $81, $05, $20, $20, $20, $10, $20, $81, $01
    .db $60, $84, $00, $75, $AD, $00, $08, $01, $C0, $40, $73, $8D, $00, $08, $01, $84
    .db $1A, $01, $3C, $07, $3C, $E7, $FF, $E7, $FF, $E3, $FF, $83, $7F, $C7, $3F, $EF
    .db $7F, $EF, $7F, $EF, $79, $8F, $7F, $8F, $3F, $87, $1F, $89, $05, $18, $02, $08
    .db $C1, $44, $81, $01, $3F, $81, $0D, $02, $01, $01, $82, $1F, $C4, $20, $04, $20
    .db $05, $10, $02, $0F, $84, $80, $73, $9D, $00, $08, $01, $85, $01, $C0, $81, $01
    .db $F8, $81, $01, $F8, $81, $01, $F8, $81, $01, $FC, $81, $01, $FE, $81, $01, $FF
    .db $81, $09, $FF, $70, $F7, $78, $FF, $78, $FF, $38, $FE, $81, $01, $FC, $89, $01
    .db $80, $81, $01, $B0, $81, $01, $C0, $81, $01, $90, $81, $01, $F8, $81, $01, $94
    .db $81, $01, $A2, $81, $05, $A2, $20, $C2, $10, $84, $81, $01, $48, $84, $C0, $73
    .db $AD, $00, $08, $01, $C0, $40, $7F, $8D, $00, $08, $01, $84, $1A, $01, $3C, $07
    .db $3C, $E7, $FF, $E7, $FF, $E3, $FF, $83, $7F, $C7, $3F, $EF, $7F, $EF, $7F, $EF
    .db $79, $8F, $7F, $8F, $3F, $87, $1F, $89, $05, $18, $02, $08, $C1, $44, $81, $01
    .db $3F, $81, $0D, $02, $01, $01, $82, $1F, $C4, $20, $04, $20, $05, $10, $02, $0F
    .db $84, $80, $7F, $9D, $00, $08, $01, $85, $01, $C0, $81, $01, $F8, $81, $01, $F8
    .db $81, $01, $F8, $81, $01, $FC, $81, $01, $FE, $81, $01, $FF, $81, $09, $FF, $70
    .db $F7, $78, $FF, $78, $FF, $38, $FE, $81, $01, $FC, $89, $01, $80, $81, $01, $B0
    .db $81, $01, $C0, $81, $01, $90, $81, $01, $F8, $81, $01, $94, $81, $01, $A2, $81
    .db $05, $A2, $20, $C2, $10, $84, $81, $01, $48, $84, $C0, $7F, $AD, $00, $08, $01
    .db $C0, $80, $76, $93, $00, $08, $01, $82, $1C, $C0, $7F, $FE, $7F, $FF, $7F, $FF
    .db $7F, $FF, $7F, $FF, $7F, $FF, $7F, $F7, $7F, $F7, $7F, $FF, $FF, $FF, $FF, $FB
    .db $FF, $FB, $1F, $B9, $1F, $86, $18, $80, $2A, $A4, $2A, $92, $14, $82, $3E, $F2
    .db $2B, $82, $3E, $A2, $2A, $A2, $3E, $42, $08, $51, $7F, $B1, $08, $10, $09, $84
    .db $C0, $76, $A3, $00, $08, $01, $87, $01, $1C, $81, $01, $1E, $81, $01, $1E, $81
    .db $01, $0F, $81, $01, $0F, $81, $01, $07, $81, $01, $07, $81, $01, $E7, $81, $01
    .db $E0, $81, $01, $E0, $81, $01, $C0, $81, $01, $C0, $8B, $01, $08, $81, $01, $04
    .db $81, $01, $04, $81, $01, $02, $81, $01, $02, $81, $01, $02, $83, $01, $40, $81
    .db $01, $80, $81, $01, $80, $84, $40, $4E, $8D, $00, $08, $01, $82, $1C, $81, $03
    .db $F1, $77, $F1, $7F, $F8, $7F, $FF, $FF, $FF, $FF, $F7, $FF, $F0, $3F, $F0, $3F
    .db $F8, $3F, $F8, $7F, $F8, $FF, $F8, $FF, $F8, $EF, $87, $17, $01, $E0, $23, $20
    .db $11, $F0, $07, $E3, $73, $20, $12, $E0, $11, $E0, $13, $80, $12, $F0, $17, $80
    .db $28, $F0, $47, $84, $00, $4F, $9D, $00, $08, $01, $83, $1B, $F0, $0F, $FC, $0F
    .db $FC, $0F, $FC, $0F, $FC, $0F, $FE, $0F, $DE, $0F, $0E, $0F, $1E, $0F, $1E, $0F
    .db $3C, $0F, $FC, $0F, $F8, $0F, $F0, $87, $04, $E0, $06, $18, $06, $81, $0A, $06
    .db $70, $06, $88, $06, $04, $06, $04, $06, $04, $81, $01, $08, $81, $05, $08, $06
    .db $10, $06, $60, $84, $40, $4F, $AD, $00, $08, $01, $C0
.ends

.bank 42 slot 0
.org $0000
.section "M27_00A000_15EA" force
M27_0A000_CaptionDispatch:
    tax
    lda $C31E,x
    sta $C106
    lda $C31F,x
    sta $C107
    lda $C320,x
    sta $C108
    jsr $C048
    lda #$0D
    sta.b $33
    cla
    rts
    jsr $CF6A
    lda $2ACF
    sec
    sbc #$02
    asl
    asl
    asl
    sta $C106
    lda $2AD3
    sec
    sbc #$0F
    sta $C107
    clc
    adc $2AD4
    ina
    sta $C108
    lda $2AD4
    cmp #$EF
    bcc M27_0A048
    lda #$F0
    sta $C108
M27_0A048:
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
    jsr $CC88
    jsr $C368
    bcs M27_0A091
    st0 #$07
    sec
    lda $2431
    sbc $C106
    sta.w $0002
    lda $2432
    sbc #$00
    sta.w $0003
    st0 #$08
    sec
    lda $2433
    sbc $C107
    sta.w $0002
    lda $2434
    sbc #$00
    sta.w $0003
M27_0A091:
    rts
    tii $2052,$C109,$0004
    sec
    lda.b $52
    sbc $C106
    sta.b $52
    lda.b $53
    sbc #$00
    sta.b $53
    sec
    lda.b $54
    sbc $C106
    sta.b $54
    lda.b $55
    sbc #$00
    sta.b $55
    jsr $CF99
    jsr $CD7A
    jsr $D18C
    rts
    tii $C109,$2052,$0004
    lda $5C4E
    sta $CFB5
    jsr $CE5C
    jsr $D1DF
    rts
    lda ($14),y
    sec
    sbc.b $56,x
    sta $C10D
    iny
    lda ($14),y
    sbc.b $57,x
    and #$03
    sta $C10E
    ora $C10D
    beq M27_0A0FE
    lda $C10D
    clc
    adc $C107
    sta.w $0002
    lda $C10E
    adc #$00
    sta.w $0003
    iny
    rts
M27_0A0FE:
    stz.w $0002
    stz.w $0003
    iny
    rts
    .db $00, $00, $F0, $00, $00, $00, $00, $00, $00
    lda $5BF3
    cmp #$80
    bne M27_0A122
    lda $5BF4
    bit #$40
    beq M27_0A11F
    bmi M27_0A12C
M27_0A11F:
    lda $5BF3
M27_0A122:
    cmp #$40
    bne M27_0A12F
    lda.b $F3
    and.b $24
    ora #$04
M27_0A12C:
    jmp $C17B
M27_0A12F:
    cmp #$00
    bne M27_0A186
    lda $29C0
    bne M27_0A181
    lda.b $F3
    and.b $24
    bit #$C0
    bne M27_0A14C
    lda $C108
    cmp #$F0
    bcs M27_0A181
    jsr $C2AA
    bra M27_0A17B
M27_0A14C:
    lda $C107
    bne M27_0A16C
    lda $C108
    cmp #$F0
    bcs M27_0A181
    lda #$02
    sta $C31D
    lda $C108
    dea
    jsr $C187
    lda.b $F3
    and.b $24
    ora #$04
    bra M27_0A17B
M27_0A16C:
    stz $C31D
    cla
    jsr $C187
    lda.b $F3
    and.b $24
    and #$3F
    ora #$44
M27_0A17B:
    st0 #$05
    sta.w $0002
    rts
M27_0A181:
    lda #$04
    sta $C31D
M27_0A186:
    rts
    clc
    adc #$40
    st0 #$06
    sta.w $0002
    lda #$00
    adc #$00
    sta.w $0003
    rts
    jsr $D421
    stz $5BF5
    lda.w $0000
    sta $C31C
    jsr $C7A4
    bcs M27_0A1B5
    jsr $C2D3
    lda $C31C
    and #$04
    bne M27_0A1B6
    jmp $C236
M27_0A1B5:
    rts
M27_0A1B6:
    lda $C31D
    cmp #$04
    bcs M27_0A236
    inc $C31D
    cmp #$03
    bcs M27_0A201
    cmp #$01
    beq M27_0A1DD
    cmp #$02
    beq M27_0A1F1
    lda $C107
    dea
    jsr $C187
    lda.b $F3
    and.b $24
    and #$3F
    ora #$04
    bra M27_0A22B
M27_0A1DD:
    lda $C108
    dea
    jsr $C187
    jsr $CFCF
    bra M27_0A1ED
    lda.b $F3
    and.b $24
M27_0A1ED:
    ora #$04
    bra M27_0A22B
M27_0A1F1:
    lda $C108
    jsr $C187
    lda.b $F3
    and.b $24
    and #$3F
    ora #$04
    bra M27_0A22B
M27_0A201:
    lda #$04
    sta $C31D
    lda $C31C
    and #$20
    bne M27_0A225
    lda #$80
    sta $5BF3
    stz $D012
    jsr $CF7F
    lda $C31C
    ora #$20
    sta $C31C
    jsr $C274
    bra M27_0A22B
M27_0A225:
    lda.b $F3
    and.b $24
    and #$3B
M27_0A22B:
    jsr $C17B
    lda $C31C
    and #$FB
    sta.b $01
    rts
M27_0A236:
    lda $C31C
    and #$20
    beq M27_0A255
    lda $5BF3
    beq M27_0A255
    stz $5BF3
    lda #$80
    sta $5BF4
    jsr $C10F
    lda $C31C
    and #$DF
    sta.b $01
    rts
M27_0A255:
    tst #$FF,$D012
    beq M27_0A25E
    stz.b $01
    rts
M27_0A25E:
    tst #$FF,$D129
    beq M27_0A26E
    lda $C31C
    cmp #$08
    bne M27_0A26E
    stz.b $01
    rts
M27_0A26E:
    lda $C31C
    sta.b $01
    rts
    lda.b $F3
    and.b $24
    sta $D005
    bit #$C0
    beq M27_0A299
    tst #$FF,$C107
    beq M27_0A2CF
    stz $C31D
    lda #$01
    sta $C31B
    cla
    jsr $C187
    jsr $C2BE
    jsr $C8AB
    bra M27_0A2C7
M27_0A299:
    lda $C108
    cmp #$F0
    bcs M27_0A2CB
    lda #$02
    sta $C31B
    jsr $C2AA
    bra M27_0A2C7
    lda #$03
    sta $C31D
    lda $C108
    jsr $C187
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
M27_0A2C7:
    sta $5BF4
    rts
M27_0A2CB:
    lda.b $F3
    and.b $24
M27_0A2CF:
    and #$3B
    bra M27_0A2C7
    lda $C31B
    beq M27_0A31A
    lda $C31C
    and #$20
    beq M27_0A31A
    lda $C31B
    cmp #$02
    bne M27_0A307
    lda.b $F3
    and.b $24
    bit #$C0
    beq M27_0A307
    jsr $CFB6
    bcs M27_0A307
    lda $C107
    beq M27_0A307
    dea
    jsr $C187
    lda #$01
    sta $C31D
    jsr $C2BE
    jsr $C17B
M27_0A307:
    stz $C31B
    stz $5BF3
    lda #$80
    sta $5BF4
    lda $C31C
    and #$DF
    sta $C31C
M27_0A31A:
    rts
    .db $00, $00, $04, $40, $37, $B7, $00, $37, $B7, $00, $00
T27_ClockTail: .db $F0
T27_AfterClock:
    st0 #$00
    tya
    asl
    asl
    asl
    asl
    asl
    sta.w $0002
    tya
    lsr
    lsr
    lsr
    ora #$06
    sta.w $0003
    tya
    lsr
    lsr
    pha
    tya
    asl
    asl
    asl
    asl
    asl
    asl
    clc
    adc #$A4
    sta $C355
    pla
    adc #$C3
    sta $C356
    st0 #$02
    tia $C3A4,$0002,$0040
    lda.b $33
    sta.w $0000
    cpy #$0F
    bne M27_0A367
    inc $C3A3
M27_0A367:
    rts
    lda $C3A3
    beq M27_0A3A1
    lda $C106
    cmp #$40
    bne M27_0A3A1
    lda $C107
    cmp #$37
    bne M27_0A3A1
    lda $2434
    cmp #$01
    bne M27_0A3A1
    lda $2433
    ora $2432
    bne M27_0A3A1
    lda $2431
    beq M27_0A393
    cmp #$80
    bne M27_0A3A1
M27_0A393:
    st0 #$07
    st1 #$00
    st2 #$00
    st0 #$08
    st1 #$49
    st2 #$01
    sec
    rts
M27_0A3A1:
    clc
    rts
T27_ShadowState: .db 0
T27_ShadowRows:
    .dsw 8,$00FF
    BatRow16 $600, $23, $02, $00, $00, $00, $00, $00, $00
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $610, $23, $02, $00, $00, $00, $00, $00, $00
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $620, $33, $22, $00, $00, $00, $00, $00, $00
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $630, $33, $22, $02, $00, $00, $00, $00, $00
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $640, $33, $33, $22, $00, $00, $00, $00, $00
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $650, $33, $33, $22, $00, $00, $00, $00, $00
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $660, $33, $33, $23, $00, $00, $00, $00, $00
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $670, $33, $33, $23, $00, $00, $00, $00, $00
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $680, $33, $33, $23, $00, $00, $00, $00, $00
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $690, $33, $33, $23, $02, $00, $00, $00, $00
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $6A0, $11, $33, $33, $02, $00, $00, $00, $00
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $6B0, $11, $31, $33, $13, $00, $00, $00, $00
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $6C0, $11, $11, $33, $13, $11, $11, $11, $11
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $6D0, $11, $11, $11, $13, $11, $11, $11, $11
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $6E0, $11, $11, $11, $33, $33, $13, $11, $11
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $6F0, $11, $11, $11, $33, $33, $13, $11, $11
    .dsw 8,$00FF
    lda $C31C
    and #$28
    cmp #$28
    bne M27_0A81C
    lda $C31B
    cmp #$01
    bne M27_0A81C
    lda $C108
    cmp #$B7
    bne M27_0A81C
    lda $299A
    and $29A9
    cmp #$FF
    bne M27_0A81C
    lda $29AA
    cmp #$7F
    bne M27_0A81C
    lda $29A0
    and $29AF
    cmp #$08
    bne M27_0A81C
    lda $29A8
    ora $29B7
    bne M27_0A7F3
    lda $289D
    cmp #$86
    bne M27_0A81C
    lda $289C
    cmp #$10
    bne M27_0A81C
    lda $28B0
    cmp #$01
    bne M27_0A81C
M27_0A7F3:
    jsr $D3F1
    stz $C31B
    lda #$40
    sta $5BF3
    lda #$02
    sta $C31D
    lda $C108
    dea
    jsr $C187
    lda.b $F3
    and.b $24
    ora #$04
    jsr $C17B
    lda $C31C
    and #$FB
    sta.b $01
    sec
    rts
M27_0A81C:
    clc
    rts
    lda $C106
    cmp #$40
    bne M27_0A828
    jmp $C905
M27_0A828:
    stz.b $34
    stz.b $39
    phy
    ldy #$10
M27_0A82F:
    jsr $C846
    iny
    cpy #$18
    bne M27_0A82F
    ldy #$39
M27_0A839:
    jsr $C846
    iny
    cpy #$40
    bne M27_0A839
    ply
    inc $C8AA
    rts
    php
    sei
    st0 #$00
    tya
    asl
    asl
    asl
    asl
    asl
    sta.w $0002
    tya
    lsr
    lsr
    lsr
    sta.w $0003
    st0 #$02
    tia $C86A,$0002,$0040
    lda.b $33
    sta.w $0000
    plp
    rts
T27_BlankRow: .dsw 32,$00FF
T27_BatFlag: .db 0
    pha
    lda $C8AA
    beq M27_0A8DD
    lda $C108
    cmp #$B7
    bne M27_0A8DD
    lda $299A
    and $29A9
    cmp #$FF
    bne M27_0A8DD
    lda $29AA
    cmp #$7F
    bne M27_0A8DD
    lda $29A0
    ora $29AF
    bne M27_0A8DD
    lda $29A8
    and $29B7
    beq M27_0A8DD
    pla
    ora #$80
    rts
M27_0A8DD:
    pla
    rts
    php
    sei
    st0 #$05
    lda.b $F3
    and.b $24
    sta.w $0002
    lda.b $33
    sta.w $0000
    stz $0402
    lda #$01
    sta $0403
    lda $264B
    sta $0404
    lda $264C
    sta $0405
    plp
    rts
    lda.b $F3
    and.b $24
    sta $CA87
    jsr $7069
    php
    sei
M27_0A911_VdcUpload:
    st0 #$00
    st1 #$08
    st2 #$00
    st0 #$02
    tia $CA88,$0002,$0020
    lda.b $33
    sta.w $0000
    plp
    php
    sei
    st0 #$00
    st1 #$28
    st2 #$00
    st0 #$02
    tia $CAA8,$0002,$0020
    lda.b $33
    sta.w $0000
    plp
    php
    sei
    st0 #$00
    st1 #$48
    st2 #$00
    st0 #$02
    tia $CAC8,$0002,$0020
    lda.b $33
    sta.w $0000
    plp
    php
    sei
    st0 #$00
    st1 #$68
    st2 #$00
    st0 #$02
    tia $CAE8,$0002,$0020
    lda.b $33
    sta.w $0000
    plp
    php
    sei
    st0 #$00
    st1 #$88
    st2 #$00
    st0 #$02
    tia $CB08,$0002,$0020
    lda.b $33
    sta.w $0000
    plp
    php
    sei
    st0 #$00
    st1 #$A8
    st2 #$00
    st0 #$02
    tia $CB28,$0002,$0020
    lda.b $33
    sta.w $0000
    plp
    php
    sei
    st0 #$00
    st1 #$C8
    st2 #$00
    st0 #$02
    tia $CB48,$0002,$0020
    lda.b $33
    sta.w $0000
    plp
    php
    sei
    st0 #$00
    st1 #$E8
    st2 #$00
    st0 #$02
    tia $CB68,$0002,$0020
    lda.b $33
    sta.w $0000
    plp
    php
    sei
    st0 #$00
    st1 #$08
    st2 #$01
    st0 #$02
    tia $CB88,$0002,$0020
    lda.b $33
    sta.w $0000
    plp
    php
    sei
    st0 #$00
    st1 #$28
    st2 #$01
    st0 #$02
    tia $CBA8,$0002,$0020
    lda.b $33
    sta.w $0000
    plp
    php
    sei
    st0 #$00
    st1 #$48
    st2 #$01
    st0 #$02
    tia $CBC8,$0002,$0020
    lda.b $33
    sta.w $0000
    plp
    php
    sei
    st0 #$00
    st1 #$68
    st2 #$01
    st0 #$02
    tia $CBE8,$0002,$0020
    lda.b $33
    sta.w $0000
    plp
    php
    sei
    st0 #$00
    st1 #$88
    st2 #$01
    st0 #$02
    tia $CC08,$0002,$0020
    lda.b $33
    sta.w $0000
    plp
    php
    sei
    st0 #$00
    st1 #$A8
    st2 #$01
    st0 #$02
    tia $CC28,$0002,$0020
    lda.b $33
    sta.w $0000
    plp
    php
    sei
    st0 #$00
    st1 #$C8
    st2 #$01
    st0 #$02
    tia $CC48,$0002,$0020
    lda.b $33
    sta.w $0000
    plp
    php
    sei
    st0 #$00
    st1 #$E8
    st2 #$01
    st0 #$02
    tia $CC68,$0002,$0020
    lda.b $33
    sta.w $0000
    plp
    lda #$02
    sta.b $33
    sta.w $0000
    rts
T27_FinalBatState: .db 0
T27_FinalBat:
    BatRow16 $300, $00, $00, $00, $20, $02, $00, $42, $44
    BatRow16 $310, $00, $00, $00, $20, $20, $22, $22, $44
    BatRow16 $320, $00, $00, $22, $20, $22, $22, $22, $44
    BatRow16 $330, $00, $22, $22, $22, $22, $22, $22, $44
    BatRow16 $340, $00, $00, $20, $22, $22, $22, $22, $44
    BatRow16 $350, $22, $02, $20, $22, $22, $22, $22, $44
    BatRow16 $360, $22, $02, $00, $00, $00, $20, $42, $44
    BatRow16 $370, $22, $02, $00, $00, $00, $02, $44, $64
    BatRow16 $380, $22, $22, $00, $00, $00, $42, $44, $66
    BatRow16 $390, $20, $22, $00, $00, $20, $42, $44, $66
    BatRow16 $3A0, $20, $22, $00, $00, $20, $22, $54, $66
    BatRow16 $3B0, $21, $22, $00, $00, $20, $12, $54, $55
    BatRow16 $3C0, $21, $02, $20, $02, $22, $11, $15, $55
    BatRow16 $3D0, $31, $22, $20, $22, $11, $11, $11, $55
    BatRow16 $3E0, $31, $22, $22, $12, $11, $11, $11, $55
    BatRow16 $3F0, $31, $22, $22, $12, $11, $11, $11, $55
    lda $C106
    cmp #$30
    beq M27_0AC90
    rts
M27_0AC90:
    lda.b $69
    bne M27_0AC95
    rts
M27_0AC95:
    phx
    phy
    lda $CD20
    cmp #$FF
    bne M27_0ACC3
    ldy #$00
M27_0ACA0:
    st0 #$00
    lda $CD32,y
    ora #$04
    sta.w $0002
    lda $CD44,y
    sta.w $0003
    st0 #$02
    tia $CD22,$0002,$0010
    iny
    cpy #$12
    bne M27_0ACA0
    lda #$0C
    sta $CD20
M27_0ACC3:
    lda $2431
    lsr
    lsr
    lsr
    cmp $CD20
    beq M27_0AD1D
    sta $CD20
    clc
    adc #$17
    and #$1F
    sta $CD21
    ldy #$00
M27_0ACDB:
    st0 #$00
    lda $CD32,y
    ora $CD20
    sta.w $0002
    lda $CD44,y
    sta.w $0003
    st0 #$02
    sec
    lda $CD56,y
    sbc #$08
    clc
    adc $CD20
    sta.w $0002
    lda $CD68,y
    sta.w $0003
    st0 #$00
    lda $CD32,y
    ora $CD21
    sta.w $0002
    lda $CD44,y
    sta.w $0003
    st0 #$02
    st1 #$FF
    st2 #$00
    iny
    cpy #$12
    bne M27_0ACDB
M27_0AD1D:
    ply
    plx
    rts
track27WideBatColumn: .db $FF
track27WideRetireColumn: .db 0
track27WideBlankEight:
  .dsw 8,$00FF
track27WideBatRowLow:
  .rept 18 index wideRow
    .db ((wideRow+7)*32)&$FF
  .endr
track27WideBatRowHigh:
  .rept 18 index wideRow
    .db ((wideRow+7)*32)>>8
  .endr
track27WideRevealTileLow:
  .db $20,$30
  .rept 16 index wideRow
    .db $08+wideRow*16
  .endr
track27WideRevealTileHigh:
  .dsb 18,$04
    stz.b $1E
    stz $CE89
    lda #$20
    sta $5CB6
    lda $C106
    cmp #$30
    bne M27_0ADDC
    lda.b $69
    beq M27_0ADDC
    inc $CE89
    tii $3818,$CE8A,$0090
    tii $3900,$CF1A,$0050
    ldx #$00
    ldy #$18
M27_0ADA4:
    lda #$38
    jsr $CDDD
    cpy #$A8
    bcc M27_0ADA4
    ldx #$00
    lda.b $68
    beq M27_0ADB5
    inx
    inx
M27_0ADB5:
    ldy #$00
M27_0ADB7:
    lda #$39
    jsr $CDDD
    cpy #$50
    bcc M27_0ADB7
    st0 #$00
    st1 #$00
    lda $5C4E
    sta.w $0003
    st0 #$02
    tia $CE70,$0002,$0018
    lda #$1D
    sta $5CB6
    lda #$0C
    sta.b $1E
M27_0ADDC:
    rts
    sta.b $15
    stz.b $14
    phy
    iny
    iny
    sec
    lda ($14),y
    sbc $C109,x
    sta $CE88
    iny
    lda ($14),y
    sbc $C10A,x
    and #$03
    bne M27_0AE49
    lda $CE88
    cmp #$D0
    bcs M27_0AE49
    iny
    iny
    iny
    iny
    lda ($14),y
    and #$01
    beq M27_0AE17
    lda $CE88
    beq M27_0AE45
    cmp #$11
    bcc M27_0AE20
    cmp #$C0
    bcs M27_0AE3D
    bra M27_0AE55
M27_0AE17:
    lda $CE88
    cmp #$11
    bcc M27_0AE45
    bra M27_0AE55
M27_0AE20:
    dey
    dey
    dey
    lda ($14),y
    ora #$02
    sta ($14),y
    dey
    dey
    clc
    lda ($14),y
    adc #$10
    sta ($14),y
    iny
    lda ($14),y
    adc #$00
    sta ($14),y
    iny
    iny
    iny
    iny
M27_0AE3D:
    lda ($14),y
    and #$FE
    sta ($14),y
    bra M27_0AE55
M27_0AE45:
    dey
    dey
    dey
    dey
M27_0AE49:
    dey
    dey
    dey
    lda.b $56,x
    sta ($14),y
    iny
    lda.b $57,x
    sta ($14),y
M27_0AE55:
    ply
    tya
    clc
    adc #$08
    tay
    rts
    lda $CE89
    beq M27_0AE6F
    tii $CE8A,$3818,$0090
    tii $CF1A,$3900,$0050
M27_0AE6F:
    rts
track27WideSpriteMaskRecords:
  .dw 120,64,$0380,$308F
  .dw 184,64,$0380,$308F
  .dw 248,64,$0380,$308F
track27WideNativeSpriteX: .db 0
track27WideSpriteCropActive: .db 0
track27WideSpriteGroupOne: .dsb 144,0
track27WideSpriteGroupTwo: .dsb 80,0
    lda $5C66
    cmp #$B1
    bne M27_0AF78
    tii $CF79,$5C66,$0006
M27_0AF78:
    rts
    jsr $797F
    jmp $5C77
    lda $C107
    cmp #$37
    bne M27_0AF98
    lda $CFB5
    sta $5CC1
    st0 #$13
    st1 #$00
    sta.w $0003
    lda.b $33
    sta.w $0000
M27_0AF98:
    rts
    lda #$0C
    ldx $C107
    cpx #$37
    bne M27_0AFAE
    ldx $5BF3
    beq M27_0AFAE
    lda $CFB5
    eor #$01
    bra M27_0AFB1
M27_0AFAE:
    sta $5CC1
M27_0AFB1:
    sta $5C4E
    rts
    .db $0C
    lda $C106
    cmp #$40
    bne M27_0AFCD
    lda $C107
    cmp #$37
    bne M27_0AFCD
    lda $2431
    cmp #$80
    bne M27_0AFCD
    sec
    rts
M27_0AFCD:
    clc
    rts
    lda.b $F3
    and.b $24
    bit #$C0
    bne M27_0B004
    lda $CA87
    beq M27_0AFE0
    stz $CA87
    rts
M27_0AFE0:
    lda $204B
    bne M27_0B000
    lda $C8AA
    bne M27_0B000
    lda $C107
    cmp #$40
    beq M27_0AFFC
    cmp #$37
    bne M27_0B000
    lda $C106
    cmp #$40
    bne M27_0B000
M27_0AFFC:
    lda $D005
    rts
M27_0B000:
    lda.b $F3
    and.b $24
M27_0B004:
    rts
    .db $00
    php
    sei
    lda #$01
    sta $D012
    sta $22D2
    plp
    rts
    .db $00
    phy
M27_0B014:
    lda $C31D
    cmp #$02
    beq M27_0B014
    php
    sei
    lda #$02
    sta.b $33
    st0 #$02
    plp
    ldy #$00
M27_0B026:
    jsr $C846
    iny
    cpy #$20
    bcc M27_0B026
    stz.b $D4
    stz.b $D5
    ply
    cla
    rts
M27_0B035:
    lda $C31D
    cmp #$02
    bcc M27_0B035
    jmp $5606
    phx
    tsx
    lda $2106,x
    cmp #$7F
    bne M27_0B051
    lda $2105,x
    cmp #$F8
    beq M27_0B09B
    bra M27_0B097
M27_0B051:
    cmp #$80
    bne M27_0B05E
    lda $2105,x
    cmp #$03
    beq M27_0B0B0
    bra M27_0B097
M27_0B05E:
    cmp #$50
    bne M27_0B06D
    lda $2105,x
    cmp #$CD
    bne M27_0B097
    plx
    jmp $D138
M27_0B06D:
    cmp #$81
    bne M27_0B07C
    lda $2105,x
    cmp #$CA
    bne M27_0B097
    plx
    jmp $D116
M27_0B07C:
    cmp #$7E
    bne M27_0B097
    lda $2105,x
    cmp #$0B
    beq M27_0B08F
    cmp #$20
    beq M27_0B093
    plx
    jmp $D006
M27_0B08F:
    plx
    jmp $D013
M27_0B093:
    plx
    jmp $D035
M27_0B097:
    plx
    jmp $C81E
M27_0B09B:
    tii $D0BB,$5C6C,$000A
    tii $D0C5,$6488,$0026
    stz $5BF5
    plx
    jmp $6346
M27_0B0B0:
    tii $D0EB,$6488,$002B
    plx
    jmp $74E3
    st0 #$00
    tia $2444,$0002,$0002
    rts
    pha
    sei
    lda $5BF5
    bne M27_0B0D4
    jsr $5C6C
    st0 #$02
    inc $5BF5
M27_0B0D4:
    lda $647D
    sta.w $0002
    pla
    sta.w $0003
    cli
    inc $2444
    bne M27_0B0E7
    inc $2445
M27_0B0E7:
    stz $2AD8
    rts
    phx
    tax
    sei
    st0 #$00
    lda $2444
    sta.w $0002
    lda $2445
    sta.w $0003
    st0 #$02
    lda $647D
    sta.w $0002
    txa
    sta.w $0003
    cli
    plx
    inc $2444
    bne M27_0B112
    inc $2445
M27_0B112:
    stz $2AD8
    rts
    php
    sei
    tii $D12A,$50CB,$0007
    lda #$01
    sta $D129
    sta $22D2
    plp
    rts
    .db $00
    jsr $7AD0
    nop
    nop
    nop
    nop
    tia $244B,$0404,$0400
    tia $244B,$0404,$01A0
    stz $0402
    phx
    lda $264B
    ldx $264C
    jmp $D5E0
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
    plx
    stz $0402
    lda #$01
    sta $0403
    tia $264B,$0404,$0002
    lda #$D0
    sta $0402
    stz $0403
    tia $25EB,$0404,$0060
    lda #$01
    sta $0402
    tia $264D,$0404,$01FE
    tii $D131,$50CB,$0007
    stz $D129
    rts
    lda $C8AA
    beq M27_0B1CF
    lda $29A8
    and $29B7
    beq M27_0B1CF
    lda $D1EF
    bne M27_0B1A8
    tii $D1F4,$5C66,$0011
    inc $D1EF
M27_0B1A8:
    tii $2056,$D1F0,$0004
    sec
    lda.b $56
    sbc $C107
    sta.b $56
    lda.b $57
    sbc #$00
    sta.b $57
    sec
    lda.b $58
    sbc $C107
    sta.b $58
    lda.b $59
    sbc #$00
    sta.b $59
    jsr $D205
    rts
M27_0B1CF:
    lda $D1EF
    beq M27_0B1DE
    stz $D1EF
    tii $CF79,$5C66,$0006
M27_0B1DE:
    rts
    lda $D1EF
    beq M27_0B1DE
    tii $D1F0,$2056,$0004
    jsr $D218
    rts
    .db $00, $00, $00, $00, $00
    lda ($14),y
    sec
    sbc.b $56,x
    sta.w $0002
    iny
    lda ($14),y
    sbc.b $57,x
    sta.w $0003
    iny
    lda $29A0
    and $29AF
    cmp #$08
    bne M27_0B217
    lda #$08
    sta $5CB6
    inc $D22D
M27_0B217:
    rts
    lda $D22D
    beq M27_0B22C
    stz $D22D
    st0 #$02
    tia $D22E,$0002,$00C0
    jmp $D32E
M27_0B22C:
    rts
T27_FinalSatTailActive: .db 0
T27_EmptySatTail: .dsb 256,0
    phx
    lda $29B6
    asl
    tax
    jmp ($D337,x)
M27_0B337_DispatchTable:
    .dw $D3EF,$D5D0,$D371,$D34D,$D384,$D353,$D359,$D39E
    bit $2000
    jmp $D35F
    bit $2000
    jmp $D377
    bit $2000
    jmp $D360
    bit $2000
    jmp $D38C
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
    nop
    plx
    rts
    lda $C106
    bne M27_0B420
    lda $29A8
    and $29B7
    beq M27_0B420
    lda $29A0
    and $29AF
    cmp #$08
    bne M27_0B420
    tii $D440,$50A4,$0006
    tii $D446,$50B9,$0004
    tii $D44A,$50C0,$0003
    inc $D43F
M27_0B420:
    rts
    lda $D43F
    beq M27_0B420
    stz $D43F
    tii $D44D,$50A4,$0006
    tii $D453,$50B9,$0004
    tii $D457,$50C0,$0003
    rts
; Skip restoration when $D43F is zero. Both variants target $50A4, $50B9 and $50C0 in order.
; Copy 6, 4 and 3 bytes respectively. Preserve the high length byte of the first TIA in RAM.
M27_0B43F_midFadeActive: .db $00
M27_0B440_nativeMidFadeBeginning: .db $E3,$31,$24,$02,$00,$02
M27_0B446_nativeMidFadeControl:
    lda.b $F3
    ora #$04
M27_0B44A_nativeMidFadeMarker:
    lda $2066
M27_0B44D_projectedMidFadeBeginning:
    jsr $7971
    jmp $50B7
M27_0B453_projectedMidFadeControl:
    jsr $5BE9
    nop
M27_0B457_projectedMidFadeMarker:
    jsr $5BD8
    jsr $C10F
    tst #$FF,$D9D4
    beq M27_0B485
    lda.b $F3
    and #$C0
    bne M27_0B482
    lda $C108
    cmp #$F0
    bne M27_0B485
    lda.b $F3
    and.b $24
    ora #$40
    st0 #$05
    sta.w $0002
    lda.b $33
    sta.w $0000
    bra M27_0B485
M27_0B482:
    stz $D9D4
M27_0B485:
    lda $2066
    beq M27_0B49A
    stz $27AD
    stz $27AE
    lda #$FF
    sta $27C9
    lda #$01
    sta $27CA
M27_0B49A:
    rts
    lda.w $0000
    bit #$20
    beq M27_0B4AD
    sta $5024
    inc $5025
    bne M27_0B4AD
    inc $5026
M27_0B4AD:
    rts
    inc $5025
    bne M27_0B4B6
    inc $5026
M27_0B4B6:
    jmp $D3F1
    lda.w $0000
    bit #$20
    bne M27_0B4D3
    bit #$04
    beq M27_0B4DD
    pha
    lda.b $F3
    and.b $24
    and #$3F
    ora #$40
    jsr $C17B
    pla
    and #$FB
M27_0B4D3:
    tii $D635,$C19D,$0003
    jmp $D49E
M27_0B4DD:
    rts
    php
    pha
    sty $C1FE
    cpy #$44
    bne M27_0B4F7
    tii $D51D,$C2AA,$0005
    tii $D522,$C225,$0004
    bra M27_0B51A
M27_0B4F7:
    tii $D526,$C2AA,$0005
    tii $D52B,$C225,$0004
    lda $D5AF
    beq M27_0B513
    stz $D5AF
    lda $D5B0
    jsr $C187
M27_0B513:
    tii $D56B,$D49B,$0003
M27_0B51A:
    pla
    plp
    rts
    jmp $D52F
    nop
    nop
    jmp $D55D
    nop
    lda #$03
    sta $C31D
    lda.b $F3
    and.b $24
    lda $C107
    beq M27_0B555
    lda $C108
    sta $D5B0
    lda #$01
    sta $D5AF
    tii $D568,$D49B,$0003
    lda #$03
    sta $C31D
    lda $C107
    dea
    jsr $C187
    jmp $C2BE
M27_0B555:
    lda #$03
    sta $C31D
    jmp $C2AF
    lda.b $F3
    and.b $24
    and #$3B
    ora #$40
    jmp $C22B
    jsr $D56E
    lda.w $0000
    lda.w $0000
    pha
    lda $D5AF
    beq M27_0B5AD
    lda $C31D
    cmp #$03
    bne M27_0B5A3
    pla
    pha
    bit #$04
    beq M27_0B5AD
    stz $D5AF
    tii $D56B,$D49B,$0003
    lda $D5B0
    jsr $C187
    lda.b $F3
    and.b $24
    and #$3F
    ora #$04
    jsr $C17B
    pla
    and #$FB
    rts
M27_0B5A3:
    stz $D5AF
    tii $D56B,$D49B,$0003
M27_0B5AD:
    pla
    rts
    .db $00, $00
    tia $D22E,$0002,$0038
    phx
    lda $29B6
    cmp #$07
    beq M27_0B5C6
    ldx #$93
    nop
    nop
    bra M27_0B5CA
M27_0B5C6:
    ldx #$8B
    nop
    nop
M27_0B5CA:
    dex
    bne M27_0B5CA
    plx
    rts
    .db $FF
M27_0B5D0_DispatchDelay:
    bit $2000
    nop
    nop
    jmp $D35F
    .dsb 8,$FF
M27_0B5E0_Backdrop:
    tia $264B,$0404,$0002
    jmp $D156
.ends

.bank 42 slot 0
.org $1600
.section "M27_00B600_0965" force
M27_0B600:
    php
    sei
    tii $BBBB,$5000,$0028
    tii $B62A,$51BC,$0005
    tma #$40
    pha
    lda #$85
    tam #$40
    tii $B635,$C19D,$0003
    tii $B638,$C7F3,$0003
    pla
    tam #$40
    plp
    rts
    jsr $5000
    nop
    nop
    jsr $7BF4
    jmp $7C0A
    jsr $D49B
    jsr $D4AE
    jsr $D45A
    stz $5024
    jsr $B7AC
    jsr $3E90
    lda $B9CF
    cmp #$14
    bne M27_0B653
    lda $B9CE
    beq M27_0B69E
M27_0B653:
    tst #$FF,$B9D3
    bne M27_0B694
    inc $B9D3
    tii $B62F,$5C46,$0003
    tii $B632,$5CB9,$0003
    tii $B63B,$5BDF,$0003
    tii $BBEE,$7BF4,$004B
    tma #$40
    pha
    lda #$85
    tam #$40
    lda #$44
    sta $CDC3
    tii $B697,$D222,$0007
    pla
    tam #$40
    jsr $B9A8
    jsr $B970
M27_0B694:
    jmp $B827
    jsr $D5B1
    nop
    nop
    nop
    nop
M27_0B69E:
    jsr $BF50
    nop
    nop
    nop
    nop
    tii $B6EA,$5C46,$0003
    tii $B6ED,$5CB9,$0003
    tii $B6F0,$5BDF,$0003
    lda #$FF
    sta $27AD
    lda #$01
    sta $27AE
    tma #$40
    pha
    lda #$85
    tam #$40
    tii $D56B,$C19D,$0003
    tii $B6F3,$D222,$0007
    tii $B6FA,$C7F3,$0003
    stz $CDC3
    pla
    tam #$40
    inc $5027
    rts
    jsr $79D7
    jsr $79E9
    jsr $C10F
    tia $D22E,$0002,$00C0
    jsr $D3F1
    lda.b $33
    sta.w $0000
    phx
    tsx
    lda $2105,x
    cmp #$DC
    beq M27_0B745
    cmp #$47
    beq M27_0B768
    plx
    php
    sei
    lda $B9CD
    beq M27_0B73E
    phy
    phx
    lda #$01
    sta $B9D4
    st0 #$00
    st1 #$00
    st2 #$0E
    st0 #$02
    tia $B22E,$0002,$0100
    tia $B22E,$0002,$0100
    lda #$0E
    jsr $B98C
    jsr $B7A0
    plx
    ply
M27_0B73E:
    lda #$01
    sta $22D2
    plp
    rts
M27_0B745:
    plx
    jsr $548E
    tst #$FF,$B9D4
    beq M27_0B767
    php
    sei
    pha
    jsr $B7A0
    lda.b $F3
    and.b $24
    ora #$40
    st0 #$05
    sta.w $0002
    lda.b $33
    sta.w $0000
    pla
    plp
M27_0B767:
    rts
M27_0B768:
    plx
    php
    sei
    lda #$01
    sta $22D2
    lda $B9CE
    beq M27_0B79B
    tma #$40
    pha
    lda #$85
    tam #$40
    tii $B79D,$C19D,$0003
    lda $C108
    dea
    jsr $C187
    lda.b $F3
    and.b $24
    ora #$04
    jsr $C17B
    lda.b $33
    sta.w $0000
    pla
    tam #$40
M27_0B79B:
    plp
    rts
    jsr $D4B9
    st0 #$13
    st1 #$00
    st2 #$0E
    lda.b $33
    sta.w $0000
    rts
    lda $B9CD
    cmp $B9CE
    beq M27_0B7CE
    sta $B9CE
    cmp #$00
    beq M27_0B7BF
    ldy #$44
    bra M27_0B7C1
M27_0B7BF:
    ldy #$04
M27_0B7C1:
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $D4DE
    pla
    tam #$40
M27_0B7CE:
    rts
M27_0B7CF:
    ldx $B9CF
    cpx #$14
    bcs M27_0B81B
    lda $3EF3
    cmp $BC75,x
    bcc M27_0B7ED
    bne M27_0B7E8
    lda $3EF2
    cmp $BC61,x
    bcc M27_0B7ED
M27_0B7E8:
    inc $B9CF
    bra M27_0B7CF
M27_0B7ED:
    lda $3EF3
    cmp $BC4D,x
    bcc M27_0B81B
    bne M27_0B7FF
    lda $3EF2
    cmp $BC39,x
    bcc M27_0B81B
M27_0B7FF:
    txa
    ina
    cmp $B9CD
    beq M27_0B826
    cmp $B9D1
    bne M27_0B826
    sta $B9CD
    tii $BAAB,$BA23,$0088
    jsr $B7AC
    jmp $B970
M27_0B81B:
    lda $B9CD
    beq M27_0B826
    stz $B9CD
    jmp $B970
M27_0B826:
    rts
    ldx $B9CF
    txa
    ina
    cmp $B9CD
    bne M27_0B832
    inx
M27_0B832:
    cpx #$14
    bcs M27_0B894
    txa
    ina
    cmp $B9D1
    beq M27_0B894
    cmp $B9D0
    beq M27_0B864
    sta $B9D0
    lda $BCB1,x
    sta $B9D5
    lda $BCC5,x
    sta $B9D6
    lda $BCD9,x
    sta $B9D7
    stz $B9D2
    stz $BAAB
    tii $BAAB,$BAAC,$0087
M27_0B864:
    lda $3EF1
    cmp $BC9D,x
    bcc M27_0B894
    bne M27_0B876
    lda $3EF0
    cmp $BC89,x
    bcc M27_0B894
M27_0B876:
    lda $B9D2
    cmp $BCED,x
    bcs M27_0B88E
    phx
    jsr $B895
    plx
    inc $B9D2
    lda $B9D2
    cmp $BCED,x
    bcc M27_0B894
M27_0B88E:
    lda $B9D0
    sta $B9D1
M27_0B894:
    rts
    tii $20E8,$B9DF,$0004
    tma #$40
    pha
    lda $B9D7
    tam #$40
    lda $B9D5
    sta.b $E8
    lda $B9D6
    sta.b $E9
    cly
    jsr $B8E4
    tya
    clc
    adc $B9D5
    sta $B9D5
    bcc M27_0B8BF
    inc $B9D6
M27_0B8BF:
    pla
    tam #$40
    st0 #$00
    lda $B9DC
    sta.w $0002
    lda $B9DD
    sta.w $0003
    st0 #$02
    lda #$E3
    ldy #$B9
    jsr $BF00
    jsr $B934
    tii $B9DF,$20E8,$0004
    rts
    lda ($E8),y
    sta $B9DC
    iny
    lda ($E8),y
    sta $B9DD
    iny
    lda ($E8),y
    sta $B9D8
    iny
    lda ($E8),y
    sta $B9D9
    iny
    lda ($E8),y
    sta $B9DA
    iny
    lda ($E8),y
    sta $B9DB
    iny
    clx
M27_0B909:
    lda ($E8),y
    bmi M27_0B91F
    iny
    sta $B9DE
M27_0B911:
    lda ($E8),y
    iny
    sta $B9E3,x
    inx
    dec $B9DE
    bne M27_0B911
    bra M27_0B92F
M27_0B91F:
    iny
    and #$7F
    sta $B9DE
    cla
M27_0B926:
    sta $B9E3,x
    inx
    dec $B9DE
    bne M27_0B926
M27_0B92F:
    cpx #$40
    bcc M27_0B909
    rts
    lda $B9D2
    asl
    asl
    asl
    tax
    lda $B9DA
    sta $BAAB,x
    lda $B9DB
    sta $BAAC,x
    lda $B9D8
    sta $BAAD,x
    lda $B9D9
    sta $BAAE,x
    ldy #$05
M27_0B955:
    lsr $B9DD
    ror $B9DC
    dey
    bne M27_0B955
    lda $B9DC
    sta $BAAF,x
    lda $B9DD
    sta $BAB0,x
    lda #$8B
    sta $BAB1,x
    rts
    jsr $B975
    bra M27_0B97A
    clx
M27_0B976:
    dex
    bne M27_0B976
    rts
M27_0B97A:
    lda #$0C
    jsr $B98C
    lda #$0D
    jsr $B98C
    tst #$FF,$B9D4
    beq M27_0B9A7
    lda #$0E
    st0 #$00
    st1 #$00
    sta.w $0003
    st0 #$02
    ldx #$23
    ldy #$BA
    lda $B9CD
    bne M27_0B9A2
    ldx #$33
    ldy #$BB
M27_0B9A2:
    lda #$88
    jmp $BF2E
M27_0B9A7:
    rts
    lda #$B1
    sta $0402
    lda #$01
    sta $0403
    stz $0404
    stz $0405
    lda #$BF
    sta $0402
    lda #$01
    sta $0403
    lda #$FF
    sta $0404
    lda #$01
    sta $0405
    rts
T27_visibleCaption: .db 0
T27_latchedCaption: .db 0
T27_nextCaption: .db 0
T27_preparingCue: .db 0
T27_preparedCue: .db 0
T27_preparedTiles: .db 0
T27_captionSatReady: .db 0
T27_blankSatLease: .db 0
T27_dataPointer: .dw 0
T27_dataBank: .db 0
T27_tileX: .dw 0
T27_tileY: .dw 0
T27_tilePattern: .dw 0
T27_runLength: .db 0
T27_previousPointers: .dsb 4,0
T27_tilePlanes: .dsb 64,0
T27_captionSat: .dsb 17*8,0
T27_queuedSat: .dsb 17*8,0
T27_blankSat: .dsb 17*8,0
    tst #$FF,$5024
    beq M27_0BBD4
    tma #$20
    pha
    lda #$85
    tam #$20
    jsr $B63E
    pla
    tam #$20
    tst #$FF,$5027
    bne M27_0BBDA
M27_0BBD4:
    lda.b $33
    sta.w $0000
    rts
M27_0BBDA:
    pla
    pla
    jmp $51BC
    .db $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00
    jsr $79D7
    pha
    lda $5CB6
    cmp #$08
    beq M27_0BBFF
    sec
    sbc #$11
    sta $5CB6
M27_0BBFF:
    pla
    clc
    adc #$44
    rts
    lda $5CB6
    cmp #$08
    beq M27_0BC25
    asl
    asl
    asl
    sta.b $1E
    cpy.b $1E
    bne M27_0BC25
    jmp $3EB1
    asl $1FE6,x
    st0 #$00
    st1 #$00
    st2 #$80
    st0 #$02
    jmp $5C66
M27_0BC25:
    jsr $79E9
    jmp $5CBC
    tma #$20
    pha
    lda #$85
    tam #$20
    jsr $B702
    pla
    tam #$20
    rts
T27_ShowTimeLo:
    .db $0C, $17, $AA, $36, $89, $39, $AF, $4C, $B7, $6C, $3A, $A4, $7E, $E5, $36, $96
    .db $05, $7B, $AE, $19
T27_ShowTimeHi:
    .db $01, $02, $02, $03, $03, $04, $04, $05, $05, $06, $07, $07, $08, $08, $09, $09
    .db $0A, $0A, $0B, $0C
T27_HideTimeLo:
    .db $B4, $68, $10, $71, $26, $A4, $25, $82, $25, $F5, $78, $0E, $CF, $23, $94, $E5
    .db $50, $83, $EE, $76
T27_HideTimeHi:
    .db $01, $02, $03, $03, $04, $04, $05, $05, $06, $06, $07, $08, $08, $09, $09, $09
    .db $0A, $0B, $0B, $0C
T27_PrepareTimeLo:
    .db $E1, $EC, $7F, $0A, $5C, $0D, $82, $1E, $8A, $3E, $0B, $75, $4F, $B5, $06, $65
    .db $D5, $4A, $7B, $E7
T27_PrepareTimeHi:
    .db $00, $01, $02, $03, $03, $04, $04, $05, $05, $06, $07, $07, $08, $08, $09, $09
    .db $09, $0A, $0B, $0B
T27_CaptionPtrLo:
    .db $99, $C0, $5D, $A7, $A1, $05, $E5, $BB, $6C, $28, $16, $1A, $98, $60, $D9, $C6
    .db $D3, $00, $40, $C3
T27_CaptionPtrHi:
    .db $C3, $D4, $C6, $D8, $C8, $D1, $CA, $DB, $D2, $CF, $DA, $CD, $D3, $D9, $D5, $D7
    .db $D6, $C0, $DB, $DA
T27_CaptionBank:
    .dsb 20, $84
T27_CaptionCapacity:
    .db $0D, $05, $0B, $04, $0B, $07, $0A, $02, $06, $09, $03, $0A, $06, $04, $05, $04
    .db $05, $10, $03, $03
    .dsb 511, $00
M27_0BF00_sharedSubtitleTile:
    EmitSharedSubtitleOutput
    .dsb 13,$FF ; gap before the next entry
M27_0BF50:
    tma #$40
    pha
    lda #$83
    tam #$40
    jsr $C010
    pla
    tam #$40
    tii $B6FD,$51BC,$0005
    rts
.ends

; ===== Module 25 / sector 2050 =====

.bank 43 slot 0
.org $0000
.section "M25_000000_0014" force
M25_00000:
    .db $00
    phx
    phy
    tma #$20
    pha
    lda #$86
    tam #$20
    jsr $A000
    pla
    tam #$20
    ply
    plx
    cla
    rts
.ends

.bank 43 slot 0
.org $108E
.section "M25_00108E_0035" force
M25_0108E:
    jmp $79D0
    lda.w $0000
    sta.b $01
    lda.b $01
    and #$20
    bne M25_0109F
    jmp $51B3
M25_0109F:
    lda #$07
    sta.w $0000
    jsr $7947
    jmp $50B7
    .db $00
M25_010AB:
    lda #$08
    sta.w $0000
    tia $2433,$0002,$0002
    st0 #$05
    jsr $5BE9
    nop
    sta.w $0002
    jsr $5BD8
.ends

.bank 43 slot 0
.org $1BD2
.section "M25_001BD2_0023" force
M25_01BD2:
    jsr $7939
    jmp $5BF6
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $C143
    pla
    tam #$40
    lda $2066
    rts
    lda $5BF4
    bpl M25_01BF2
    lda.b $F3
    and.b $24
M25_01BF2:
    rts
    .db $00, $80
.ends

.bank 43 slot 0
.org $1C46
.section "M25_001C46_0004" force
M25_01C46:
    jsr $79AD
    nop
.ends

.bank 43 slot 0
.org $1C66
.section "M25_001C66_0006" force
M25_01C66:
    jsr $7955
    jmp $5C77
.ends

.bank 43 slot 0
.org $1CB9
.section "M25_001CB9_0004" force
M25_01CB9:
    jsr $79BF
    nop
.ends

.bank 44 slot 0
.org $14A9
.section "M25_0034A9_0006" force
M25_034A9:
    .db $04, $0C, $02, $0F, $0D, $EF
.ends

.bank 44 slot 0
.org $191E
.section "M25_00391E_01A5" force
M25_0391E:
    lda #$00
    jmp $7923
M25_03923_CaptionBankBridge:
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
    jsr $C030
    pla
    tam #$40
    rts
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $C072
    pla
    tam #$40
    rts
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $C0CF
    pla
    tam #$40
    rts
    lda.b $D2
    sta $2444
    lda.b $D3
    sta $2445
    stz $647D
    lda #$ED
    sta.b $D6
    lda #$79
    sta.b $D7
    stz $2AD8
    stz $7A2F
    jmp $6383
    php
    sei
    sta $22D2
    tii $799E,$79E1,$0003
    plp
    rts
    bit #$20
    beq M25_0399D
    stz $22D2
    tii $79A1,$79E1,$0003
M25_0399D:
    rts
    jsr $798F
    stz $22D2
    sta.w $0003
    rts
    lda #$03
    jmp $7923
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $C0A0
    pla
    tam #$40
    st0 #$00
    lda.b $1E
    rts
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $C0C7
    pla
    tam #$40
    st0 #$13
    cla
    rts
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $C1AC
    pla
    tam #$40
    lda.b $01
    beq M25_039E7
    stz $22D2
    jmp $5096
M25_039E7:
    jmp $51BC
    st0 #$00
    rts
    ldx #$01
    stx $2272
    ldx $2AD8
    beq M25_03A28
    pha
    sei
    lda $7A2F
    bne M25_03A11
    st0 #$00
    lda $2444
    sta.w $0002
    lda $2445
    sta.w $0003
    st0 #$02
    inc $7A2F
M25_03A11:
    lda $647D
    sta.w $0002
    pla
    sta.w $0003
    cli
    inc $2444
    bne M25_03A24
    inc $2445
M25_03A24:
    stz $2AD8
    rts
M25_03A28:
    sta $647D
    dec $2AD8
    rts
    .db $00, $00, $60, $00
    sei
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $DE8B
    tay
    pla
    tam #$40
    tya
    ldy #$00
    cli
    rts
    lda #$01
    bra M25_03A4D
    lda #$02
M25_03A4D:
    php
    sei
    phx
    tax
    tma #$40
    pha
    lda #$85
    tam #$40
    txa
    cmp #$02
    beq M25_03A62
    sta $C92A
    bra M25_03A65
M25_03A62:
    jsr $C935
M25_03A65:
    pla
    tam #$40
    plx
    plp
    lda #$C0
    tsb.b $F3
    rts
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $C791
    pla
    tam #$40
    cli
    rts
    .db $00
    rts
    lda #$06
    jmp $7923
    php
    sei
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $C543
    pla
    tam #$40
    plp
    jmp $72BE
    sei
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $C4C0
    pla
    tam #$40
    stz.b $D4
    stz.b $D5
    sec
    cla
    cli
    rts
    php
    sei
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $C4EE
    pla
    tam #$40
    plp
    lda #$80
    sta.b $34
    rts
.ends

.bank 44 slot 0
.org $1C1F
.section "M25_003C1F_0004" force
M25_03C1F:
    jsr $4001
    nop
.ends

.bank 44 slot 0
.org $1CF4
.section "M25_003CF4_001B" force
M25_03CF4:
    jsr $3F3D
M25_03CF7:
    jsr $3ECF
    and #$80
    beq M25_03CF7
    stz $204B
    lda #$01
    sta $22D2
M25_03D06:
    lda $22D2
    bne M25_03D06
    lda #$C0
    trb.b $F3
.ends

.bank 44 slot 0
.org $1D96
.section "M25_003D96_001C" force
M25_03D96:
    jsr $3ECF
    and #$80
    beq M25_03D96
    stz $204B
    lda #$01
    sta $22D2
M25_03DA5:
    lda $22D2
    bne M25_03DA5
    lda #$C0
    trb.b $F3
    jsr $7AAE
    nop
.ends

.bank 44 slot 0
.org $1E3F
.section "M25_003E3F_0003" force
M25_03E3F:
    jsr $7963
.ends

.bank 44 slot 0
.org $1E5B
.section "M25_003E5B_0003" force
M25_03E5B:
    jsr $7963
.ends

.bank 44 slot 0
.org $1E89
.section "M25_003E89_003A" force
M25_03E89:
    jsr $7A33
    lda #$01
    sta $204B
    lda #$70
    sta.b $96
    lda #$20
    sta.b $97
    jsr $6225
    stz $5D53
M25_03E9F:
    jsr $3ECF
    and #$80
    beq M25_03E9F
    stz $204B
    lda #$01
    sta $22D2
M25_03EAE:
    lda $22D2
    bne M25_03EAE
    lda #$C0
    trb.b $F3
    cla
    sta.b $38
    sta.b $34
    sta.b $56
    sta.b $57
    jsr $7A85
.ends

.bank 44 slot 0
.org $1F28
.section "M25_003F28_0003" force
M25_03F28:
    jsr $7963
.ends

.bank 44 slot 0
.org $1F44
.section "M25_003F44_0003" force
M25_03F44:
    jsr $7963
.ends

.bank 44 slot 0
.org $1F72
.section "M25_003F72_001F" force
M25_03F72:
    jsr $7A33
M25_03F75:
    jsr $3ECF
    and #$80
    beq M25_03F75
    stz $204B
    lda #$01
    sta $22D2
M25_03F84:
    lda $22D2
    bne M25_03F84
    lda #$C0
    trb.b $F3
    jsr $7AAE
    nop
.ends

.bank 44 slot 0
.org $1FCB
.section "M25_003FCB_0003" force
M25_03FCB:
    jsr $7963
.ends

.bank 44 slot 0
.org $1FE7
.section "M25_003FE7_0003" force
M25_03FE7:
    jsr $7963
.ends

.bank 45 slot 0
.org $0001
.section "M25_004001_001B" force
M25_04001:
    jsr $7A6F
M25_04004:
    jsr $3ECF
    and #$80
    beq M25_04004
    stz $204B
    lda #$01
    jsr $7981
M25_04013:
    lda $22D2
    bne M25_04013
    lda #$C0
    trb.b $F3
.ends

.bank 45 slot 0
.org $00B5
.section "M25_0040B5_001F" force
M25_040B5:
    jsr $3ECF
    and #$80
    beq M25_040B5
    stz $204B
    lda #$C0
    tsb.b $F3
    stz $2992
    lda #$01
    jsr $7981
M25_040CB:
    lda $22D2
    bne M25_040CB
    lda #$C0
    trb.b $F3
.ends

.bank 45 slot 0
.org $0118
.section "M25_004118_0016" force
M25_04118:
    jsr $7981
M25_0411B:
    lda $22D2
    bne M25_0411B
    lda #$01
    jsr $7981
M25_04125:
    lda $22D2
    bne M25_04125
    jsr $7A47
    nop
.ends

.bank 45 slot 0
.org $0147
.section "M25_004147_0003" force
M25_04147:
    jsr $7963
.ends

.bank 45 slot 0
.org $0163
.section "M25_004163_0003" force
M25_04163:
    jsr $7963
.ends

.bank 45 slot 0
.org $0194
.section "M25_004194_001B" force
M25_04194:
    jsr $7A6F
    ldy #$07
    ldx #$1D
    jsr $523F
    stz $2992
    lda #$01
    jsr $7981
M25_041A6:
    lda $22D2
    bne M25_041A6
    lda #$C0
    trb.b $F3
.ends

.bank 45 slot 0
.org $01CB
.section "M25_0041CB_001A" force
M25_041CB:
    cmp ($22)
M25_041CD:
    lda $22D2
    bne M25_041CD
    lda #$01
    sta $204B
    lda #$01
    jsr $7981
M25_041DC:
    lda $22D2
    bne M25_041DC
    jsr $7A47
    nop
.ends

.bank 45 slot 0
.org $0267
.section "M25_004267_0003" force
M25_04267:
    jsr $7A6F
.ends

.bank 45 slot 0
.org $0298
.section "M25_004298_0006" force
M25_04298:
    jsr $7A6F
    jsr $3ECF
.ends

.bank 45 slot 0
.org $030B
.section "M25_00430B_0003" force
M25_0430B:
    jsr $7963
.ends

.bank 45 slot 0
.org $0327
.section "M25_004327_0003" force
M25_04327:
    jsr $7963
.ends

.bank 45 slot 0
.org $0355
.section "M25_004355_000A" force
M25_04355:
    jsr $7A33
    jsr $7A6F
    jsr $523F
    nop
.ends

.bank 45 slot 0
.org $03AA
.section "M25_0043AA_0003" force
M25_043AA:
    jsr $7A85
.ends

.bank 45 slot 0
.org $03DA
.section "M25_0043DA_0004" force
M25_043DA:
    jsr $7A4B
    nop
.ends

.bank 45 slot 0
.org $0444
.section "M25_004444_001B" force
M25_04444:
    jsr $7A6F
M25_04447:
    jsr $3ECF
    and #$80
    beq M25_04447
    stz $204B
    lda #$01
    jsr $7981
M25_04456:
    lda $22D2
    bne M25_04456
    lda #$C0
    trb.b $F3
.ends

.bank 45 slot 0
.org $0490
.section "M25_004490_0003" force
M25_04490:
    jsr $7A85
.ends

.bank 45 slot 0
.org $04D8
.section "M25_0044D8_0004" force
M25_044D8:
    jsr $7A4B
    nop
.ends

.bank 45 slot 0
.org $055E
.section "M25_00455E_0027" force
M25_0455E:
    jsr $7A6F
M25_04561:
    jsr $3ECF
    and #$80
    beq M25_04561
    stz $204B
    lda #$01
    sta $22D2
M25_04570:
    lda $22D2
    bne M25_04570
    lda #$C0
    trb.b $F3
    jsr $791E
    lda #$80
    sta.b $34
    stz.b $38
    jsr $7A85
.ends

.bank 45 slot 0
.org $05B2
.section "M25_0045B2_0007" force
M25_045B2:
    jsr $7A4B
    nop
    jsr $3ECF
.ends

.bank 45 slot 0
.org $05D0
.section "M25_0045D0_0003" force
M25_045D0:
    jsr $7A85
.ends

.bank 45 slot 0
.org $0609
.section "M25_004609_0026" force
M25_04609:
    jsr $7A47
    nop
M25_0460D:
    jsr $3ECF
    and #$80
    beq M25_0460D
    stz $204B
    lda #$01
    jsr $7981
M25_0461C:
    lda $22D2
    bne M25_0461C
    lda #$C0
    trb.b $F3
    inc $7A32
    lda #$80
    sta.b $38
    jsr $7A85
.ends

.bank 45 slot 0
.org $0694
.section "M25_004694_0024" force
M25_04694:
    jsr $3ECF
    and #$80
    beq M25_04694
    stz $204B
    lda #$01
    sta $22D2
M25_046A3:
    lda $22D2
    bne M25_046A3
    lda #$C0
    trb.b $F3
    jsr $791E
    lda #$80
    sta.b $34
    stz.b $38
    jsr $7A85
.ends

.bank 45 slot 0
.org $0733
.section "M25_004733_0047" force
M25_04733:
    jsr $7A6F
M25_04736:
    jsr $3ECF
    and #$80
    beq M25_04736
    stz $204B
    lda #$01
    jsr $7981
M25_04745:
    lda $22D2
    bne M25_04745
    lda #$C0
    trb.b $F3
    lda #$80
    sta.b $38
    jsr $7A85
    lda #$C0
    sta.b $04
    lda #$C3
    sta.b $05
    lda #$4B
    sta.b $06
    lda #$24
    sta.b $07
    jsr $548E
    jsr $7C05
    nop
    nop
M25_0476D:
    lda $22D2
    bne M25_0476D
    lda #$C0
    tsb.b $F3
    ldy #$01
    ldx #$1D
.ends

.bank 45 slot 0
.org $0796
.section "M25_004796_0003" force
M25_04796:
    jsr $7963
.ends

.bank 45 slot 0
.org $0839
.section "M25_004839_0003" force
M25_04839:
    jsr $7A33
.ends

.bank 45 slot 0
.org $0862
.section "M25_004862_002D" force
M25_04862:
    jsr $7A33
    lda #$A8
    sta.b $96
    lda #$29
    sta.b $97
    jsr $6225
    ldy #$02
    ldx #$1E
    jsr $523B
    lda #$01
    jsr $7981
M25_0487C:
    lda $22D2
    bne M25_0487C
    lda #$C0
    trb.b $F3
    sei
    lda #$80
    sta.b $56
    stz.b $57
    jsr $7A85
.ends

.bank 45 slot 0
.org $0985
.section "M25_004985_0003" force
M25_04985:
    jsr $7A6F
.ends

.bank 45 slot 0
.org $099D
.section "M25_00499D_002B" force
M25_0499D:
    lda #$01
    jsr $7981
M25_049A2:
    lda $22D2
    bne M25_049A2
    lda #$C0
    trb.b $F3
    jsr $79A8
    lda #$01
    sta.b $39
    cla
    sta.b $38
    sta.b $34
    sta.b $56
    sta.b $57
    lda #$01
    jsr $7981
M25_049C0:
    lda $22D2
    bne M25_049C0
    jsr $7A85
.ends

.bank 45 slot 0
.org $0A5F
.section "M25_004A5F_001B" force
M25_04A5F:
    jsr $7A6F
M25_04A62:
    jsr $3ECF
    and #$80
    beq M25_04A62
    stz $204B
    lda #$01
    jsr $7981
M25_04A71:
    lda $22D2
    bne M25_04A71
    lda #$C0
    trb.b $F3
.ends

.bank 45 slot 0
.org $0B38
.section "M25_004B38_0018" force
M25_04B38:
    jsr $3ECF
    and #$80
    beq M25_04B38
    stz $204B
    lda #$01
    jsr $7981
M25_04B47:
    lda $22D2
    bne M25_04B47
    lda #$C0
    trb.b $F3
.ends

.bank 45 slot 0
.org $0B87
.section "M25_004B87_0003" force
M25_04B87:
    jsr $7A33
.ends

.bank 45 slot 0
.org $0BB0
.section "M25_004BB0_0003" force
M25_04BB0:
    jsr $7A33
.ends

.bank 45 slot 0
.org $0C2A
.section "M25_004C2A_0004" force
M25_04C2A:
    jsr $7BCA
    nop
.ends

.bank 45 slot 0
.org $0C53
.section "M25_004C53_0003" force
M25_04C53:
    jmp $5028
.ends

.bank 45 slot 0
.org $0C92
.section "M25_004C92_0003" force
M25_04C92:
    jsr $7A98
.ends

.bank 46 slot 0
.org $05B5
.section "M25_0065B5_0001" force
M25_065B5:
    .db $3B
.ends

.bank 47 slot 0
.org $0000
.section "M25_008000_2000" force
M25_08000:
T25_StartEpochLow:
    .db $7E, $52, $A1, $DE, $93, $EA, $C1, $93, $02, $AF, $21, $68, $E1, $6E, $D8, $74
    .db $AC, $36, $D3, $90, $F2, $4D, $CF, $7E, $EB, $E6, $2D, $18, $92, $DB, $26, $D5
    .db $37, $74, $49, $0F, $74, $D5, $B0, $48, $06, $60, $E8, $36, $AE, $8F, $0D, $CA
    .db $9A, $20, $F7, $05, $76, $5B, $46, $93, $18, $C8, $F0, $1F, $A6, $B1, $FA, $88
    .db $5C, $1C, $E7
    .db $FF
T25_StartEpochHigh:
    .db $01, $02, $02, $02, $03, $03, $04, $05, $06, $06, $07, $07, $07, $08, $08, $09
    .db $09, $0A, $0A, $0B, $0B, $0C, $0C, $0D, $0D, $0E, $0F, $10, $10, $11, $12, $12
    .db $14, $14, $15, $16, $16, $16, $17, $18, $19, $19, $19, $1A, $1A, $1B, $1C, $1C
    .db $1D, $1E, $1E, $20, $20, $21, $22, $22, $23, $23, $24, $29, $29, $2A, $2A, $2B
    .db $2C, $2D, $2D
    .db $FF
T25_EndEpochLow:
    .db $E8, $84, $D3, $7D, $D0, $40, $5B, $B3, $60, $EF, $51, $BB, $2E, $A9, $40, $96
    .db $0C, $AE, $32, $DE, $2E, $BA, $3A, $DA, $B3, $10, $A9, $75, $47, $17, $AB, $CE
    .db $63, $2B, $DB, $5E, $BC, $92, $26, $E5, $46, $A9, $25, $A0, $78, $EA, $C3, $25
    .db $11, $E7, $B7, $4F, $38, $1C, $7F, $EB, $8D, $9F, $25, $87, $66, $ED, $7A, $16
    .db $EE, $A4, $72
    .db $FF
T25_EndEpochHigh:
    .db $01, $02, $02, $03, $03, $04, $05, $05, $06, $06, $07, $07, $08, $08, $09, $09
    .db $0A, $0A, $0B, $0B, $0C, $0C, $0D, $0D, $0E, $0F, $0F, $10, $11, $12, $12, $13
    .db $14, $15, $15, $16, $16, $17, $18, $18, $19, $19, $1A, $1A, $1B, $1B, $1C, $1D
    .db $1E, $1E, $1F, $20, $21, $22, $22, $22, $23, $24, $25, $29, $2A, $2A, $2B, $2C
    .db $2C, $2D, $2E
    .db $FF
T25_PrepareLow:
    .db $6E, $77, $DA, $27, $09, $77, $84, $8C, $17, $F0, $7F, $D8, $6F, $20, $A5, $68
    .db $AE, $5B, $21, $0D, $89, $FB, $9E, $78, $02, $3C, $95, $BB, $55, $F1, $50, $2A
    .db $E7, $33, $3E, $37, $B5, $2E, $41, $FF, $ED, $5F, $09, $6B, $02, $1B, $B9, $A7
    .db $AA, $53, $60, $B3, $41, $60, $86, $E7, $8D, $6A, $DD, $1C, $C5, $14, $6F, $21
    .db $2C, $1C, $1A
    .db $FF
T25_PrepareHigh:
    .db $01, $02, $02, $03, $04, $04, $05, $06, $07, $07, $08, $08, $09, $0A, $0A, $0B
    .db $0B, $0C, $0D, $0E, $0E, $0E, $0F, $10, $11, $12, $12, $13, $14, $15, $16, $17
    .db $18, $19, $1A, $1B, $1B, $1C, $1D, $1D, $1E, $1F, $20, $20, $21, $22, $22, $23
    .db $24, $25, $26, $27, $28, $29, $2A, $2A, $2B, $2C, $2D, $33, $33, $35, $35, $36
    .db $37, $38, $39
    .db $FF
; Track 25 resolves pointers relative to CPU $C000 in the bank at module offset $8000.
T25_CaptionPtrLo:
    .db $A8, $C7, $CE, $D7, $F9, $0C, $19, $3F, $46, $5A, $6A, $73, $8C, $9B, $AA, $C0
    .db $CA, $E7, $06, $1C, $36, $48, $5F, $78, $92, $C7, $D1, $E8, $02, $2E, $36, $52
    .db $8B, $95, $B8, $D5, $E1, $F0, $0E, $29, $48, $5B, $68, $76, $8A, $B3, $CB, $E7
    .db $00, $19, $46, $64, $70, $92, $AB, $BA, $CE, $E7, $11, $1A, $38, $62, $70, $8F
    .db $AE, $C9, $DA, $00
T25_CaptionPtrHi:
    .db $C2, $C2, $C2, $C2, $C2, $C3, $C3, $C3, $C3, $C3, $C3, $C3, $C3, $C3, $C3, $C3
    .db $C3, $C3, $C4, $C4, $C4, $C4, $C4, $C4, $C4, $C4, $C4, $C4, $C5, $C5, $C5, $C5
    .db $C5, $C5, $C5, $C5, $C5, $C5, $C6, $C6, $C6, $C6, $C6, $C6, $C6, $C6, $C6, $C6
    .db $C7, $C7, $C7, $C7, $C7, $C7, $C7, $C7, $C7, $C7, $C8, $C8, $C8, $C8, $C8, $C8
    .db $C8, $C8, $C8, $00, $E7, $FD, $01, $07, $1F, $2D, $35, $4F, $53, $61, $6D, $73
    .db $83, $8D, $97, $A7, $AD, $C1, $D7, $E7, $F9, $05, $17, $29, $3B, $5F, $65, $75
    .db $87, $A5, $A9, $BD, $E7, $ED, $05, $19, $21, $2B, $3F, $51, $67, $75, $7D, $85
    .db $93, $AF, $BF, $D3, $E5, $F5, $15, $2B, $33, $4B, $5D, $67, $75, $87, $A5, $AB
    .db $BF, $DD, $E5, $FB, $11, $25, $33, $00, $C8, $C8
    .dsb 19, $C9
    .db $CA, $CA, $CA, $CA, $CA, $CA, $CA, $CA, $CA, $CA, $CA, $CA, $CA
    .dsb 16, $CB
    .db $CC, $CC, $CC, $CC, $CC, $CC, $CC, $CC, $CC, $CC, $CC, $CC, $CC, $CC, $CD, $CD
    .db $CD, $00
T25_Cue01_Text:
    .db 1, 11
    .dsb 29,0
T25_Cue02_Text:
    .db 1, 2
    .dsb 5,0
T25_Cue03_Text:
    .db 1, 3
    .dsb 7,0
T25_Cue04_Text:
    .db 1, 12
    .dsb 32,0
T25_Cue05_Text:
    .db 1, 7
    .dsb 17,0
T25_Cue06_Text:
    .db 1, 4
    .dsb 11,0
T25_Cue07_Text:
    .db 2, 6, 7
    .dsb 35,0
T25_Cue08_Text:
    .db 1, 2
    .dsb 5,0
T25_Cue09_Text:
    .db 1, 7
    .dsb 18,0
T25_Cue10_Text:
    .db 1, 6
    .dsb 14,0
T25_Cue11_Text:
    .db 1, 3
    .dsb 7,0
T25_Cue12_Text:
    .db 1, 8
    .dsb 23,0
T25_Cue13_Text:
    .db 1, 5
    .dsb 13,0
T25_Cue14_Text:
    .db 1, 5
    .dsb 13,0
T25_Cue15_Text:
    .db 1, 8
    .dsb 20,0
T25_Cue16_Text:
    .db 1, 3
    .dsb 8,0
T25_Cue17_Text:
    .db 1, 10
    .dsb 27,0
T25_Cue18_Text:
    .db 1, 11
    .dsb 29,0
T25_Cue19_Text:
    .db 1, 8
    .dsb 20,0
T25_Cue20_Text:
    .db 1, 9
    .dsb 24,0
T25_Cue21_Text:
    .db 1, 6
    .dsb 16,0
T25_Cue22_Text:
    .db 1, 9
    .dsb 21,0
T25_Cue23_Text:
    .db 1, 9
    .dsb 23,0
T25_Cue24_Text:
    .db 1, 9
    .dsb 24,0
T25_Cue25_Text:
    .db 2, 8, 10
    .dsb 50,0
T25_Cue26_Text:
    .db 1, 3
    .dsb 8,0
T25_Cue27_Text:
    .db 1, 8
    .dsb 21,0
T25_Cue28_Text:
    .db 1, 9
    .dsb 24,0
T25_Cue29_Text:
    .db 2, 7, 8
    .dsb 41,0
T25_Cue30_Text:
    .db 1, 2
    .dsb 6,0
T25_Cue31_Text:
    .db 1, 10
    .dsb 26,0
T25_Cue32_Text:
    .db 2, 9, 12
    .dsb 54,0
T25_Cue33_Text:
    .db 1, 3
    .dsb 8,0
T25_Cue34_Text:
    .db 1, 12
    .dsb 33,0
T25_Cue35_Text:
    .db 1, 10
    .dsb 27,0
T25_Cue36_Text:
    .db 1, 4
    .dsb 10,0
T25_Cue37_Text:
    .db 1, 5
    .dsb 13,0
T25_Cue38_Text:
    .db 1, 10
    .dsb 28,0
T25_Cue39_Text:
    .db 1, 9
    .dsb 25,0
T25_Cue40_Text:
    .db 1, 11
    .dsb 29,0
T25_Cue41_Text:
    .db 1, 7
    .dsb 17,0
T25_Cue42_Text:
    .db 1, 4
    .dsb 11,0
T25_Cue43_Text:
    .db 1, 4
    .dsb 12,0
T25_Cue44_Text:
    .db 1, 7
    .dsb 18,0
T25_Cue45_Text:
    .db 2, 7, 7
    .dsb 38,0
T25_Cue46_Text:
    .db 1, 8
    .dsb 22,0
T25_Cue47_Text:
    .db 1, 10
    .dsb 26,0
T25_Cue48_Text:
    .db 1, 9
    .dsb 23,0
T25_Cue49_Text:
    .db 1, 8
    .dsb 23,0
T25_Cue50_Text:
    .db 2, 9, 7
    .dsb 42,0
T25_Cue51_Text:
    .db 1, 11
    .dsb 28,0
T25_Cue52_Text:
    .db 1, 4
    .dsb 10,0
T25_Cue53_Text:
    .db 1, 12
    .dsb 32,0
T25_Cue54_Text:
    .db 1, 9
    .dsb 23,0
T25_Cue55_Text:
    .db 1, 5
    .dsb 13,0
T25_Cue56_Text:
    .db 1, 7
    .dsb 18,0
T25_Cue57_Text:
    .db 1, 9
    .dsb 23,0
T25_Cue58_Text:
    .db 2, 6, 9
    .dsb 39,0
T25_Cue59_Text:
    .db 1, 3
    .dsb 7,0
T25_Cue60_Text:
    .db 1, 10
    .dsb 28,0
T25_Cue61_Text:
    .db 1, 15
    .dsb 40,0
T25_Cue62_Text:
    .db 1, 4
    .dsb 12,0
T25_Cue63_Text:
    .db 1, 11
    .dsb 29,0
T25_Cue64_Text:
    .db 1, 11
    .dsb 29,0
T25_Cue65_Text:
    .db 1, 10
    .dsb 25,0
T25_Cue66_Text:
    .db 1, 7
    .dsb 15,0
T25_Cue67_Text:
    .db 1, 4
    .dsb 11,0
T25_PatternWordTable:
    .dw $0800, $0840, $0880, $08C0, $0900, $0940, $0980, $09C0
    .dw $0F00, $0F40, $0F80, $0800, $0840, $0800, $0840, $0880
    .dw $0800, $0840, $0880, $08C0, $0900, $0940, $0980, $09C0
    .dw $0F00, $0F40, $0F80, $7D80, $0800, $0840, $0880, $08C0
    .dw $0900, $0940, $0980, $0800, $0840, $0880, $08C0, $0800
    .dw $0840, $0880, $08C0, $0900, $0940, $0980, $09C0, $0F00
    .dw $0F40, $0F80, $7D80, $7DC0, $0800, $0840, $0800, $0840
    .dw $0880, $08C0, $0900, $0940, $0980, $0800, $0840, $0880
    .dw $08C0, $0900, $0940, $0800, $0840, $0880, $0800, $0840
    .dw $0880, $08C0, $0900, $0940, $0980, $09C0, $0800, $0840
    .dw $0880, $08C0, $0900, $0800, $0840, $0880, $08C0, $0900
    .dw $0800, $0840, $0880, $08C0, $0900, $0940, $0980, $09C0
    .dw $0800, $0840, $0880, $0800, $0840, $0880, $08C0, $0900
    .dw $0940, $0980, $09C0, $0F00, $0F40, $0800, $0840, $0880
    .dw $08C0, $0900, $0940, $0980, $09C0, $0F00, $0F40, $0F80
    .dw $0800, $0840, $0880, $08C0, $0900, $0940, $0980, $09C0
    .dw $0800, $0840, $0880, $08C0, $0900, $0940, $0980, $09C0
    .dw $0F00, $0800, $0840, $0880, $08C0, $0900, $0940, $0800
    .dw $0840, $0880, $08C0, $0900, $0940, $0980, $09C0, $0F00
    .dw $0800, $0840, $0880, $08C0, $0900, $0940, $0980, $09C0
    .dw $0F00, $0800, $0840, $0880, $08C0, $0900, $0940, $0980
    .dw $09C0, $0F00, $0800, $0840, $0880, $08C0, $0900, $0940
    .dw $0980, $09C0, $0F00, $0F40, $0F80, $7D80, $7DC0, $7E00
    .dw $7E40, $7E80, $7EC0, $7F00, $0800, $0840, $0880, $0800
    .dw $0840, $0880, $08C0, $0900, $0940, $0980, $09C0, $0800
    .dw $0840, $0880, $08C0, $0900, $0940, $0980, $09C0, $0F00
    .dw $0800, $0840, $0880, $08C0, $0900, $0940, $0980, $09C0
    .dw $0F00, $0F40, $0F80, $7D80, $7DC0, $7E00, $7E40, $0800
    .dw $0840, $0800, $0840, $0880, $08C0, $0900, $0940, $0980
    .dw $09C0, $0F00, $0F40, $0800, $0840, $0880, $08C0, $0900
    .dw $0940, $0980, $09C0, $0F00, $0F40, $0F80, $7D80, $7DC0
    .dw $7E00, $7E40, $7E80, $7EC0, $7F00, $7F40, $7F80, $7FC0
    .dw $0800, $0840, $0880, $0800, $0840, $0880, $08C0, $0900
    .dw $0940, $0980, $09C0, $0F00, $0F40, $0F80, $7D80, $0800
    .dw $0840, $0880, $08C0, $0900, $0940, $0980, $09C0, $0F00
    .dw $0F40, $0800, $0840, $0880, $08C0, $0800, $0840, $0880
    .dw $08C0, $0900, $0800, $0840, $0880, $08C0, $0900, $0940
    .dw $0980, $09C0, $0F00, $0F40, $0800, $0840, $0880, $08C0
    .dw $0900, $0940, $0980, $09C0, $0F00, $0800, $0840, $0880
    .dw $08C0, $0900, $0940, $0980, $09C0, $0F00, $0F40, $0F80
    .dw $0800, $0840, $0880, $08C0, $0900, $0940, $0980, $0800
    .dw $0840, $0880, $08C0, $0800, $0840, $0880, $08C0, $0800
    .dw $0840, $0880, $08C0, $0900, $0940, $0980, $0800, $0840
    .dw $0880, $08C0, $0900, $0940, $0980, $09C0, $0F00, $0F40
    .dw $0F80, $7D80, $7DC0, $7E00, $0800, $0840, $0880, $08C0
    .dw $0900, $0940, $0980, $09C0, $0800, $0840, $0880, $08C0
    .dw $0900, $0940, $0980, $09C0, $0F00, $0F40, $0800, $0840
    .dw $0880, $08C0, $0900, $0940, $0980, $09C0, $0F00, $0800
    .dw $0840, $0880, $08C0, $0900, $0940, $0980, $09C0, $0800
    .dw $0840, $0880, $08C0, $0900, $0940, $0980, $09C0, $0F00
    .dw $0F40, $0F80, $7D80, $7DC0, $7E00, $7E40, $7E80, $0800
    .dw $0840, $0880, $08C0, $0900, $0940, $0980, $09C0, $0F00
    .dw $0F40, $0F80, $0800, $0840, $0880, $08C0, $0800, $0840
    .dw $0880, $08C0, $0900, $0940, $0980, $09C0, $0F00, $0F40
    .dw $0F80, $7D80, $0800, $0840, $0880, $08C0, $0900, $0940
    .dw $0980, $09C0, $0F00, $0800, $0840, $0880, $08C0, $0900
    .dw $0800, $0840, $0880, $08C0, $0900, $0940, $0980, $0800
    .dw $0840, $0880, $08C0, $0900, $0940, $0980, $09C0, $0F00
    .dw $0800, $0840, $0880, $08C0, $0900, $0940, $0980, $09C0
    .dw $0F00, $0F40, $0F80, $6E00, $6E40, $6E80, $6EC0, $0800
    .dw $0840, $0880, $0800, $0840, $0880, $08C0, $0900, $0940
    .dw $0980, $09C0, $0F00, $0F40, $0800, $0840, $0880, $08C0
    .dw $0900, $0940, $0980, $09C0, $0F00, $0F40, $0F80, $7D80
    .dw $7DC0, $7E00, $7E40, $0800, $0840, $0880, $08C0, $0800
    .dw $0840, $0880, $08C0, $0900, $0940, $0980, $09C0, $0F00
    .dw $0F40, $0F80, $0800, $0840, $0880, $08C0, $0900, $0940
    .dw $0980, $09C0, $0F00, $0F40, $0F80, $0800, $0840, $0880
    .dw $08C0, $0900, $0940, $0980, $09C0, $0F00, $0F40, $0800
    .dw $0840, $0880, $08C0, $0900, $0940, $0980, $0800, $0840
    .dw $0880, $08C0
T25_BuiltinLo: .dsb 16,0
T25_BuiltinHi: .dsb 16,0
; indexed_captions orders Hangul first, then the other characters. Regenerate text indices with the atlas.
T25_GlyphAtlas: ; generated by indexed_captions
    .dsb 194*24,0
    .dsb 5,$FF
    jsr $AA32
    cmp #$C0
    bcc M25_09FA2
    sta.b $EB
    jsr $AA32
    sta.b $EA
    lda #$0C
    bra M25_09FB5
M25_09FA2:
    tax
    lda $CD3B,x
    sta.b $EA
    lda $CD4B,x
    sta.b $EB
    lda #$0D
    cpx #$00
    bne M25_09FB5
    lda #$06
M25_09FB5:
    sta $DFE6
    ldx $B315
    lda $DFE7,x
    sta $BF52
    sta $BF9D
    rts
    lda $B315
    clc
    adc $DFE6
    tax
    and #$07
    sta $B315
    txa
    lsr
    lsr
    lsr
    clc
    adc $B314
    sta $B314
    dec $B311
    bne M25_09FE5
    jmp $A856
M25_09FE5:
    rts
    .db $00, $31, $2A, $23, $1C, $15, $0E, $07, $00, $FF, $FF, $FF, $FF, $FF, $FF, $FF
    .db $FF, $FF, $FF, $FF, $FF, $FF, $FF, $FF, $FF, $FF
.ends

.bank 48 slot 0
.org $0000
.section "M25_00A000_0CE3" force
M25_0A000_CaptionDispatch:
    pha
    tsx
    lda $2108,x
    cmp #$85
    bne M25_0A013
    lda $2107,x
    cmp #$7B
    bne M25_0A013
    jmp $CB37
M25_0A013:
    pla
    tax
    lda $C32E,x
    sta $C13A
    lda $C32F,x
    sta $C13B
    lda $C330,x
    sta $C13C
    jsr $C059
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
    sta $C13A
    lda $2AD3
    sec
    sbc #$0F
    sta $C13B
    clc
    adc $2AD4
    ina
    sta $C13C
    lda $2AD4
    cmp #$EF
    bcc M25_0A059
    lda #$F0
    sta $C13C
M25_0A059:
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
    jsr $C6FA
    bcs M25_0A09F
    st0 #$07
    sec
    lda $2431
    sbc $C13A
    sta.w $0002
    lda $2432
    sbc #$00
    sta.w $0003
    st0 #$08
    sec
    lda $2433
    sbc $C13B
    sta.w $0002
    lda $2434
    sbc #$00
    sta.w $0003
M25_0A09F:
    rts
    tii $2052,$C13D,$0004
    sec
    lda.b $52
    sbc $C13A
    sta.b $52
    lda.b $53
    sbc #$00
    sta.b $53
    sec
    lda.b $54
    sbc $C13A
    sta.b $54
    lda.b $55
    sbc #$00
    sta.b $55
    jsr $C951
    rts
    tii $C13D,$2052,$0004
    rts
    lda $C926
    sec
    sbc #$02
    cmp #$02
    bcs M25_0A107
    lda.b $1F
    cmp #$02
    bne M25_0A104
    cpy #$28
    bcs M25_0A104
    cpy #$20
    bne M25_0A107
    phy
    lda ($14),y
    iny
    ora ($14),y
    iny
    ora ($14),y
    iny
    ora ($14),y
    iny
    ora ($14),y
    iny
    ora ($14),y
    iny
    ora ($14),y
    iny
    ora ($14),y
    ply
    ora #$00
    bne M25_0A107
M25_0A104:
    iny
    bra M25_0A132
M25_0A107:
    lda ($14),y
    sec
    sbc.b $56,x
    sta $C141
    iny
    lda ($14),y
    sbc.b $57,x
    and #$03
    sta $C142
    ora $C141
    beq M25_0A132
    jmp $DFDE
    clc
    adc $C13B
    sta.w $0002
    lda $C142
    adc #$00
    sta.w $0003
    iny
    rts
M25_0A132:
    stz.w $0002
    stz.w $0003
    iny
    rts
    .db $00, $00, $F0, $00, $00, $00, $00, $00, $00
    lda $5BF3
    bne M25_0A19B
    lda $29C0
    bne M25_0A196
    lda.b $F3
    and.b $24
    bit #$C0
    bne M25_0A161
    lda $C13C
    cmp #$F0
    bcs M25_0A196
    jsr $C2A2
    bra M25_0A190
M25_0A161:
    lda $C13B
    bne M25_0A181
    lda $C13C
    cmp #$F0
    bcs M25_0A196
    lda #$02
    sta $C32D
    lda $C13C
    dea
    jsr $C19C
    lda.b $F3
    and.b $24
    ora #$04
    bra M25_0A190
M25_0A181:
    stz $C32D
    cla
    jsr $C19C
    lda.b $F3
    and.b $24
    and #$3F
    ora #$44
M25_0A190:
    st0 #$05
    sta.w $0002
    rts
M25_0A196:
    lda #$04
    sta $C32D
M25_0A19B:
    rts
    clc
    adc #$40
    st0 #$06
    sta.w $0002
    lda #$00
    adc #$00
    sta.w $0003
    rts
    lda.w $0000
    sta $C32C
    stz $7A2F
    jsr $C2CB
    lda $C32C
    and #$04
    bne M25_0A1C2
    jmp $C242
M25_0A1C2:
    lda $C32D
    cmp #$04
    bcs M25_0A242
    inc $C32D
    cmp #$03
    bcs M25_0A213
    cmp #$01
    beq M25_0A1E9
    cmp #$02
    beq M25_0A203
    lda $C13B
    dea
    jsr $C19C
    lda.b $F3
    and.b $24
    and #$3F
    ora #$04
    bra M25_0A237
M25_0A1E9:
    lda.b $F3
    and.b $24
    ldx $C92B
    beq M25_0A1F7
    jsr $C944
    and #$3F
M25_0A1F7:
    ora #$04
    jsr $C190
    lda $C13C
    dea
M25_0A200:
    jmp $DFFA
M25_0A203:
    lda.b $F3
    and.b $24
    and #$3F
    ora #$04
    jsr $C190
    lda $C13C
    bra M25_0A200
M25_0A213:
    lda #$04
    sta $C32D
    lda $C32C
    and #$20
    bne M25_0A231
    lda #$80
    sta $5BF3
    lda $C32C
    ora #$20
    sta $C32C
    jsr $C26A
    bra M25_0A237
M25_0A231:
    lda.b $F3
    and.b $24
    and #$3B
M25_0A237:
    jsr $C190
    lda $C32C
    and #$FB
    sta.b $01
    rts
M25_0A242:
    lda $C32C
    and #$20
    beq M25_0A264
    lda $5BF3
    beq M25_0A264
    stz $5BF3
    lda #$80
    sta $5BF4
    jsr $CC42
    jsr $C143
    lda $C32C
    and #$DF
    sta.b $01
    rts
M25_0A264:
    lda $C32C
    sta.b $01
    rts
    lda.b $F3
    and.b $24
    bit #$C0
    beq M25_0A291
    tst #$FF,$C13B
    beq M25_0A2C7
    stz $C32D
    lda #$01
    sta $C32B
    cla
    jsr $C19C
    jsr $C2B6
    tst #$FF,$C92C
    beq M25_0A28F
    and #$BF
M25_0A28F:
    bra M25_0A2BF
M25_0A291:
    lda $C13C
    cmp #$F0
    bcs M25_0A2C3
    lda #$02
    sta $C32B
    jsr $C2A2
    bra M25_0A2BF
    lda #$03
    sta $C32D
    lda $C13C
    jsr $C19C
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
M25_0A2BF:
    sta $5BF4
    rts
M25_0A2C3:
    lda.b $F3
    and.b $24
M25_0A2C7:
    and #$3B
    bra M25_0A2BF
    lda $C32B
    beq M25_0A32A
    lda $C32C
    and #$20
    beq M25_0A32A
    lda $C32B
    cmp #$02
    bne M25_0A305
    lda.b $F3
    and.b $24
    bit #$C0
    beq M25_0A305
    tst #$FF,$C92A
    beq M25_0A2F1
    stz $C92A
    bra M25_0A305
M25_0A2F1:
    lda $C13B
    beq M25_0A305
    dea
    jsr $C19C
    lda #$01
    sta $C32D
    jsr $C2B6
    jsr $C190
M25_0A305:
    tst #$FF,$C92C
    beq M25_0A314
    stz $C92C
    jsr $C2B6
    jsr $C190
M25_0A314:
    stz $C32B
    stz $5BF3
    jsr $CC42
    lda #$80
    sta $5BF4
    lda $C32C
    and #$DF
    sta $C32C
M25_0A32A:
    rts
    .db $00, $00, $04, $40, $37, $B7, $00, $37, $B7, $00, $00, $F0
    jsr $703F
    tii $2444,$2004,$0002
    lda $2441
    and #$0F
    sta.b $10
    asl
    asl
    asl
    asl
    ora.b $10
    sta.b $10
    lda $2873
    lsr
    lsr
    lsr
    lsr
    sta.b $0F
    lda.b $10
    and #$F0
    ora.b $0F
    sta.b $0F
    lda #$10
    sta $C3A8
    ldy #$00
M25_0A368:
    st0 #$00
    lda.b $04
    sta.w $0002
    lda.b $05
    sta.w $0003
    st0 #$02
    lda.b $0F
    ldx #$10
M25_0A37A:
    sty.w $0002
    sta.w $0003
    iny
    dex
    bne M25_0A37A
    clc
    lda.b $04
    adc $2870
    sta.b $04
    lda.b $05
    adc #$00
    sta.b $05
    dec $C3A8
    bne M25_0A368
    stz.b $0C
    lda #$01
    sta.b $0D
    lda #$FF
    sta.b $0E
    lda #$02
    sta.b $33
    lda.b $05
    rts
    .db $00
M25_0A3A9:
    lda $C32D
    cmp #$02
    bcc M25_0A3A9
    sei
    jsr $703F
    tii $2444,$2004,$0002
    tma #$20
    pha
    lda $2420
    tam #$20
    lda.b $09
    sec
    sbc #$20
    sta.b $09
    lda $2873
    lsr
    lsr
    lsr
    lsr
    sta $C43B
    cly
M25_0A3D5:
    st0 #$00
    lda.b $04
    sta.w $0002
    lda.b $05
    sta.w $0003
    st0 #$02
M25_0A3E3:
    lda ($08)
    sta.b $10
    inc.b $08
    bne M25_0A3ED
    inc.b $09
M25_0A3ED:
    asl
    asl
    asl
    asl
    ora $C43B
    sty.w $0002
    sta.w $0003
    iny
    lda.b $10
    and #$F0
    ora $C43B
    sta.b $0F
    sty.w $0002
    sta.w $0003
    iny
    tya
    and #$0F
    bne M25_0A3E3
    clc
    lda.b $04
    adc $2870
    sta.b $04
    lda.b $05
    adc #$00
    sta.b $05
    tya
    bne M25_0A3D5
    pla
    tam #$20
    lda.b $09
    clc
    adc #$20
    sta.b $09
    stz.b $0C
    lda #$01
    sta.b $0D
    lda #$FF
    sta.b $0E
    lda #$02
    sta.b $33
    clx
    rts
    .db $00
    jsr $703F
    tma #$20
    pha
    lda $241F
    tam #$20
    lda $A000
    sta $5604
    asl
    sta $C47E
    lda $A001
    sta $5605
    tay
    lda #$02
    sta $C47A
    lda #$A0
    sta $C47B
M25_0A462:
    sei
    st0 #$00
    stz.b $33
    lda $2444
    sta.w $0002
    lda $2445
    sta.w $0003
    st0 #$02
    lda #$02
    sta.b $33
    tia $A002,$0002,$0040
    cli
    clc
    lda $C47A
    adc $C47E
    sta $C47A
    bcc M25_0A490
    inc $C47B
M25_0A490:
    clc
    lda $2444
    adc $2870
    sta $2444
    bcc M25_0A49F
    inc $2445
M25_0A49F:
    dey
    bne M25_0A462
    lda $C47A
    sta.b $04
    lda $C47B
    clc
    adc #$20
    sta.b $05
    sei
    st0 #$0F
    lda #$0F
    sta.b $33
    st1 #$11
    st2 #$00
    plx
    txa
    tam #$20
    clx
    rts
    tii $CE63,$CE63,$07C6
    lda #$01
    sta $C926
    st0 #$00
    st1 #$00
    st2 #$00
    st0 #$02
    phx
    ldx #$08
M25_0A4D7:
    tia $CD63,$0002,$0100
    dex
    bne M25_0A4D7
    plx
    tia $CE63,$0002,$0800
    lda #$02
    sta.b $33
    rts
    lda $C926
    cmp #$01
    bne M25_0A513
    lda #$02
    sta $C926
    sta $C92A
    stz $C929
    jsr $C6F1
    tia $D663,$0002,$0800
    jsr $CC5E
M25_0A50D:
    lda.b $33
    sta.w $0000
    rts
M25_0A513:
    phx
    phy
    clx
    ldy #$10
    stz $C926
    stz $C927
M25_0A51E:
    st0 #$00
    stx.w $0002
    lda $C927
    sta.w $0003
    st0 #$02
    tia $CD63,$0002,$0020
    txa
    clc
    adc #$20
    tax
    bcc M25_0A53C
    inc $C927
M25_0A53C:
    dey
    bne M25_0A51E
    ply
    plx
    bra M25_0A50D
    phx
    phy
    tsx
    lda $2108,x
    cmp #$83
    beq M25_0A5C9
    cmp #$84
    bne M25_0A557
    jsr $CB5B
    jmp $C635
M25_0A557:
    cmp #$85
    bne M25_0A55E
    jmp $C5F4
M25_0A55E:
    cmp #$86
    bne M25_0A565
    jmp $C625
M25_0A565:
    cmp #$88
    bne M25_0A56C
    jmp $C66A
M25_0A56C:
    cmp #$87
    bne M25_0A573
    jmp $C679
M25_0A573:
    cmp #$89
    bne M25_0A57A
    jmp $C667
M25_0A57A:
    stz $C92A
    lda #$01
    sta $C92E
    lda #$02
    sta $C92D
    lda #$04
    sta $C926
    lda #$06
    sta $C927
    ldy #$10
    ldx #$08
    stz $C928
M25_0A598:
    st0 #$00
    stx.w $0002
    lda $C927
    sta.w $0003
    st0 #$02
    phx
    ldx #$10
M25_0A5A8:
    lda $C928
    sta.w $0002
    st2 #$52
    inc $C928
    dex
    bne M25_0A5A8
    plx
    txa
    clc
    adc #$20
    tax
    bcc M25_0A5C1
    inc $C927
M25_0A5C1:
    dey
    bne M25_0A598
    ply
    plx
    jmp $C50D
M25_0A5C9:
    jsr $CB5B
    tii $CB34,$C218,$0003
    tii $CC34,$C737,$0003
    lda #$03
    sta $C92E
    sta $C933
    lda #$02
    sta $C92D
    cla
    clx
    ldy #$06
    jsr $C89E
    jsr $C812
    jmp $C6EE
    lda $2107,x
    cmp #$D2
    beq M25_0A614
    cla
    ldx #$10
    ldy #$04
    tst #$FF,$CB57
    beq M25_0A60B
    jsr $C89E
    bra M25_0A60E
M25_0A60B:
    jsr $C831
M25_0A60E:
    jsr $C812
    jmp $C6EE
M25_0A614:
    jsr $CBC9
    stz $C933
    stz $C934
    ldy #$06
    jsr $C812
    jmp $C6EE
    lda $2107,x
    cmp #$2E
    beq M25_0A635
    jsr $C82B
    clx
    ldy #$10
    jmp $C518
M25_0A635:
    jsr $C82B
    ldx #$14
    ldy #$10
    lda #$02
    sta $C927
M25_0A641:
    st0 #$00
    stx.w $0002
    lda $C927
    sta.w $0003
    st0 #$02
    tia $CD63,$0002,$0018
    txa
    clc
    adc #$20
    tax
    bcc M25_0A65F
    inc $C927
M25_0A65F:
    dey
    bne M25_0A641
    ply
    plx
    jmp $C50D
    jmp $C6C7
    jsr $C82B
    lda #$26
    sta $C969
    ldx #$10
    ldy #$20
    jmp $C518
    jsr $CB03
    lda #$8D
    sta $50C5
    lda #$4D
    sta $50CC
    lda #$FE
    sta $50D0
    lda #$03
    sta $50D1
    st0 #$00
    st1 #$00
    st2 #$0B
    st0 #$02
    tia $CCE3,$0002,$0080
    tia $CCE3,$0002,$0080
    tia $CCE3,$0002,$0080
    tia $CCE3,$0002,$0080
    lda.b $33
    sta.w $0000
    lda #$02
    ldx #$10
    ldy #$06
    jsr $C831
    jsr $C812
    bra M25_0A6EE
    jsr $CB03
    stz $C932
    lda #$07
    sta $CA86
    lda #$57
    sta $C969
    lda #$02
    sta $C92D
    lda #$9C
    sta $50C5
    lda #$4B
    sta $50CC
    stz $50D0
    lda #$04
    sta $50D1
M25_0A6EE:
    ply
    plx
    rts
    st0 #$00
    st1 #$00
    st2 #$04
    st0 #$02
    rts
    lda $C926
    beq M25_0A735
    cmp #$04
    beq M25_0A754
    dea
    bne M25_0A766
    lda $2431
    ora $2432
    ora $2434
    bne M25_0A735
    lda $2433
    beq M25_0A71A
    cmp #$80
    bne M25_0A735
M25_0A71A:
    pha
    st0 #$07
    stz.w $0002
    stz.w $0003
    st0 #$08
    pla
    sec
    sbc #$37
    sta.w $0002
    lda #$01
    sbc #$00
    sta.w $0003
    sec
    rts
M25_0A735:
    clc
    rts
    lda $C905
    bra M25_0A71A
    lda $C13A
    cmp #$40
    bne M25_0A735
    cla
    tst #$80,$2433
    bne M25_0A752
    tst #$80,$2431
    beq M25_0A752
    lda #$80
M25_0A752:
    bra M25_0A71A
M25_0A754:
    lda $2431
    ora $2432
    ora $2433
    ora $2434
    bne M25_0A735
    lda #$80
    bra M25_0A71A
M25_0A766:
    lda $2432
    ora $2434
    bne M25_0A785
    lda $2431
    cmp #$80
    bne M25_0A785
    lda $2433
    cmp #$21
    bcs M25_0A785
    pha
    lda #$03
    sta $C926
    pla
    bra M25_0A71A
M25_0A785:
    lda $C926
    cmp #$03
    bne M25_0A735
    stz $C926
    bra M25_0A735
    tsx
    lda $2105,x
    cmp #$80
    bne M25_0A79C
    jmp $C43C
M25_0A79C:
    cmp #$81
    beq M25_0A7C5
    cmp #$82
    beq M25_0A7E1
    cmp #$83
    beq M25_0A801
    cmp #$85
    beq M25_0A7F7
    cmp #$87
    beq M25_0A7F7
    cmp #$89
    beq M25_0A7B7
    jmp $C3A9
M25_0A7B7:
    jsr $5606
    lda #$01
    sta $C932
    lda #$02
    sta $CA86
    rts
M25_0A7C5:
    stz.b $03
    stz.b $02
M25_0A7C9:
    lda $C32D
    cmp #$02
    bcs M25_0A7C9
    jsr $C3A9
    cli
    cla
    clx
    ldy #$04
    jsr $C831
    lda #$3D
    sta $C6FE
    rts
M25_0A7E1:
    lda $2104,x
    cmp #$9A
    beq M25_0A7EB
    jmp $C3A9
M25_0A7EB:
    jsr $C7F7
    cli
    cla
    ldx #$10
    ldy #$06
    jmp $C831
M25_0A7F7:
    lda $C32D
    cmp #$02
    beq M25_0A7F7
    jmp $C3A9
M25_0A801:
    stz.b $03
    stz.b $02
    lda #$02
    ldx #$10
    ldy #$04
    jsr $C831
    clx
    ldy #$0A
    rts
    stz $C926
    cla
    cpy #$06
    bne M25_0A81C
    lda #$80
M25_0A81C:
    sta $C905
    tst #$FF,$CB57
    bne M25_0A82A
    lda #$38
    sta $C6FE
M25_0A82A:
    rts
    lda #$36
    sta $C6FE
    rts
    sta $C901
    sty $C902
    stz $C903
    lda #$10
    sta $C904
M25_0A83F:
    php
    sei
    st0 #$01
    stx.w $0002
    lda $C901
    sta.w $0003
    st0 #$02
    tai $0002,$C906,$0020
    st0 #$00
    lda $C903
    sta.w $0002
    lda $C902
    sta.w $0003
    st0 #$02
    tia $CD63,$0002,$0010
    tia $C906,$0002,$0020
    tia $CD63,$0002,$0010
    lda.b $33
    sta.w $0000
    plp
    txa
    clc
    adc #$20
    tax
    bcc M25_0A88A
    inc $C901
M25_0A88A:
    lda $C903
    clc
    adc #$20
    sta $C903
    bcc M25_0A898
    inc $C902
M25_0A898:
    dec $C904
    bne M25_0A83F
    rts
    cli
    sta $C901
    sty $C902
    lda #$08
    sta $C903
    lda #$10
    sta $C904
M25_0A8AF:
    php
    sei
    st0 #$01
    stx.w $0002
    lda $C901
    sta.w $0003
    st0 #$02
    tai $0002,$C906,$0020
    st0 #$00
    lda $C903
    sta.w $0002
    lda $C902
    sta.w $0003
    st0 #$02
    tia $C906,$0002,$0020
    lda.b $33
    sta.w $0000
    plp
    txa
    clc
    adc #$20
    tax
    bcc M25_0A8EC
    inc $C901
M25_0A8EC:
    lda $C903
    clc
    adc #$20
    sta $C903
    bcc M25_0A8FA
    inc $C902
M25_0A8FA:
    dec $C904
    bne M25_0A8AF
    sei
    rts

track25CenteredSourceHigh: .db 0
track25CenteredTargetHigh: .db 0
track25CenteredTargetLow: .db 0
track25CenteredRows: .db 0
track25CenteredBatScroll: .db 0
track25CenteredRow: .dsb $20,0

track25StagedBatActive: .db 0
track25FifthRowHigh: .db 0
track25FourthTile: .db 0

track25SatAwaitingDma: .db 0
track25KeepInitialBurst: .db 0
track25HoldNextBand: .db 0
track25DeferPrearmSprite: .db 0
track25WideSatWarmup: .db 0
track25MiddleSatPhase: .db 0
track25WideSatPage: .db 0
track25NextWideSatPage: .db 0
track25WideSatTransferStarted: .db 0
track25MaskedSatCanFlip: .db 0
track25QueueMiddleSat: .db 0
track25QueuedSatPage: .db 0
    sta $C92B
    tsx
    lda $2107,x
    cmp #$85
    bne M25_0A943
    inc $C92B
M25_0A943:
    rts
    tst #$01,$C92B
    beq M25_0A94D
    inc $C92C
M25_0A94D:
    stz $C92B
    rts
    stz.b $1E
    lda $C92E
    beq M25_0A95B
    jmp $CA25
M25_0A95B:
    lda $C926
    cmp #$01
    beq M25_0A9C4
    cmp #$02
    beq M25_0A96A
    cmp #$03
    bne M25_0A9DC
M25_0A96A:
    ldx $5BF3
    beq M25_0A976
    lda #$0D
    sta $C929
    bra M25_0A978
M25_0A976:
    lda #$0C
M25_0A978:
    pha
    st0 #$00
    st1 #$54
    sta.w $0003
    st0 #$02
    tia $CC83,$0002,$0018
    lda #$0C
    sta.b $1E
    pla
    bra M25_0A9DE
    ldx $5BF3
    beq M25_0A9A7
    tst #$FF,$C932
    beq M25_0A9A0
    jsr $CA6A
    bra M25_0A9A9
M25_0A9A0:
    lda #$0E
    sta $C929
    bra M25_0A9A9
M25_0A9A7:
    lda #$0C
M25_0A9A9:
    pha
    st0 #$00
    st1 #$54
    sta.w $0003
    st0 #$02
    tia $CC9B,$0002,$0048
    lda #$24
    sta.b $1E
    pla
    bra M25_0A9DE
    jmp $C9E2
M25_0A9C4:
    ldx $5BF3
    beq M25_0A9DC
    lda $204B
    beq M25_0A9DC
    lda $2433
    cmp #$80
    beq M25_0A9DC
M25_0A9D5:
    lda #$0B
    sta $C929
    bra M25_0A9DE
M25_0A9DC:
    lda #$0C
M25_0A9DE:
    sta $5C4E
    rts
    ldx $5BF3
    beq M25_0A9DC
    lda $C13A
    cmp #$40
    beq M25_0AA03
    lda $C13B
    beq M25_0A9DC
    lda.b $F3
    bit #$C0
    beq M25_0A9DC
    lda $C92D
    beq M25_0AA6A
    dec $C92D
    bra M25_0A9DC
M25_0AA03:
    ldx $C92F
    beq M25_0A9D5
    stz $C92F
    stz $C930
    stz $C931
    tii $CC40,$5CC0,$0002
    tii $CC3D,$C1B2,$0003
    cpx #$0B
    beq M25_0A9DC
    bra M25_0A9D5
    lda $C92E
    cmp #$03
    beq M25_0AA43
    lda $C13A
    beq M25_0AA3E
    lda $C92E
    cmp #$02
    bne M25_0AA43
    stz $C92E
    jmp $CA03
M25_0AA3E:
    lda #$02
    sta $C92E
M25_0AA43:
    lda $C92F
    beq M25_0AA54
    ldx $5BF3
    bne M25_0AA6A
    jsr $CA6A
    inc $C931
    rts
M25_0AA54:
    ldx $5BF3
    beq M25_0AA67
    lda.b $F3
    bit #$C0
    beq M25_0AA67
    lda $C92D
    beq M25_0AA6A
    dec $C92D
M25_0AA67:
    jmp $C9DC
M25_0AA6A:
    lda $C92F
    bne M25_0AA85
    tii $CC3A,$C1B2,$0003
    lda #$80
    sta $5CC0
    lda #$03
    sta $5CC1
    lda #$0C
    sta $C92F
M25_0AA85:
    eor #$07
    tst #$FF,$C933
    bne M25_0AA95
    cmp #$09
    bne M25_0AAAF
    lda #$0C
    bra M25_0AAAF
M25_0AA95:
    tst #$FF,$C934
    beq M25_0AAA6
    lda #$25
    sec
    sbc $C92F
    sbc $C934
    bra M25_0AAAF
M25_0AAA6:
    lda #$0E
    cmp $C92F
    bne M25_0AAAF
    lda #$0B
M25_0AAAF:
    sta $C930
    stz $C931
    jmp $C9DE
    stz $7A2F
    lda $C930
    beq M25_0AB02
    lda $C32C
    bit #$20
    beq M25_0AACA
    sta $C931
M25_0AACA:
    bit #$08
    bne M25_0AAD8
    cmp #$04
    bne M25_0AB02
    tst #$FF,$C92E
    beq M25_0AB02
M25_0AAD8:
    tst #$FF,$C931
    beq M25_0AB02
    lda $C930
    tst #$FF,$C933
    beq M25_0AAF0
    ldx $C934
    sta $C934
    txa
    beq M25_0AAFF
M25_0AAF0:
    st0 #$13
    st1 #$00
    sta.w $0003
    sta $C92F
    lda.b $33
    sta.w $0000
M25_0AAFF:
    stz $C930
M25_0AB02:
    rts
    stz $C92E
    stz $C933
    stz $C934
    stz $C92F
    stz $C930
    stz $C931
    tii $CC40,$5CC0,$0002
    tii $CC3D,$C1B2,$0003
    st0 #$13
    st1 #$00
    st2 #$0C
    rts
    tii $CC37,$C737,$0003
    jmp $CB7F
    jsr $CB2A
    pla
    tax
    lda $C32E,x
    sta $CB58
    lda $C32F,x
    sta $CB59
    lda $C330,x
    sta $CB5A
    inc $CB57
    jsr $CB5B
    lda #$0D
    sta.b $33
    cla
    rts
    .db $00, $00, $00, $00
    tii $CBB3,$C1E9,$0004
    tii $CBB7,$C218,$0003
    tii $CBBD,$548E,$0003
    tii $CBC0,$54B5,$0003
    rts
    lda.b $F3
    and.b $24
    ora #$C0
    rts
    tst #$FF,$CB57
    beq M25_0AB94
    stz $CB57
    tii $CB58,$C13A,$0003
    lda #$38
    sta $C6FE
M25_0AB94:
    tii $CC30,$C1E9,$0004
    tii $CBBA,$C218,$0003
    tii $CBC3,$548E,$0003
    tii $CBC6,$54B5,$0003
    lda #$20
    rts
    jsr $CB78
    nop
    jsr $CB7F
    lda $C32C
    rmb3 $F3
    nop
    smb3 $F3
    nop
    jsr $E087
    jsr $E084
    stz $CC24
    tii $CC25,$C1B2,$0003
    tii $CC28,$C1E9,$0004
    tii $CC2C,$C26A,$0004
    tii $CC34,$C737,$0003
    rts
    lda $C32C
    and #$20
    beq M25_0ABFA
    sta $CC24
    tii $CC3A,$C1B2,$0003
M25_0ABFA:
    jmp $CAB8
M25_0ABFD:
    lda.b $F3
    and.b $24
    ora #$80
    rts
    tst #$FF,$CC24
    beq M25_0ABFD
    tii $CC30,$C1E9,$0004
    tii $CC30,$C26A,$0004
    tii $CC37,$C737,$0003
    lda.b $F3
    and.b $24
    rts
    .db $00
    jsr $CBE9
    jsr $CBFD
    nop
    jsr $CC04
    nop
    lda.b $F3
    and.b $24
    lda #$00
    nop
    lda $C905
    jsr $CAB8
    stz $7A2F
    lda #$0C
    lda $C929
    beq M25_0AC5D
    stz $C929
    st0 #$10
    st1 #$00
    sta.w $0003
    st0 #$11
    st1 #$00
    st2 #$0C
    st0 #$12
    st1 #$FF
    st2 #$00
M25_0AC5D:
    rts
    st0 #$00
    st1 #$00
    st2 #$0A
    st0 #$02
    tia $CCE3,$0002,$0080
    tia $CCE3,$0002,$0080
    tia $CCE3,$0002,$0080
    tia $CCE3,$0002,$0080
    rts
T25_ThirdSceneMasks: ; $CC83, 3 records
    ; Each SAT entry contains four words in order: Y, X, pattern and attributes.
    .dw $00F7, $0074, $0050, $1181
    .dw $00F7, $0094, $0050, $1181
    .dw $00F7, $00B4, $0050, $1181
T25_LateSceneMasks: ; $CC9B, 9 records
    .dw $0037, $0040, $0050, $3184
    .dw $0037, $0060, $0050, $3184
    .dw $0037, $0080, $0050, $3184
    .dw $0037, $00A0, $0050, $3184
    .dw $0037, $00C0, $0050, $3184
    .dw $00F7, $0060, $0050, $3184
    .dw $00F7, $0080, $0050, $3184
    .dw $00F7, $00A0, $0050, $3184
    .dw $00F7, $00C0, $0050, $3184
.ends

.bank 48 slot 0
.org $0D03
.section "M25_00AD03_12FD" force
M25_0AD03:
T25_MaskColor:
    .dsb 96,0
T25_BlankRows: .dsw 128,$FF
T25_BatPage1:
    .dsw 8,$00FF
    BatRow16 $100, $00, $00, $00, $00, $00, $00, $00, $00
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $110, $00, $00, $00, $00, $00, $00, $00, $00
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $120, $00, $00, $00, $00, $00, $00, $00, $00
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $130, $00, $00, $00, $00, $00, $00, $00, $00
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $140, $00, $00, $00, $00, $00, $00, $00, $00
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $150, $00, $00, $00, $00, $00, $00, $00, $00
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $160, $00, $00, $00, $00, $00, $00, $00, $00
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $170, $00, $00, $00, $00, $00, $00, $00, $00
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $180, $00, $00, $00, $00, $00, $00, $00, $00
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $190, $00, $00, $00, $00, $00, $00, $00, $00
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $1A0, $00, $00, $00, $00, $00, $00, $00, $00
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $1B0, $00, $00, $00, $00, $00, $00, $00, $00
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $1C0, $00, $00, $00, $00, $00, $00, $00, $00
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $1D0, $00, $00, $00, $00, $00, $00, $00, $00
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $1E0, $00, $00, $00, $00, $00, $00, $00, $00
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $1F0, $00, $00, $00, $00, $00, $00, $00, $00
    .dsw 8,$00FF
T25_BatPage2:
    .dsw 8,$00FF
    BatRow16 $300, $11, $11, $11, $11, $11, $11, $11, $11
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $310, $11, $11, $11, $11, $11, $11, $11, $11
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $320, $11, $11, $11, $11, $11, $11, $11, $11
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $330, $11, $11, $11, $11, $11, $11, $11, $11
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $340, $11, $11, $11, $11, $11, $11, $11, $11
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $350, $11, $11, $11, $11, $11, $11, $11, $11
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $360, $11, $11, $11, $11, $11, $11, $11, $11
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $370, $11, $11, $11, $11, $11, $11, $11, $11
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $380, $11, $11, $11, $11, $11, $11, $11, $11
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $390, $11, $11, $11, $11, $11, $11, $11, $11
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $3A0, $11, $11, $11, $11, $11, $11, $11, $11
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $3B0, $11, $11, $11, $11, $11, $11, $11, $11
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $3C0, $11, $11, $11, $11, $11, $11, $11, $11
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $3D0, $11, $11, $11, $11, $11, $11, $11, $11
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $3E0, $11, $11, $11, $11, $11, $11, $11, $11
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $3F0, $11, $11, $11, $11, $11, $11, $11, $11
    .dsw 8,$00FF
T25_BatPage3:
    .dsw 8,$00FF
    BatRow16 $500, $33, $33, $33, $33, $24, $33, $33, $33
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $510, $33, $33, $33, $33, $22, $33, $43, $44
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $520, $33, $33, $33, $33, $22, $42, $44, $44
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $530, $33, $33, $44, $44, $24, $42, $24, $23
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $540, $33, $33, $44, $44, $44, $22, $22, $23
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $550, $33, $33, $42, $22, $22, $22, $22, $22
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $560, $33, $33, $33, $23, $22, $22, $22, $22
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $570, $33, $33, $33, $33, $22, $22, $22, $22
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $580, $33, $33, $33, $33, $22, $22, $22, $22
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $590, $33, $33, $33, $33, $22, $22, $22, $22
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $5A0, $33, $33, $33, $33, $22, $22, $22, $22
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $5B0, $33, $33, $33, $33, $22, $22, $22, $22
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $5C0, $33, $33, $33, $33, $22, $22, $22, $22
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $5D0, $33, $33, $33, $33, $22, $22, $32, $33
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $5E0, $33, $33, $33, $33, $22, $22, $32, $33
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $5F0, $33, $33, $33, $33, $33, $23, $32, $33
    .dsw 8,$00FF
T25_BatPage4:
    .dsw 8,$00FF
    BatRow16 $700, $33, $33, $33, $33, $33, $33, $33, $33
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $710, $33, $33, $33, $33, $33, $33, $33, $33
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $720, $33, $33, $33, $33, $33, $33, $33, $33
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $730, $33, $33, $33, $33, $33, $33, $33, $33
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $740, $33, $33, $33, $33, $33, $33, $33, $33
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $750, $33, $33, $33, $33, $33, $33, $33, $33
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $760, $33, $33, $33, $33, $33, $33, $33, $33
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $770, $33, $33, $33, $33, $33, $33, $33, $33
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $780, $22, $22, $22, $22, $22, $22, $22, $22
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $790, $22, $22, $22, $22, $22, $22, $22, $22
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $7A0, $22, $22, $22, $22, $22, $22, $22, $22
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $7B0, $22, $22, $22, $22, $22, $22, $22, $22
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $7C0, $22, $22, $22, $22, $22, $22, $22, $22
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $7D0, $22, $22, $22, $22, $22, $22, $22, $22
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $7E0, $22, $22, $22, $22, $22, $22, $22, $22
    .dsw 8,$00FF
    .dsw 8,$00FF
    BatRow16 $7F0, $22, $22, $22, $22, $22, $22, $22, $22
    .dsw 8,$00FF
M25_0BE63:
    tma #$20
    cmp #$86
    bne M25_0BE74
    tst #$FF,$503B
    beq M25_0BE74
    lda $5038
    tam #$20
M25_0BE74:
    lda.w $0000
    sta $C32C
    bit #$20
    beq M25_0BE87
    lda $C32C
    jsr $5000
    sta $C32C
M25_0BE87:
    lda $C32C
    rts
    tsx
    lda $2104,x
    cmp #$74
    bne M25_0BEA3
    lda $2105,x
    cmp #$7F
    bne M25_0BEA3
    cli
M25_0BE9B:
    lda $C32D
    cmp #$02
    bcc M25_0BE9B
    sei
M25_0BEA3:
    jmp $C337
    tst #$FF,$503A
    beq M25_0BEC5
    tii $DF05,$C1AC,$0003
    lda $C13C
    dea
    jsr $C19C
    lda.b $F3
    and.b $24
    ora #$04
    st0 #$05
    sta.w $0002
M25_0BEC5:
    lda #$01
    sta $22D2
    pla
    plp
    pha
    jmp $571D
    lda.w $0000
    sta $C32C
    bit #$20
    bne M25_0BEF3
    bit #$04
    beq M25_0BF04
    lda.b $F3
    and.b $24
    and #$3F
    ora #$40
    st0 #$05
    sta.w $0002
    lda $C32C
    and #$FB
    sta $C32C
M25_0BEF3:
    tii $DF08,$C1AC,$0003
    lda $C32C
    bit #$20
    beq M25_0BF04
    jmp $DE7E
M25_0BF04:
    rts
    jsr $DED0
    jsr $DE63
    php
    pha
    sty $C20A
    cpy #$44
    bne M25_0BF24
    tii $DF4A,$C2A2,$0005
    tii $DF4F,$C231,$0004
    bra M25_0BF47
M25_0BF24:
    tii $DF53,$C2A2,$0005
    tii $DF58,$C231,$0004
    lda $DFDC
    bne M25_0BF47
    bra M25_0BF40
    nop
    nop
    nop
    nop
    nop
    nop
    nop
M25_0BF40:
    tii $DF98,$DE74,$0003
M25_0BF47:
    pla
    plp
    rts
    jmp $DF5C
    nop
    nop
    jmp $DF8A
    nop
    lda #$03
    sta $C32D
    lda.b $F3
    and.b $24
    lda $C13B
    beq M25_0BF82
    lda $C13C
    sta $DFDD
    lda #$01
    sta $DFDC
    tii $DF95,$DE74,$0003
    lda #$03
    sta $C32D
    lda $C13B
    dea
    jsr $C19C
    jmp $C2B6
M25_0BF82:
    lda #$03
    sta $C32D
    jmp $C2A7
    lda.b $F3
    and.b $24
    and #$3B
    ora #$40
    jmp $C237
    jsr $DF9B
    lda.w $0000
    lda.w $0000
    pha
    lda $DFDC
    beq M25_0BFDA
    lda $C32D
    cmp #$03
    bne M25_0BFD0
    pla
    pha
    bit #$04
    beq M25_0BFDA
    stz $DFDC
    tii $DF98,$DE74,$0003
    lda $DFDD
    jsr $C19C
    lda.b $F3
    and.b $24
    and #$3F
    ora #$04
    jsr $C190
    pla
    and #$FB
    rts
M25_0BFD0:
    stz $DFDC
    tii $DF98,$DE74,$0003
M25_0BFDA:
    pla
    rts
    .db $00, $00
    lda $C142
    cmp #$03
    bne M25_0BFF4
    lda $C141
    clc
    adc $C13B
    bcc M25_0BFF4
    st1 #$FF
    st2 #$03
    iny
    rts
M25_0BFF4:
    lda $C141
    jmp $C121
    jsr $C19C
    jmp $C23A
.ends

.bank 49 slot 0
.org $0000
.section "M25_00C000_1FE6" force
M25_0C000:
    php
    sei
    tii $BBF9,$5000,$003D
    tii $A059,$51BC,$0005
    tii $A05E,$5C46,$0003
    tii $A061,$5C62,$0004
    tii $A065,$5CB9,$0003
    tii $A43F,$523F,$0003
    tii $BC49,$7BEA,$0027
    tma #$40
    pha
    lda #$85
    tam #$40
    tii $A068,$C1AC,$0006
    pla
    tam #$40
    jsr $A12E
    jsr $A279
    tii $BC70,$7BCA,$0020
    lda #$01
    sta $B30B
    plp
    cla
    rts
    jsr $5000
    nop
    nop
    jsr $5000
    jsr $5000
    nop
    jmp $502E
    jsr $DE63
    nop
    nop
    nop
    tsx
    lda $2109,x
    cmp #$7B
    beq M25_0C09B
    cmp #$51
    beq M25_0C0F4
    cmp #$5C
    beq M25_0C0D3
    cmp #$7C
    beq M25_0C0AB
    cmp #$8C
    beq M25_0C0D0
    cmp #$7D
    bcc M25_0C08E
    cmp #$8C
    bcc M25_0C0B4
M25_0C08E:
    cmp #$50
    bne M25_0C0A8
    lda $2108,x
    cmp #$30
    beq M25_0C0A5
    bra M25_0C0D0
M25_0C09B:
    lda $2108,x
    cmp #$F2
    bne M25_0C0B4
    jmp $A3CD
M25_0C0A5:
    jmp $A230
M25_0C0A8:
    jmp $A628
M25_0C0AB:
    lda $2108,x
    cmp #$21
    beq M25_0C0CD
    bra M25_0C0B4
M25_0C0B4:
    lda $297A
    bmi M25_0C0C9
    lda $28B0
    cmp #$02
    bcc M25_0C0C9
    lda $2104,x
    sta $5038
    jsr $A407
M25_0C0C9:
    lda $297A
    rts
M25_0C0CD:
    jmp $A12E
M25_0C0D0:
    jmp $A1B1
M25_0C0D3:
    lda $2108,x
    cmp #$48
    bne M25_0C0DD
    jmp $A1F2
M25_0C0DD:
    cly
    lda.b $1F
    cmp #$02
    beq M25_0C0EF
    lda #$20
    sec
    sbc #$15
    sbc $B309
    sta.b $1E
    rts
M25_0C0EF:
    lda #$20
    sta.b $1E
    rts
M25_0C0F4:
    lda $B2DE
    beq M25_0C11D
    lda $503B
    bne M25_0C11D
    lda $B2E3
    beq M25_0C109
    stz $B2E3
    jsr $A296
M25_0C109:
    bbr5 $01,M25_0C11D
    jsr $A6BC
    lda $503A
    beq M25_0C117
    jsr $A568
M25_0C117:
    jsr $A379
    jsr $A445
M25_0C11D:
    lda $503B
    beq M25_0C128
    tsx
    lda #$86
    sta $2104,x
M25_0C128:
    lda.b $33
    sta.w $0000
    rts
    php
    sei
    lda $2204
    sta $B2E8
    lda $2205
    sta $B2E9
    tii $5261,$B2EA,$000C
    tii $BC3D,$5261,$000C
    lda #$61
    sta $2204
    lda #$52
    sta $2205
    smb2 $F5
    stz $5034
    stz $5035
    lda #$01
    sta $B2E1
    stz $B2E2
    stz $B2E3
    stz $B2DF
    stz $5039
    stz $503A
    stz $B2E0
    stz $B2E4
    stz $B2E5
    stz $B30C
    stz $AA47
    stz $503B
    stz $503C
    stz $B2F8
    stz $B2F9
    jsr $A55D
    stz $0C01
    lda #$7F
    sta $0C00
    stz $1403
    lda $1402
    sta $B2E7
    and #$FB
    sta $1402
    jsr $A2A9
    nop
    nop
    sta $B2DE
    plp
    cla
    sta.b $34
    rts
    php
    sei
    jsr $A2B1
    stz $1403
    rmb2 $F5
    lda $B2E8
    sta $2204
    lda $B2E9
    sta $2205
    tii $B2EA,$5261,$000C
    lda $B2E7
    sta $1402
    stz $B2DE
    stz $503C
    lda #$04
    jsr $A698
    tii $BC90,$50B9,$0003
    tii $A442,$523F,$0003
    plp
    lda $5036
    rts
    jsr $79AD
    lda.b $1E
    lsr
    lsr
    sta $B309
    clc
    adc #$15
    sta $B30A
    lda $5C4E
    sta $B308
    cmp #$0B
    bne M25_0C223
    lda $50C5
    cmp #$8D
    bne M25_0C218
    stz $B30B
    bra M25_0C223
M25_0C218:
    lda $B30B
    bne M25_0C223
    inc $B30B
    jsr $A259
M25_0C223:
    lda $B309
    asl
    asl
    clc
    adc #$54
    sta.b $1E
    st0 #$00
    rts
    lda $B30A
    beq M25_0C24F
    sec
    sbc #$0A
    sta.b $1E
    stz $B30A
    lda #$01
    sta.b $1F
    st0 #$00
    st1 #$00
    st2 #$80
    st0 #$02
    lda #$66
    sta $5032
    rts
M25_0C24F:
    jsr $79BF
    lda #$BD
    sta $5032
    cla
    rts
    st0 #$00
    st1 #$00
    lda $B308
    sta.w $0003
    st0 #$02
    lda $5039
    beq M25_0C270
    ldx #$29
    ldy #$B3
    bra M25_0C274
M25_0C270:
    ldx #$D1
    ldy #$B3
M25_0C274:
    lda #$A8
    jmp $BF2E
    lda #$0B
    sta $B308
    lda $50C5
    cmp #$8D
    bne M25_0C288
    inc $B308
M25_0C288:
    jsr $A259
    inc $B308
    lda $B308
    cmp #$0F
    bne M25_0C288
    rts
    dec $3F3B
    bne M25_0C29F
    clx
    jsr $A2B3
M25_0C29F:
    ldx $B2DF
    lda $3F3C
    beq M25_0C2CB
    bra M25_0C2C3
    ldx #$02
    jsr $A2B3
    lda #$01
    rts
    ldx #$04
    tma #$40
    pha
    lda #$87
    tam #$40
    jsr $D6E0
    pla
    tam #$40
    rts
    bcc M25_0C2CB
M25_0C2C3:
    txa
    ina
    cmp $5039
    bne M25_0C2E4
    rts
M25_0C2CB:
    lda $5039
    beq M25_0C2E3
    stz $5039
    jsr $A55D
    jsr $A346
    lda #$01
    sta $B2E4
    lda #$02
    sta $B2F6
M25_0C2E3:
    rts
M25_0C2E4:
    pha
    jsr $A51F
    pla
    sta $5039
    stz $B2E0
    tii $AA4F,$B329,$00A8
    cmp $B2F8
    beq M25_0C33A
    inc $B2FA
    tii $20E8,$B321,$0008
    ldx $B2DF
    lda $C220,x
    sta.b $EE
    sta $B30D
    lda $C264,x
    sta.b $EF
    sta $B30E
    stz $B30C
    stz $B31E
    lda #$F7
    sta $A365
    lda #$AA
    sta $A366
M25_0C328:
    jsr $A353
    lda $B31E
    cmp $AA49
    bcc M25_0C328
    tii $B321,$20E8,$0008
M25_0C33A:
    stz $B2F8
    stz $B2F9
    jsr $A568
    jmp $A346
    tst #$08,$B2E6
    bne M25_0C350
    clx
M25_0C34D:
    dex
    bne M25_0C34D
M25_0C350:
    jmp $A279
    jsr $A58D
    jsr $A6A7
    lda $A365
    ldy $A366
    jsr $BF00
    bra M25_0C367
M25_0C364_pageGap: .db $00
; $A365/$A366 hold the source pointer for $BF00. Advance by $40 bytes per cell.
M25_0C365_tileSource: .dw $AAF7
M25_0C367:
    lda $A365
    clc
    adc #$40
    sta $A365
    bcc M25_0C375
    inc $A366
M25_0C375:
    inc $B31E
    rts
    ldx $B2DF
    txa
    ina
    cmp $5039
    bne M25_0C384
    inx
M25_0C384:
    cpx #$43
    bcs M25_0C3CC
    txa
    ina
    cmp $B2E0
    beq M25_0C3CC
    lda $5035
    cmp $C154,x
    bcc M25_0C3CC
    bne M25_0C3A1
    lda $5034
    cmp $C110,x
    bcc M25_0C3CC
M25_0C3A1:
    tii $20E8,$B321,$0008
    tii $B300,$20E8,$0008
    txa
    ina
    cmp $AA48
    bne M25_0C3BB
    lda $AA47
    bne M25_0C3BE
M25_0C3BB:
    jsr $A6CF
M25_0C3BE:
    tii $20E8,$B300,$0008
    tii $B321,$20E8,$0008
M25_0C3CC:
    rts
    lda $2104,x
    sta $5038
    lda $2106,x
    sta $B2FD
    lda $2105,x
    sta $B2FE
    cmp.b $02
    bcc M25_0C43E
    bne M25_0C3F3
    lda $B2FD
    sec
    sbc.b $03
    bcc M25_0C43E
    cmp #$03
    bcc M25_0C43E
    bra M25_0C407
M25_0C3F3:
    sec
    sbc.b $02
    cmp #$02
    bcs M25_0C407
    lda $B2FD
    clc
    adc #$3C
    sec
    sbc.b $03
    cmp #$03
    bcc M25_0C43E
M25_0C407:
    lda $AA47
    beq M25_0C438
    lda #$01
    sta $503B
    cli
    tii $20E8,$B321,$0008
    tii $B300,$20E8,$0008
    jsr $A718
    sei
    stz $503B
    tii $20E8,$B300,$0008
    tii $B321,$20E8,$0008
    jmp $A445
M25_0C438:
    jsr $A482
    jmp $A445
M25_0C43E:
    rts
    jsr $7BEA
    txa
    cmp.b $03
    stz $503C
    lda $AA47
    bne M25_0C47E
    lda $5039
    ora $503A
    ora $B2F6
    bne M25_0C481
    lda $B2E5
    cmp #$02
    beq M25_0C469
    lda $B2E0
    beq M25_0C481
    cmp $B2F8
    beq M25_0C481
M25_0C469:
    tma #$40
    pha
    lda #$85
    tam #$40
    lda $C32D
    sta $B2FB
    pla
    tam #$40
    lda $B2FB
    bne M25_0C481
M25_0C47E:
    inc $503C
M25_0C481:
    rts
    lda $B2F6
    beq M25_0C488
    rts
M25_0C488:
    lda $5039
    ora $503A
    beq M25_0C491
    rts
M25_0C491:
    tma #$40
    pha
    lda #$85
    tam #$40
    lda $C32D
    sta $B2FB
    pla
    tam #$40
    lda $B2FB
    beq M25_0C4A7
    rts
M25_0C4A7:
    lda $B2E5
    cmp #$02
    bne M25_0C4B1
    jmp $A5BE
M25_0C4B1:
    lda $B2E0
    beq M25_0C51E
    cmp $B2F8
    beq M25_0C51E
    tii $20E8,$B321,$0008
    ldx $AA48
    dex
    lda $C220,x
    sta.b $EE
    sta $B30D
    lda $C264,x
    sta.b $EF
    sta $B30E
    lda $B2F9
    sta $B31E
    asl
    asl
    asl
    asl
    asl
    asl
    sta $A365
    lda $B2F9
    lsr
    lsr
    clc
    adc #$AA
    sta $A366
    lda $A365
    clc
    adc #$F7
    sta $A365
    bcc M25_0C4FE
    inc $A366
M25_0C4FE:
    jsr $A353
    lda $B31E
    sta $B2F9
    cmp $AA49
    bcc M25_0C512
    lda $B2E0
    sta $B2F8
M25_0C512:
    tii $B321,$20E8,$0008
    lda.b $33
    sta.w $0000
M25_0C51E:
    rts
    txa
    ina
    cmp $B2E0
    beq M25_0C55C
    inc $B2FF
    tii $20E8,$B321,$0008
    tii $B300,$20E8,$0008
    txa
    ina
    cmp $AA48
    bne M25_0C543
    lda $AA47
    bne M25_0C546
M25_0C543:
    jsr $A6CF
M25_0C546:
    jsr $A718
    lda $AA47
    bne M25_0C546
    tii $20E8,$B300,$0008
    tii $B321,$20E8,$0008
M25_0C55C:
    rts
    stz $B329
    tii $B329,$B32A,$00A7
    rts
    lda #$E1
    sta $0402
    lda #$01
    sta $0403
    stz $0404
    stz $0405
    lda #$EF
    sta $0402
    lda #$01
    sta $0403
    lda #$FF
    sta $0404
    lda #$01
    sta $0405
    rts
    lda $B31E
    cmp #$0B
    bcc M25_0C5BD
    asl
    tay
    st0 #$01
    lda ($EE),y
    sta.w $0002
    iny
    lda ($EE),y
    sta.w $0003
    st0 #$02
    tai $0002,$B6F9,$0080
    lda $A5A8
    clc
    adc #$80
    sta $A5A8
    bcc M25_0C5BA
    inc $A5A9
M25_0C5BA:
    inc $B30C
M25_0C5BD:
    rts
    lda $B31E
    pha
    tii $20E8,$B321,$0008
    lda $B30D
    sta.b $EE
    lda $B30E
    sta.b $EF
    lda $B2FC
    sta $B31E
    lda $B30C
    beq M25_0C604
    jsr $A6A7
    tia $B6F9,$0002,$0080
    lda $A5E2
    clc
    adc #$80
    sta $A5E2
    bcc M25_0C5F6
    inc $A5E3
M25_0C5F6:
    inc $B31E
    lda $B31E
    sta $B2FC
    dec $B30C
    bne M25_0C61C
M25_0C604:
    stz $B2E5
    lda #$0B
    sta $B2FC
    lda #$F9
    sta $A5A8
    sta $A5E2
    lda #$B6
    sta $A5A9
    sta $A5E3
M25_0C61C:
    tii $B321,$20E8,$0008
    pla
    sta $B31E
    rts
    lda $5036
    sta $B2E6
    jsr $A6BC
    inc $B2E1
    bne M25_0C639
    inc $B2E2
M25_0C639:
    lda #$01
    sta $B2E3
    lda $5039
    beq M25_0C645
    lda #$40
M25_0C645:
    cmp $503A
    beq M25_0C656
    sta $503A
    ora #$04
    jsr $A698
    nop
    nop
    nop
    nop
M25_0C656:
    lda $503B
    bne M25_0C694
    lda $B2E4
    beq M25_0C694
    dec $B2F6
    bne M25_0C694
    stz $B2E4
    lda #$02
    sta $B2E5
    lda #$01
    sta $503C
    lda #$E1
    sta $0402
    lda #$01
    sta $0403
    tia $280D,$0404,$0002
    lda #$EF
    sta $0402
    lda #$01
    sta $0403
    tia $2829,$0404,$0002
M25_0C694:
    lda $B2E6
    rts
    tay
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $DF0B
    pla
    tam #$40
    rts
    lda $B31E
    asl
    tay
    st0 #$00
    lda ($EE),y
    sta.w $0002
    iny
    lda ($EE),y
    sta.w $0003
    st0 #$02
    rts
    lda $1403
    and #$00
    beq M25_0C6CE
    stz $1403
    inc $5034
    bne M25_0C6CE
    inc $5035
M25_0C6CE:
    rts
    txa
    ina
    sta $AA48
    stz $B2E0
    stz $AA49
    stz $B31E
    stz $B320
    stz $AA4A
    lda $C198,x
    sta.b $E8
    lda $C1DC,x
    sta.b $E9
    lda $C220,x
    sta.b $EE
    sta $AA4B
    lda $C264,x
    sta.b $EF
    sta $AA4C
    stz $AA4F
    tii $AA4F,$AA50,$00A7
    lda #$08
    sta $B31B
    jsr $AA32
    sta $B313
    lda #$01
    sta $AA47
    rts
    lda $AA47
    beq M25_0C733
    cmp #$02
    bne M25_0C724
    jmp $A8E7
M25_0C724:
    lda $AA4A
    beq M25_0C734
    cmp #$01
    bne M25_0C730
    jmp $A77E
M25_0C730:
    jmp $A7BF
M25_0C733:
    rts
M25_0C734:
    jsr $AA1C
    stz $B314
    stz $B315
    lda #$00
    ldx #$1F
M25_0C741:
    sta $B4B9,x
    sta $B4D9,x
    sta $B4F9,x
    sta $B519,x
    sta $B539,x
    sta $B559,x
    sta $B579,x
    sta $B599,x
    sta $B5B9,x
    sta $B5D9,x
    sta $B5F9,x
    sta $B619,x
    sta $B639,x
    sta $B659,x
    sta $B679,x
    sta $B699,x
    sta $B6B9,x
    sta $B6D9,x
    dex
    bpl M25_0C741
    inc $AA4A
    rts
    lda #$00
    ldx #$1F
M25_0C782:
    sta $B037,x
    sta $B057,x
    sta $B077,x
    sta $B097,x
    sta $B0B7,x
    sta $B0D7,x
    sta $B0F7,x
    sta $B117,x
    sta $B137,x
    sta $B157,x
    sta $B177,x
    sta $B197,x
    sta $B1B7,x
    sta $B1D7,x
    sta $B1F7,x
    sta $B217,x
    sta $B237,x
    sta $B257,x
    dex
    bpl M25_0C782
    inc $AA4A
    rts
    jsr $DF90
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    lda #$19
    clc
    adc $B314
    sta.b $EC
    lda #$B5
    adc #$00
    sta.b $ED
    lda #$97
    clc
    adc $B314
    sta.b $EE
    lda #$B0
    adc #$00
    sta.b $EF
    ldx #$0C
    cly
    lda ($EA),y
    sta $B316
    iny
    lda ($EA),y
    sta $B317
    lda $B316
    lsr
    sta $AA4D
    lda $B317
    ror
    sta $AA4E
    lda $B317
    asl
    ora $B317
    ora $AA4E
    sta $AA4E
    lda $B316
    rol
    ora $B316
    ora $AA4D
    sta $AA4D
    jsr $A85F
    jsr $A8A3
    clc
    lda.b $EA
    adc #$02
    sta.b $EA
    bcc M25_0C82C
    inc.b $EB
M25_0C82C:
    jsr $AA3B
    clc
    lda.b $EE
    adc #$20
    sta.b $EE
    bcc M25_0C83A
    inc.b $EF
M25_0C83A:
    dex
    beq M25_0C840
    jmp $A7E7
M25_0C840:
    jmp $DFC5
    lda $B315
    eor #$01
    sta $B315
    bne M25_0C850
    inc $B314
M25_0C850:
    dec $B311
    beq M25_0C856
    rts
M25_0C856:
    stz $B31F
    lda #$02
    sta $AA47
    rts
    jmp $BF50
    tst #$F0,$AD2E,x
    asl.b $B3,x
    lsr
    lsr
    lsr
    lsr
    ora ($EC),y
    sta ($EC),y
    iny
    lda $B316
    asl
    asl
    asl
    asl
    sta $B318
    lda $B317
    lsr
    lsr
    lsr
    lsr
    ora $B318
    ora ($EC),y
    sta ($EC),y
    iny
    lda $B317
    asl
    asl
    asl
    asl
    bra M25_0C89E
    lda $B316
    ora ($EC),y
    sta ($EC),y
    iny
    lda $B317
M25_0C89E:
    ora ($EC),y
    sta ($EC),y
    rts
    jmp $BF9B
    .db $B3
    beq M25_0C8D7
    lda $AA4D
    lsr
    lsr
    lsr
    lsr
    ora ($EE),y
    sta ($EE),y
    iny
    lda $AA4D
    asl
    asl
    asl
    asl
    sta $B318
    lda $AA4E
    lsr
    lsr
    lsr
    lsr
    ora $B318
    ora ($EE),y
    sta ($EE),y
    iny
    lda $AA4E
    asl
    asl
    asl
    asl
    bra M25_0C8E2
M25_0C8D7:
    lda $AA4D
    ora ($EE),y
    sta ($EE),y
    iny
    lda $AA4E
M25_0C8E2:
    ora ($EE),y
    sta ($EE),y
    rts
    jsr $A959
    lda $B31E
    asl
    asl
    asl
    asl
    asl
    asl
    sta $B27A
    lda $B31E
    lsr
    lsr
    clc
    adc #$AA
    sta $B27B
    lda $B27A
    clc
    adc #$F7
    sta $B27A
    bcc M25_0C90F
    inc $B27B
M25_0C90F:
    lda $B27A
    sta.b $EE
    lda $B27B
    sta.b $EF
    cly
M25_0C91A:
    lda $B479,y
    sta ($EE),y
    iny
    cpy #$40
    bne M25_0C91A
    jsr $A9B4
    inc $B31E
    inc $B31F
    inc $B31F
    dec $B312
    beq M25_0C936
    rts
M25_0C936:
    dec $B313
    beq M25_0C949
    lda #$18
    sta $B31B
    stz $AA4A
    lda #$01
    sta $AA47
    rts
M25_0C949:
    lda $B31E
    sta $AA49
    lda $AA48
    sta $B2E0
    stz $AA47
    rts
    lda #$37
    clc
    adc $B31F
    sta.b $EC
    lda #$B0
    adc #$00
    sta.b $ED
    lda #$D9
    clc
    adc $B31F
    sta.b $EA
    lda #$B4
    adc #$00
    sta.b $EB
    clx
M25_0C976:
    cly
    lda ($EA),y
    sta $B49A,x
    iny
    lda ($EA),y
    sta $B499,x
    cly
    lda ($EC),y
    ldy #$20
    ora ($EC),y
    ldy #$40
    ora ($EC),y
    sta $B47A,x
    ldy #$01
    lda ($EC),y
    ldy #$21
    ora ($EC),y
    ldy #$41
    ora ($EC),y
    sta $B479,x
    jsr $AA3B
    clc
    lda.b $EA
    adc #$20
    sta.b $EA
    bcc M25_0C9AD
    inc.b $EB
M25_0C9AD:
    inx
    inx
    cpx #$20
    bne M25_0C976
    rts
    ldy $B320
.ifdef T25_CUSTOM_Y
    phx
    ldx $AA48
    lda $B31B
    jsr $BC93
    plx
.else
    lda $B31B
    sta $AA4F,y
    lda #$01
    sta $AA50,y
.endif
    lda $B31C
    sta $AA51,y
    lda $B31D
    sta $AA52,y
    lda $B31C
    clc
    adc #$10
    sta $B31C
    bcc M25_0C9DC
    inc $B31D
M25_0C9DC:
    phy
    lda $AA4B
    sta.b $EE
    lda $AA4C
    sta.b $EF
    lda $B31E
    asl
    tay
    lda ($EE),y
    sta $B30F
    iny
    lda ($EE),y
    sta $B310
    ldx #$05
M25_0C9F9:
    lsr $B310
    ror $B30F
    dex
    bne M25_0C9F9
    ply
    lda $B30F
    sta $AA53,y
    lda $B310
    sta $AA54,y
    lda #$8E
    sta $AA55,y
    tya
    clc
    adc #$08
    sta $B320
    rts
    jsr $AA32
    sta $B311
    jsr $AA32
    sta $B312
    jsr $AA32
    sta $B31C
    stz $B31D
    rts
    lda ($E8)
    inc.b $E8
    bne M25_0CA3A
    inc.b $E9
M25_0CA3A:
    rts
    lda.b $EC
    clc
    adc #$20
    sta.b $EC
    bcc M25_0CA46
    inc.b $ED
M25_0CA46:
    rts
T25_paintState: .db 0
T25_workCueId: .db 0
T25_preparedTileCount: .db 0
T25_paintLineInitPhase: .db 0
T25_workPoolPointer: .dw 0
T25_paintCoveredHigh: .db 0
T25_paintCoveredLow: .db 0
T25_workingCaptionSat: .dsb 21*8,0
T25_preparedPatterns: .dsb 21*64,0
T25_paintCoverageRows: .dsb 576,0
; Operand storage for paintStoreTile. Control flow skips these bytes.
T25_paintStoreTile: .db $73
    .dw $B479,$AAF7,64
T25_thirdMasks:
    .dw $00F7, $0074, $0050, $1181
    .dw $00F7, $0094, $0050, $1181
    .dw $00F7, $00B4, $0050, $1181
T25_lateMasks:
    .dw $0037, $0040, $0050, $3184
    .dw $0037, $0060, $0050, $3184
    .dw $0037, $0080, $0050, $3184
    .dw $0037, $00A0, $0050, $3184
    .dw $0037, $00C0, $0050, $3184
    .dw $00F7, $0060, $0050, $3184
    .dw $00F7, $0080, $0050, $3184
    .dw $00F7, $00A0, $0050, $3184
    .dw $00F7, $00C0, $0050, $3184
T25_captionActive: .db 0
T25_nextCaption: .db 0
T25_preparedCaption: .db 0
T25_physicalCaptionField: .dw 0
T25_physicalCaptionTick: .db 0
T25_restorePending: .db 0
T25_restorePatternsPending: .db 0
T25_rawStatus: .db 0
T25_oldIrqMask: .db 0
T25_oldTimerVector: .dw 0
T25_oldTimerInit: .dsb 12,0
T25_retireDelay: .db 0
T25_paintStepBudget: .db 0
T25_uploadedCaption: .db 0
T25_uploadedTiles: .db 0
T25_uploadFallbacks: .db 0
T25_uploadBandPhase: .db 0
T25_restoreTile: .db 11
T25_idleTargetFrame: .db 0
T25_idleTargetSecond: .db 0
T25_preparationFallbacks: .db 0
T25_workZeroPage: .dsb 8,0
T25_currentSatPage: .db 0
T25_nativeMaskSlots: .db 0
T25_discardSatRecords: .db 0
T25_bPrefixReady: .db 0
T25_backedUpCount: .db 0
T25_savedPoolPointer: .dw 0
T25_patternWord: .dw 0
T25_glyphsRemaining: .db 0
T25_tilesRemaining: .db 0
T25_linesRemaining: .db 0
T25_glyphColumn: .db 0
T25_glyphShift: .db 0
T25_glyphLeft: .db 0
T25_glyphRight: .db 0
T25_shiftedGlyph: .db 0
T25_verticalHigh: .db 0
T25_verticalLow: .db 0
T25_spriteYLow: .db 0
T25_spriteX: .db 0
T25_spriteXHigh: .db 0
T25_tileNumber: .db 0
T25_tileColumn: .db 0
T25_slotOffset: .db 0
T25_savedZeroPage: .dsb 8,0
T25_captionSat: .dsb 21*8,0
T25_blankCaptionSat: .dsb 21*8,0
T25_outlinePlane: .dsb 32,0
T25_inkPlane: .dsb 32,0
T25_inkRows: .dsb 576,0
T25_patternBackup: .dsb 10*128,0
    php
    sei
    sta $5036
    phx
    phy
    tma #$20
    pha
    lda #$86
    tam #$20
    tma #$40
    pha
    lda #$84
    tam #$40
    jsr $A06E
    sta $5037
    pla
    tam #$40
    pla
    tam #$20
    ply
    plx
    lda $5037
    plp
    rts
    jsr $5000
    jmp $3F00
    jsr $5000
    jmp $5CBD
    .db $00, $00, $00, $00, $83, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00
    jmp $3F29
    inc $5034
    bne M25_0DC48
    inc $5035
M25_0DC48:
    rti
    tst #$FF,$503C
    beq M25_0DC52
    jsr $5000
M25_0DC52:
    txa
    cmp.b $03
    rts
    tst #$FF,$503C
    beq M25_0DC60
    jsr $5000
    rts
M25_0DC60:
    lda $297A
    rts
    php
    sei
    tma #$40
    pha
    lda #$85
    tam #$40
    jmp $DEA6
    lda #$C0
    trb.b $F3
    lda $5039
    beq M25_0DC80
    tii $7BE7,$50B9,$0003
M25_0DC80:
    rts
    jsr $5BE9
    tst #$FF,$503A
    beq M25_0DC8C
    ora #$40
M25_0DC8C:
    rts
T25_TerminalLayerCall: ; copied to $50B9
    .db $20
    .dw $7BDB
T25_NativeLayerCall:
    .db $20
    .dw $5BE9
.ifdef T25_CUSTOM_Y
; $AA48 is the one-based cue being prepared. $B31B selects the row.
T25_WriteCustomY:
    cmp #$08
    beq T25_WriteSatY
    txa
    clc
    adc #67
    tax
T25_WriteSatY:
    lda $BCBF,x
    sta $AA4F,y
    lda $BD45,x
    sta $AA50,y
    rts
    .dsb 23,0
T25_CustomYLow:  .dsb 2*67,0 ; $BCC0
T25_CustomYHigh: .dsb 2*67,0 ; $BD46
    .dsb $DF00-$DDCC,0
.else
    .dsb $DF00-$DC93,0 ; align the shared tile uploader
.endif
M25_0DF00_sharedSubtitleTile:
    EmitSharedSubtitleOutput
    .db $FF, $FF, $FF, $FF, $FF, $FF, $FF, $FF, $FF, $FF, $FF, $FF, $FF
M25_0DF50_mergeInk:
    cla
    bra M25_0DF84
    ; Patch the BRA displacement at runtime to select the shift count.
    .rept 7
    lsr $B316
    ror $B317
    ror
    .endr
M25_0DF84:
    ldy #$02
    ora ($EC),y
    sta ($EC),y
    dey
    lda $B317
    ora ($EC),y
    sta ($EC),y
    dey
    lda $B316
    ora ($EC),y
    sta ($EC),y
    rts
M25_0DF9B_mergeCoverage:
    cla
    bra M25_0DFCF
    ; Patch the BRA displacement at runtime to select the shift count.
    .rept 7
    lsr $AA4D
    ror $AA4E
    ror
    .endr
M25_0DFCF:
    ldy #$02
    ora ($EE),y
    sta ($EE),y
    dey
    lda $AA4E
    ora ($EE),y
    sta ($EE),y
    dey
    lda $AA4D
    ora ($EE),y
    sta ($EE),y
    rts
.ends

.bank 50 slot 0
.org $0700
.section "M25_00E700_007A" force
M25_0E700:
    lda $2433
    cmp #$80
    bne M25_0E712
    lda $5CC1
    eor #$07
    sta $5CC1
    jmp $C9DE
M25_0E712:
    ldx $5BF3
    jmp $C9C7
    lda #$0C
    sta $5CC1
    stz $C929
    lda #$02
    rts
    ldx $5BF3
    bne M25_0E737
    lda #$0D
    sta $3EF8
    tii $A75A,$5CC2,$0003
    jmp $C978
M25_0E737:
    jmp $C96F
    tii $A75D,$5CC2,$0003
    tma #$40
    pha
    lda #$85
    tam #$40
    lda $3EF8
    sta $C929
    stz $3EF8
    jsr $CC42
    pla
    tam #$40
    st0 #$13
    rts
    jsr $3E9F
    sta.w $0003
    lda $C929
    stz $C929
    st0 #$10
    st1 #$00
    sta.w $0003
    st0 #$11
    st1 #$00
    st2 #$0C
    st0 #$12
    st1 #$FF
    st2 #$00
    rts
.ends

.bank 50 slot 0
.org $16E0
.section "M25_00F6E0_068C" force
M25_0F6E0_IndirectDispatch:
    jmp ($D6E3,x)
T25_ClockDispatch:
    .dw $D770,$D700,$D760
    .dsb 23,0
M25_0F700_CddaClock:
    tii $DB7F,$3F29,$0050
    tii $DF60,$3E90,$0069
    tii $DBCF,$5648,$0003
    tma #$20
    pha
    lda #$85
    tam #$20
    tii $D741,$A9C4,$0003
    tii $D744,$A4FD,$0003
    tii $D747,$A96A,$0003
    tii $D74A,$AC42,$0016
    pla
    tam #$20
    lda #$FF
    sta $3F3B
    rts
    jmp $3E90
    jsr $3E95
    jmp $3E9A
    lda $C929
    beq M25_0F75F
    cmp #$0E
    bne M25_0F759
    tst #$04,$C32C
    bne M25_0F75F
M25_0F759:
    phx
    ldx #$08
    jmp $3EAD
M25_0F75F:
    rts
    tii $DBD2,$5648,$0003
    stz $0C01
    stz $3EF6
    jmp $D9CA
    jsr $D795
    lda #$00
    adc #$00
    sta $3F3C
    rts
    jsr $DA2A
    bcc M25_0F788
    inc $DB28
    lda #$01
    sta $3F3B
M25_0F788:
    rts
    lda #$80
    sta $3EF6
    jsr $D77B
    stz $3EF6
    rts
    stz $DB20
    ldx $B2DF
    lda $DCA1,x
    cmp #$FF
    bne M25_0F7A9
    lda #$FF
    sta $3F3B
    bra M25_0F80E
M25_0F7A9:
    lda #$01
    sta $3F3B
    lda $DB28
    beq M25_0F7B8
    stz $DB28
    bra M25_0F7EF
M25_0F7B8:
    tst #$80,$3EF6
    bne M25_0F80E
    lda $DB26
    bne M25_0F7CF
    lda $DB25
    bmi M25_0F7E2
    beq M25_0F7E2
    jsr $D8CF
    bra M25_0F80E
M25_0F7CF:
    dec $DB27
    bne M25_0F80E
    stz $0C01
    stz $1403
    jsr $D9CA
    stz $DB25
    bra M25_0F80E
M25_0F7E2:
    tst #$FF,$3EF6
    bne M25_0F80E
    lda #$01
    sta $3EF6
    bra M25_0F80E
M25_0F7EF:
    lda #$FF
    sta $3F3B
    inc $DB20
    lda $DB1C
    sta $5034
    clc
    adc #$03
    sta $DB1E
    lda $DB1D
    sta $5035
    adc #$00
    sta $DB1F
M25_0F80E:
    ldx $B2DF
M25_0F811:
    lda $DB1F
    cmp $DCA1,x
    bcc M25_0F829
    bne M25_0F823
    lda $DB1E
    cmp $DC5D,x
    bcc M25_0F829
M25_0F823:
    inx
    stx $B2DF
    bra M25_0F811
M25_0F829:
    lda $DB1F
    cmp $DC19,x
    bcc M25_0F859
    bne M25_0F83B
    lda $DB1E
    cmp $DBD5,x
    bcc M25_0F859
M25_0F83B:
    lda $DB20
    beq M25_0F857
    lda $DC5D,x
    ldy $DCA1,x
    jsr $D884
    inx
    lda $DCE5,x
    ldy $DD29,x
    jsr $D88F
    dex
    jsr $D87A
M25_0F857:
    sec
    rts
M25_0F859:
    lda $DB20
    beq M25_0F878
    lda $DC19,x
    cmp #$FF
    beq M25_0F878
    tay
    lda $DBD5,x
    jsr $D884
    lda $DCE5,x
    ldy $DD29,x
    jsr $D88F
    jsr $D87A
M25_0F878:
    clc
    rts
    lda $3F3B
    cmp #$01
    bne M25_0F8CC
    jmp $D8CF
    sec
    sbc $DB1E
    pha
    tya
    sbc $DB1F
    bra M25_0F898
    sec
    sbc $5034
    pha
    tya
    sbc $5035
M25_0F898:
    bcc M25_0F8CD
    cmp #$02
    bcs M25_0F8CD
    sta $DB22
    lsr
    pla
    sta $DB21
    ror
    lsr
    sta $DB23
    lda $DB21
    sec
    sbc $DB23
    pha
    lda $DB22
    sbc #$00
    bne M25_0F8CD
    pla
    cmp #$04
    bcs M25_0F8C3
    lda #$01
    bra M25_0F8C4
M25_0F8C3:
    dea
M25_0F8C4:
    cmp $3F3B
    bcs M25_0F8CC
    sta $3F3B
M25_0F8CC:
    rts
M25_0F8CD:
    pla
    rts
    lda $DB25
    bmi M25_0F916
    lda $DB26
    bne M25_0F916
    lda $22A4
    bne M25_0F916
    lda $1800
    bmi M25_0F917
    lda $1802
    and #$1F
    sta $DB29
    sta $1802
    lda #$81
    sta $1801
    sta $1800
    stz $DB2B
    stz $DB2C
    stz $DB2D
    lda #$FF
    sta $DB2E
    lda #$40
    sta $DB2A
    lda #$04
    sta $DB27
    inc $DB26
    lda #$18
    jmp $D9C1
M25_0F916:
    rts
M25_0F917:
    lda #$FF
    sta $DB25
    rts
    phx
    phy
    stz $0C01
    stz $1403
    lda $DB26
    bne M25_0F92D
    jmp $D9BE
M25_0F92D:
    lda $1800
    and #$F8
    tax
    lda $DB2D
    beq M25_0F947
    txa
    and #$40
    bne M25_0F997
M25_0F93D:
    lda #$80
    trb $1802
    stz $DB2D
    bra M25_0F990
M25_0F947:
    txa
    bpl M25_0F9A2
    and #$40
    beq M25_0F997
    cpx #$D0
    bne M25_0F964
    ldx $DB2C
    cpx #$0A
    bcs M25_0F9B8
    lda $DB2F,x
    sta $1801
    inc $DB2C
    bra M25_0F981
M25_0F964:
    lda $1801
    cpx #$C8
    bne M25_0F97A
    ldx $DB2B
    cpx #$0A
    bcs M25_0F9B8
    sta $DB39,x
    inc $DB2B
    bra M25_0F981
M25_0F97A:
    cpx #$D8
    bne M25_0F981
    sta $DB2E
M25_0F981:
    lda #$80
    tsb $1802
    inc $DB2D
    lda $1800
    and #$40
    beq M25_0F93D
M25_0F990:
    lda #$40
    sta $DB2A
    bra M25_0F99C
M25_0F997:
    dec $DB2A
    beq M25_0F9B8
M25_0F99C:
    cla
    jsr $D9C1
    bra M25_0F9BE
M25_0F9A2:
    lda $DB2B
    cmp #$0A
    bne M25_0F9B8
    lda $DB2E
    bne M25_0F9B8
    jsr $D9D9
    bcc M25_0F9B8
    inc $DB28
    bra M25_0F9BB
M25_0F9B8:
    jsr $D917
M25_0F9BB:
    jsr $D9CA
M25_0F9BE:
    jmp $3F34
    sta $0C00
    lda #$01
    sta $0C01
    rts
    lda $DB26
    beq M25_0F9D8
    lda $DB29
    sta $1802
    stz $DB26
M25_0F9D8:
    rts
    lda $DB39
    bne M25_0FA28
    lda $DB3B
    cmp #$25
    bne M25_0FA28
    lda $DB3F
    jsr $DA7E
    cmp #$4B
    bcs M25_0FA28
    sta $DB24
    lda $DB3E
    jsr $DA7E
    cmp #$3C
    bcs M25_0FA28
    tay
    lda $DB3D
    cmp #$04
    bcs M25_0FA28
    tax
    lda $DA9C,y
    clc
    adc $DB24
    sta $DB24
    lda $DAD8,y
    adc #$00
    tay
    lda $DB24
    clc
    adc $DB14,x
    sta $DB1C
    tya
    adc $DB18,x
    sta $DB1D
    sec
    rts
M25_0FA28:
    clc
    rts
    lda $22A4
    bne M25_0FA28
    lda $1802
    pha
    lda $229B
    pha
    tii $20F8,$DB43,$0008
    tii $224C,$DB4B,$0034
    lda #$39
    sta.b $FA
    lda #$DB
    sta.b $FB
    jsr $E01E
    pha
    tii $DB4B,$224C,$0034
    tii $DB43,$20F8,$0008
    pla
    tax
    pla
    sta $229B
    pla
    and #$1F
    sta $1802
    cpx #$00
    bne M25_0FA28
    jsr $D9D9
    bcc M25_0FA28
    lda $DB25
    nop
    lda #$01
    sta $DB25
    rts
    pha
    lsr
    lsr
    lsr
    lsr
    tax
    pla
    and #$0F
    clc
    adc $DA8C,x
    rts
T25_BcdTens:
    BcdTens
    SectorLookup 60,75
    SectorLookup 4,4500
; Keep separate 16-bit CD and caption positions. freshPosition marks a new response.
T25_sampledPosition: .dw 0
T25_drawPosition: .dw 0
T25_freshPosition: .db 0
T25_pollDistance: .db 0
T25_pollDistanceHigh: .db 0
T25_pollQuarter: .db 0
T25_cdFrames: .db 0

T25_busInitialized: .db 0
T25_queryPending: .db 0

T25_queryFields: .db 0
T25_positionReply: .db 0
T25_savedSelection: .db 0
T25_selectRetries: .db 0
T25_transferOffset: .db 0
T25_commandOffset: .db 0
T25_ackPending: .db 0
T25_commandStatus: .db 0
T25_commandBytes: .db $DD,10,0,0,0,0,0,0,0,0
T25_subQ: .dsb 10,0
T25_savedParameters: .dsb 8,0
T25_savedCdWorkspace: .dsb $34,0
    pha
    tma #$40
    pha
    lda #$87
    tam #$40
    jmp $D91D
    ply
    plx
    pla
    tam #$40
    pla
    rti
T25_WorkerCountdown: .db 0
T25_WorkerSelection: .db 0
T25_PrimeFirstHold:
    jsr $5721
    php
    pha
    phx
    phy
    tma #$40
    pha
    lda #$87
    tam #$40
    jsr $D77B
    pla
    tam #$40
    ply
    plx
    pla
    plp
    rts
T25_RawBatRowStart:
    .assert T25_RawBatRowStart - M25_0F700_CddaClock == $DBAC - $D700
    tii $2004,$3F63,$0002
    txa
    asl
    sta $3F67
T25_RawBatRowOp:
    tia $FFFF,$0002,$0000
    ; After relocation to $3F56, $3F63 holds the source address and $3F67 the low length byte.
    .assert T25_RawBatRowOp - T25_RawBatRowStart == $3F62 - $3F56
    clc
    lda.b $04
    adc $3F67
    sta.b $04
    bcc M25_0FBCB
    inc.b $05
M25_0FBCB:
    clx
    jmp $5661
M25_RawBatTransferHook:
    .assert M25_RawBatTransferHook - T25_RawBatRowStart == $3F79 - $3F56
    jmp $3F56
M25_NativeRawBatTransfer:
    RestoreRowPrefix
T25_ShowTimeLo:
    .db $E0, $E9, $4D, $99, $7D, $EA, $F6, $FF, $89, $62, $F1, $4B, $E2, $92, $18, $DB
    .db $21, $CE, $93, $80, $FB, $6D, $0F, $EB, $74, $AE, $08, $2F, $C8, $64, $C2, $9D
    .db $59, $A6, $B0, $A9, $27, $A0, $B3, $72, $60, $D1, $7B, $DD, $73, $8D, $2C, $19
    .db $1D, $C6, $D3, $26, $B3, $D3, $F9, $5A, $00, $DC, $50, $8F, $38, $87, $E2, $94
    .db $9E, $8F, $8D, $FF
T25_ShowTimeHi:
    .db $01, $02, $03, $03, $04, $04, $05, $06, $07, $08, $08, $09, $09, $0A, $0B, $0B
    .db $0C, $0C, $0D, $0E, $0E, $0F, $10, $10, $11, $12, $13, $14, $14, $16, $16, $17
    .db $19, $19, $1A, $1B, $1C, $1C, $1D, $1E, $1F, $1F, $20, $20, $21, $22, $23, $24
    .db $25, $25, $26, $28, $28, $29, $2A, $2B, $2C, $2C, $2E, $33, $34, $35, $35, $36
    .db $37, $38, $39, $FF
T25_HideTimeLo:
    .db $65, $28, $8B, $60, $C9, $55, $B8, $26, $FE, $B2, $2D, $B2, $42, $DD, $9A, $06
    .db $9A, $64, $0A, $E1, $46, $F5, $96, $5F, $6E, $E4, $A3, $A2, $AA, $AE, $69, $D5
    .db $8F, $8B, $67, $0C, $82, $8E, $48, $37, $B0, $2D, $C8, $62, $70, $FF, $10, $8B
    .db $B3, $BE, $C3, $82, $A6, $C4, $41, $C8, $92, $EA, $92, $11, $28, $D2, $82, $46
    .db $54, $39, $3B, $FF
T25_HideTimeHi:
    .db $02, $03, $03, $04, $04, $05, $06, $07, $07, $08, $09, $09, $0A, $0A, $0B, $0C
    .db $0C, $0D, $0E, $0E, $0F, $0F, $10, $11, $12, $12, $13, $14, $15, $16, $17, $18
    .db $19, $1A, $1B, $1C, $1C, $1D, $1E, $1F, $1F, $20, $20, $21, $22, $22, $24, $24
    .db $25, $26, $27, $28, $29, $2A, $2B, $2B, $2C, $2D, $2E, $34, $35, $35, $36, $37
    .db $38, $39, $3A, $FF
T25_PrepareTimeLo:
    .db $6E, $77, $DA, $27, $09, $77, $84, $8C, $17, $F0, $7F, $D8, $6F, $20, $A5, $68
    .db $AE, $5B, $21, $0D, $89, $FB, $9E, $78, $02, $3C, $95, $BB, $55, $F1, $50, $2A
    .db $E7, $33, $3E, $37, $B5, $2E, $41, $FF, $ED, $5F, $09, $6B, $02, $1B, $B9, $A7
    .db $AA, $53, $60, $B3, $41, $60, $86, $E7, $8D, $6A, $DD, $1C, $C5, $14, $6F, $21
    .db $2C, $1C, $1A, $FF
T25_PrepareTimeHi:
    .db $01, $02, $02, $03, $04, $04, $05, $06, $07, $07, $08, $08, $09, $0A, $0A, $0B
    .db $0B, $0C, $0D, $0E, $0E, $0E, $0F, $10, $11, $12, $12, $13, $14, $15, $16, $17
    .db $18, $19, $1A, $1B, $1B, $1C, $1D, $1D, $1E, $1F, $20, $20, $21, $22, $22, $23
    .db $24, $25, $26, $27, $28, $29, $2A, $2A, $2B, $2C, $2D, $33, $33, $35, $35, $36
    .db $37, $38, $39
.ends

.bank 50 slot 0
.org $1F60
.section "M25_00FF60_0069" force
M25_0FF60:
    phx
    ldx #$00
    bra M25_0FF7D
    phx
    ldx #$02
    bra M25_0FF7D
    phx
    ldx #$04
    bra M25_0FF7D
    sta.w $0003
    lda $3EF8
    beq M25_0FF7C
    phx
    ldx #$06
    bra M25_0FF7D
M25_0FF7C:
    rts
M25_0FF7D:
    tma #$20
    pha
    lda #$87
    tam #$20
    jsr $3EC2
    sta $3EF7
    pla
    tam #$20
    plx
    lda $3EF7
    rts
    jmp ($3EC5,x)
T25_GraphicsProtectionCalls:
    .dw $A700,$A718,$A723,$A73A,$A760
T25_RetryCdInAnimationWait:
    tst #$01,$3EF6
    beq M25_0FFC3
    lda $297A
    bmi M25_0FFC3
    php
    pla
    pha
    and #$04
    bne M25_0FFC2
    phx
    phy
    tma #$40
    pha
    lda #$87
    tam #$40
    jsr $D789
    pla
    tam #$40
    ply
    plx
M25_0FFC2:
    plp
M25_0FFC3:
    jmp $7BF7
    .db $00, $00, $00
.ends

; ===== Module 24 / sector 1922 =====

.bank 51 slot 0
.org $0001
.section "M24_000001_0010" force
M24_00001:
    tma #$20
    pha
    lda #$86
    tam #$20
    jsr $A000
    pla
    tam #$20
    jmp $7FCF
.ends

.bank 51 slot 0
.org $0A00
.section "M24_000A00_00A0" force
M24_00A00_primeDuringSchoolHold:
    stz.b $03
    stz.b $02
    php
    pha
    phx
    phy
    tma #$40
    pha
    lda #$7F
    tam #$40
    jsr $DE8B
    pla
    tam #$40
    ply
    plx
    pla
    plp
    jmp $523F
    .db $FF, $FF, $FF, $FF
M24_00A20_schoolWideTransition:
    tii $4A94,$508E,$0003
    tii $4A97,$50BD,$0003
    st0 #$06
    st1 #$50
    st2 #$00
    st0 #$05
    st1 #$8C
    st0 #$08
    st1 #$49
    st2 #$00
    st0 #$0C
    st1 #$02
    st2 #$0F
    st0 #$0D
    st1 #$EF
    st2 #$00
    inc $7DA6
    rts
M24_00A4E_schoolGuardSprite:
    and #$BF
    ora #$04
    sta.w $0002
    rts
M24_00A56_schoolRasterIrq:
    lda.w $0000
    sta.b $01
    bit #$04
    beq M24_00A8B_schoolNativeIrq
    tii $4A9A,$508E,$0003
    tii $4A9D,$50BD,$0003
    st0 #$05
    lda.b $F3
    and.b $24
    sta.w $0002
    st0 #$06
    st1 #$00
    st2 #$01
    lda.b $33
    sta.w $0000
    lda.b $01
    and #$FB
    sta.b $01
    and #$28
    beq M24_00A91
M24_00A8B_schoolNativeIrq:
    stz $22D2
    jmp $5096
M24_00A91:
    jmp $51BC
    jmp $4A56
    jsr $4A4E
    stz $22D2
    sta.w $0002
.ends

.bank 51 slot 0
.org $1033
.section "M24_001033_0003" force
M24_01033:
    jmp $4001
.ends

.bank 52 slot 0
.org $00BC
.section "M24_0020BC_000E" force
M24_020BC:
    ldy #$FF
    jsr $5020
    bra <($20CA-$20C3)
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.ends

.bank 52 slot 0
.org $08BF
.section "M24_0028BF_0003" force
M24_028BF:
    lda $2409
.ends

.bank 52 slot 0
.org $090C
.section "M24_00290C_0003" force
M24_0290C:
    jmp $8244
.ends

.bank 52 slot 0
.org $0948
.section "M24_002948_0003" force
M24_02948:
    jsr $84A7
.ends

.bank 52 slot 0
.org $1DA0
.section "M24_003DA0_000D" force
M24_03DA0:
    jsr $7DFE
    jmp $7D23
    .db $00
    jsr $E087
    jmp $7DFE
.ends

.bank 52 slot 0
.org $1DF2
.section "M24_003DF2_0092" force
M24_03DF2_activateSchoolWindow:
    lda $7DA6
    bne M24_03DFA_schoolAnimationStatus
    clc
    bsr M24_03E04_mappedSchoolOperation
M24_03DFA_schoolAnimationStatus:
    lda $297A
    rts
M24_03DFE_releaseSchoolWindow:
    lda $7DA6
    beq M24_03E14_schoolWindowReleased
    sec
M24_03E04_mappedSchoolOperation:
    php
    sei
    tma #$40
    pha
    lda #$7D
    tam #$40
    jsr $D000
M24_03E10_restoreSchoolBank:
    pla
    tam #$40
    plp
M24_03E14_schoolWindowReleased:
    rts
M24_03E15_selectSceneScrollPath:
    lda $7DA6
    beq M24_03E28_nativeSceneScroll
    tma #$40
    pha
    lda #$7D
    tam #$40
    jsr $D0A9
    pla
    tam #$40
    rts
M24_03E28_nativeSceneScroll:
    jmp $7D77
M24_03E2B_fillStartupSchoolBat:
    php
    sei
    tma #$40
    pha
    lda #$7D
    tam #$40
    jmp $D1D1
M24_03E37_schoolBridgeEnd:
    .db $00
M24_03E38_fifthScrollBridge:
    tma #$40
    pha
    lda #$7D
    tam #$40
    jsr $C8DA
    pla
    tam #$40
    rts
M24_03E46_lateBackdropPalette:
    lda $7E78
    bne M24_03E51_lateBackdropMirror
    stz $0402
    jmp $50C8
M24_03E51_lateBackdropMirror:
    lda $2649
    pha
    lda $264A
    pha
    tii $264B,$2649,$0002
    stz $0402
    stz $0403
    tia $244B,$0404,$0400
    pla
    sta $264A
    pla
    sta $2649
    jmp $50D2
    .db $00
    jsr $548E
    rmb7 $F3
    rts
    ora #$04
    sta.w $0002
.ends

.bank 53 slot 0
.org $0019
.section "M24_004019_0003" force
M24_04019:
    jsr $7E2B
.ends

.bank 53 slot 0
.org $0101
.section "M24_004101_000A" force
M24_04101:
    jsr $5000
    ldy #$01
    ldx #$00
    jsr $4A00
.ends

.bank 53 slot 0
.org $0167
.section "M24_004167_0003" force
M24_04167:
    jsr $7DF2
.ends

.bank 53 slot 0
.org $0216
.section "M24_004216_0002" force
M24_04216:
    ldx #$0E
.ends

.bank 53 slot 0
.org $03CA
.section "M24_0043CA_0003" force
M24_043CA:
    jsr $5BE0
.ends

.bank 53 slot 0
.org $048F
.section "M24_00448F_0003" force
M24_0448F:
    jsr $7EBC
.ends

.bank 53 slot 0
.org $04B0
.section "M24_0044B0_0002" force
M24_044B0:
    ldx #$37
.ends

.bank 53 slot 0
.org $0509
.section "M24_004509_0003" force
M24_04509:
    jsr $83B4
.ends

.bank 53 slot 0
.org $0619
.section "M24_004619_0003" force
M24_04619:
    jsr $5BE0
.ends

.bank 53 slot 0
.org $0747
.section "M24_004747_0003" force
M24_04747:
    jsr $5BE0
.ends

.bank 53 slot 0
.org $07F6
.section "M24_0047F6_0003" force
M24_047F6:
    jsr $DE7F
.ends

.bank 53 slot 0
.org $0823
.section "M24_004823_0003" force
M24_04823:
    jsr $5BE0
.ends

.bank 53 slot 0
.org $08B6
.section "M24_0048B6_0003" force
M24_048B6:
    jsr $DE92
.ends

.bank 53 slot 0
.org $095C
.section "M24_00495C_0003" force
M24_0495C:
    jsr $5BE0
.ends

.bank 53 slot 0
.org $0995
.section "M24_004995_0003" force
M24_04995:
    jsr $5BE0
.ends

.bank 53 slot 0
.org $09CA
.section "M24_0049CA_0003" force
M24_049CA:
    jsr $5BE0
.ends

.bank 53 slot 0
.org $0A65
.section "M24_004A65_0003" force
M24_04A65:
    jsr $5BE0
.ends

.bank 53 slot 0
.org $0B45
.section "M24_004B45_001C" force
M24_04B45:
    sei
    ldy #$03
    jsr $5020
    cli
    bra M24_04B50
    nop
    nop
M24_04B50:
    lda #$C0
    trb.b $F3
    lda #$01
    sta $22D2
M24_04B59:
    lda $22D2
    bne M24_04B59
    jsr $5BE0
.ends

.bank 53 slot 0
.org $0C64
.section "M24_004C64_0003" force
M24_04C64:
    jsr $5BE0
.ends

.bank 53 slot 0
.org $0DAF
.section "M24_004DAF_0003" force
M24_04DAF:
    jsr $5BE0
.ends

.bank 53 slot 0
.org $0E8A
.section "M24_004E8A_000B" force
M24_04E8A:
    sei
    ldy #$03
    jsr $5020
    cli
    bra <($4E95-$4E93)
    nop
    nop
.ends

.bank 53 slot 0
.org $0F12
.section "M24_004F12_0003" force
M24_04F12:
    jsr $5BE0
.ends

.bank 53 slot 0
.org $0F8F
.section "M24_004F8F_0013" force
M24_04F8F:
    sei
    lda #$00
    sta.b $08
    lda #$C5
    sta.b $09
    ldy #$04
    jsr $5020
    cli
    bra <($4FA2-$4FA0)
    nop
    nop
.ends

.bank 53 slot 0
.org $0FC0
.section "M24_004FC0_0013" force
M24_04FC0:
    sei
    lda #$80
    sta.b $08
    lda #$C5
    sta.b $09
    ldy #$04
    jsr $5020
    cli
    bra <($4FD3-$4FD1)
    nop
    nop
.ends

.bank 53 slot 0
.org $0FF1
.section "M24_004FF1_0013" force
M24_04FF1:
    sei
    lda #$00
    sta.b $08
    lda #$C6
    sta.b $09
    ldy #$04
    jsr $5020
    cli
    bra <($5004-$5002)
    nop
    nop
.ends

.bank 53 slot 0
.org $1025
.section "M24_005025_0003" force
M24_05025:
    jsr $5BE0
.ends

.bank 53 slot 0
.org $11B3
.section "M24_0051B3_0013" force
M24_051B3:
    sei
    lda #$80
    sta.b $08
    lda #$C6
    sta.b $09
    ldy #$04
    jsr $5020
    cli
    bra <($51C6-$51C4)
    nop
    nop
.ends

.bank 53 slot 0
.org $11E4
.section "M24_0051E4_0013" force
M24_051E4:
    sei
    lda #$00
    sta.b $08
    lda #$C7
    sta.b $09
    ldy #$04
    jsr $5020
    cli
    bra <($51F7-$51F5)
    nop
    nop
.ends

.bank 53 slot 0
.org $1220
.section "M24_005220_0003" force
M24_05220:
    jsr $5BE0
.ends

.bank 53 slot 0
.org $135B
.section "M24_00535B_0003" force
M24_0535B:
    jsr $5BE0
.ends

.bank 53 slot 0
.org $13FD
.section "M24_0053FD_0002" force
M24_053FD:
    lda #$40
.ends

.bank 53 slot 0
.org $1427
.section "M24_005427_0003" force
M24_05427:
    jsr $7E79
.ends

.bank 53 slot 0
.org $1535
.section "M24_005535_0003" force
M24_05535:
    jsr $8338
.ends

.bank 53 slot 0
.org $154E
.section "M24_00554E_0003" force
M24_0554E:
    jsr $8369
.ends

.bank 53 slot 0
.org $164F
.section "M24_00564F_0002" force
M24_0564F:
    lda #$F0
.ends

.bank 53 slot 0
.org $1675
.section "M24_005675_0025" force
M24_05675:
    sei
    lda #$80
    sta.b $08
    lda #$C7
    sta.b $09
    ldy #$04
    jsr $5020
    cli
    bra M24_05688
    nop
    nop
M24_05688:
    ldy #$03
    ldx #$1E
    jsr $523B
    lda #$C0
    trb.b $F3
    sei
    jsr $8048
    nop
    nop
    nop
.ends

.bank 53 slot 0
.org $16B2
.section "M24_0056B2_000E" force
M24_056B2:
    jsr $5BE0
    stz.b $38
    lda #$01
    sta.b $39
    stz.b $34
    jsr $80AE
.ends

.bank 53 slot 0
.org $1755
.section "M24_005755_0003" force
M24_05755:
    jsr $8407
.ends

.bank 53 slot 0
.org $17D4
.section "M24_0057D4_0003" force
M24_057D4:
    jsr $8411
.ends

.bank 53 slot 0
.org $17F1
.section "M24_0057F1_0003" force
M24_057F1:
    jsr $5BE0
.ends

.bank 53 slot 0
.org $18F7
.section "M24_0058F7_0003" force
M24_058F7:
    jsr $5018
.ends

.bank 53 slot 0
.org $1CE9
.section "M24_005CE9_0001" force
M24_05CE9:
    .db $76
.ends

.bank 53 slot 0
.org $1D0D
.section "M24_005D0D_0001" force
M24_05D0D:
    .db $76
.ends

.bank 54 slot 0
.org $1E7F
.section "M24_009E7F_0026" force
; Keep the umbrella sprite slot outside the caption list.
M24_09E7F_reserveReikoUmbrellaSat:
    php
    sei
    tii $3900,$39C0,$0008
    stz $3900
    stz $3901
    plp
    jmp $7A79
M24_09E92_releaseReikoUmbrellaSat:
    php
    sei
    tii $39C0,$3900,$0008
    stz $39C0
    stz $39C1
    plp
    jmp $5BE0
.ends

.bank 55 slot 0
.org $0000
.section "M24_00A000_0119" force
M24_0A000_armClosingBackdrop:
    stz $264B
    stz $264C
    jsr $805B
    st0 #$05
    st1 #$CC
    lda.b $33
    sta.w $0000
    rts
M24_0A013_configureNativeBackdropLine:
    tii $80A8,$508E,$0003
    st0 #$06
    st1 #$FF
    st2 #$00
    rts
M24_0A021_closingBackdropIrq:
    lda.w $0000
    sta.b $01
    and #$04
    beq M24_0A057_closingBackdropNativeIrq
    jsr $8167
    lda #$FF
    sta $0402
    stz $0403
    tia $264B,$0404,$0002
    tia $264B,$0404,$0002
    lda $8153
    bne M24_0A04F_closingBackdropStatus
    tii $80AB,$508E,$0003
M24_0A04F_closingBackdropStatus:
    lda.b $01
    and #$FB
    sta.b $01
    beq M24_0A05D_closingBackdropRasterOnly
M24_0A057_closingBackdropNativeIrq:
    stz $22D2
    jmp $5096
M24_0A05D_closingBackdropRasterOnly:
    jmp $51BC
M24_0A060_closingBackdropJump:
    jmp $8069
M24_0A063_nativeIrqPrologue:
    stz $22D2
M24_0A066_prepareFinalTopMargin:
    php
    sei
    phx
    st0 #$00
    st1 #$20
    st2 #$03
    st0 #$02
    ldx #$E0
    jsr $8131
    lda.b $33
    sta.w $0000
    plx
    plp
    jmp $76C3
M24_0A080_prepareFinalLateBat:
    jsr $CD00
    lda #$10
    sta $8150
    lda #$05
    sta $8151
    lda #$08
    jsr $8109
    lda #$08
    sta $8150
    lda #$06
    sta $8151
    lda #$10
    jsr $8109
    st0 #$08
    st1 #$C9
    st2 #$00
    tii $814C,$50A5,$0002
    inc $8153
    jsr $805B
    tii $8154,$50BD,$0003
    lda.b $33
    sta.w $0000
    rts
M24_0A0C1_fillFinalMarginRows:
    sta $8152
    ldy #$08
M24_0A0C6_fillFinalMarginRow:
    st0 #$00
    lda $8150
    sta.w $0002
    lda $8151
    sta.w $0003
    st0 #$02
    ldx $8152
    jsr $8131
    clc
    lda $8150
    adc #$20
    sta $8150
    dey
    bne M24_0A0C6_fillFinalMarginRow
    rts
M24_0A0E9_fillFinalMarginWords:
    st1 #$FF
    st2 #$F0
    dex
    bne M24_0A0E9_fillFinalMarginWords
    rts
M24_0A0F1_publishFinalByr:
    lda $2434
    bne M24_0A103_finalByrReady
    st0 #$08
    st1 #$C9
    st2 #$FF
    tii $814E,$50A5,$0002
M24_0A103_finalByrReady:
    rts
M24_0A104_finalByrScrollTarget:
    .dw $8139
M24_0A106_finalRegularScrollTarget: .dw $7E15
M24_0A108_finalMarginLow: .db 0
M24_0A109_finalMarginHigh: .db 0
M24_0A10A_finalMarginWidth: .db 0
M24_0A10B_finalBackdropActive: .db 0
    jsr $7E7F
    st0 #$05
    lda.b $F3
    and.b $24
    sta.w $0002
    rts
.ends

.bank 55 slot 0
.org $0800
.section "M24_00A800_0261" force
M24_0A800:
    lda $8153
    bne M24_0A80D
    ldx #$23
M24_0A807:
    dex
    bne M24_0A807
    bit.b $33
    rts
M24_0A80D:
    ldx #$1F
M24_0A80F:
    dex
    bne M24_0A80F
    lda $264B
    and #$07
    asl
    tax
    jmp ($8183,x)
T24_FadeDelayDispatch:
    .dw $819A,$819F,$8193,$8199,$819A,$819A,$8199,$8195
    nop
    nop
    nop
    nop
    nop
    rts
    nop
    nop
    nop
    pha
    pla
    rts
    nop
    csh
    rts
    nop
    nop
M24_0A83D_stageClosingEdgePattern:
    stz.b $03
    stz.b $02
    phx
    phy
    ldy #$00
M24_0A845_stageClosingPatternCell:
    php
    sei
    st0 #$01
    lda $8224,y
    sta.w $0002
    lda $8225,y
    sta.w $0003
    st0 #$00
    lda $822C,y
    sta.w $0002
    lda $822D,y
    sta.w $0003
    st0 #$02
    ldx #$40
M24_0A867_stageClosingPatternWord:
    lda.w $0002
    and #$80
    sta.w $0002
    lda.w $0003
    sta.w $0003
    dex
    bne M24_0A867_stageClosingPatternWord
    lda.b $33
    sta.w $0000
    plp
    iny
    iny
    cpy #$08
    bne M24_0A845_stageClosingPatternCell
    ply
    plx
    jmp $523F
M24_0A889_projectFirstClosingSat:
    php
    sei
    phy
    ldy #$00
M24_0A88E_hideClosingSlot:
    st0 #$00
    lda $8234,y
    sta.w $0002
    st2 #$0C
    st0 #$02
    st1 #$00
    st2 #$00
    iny
    cpy #$0A
    bne M24_0A88E_hideClosingSlot
    st0 #$00
    st1 #$84
    st2 #$0C
    st0 #$02
    tia $823E,$0002,$0006
    lda.b $33
    sta.w $0000
    ply
    plp
    inc $2066
    rts
M24_0A8BD_closingSourceCells:
    .dw $3440, $34C0, $3540, $35C0
M24_0A8C5_closingClippedCells:
    .db $00, $0A, $80, $0A, $00, $0B, $80, $0B
M24_0A8CD_closingHiddenSlots:
    .db $00, $04, $08, $80, $88, $8C, $90, $94, $98, $9C
M24_0A8D7_closingClippedSlot:
    .dw $00B7, $00D7, $0050
M24_0A8DD_computeMaskRow:
    lda.b $04
    sta $8289
    sta $8293
    lda.b $05
    sta $828A
    sta $8294
    lda.b $06
    sta $828C
    sta $8296
    lda.b $07
    sta $828D
    sta $8297
    lda.b $08
    sta $828F
    sta $8299
    lda.b $09
    sta $8290
    sta $829A
    ldy #$08
    tst #$FE,$2AEE
    bne M24_0A918_maskRowPace
    ldy #$09
    nop
M24_0A918_maskRowPace:
    dey
    bne M24_0A918_maskRowPace
    lda $2AF1
    lsr
    tax
    cly
M24_0A921_maskRowFirstRead:
    lda $C000,y
M24_0A924_maskRowFirstAnd:
    and $A000,y
M24_0A927_maskRowFirstStore:
    sta $A000,y
    iny
M24_0A92B_maskRowSecondRead:
    lda $C000,y
M24_0A92E_maskRowSecondAnd:
    and $A000,y
M24_0A931_maskRowSecondStore:
    sta $A000,y
    iny
    dex
    bne M24_0A921_maskRowFirstRead
    jmp $6923
M24_0A93B_maskPairPhase:
    lda $2AEE
    cmp #$07
    beq M24_0A948_pairedMaskPhase
    cmp #$04
    beq M24_0A948_pairedMaskPhase
    clc
    rts
M24_0A948_pairedMaskPhase:
    sec
    rts
M24_0A94A_writeMaskPairs:
    jsr $82A2
    bcs M24_0A983_writeHalfPairedMaskPages
    cmp #$06
    beq M24_0A983_writeHalfPairedMaskPages
    cmp #$01
    beq M24_0A95C_stageLastMaskPrefix
    lda #$1D
    sta.b $D4
    rts
M24_0A95C_stageLastMaskPrefix:
    lda #$08
    sta.b $D4
    jsr $6970
    sei
    st0 #$00
    st1 #$00
    st2 #$7C
    st0 #$02
    tia $A800,$0002,$0080
    st0 #$00
    st1 #$45
    st0 #$02
    tia $A88A,$0002,$0016
    jmp $84F6
M24_0A983_writeHalfPairedMaskPages:
    lda #$08
    sta.b $D4
    jsr $6970
    lda #$08
    sta.b $D4
M24_0A98E:
    cly
M24_0A98F:
    sei
    st0 #$00
    lda.b $D0
    sta.w $0002
    lda.b $D1
    sta.w $0003
    st0 #$02
    lda ($04),y
    sta.w $0002
    iny
    lda ($04),y
M24_0A9A6_storeFirstMaskWordHigh:
    sta.w $0003
    iny
    lda ($04),y
    sta.w $0002
    iny
    lda ($04),y
M24_0A9B2_storeSecondMaskWordHigh:
    sta.w $0003
    iny
    cli
    clc
    lda.b $D0
    adc #$02
    sta.b $D0
    bcc M24_0A9C2_maskPairNextWord
    inc.b $D1
M24_0A9C2_maskPairNextWord:
    cpy #$00
    bne M24_0A98F
    inc.b $05
    dec.b $D4
    bne M24_0A98E
    lda #$0D
    sta.b $D4
    rts
M24_0A9D1_setNativeFadeRaster:
    php
    sei
    tii $83AA,$508E,$0003
    tii $8154,$50BD,$0003
    tii $83B0,$5C67,$0002
    st0 #$06
    st1 #$F3
    st2 #$00
    st0 #$05
    lda.b $F3
    and.b $24
    ora #$04
    sta.w $0002
    lda.b $33
    sta.w $0000
    plp
    jmp $7C9F
M24_0AA02_restoreNativeFadeInterrupt:
    php
    sei
    tii $80AB,$508E,$0003
    tii $83AD,$50BD,$0003
    tii $83B2,$5C67,$0002
    jsr $8157
    lda.b $33
    sta.w $0000
    plp
    jmp $7A61
M24_0AA25_nativeFadeRasterIrq:
    lda.w $0000
    bit #$04
    bne M24_0AA32_nativeFadeRasterTick
    and #$DF
    beq M24_0AA3E_nativeFadePhysicalBlank
    bra M24_0AA39_forwardNativeFadeIrq
M24_0AA32_nativeFadeRasterTick:
    jmp $83DE
M24_0AA35_dispatchFadeRasterTick:
    and #$FB
    ora #$20
M24_0AA39_forwardNativeFadeIrq:
    sta.b $01
    jmp $809F
M24_0AA3E_nativeFadePhysicalBlank:
    stz.b $01
    jmp $51BC
M24_0AA43_nativeFadeRasterJump:
    jmp $838C
M24_0AA46_nativeFadeCr:
    sta.w $0002
M24_0AA49_fadeSpriteYTarget:
    .dw $83CA
M24_0AA4B_projectedSpriteYTarget: .dw $7DAD
M24_0AA4D_installFadeHelpers:
    tma #$20
    pha
    lda #$85
    tam #$20
    tii $AC00,$83CA,$013F
    pla
    tam #$20
    jmp $5BE0
.ends

.bank 55 slot 0
.org $0C00
.section "M24_00AC00_1380" force
M24_0AC00:
    lda ($14),y
    sec
    sbc.b $56,x
    sta.w $0002
    iny
    lda ($14),y
    sbc.b $57,x
    sta.w $0003
    iny
    jmp $5C77
M24_0AC14_synchronizeFadePalette:
    pha
    and #$08
    beq M24_0AC39_dispatchSynchronizedFade
    lda $264C
    cmp #$01
    bne M24_0AC39_dispatchSynchronizedFade
    lda $264B
    cmp #$24
    beq M24_0AC31
    cmp #$FF
    bne M24_0AC39_dispatchSynchronizedFade
    ldx #$0D
    bit.b $33
    bra M24_0AC36_waitFadePalette
M24_0AC31:
    ldx #$0B
    sxy
    cla
    sxy
M24_0AC36_waitFadePalette:
    dex
    bne M24_0AC36_waitFadePalette
M24_0AC39_dispatchSynchronizedFade:
    pla
    jmp $839C
M24_0AC3D_enableFullFadeSat:
    tii $841B,$5C46,$0003
    jmp $7C9F
M24_0AC47_disableFullFadeSat:
    tii $841E,$5C46,$0003
    jmp $5712
M24_0AC51_fullFadeSatJump:
    jmp $8422
M24_0AC54_normalFadeSatCall:
    jsr $7E90
M24_0AC57_lastFullFadeShade:
    .db $00
M24_0AC58_selectFullFadeSat:
    lda $264B
    cmp $8421
    beq M24_0AC6F_keepFullFadeSat
    sta $8421
    cmp #$DB
    beq M24_0AC76_confirmFullFadeSat
    cmp #$6D
    beq M24_0AC76_confirmFullFadeSat
    cmp #$FF
    beq M24_0AC76_confirmFullFadeSat
M24_0AC6F_keepFullFadeSat:
    jsr $7E90
    nop
    jmp $5C4A
M24_0AC76_confirmFullFadeSat:
    lda.b $52
    ora.b $53
    ora.b $54
    ora.b $55
    ora.b $56
    ora.b $57
    ora.b $58
    ora.b $59
    bne M24_0AC6F_keepFullFadeSat
    st0 #$00
    st1 #$00
    st2 #$0C
    st0 #$02
    tia $3800,$0002,$0200
    lda $8421
    cmp #$DB
    bne M24_0ACA6
    ldy #$03
    lda #$78
    csh
    jmp $8481
M24_0ACA6:
    cmp #$FF
    beq M24_0ACB3
    ldy #$03
    lda #$57
    csh
    nop
    jmp $8481
M24_0ACB3:
    ldy #$03
    lda #$5D
M24_0ACB7_paceFullFadeSatPages:
    clx
M24_0ACB8_paceFullFadeSatPage:
    dex
    bne M24_0ACB8_paceFullFadeSatPage
    dey
    bne M24_0ACB7_paceFullFadeSatPages
    tax
M24_0ACBF_paceFullFadeSatTail:
    dex
    bne M24_0ACBF_paceFullFadeSatTail
    stz.b $14
    lda #$39
    sta.b $15
    stz.b $1E
    stz.b $1F
    clx
    lda.b $68
    beq M24_0ACD3
    ldx #$02
M24_0ACD3:
    cly
    st0 #$13
    st1 #$00
    lda #$0C
    jmp $5CC2
    lda $2AEE
    cmp #$03
    bne M24_0ACE9
    ldy #$05
M24_0ACE6:
    dey
    bne M24_0ACE6
M24_0ACE9:
    jsr $695A
    php
    pha
    phx
    phy
    ldx $2AEE
    ldy $84E5,x
M24_0ACF6:
    clx
M24_0ACF7:
    dex
    bne M24_0ACF7
    dey
    bne M24_0ACF6
    ldy $2AEE
    ldx $84ED,y
M24_0AD03_maskTransferPaceTail:
    dex
    bne M24_0AD03_maskTransferPaceTail
    ldy #$FE
    lda $2AEE
    cmp #$08
    beq M24_0AD13
    cmp #$05
    bne M24_0AD14
M24_0AD13:
    cly
M24_0AD14:
    sty $8277
    ply
    plx
    pla
    plp
    rts
; Copying $AC00 to $83CA places the two tables at $84E6 and $84EE.
; The selector at $2AEE starts at one, so index from $84E5,X and $84ED,Y.
; Matching entries give the full page count and remaining byte count for one transfer.
M24_0AD1C_maskTransferPageCounts:
    .db $18,$19,$19,$28,$19,$28,$28,$19
M24_0AD24_maskTransferTailCounts:
    .db $D2,$A7,$A3,$51,$A7,$A7,$50,$A7
M24_0AD2C_stageLastMaskRightPlane:
    st0 #$00
    st1 #$58
    st0 #$02
    tia $A8B0,$0002,$0010
    cli
    lda #$15
    sta.b $D4
    rts
    .db $FF ; last byte before snapshot patterns at $CD40
; Native prerendered Japanese captions. Korean mode bypasses earlyPixels.
; Each 16x16 sprite stores coverage (ink and one-pixel outline) followed by ink shared by planes 1-3.
; Rows are little-endian words with bit 15 on the left. The native program reuses this bank.
T24_EarlyPatterns:
T24_EarlyCell00: ; $CD40
    .dw $0000,$0000,$1C00,$7F80,$7F80,$7F80,$3FC0,$3FEF,$7FFF,$FFFF,$FF77,$FFF0,$FFF0,$FFE0,$7FC0,$0000 ; coverage
    .dw $0000,$0000,$0000,$0800,$2B00,$1C00,$0900,$0F80,$1947,$2A22,$4A20,$4C20,$5840,$2480,$0000,$0000 ; ink
T24_EarlyCell01: ; $CD80
    .dw $0000,$001C,$001E,$001E,$007E,$007E,$00FE,$FFFE,$FFFF,$FF7F,$003F,$003C,$003F,$001F,$000F,$0000 ; coverage
    .dw $0000,$0000,$0008,$0004,$0004,$0038,$000C,$0048,$FE38,$000E,$0010,$0010,$0008,$0007,$0000,$0000 ; ink
T24_EarlyCell02: ; $CDC0
    .dw $0000,$01F0,$01FC,$01FC,$00FC,$07FC,$07FE,$E7DE,$F00E,$F01E,$701E,$F03C,$F0FC,$E0F8,$C0F0,$0000 ; coverage
    .dw $0000,$0000,$00E0,$0018,$0000,$0070,$0388,$0004,$4004,$2004,$2008,$2008,$4010,$8060,$0000,$0000 ; ink
T24_EarlyCell03: ; $CE00
    .dw $0000,$000F,$000F,$000F,$000F,$000F,$000F,$000F,$000F,$000F,$700F,$780F,$780F,$380E,$000E,$0000 ; coverage
    .dw $0000,$0000,$0007,$0004,$0004,$0005,$0005,$0005,$0004,$0004,$0004,$2007,$1004,$0004,$0000,$0000 ; ink
T24_EarlyCell04: ; $CE40
    .dw $0000,$FF00,$FF00,$FF00,$FF00,$FF00,$FF80,$FF9F,$FFFF,$FFFF,$FFF9,$FF83,$FF8F,$0E0F,$0E0F,$0000 ; coverage
    .dw $0000,$0000,$9E00,$A200,$D400,$0800,$1600,$6500,$BE0F,$A470,$A400,$7F00,$0401,$0406,$0000,$0000 ; ink
T24_EarlyCell05: ; $CE80
    .dw $0000,$0000,$00FE,$0FFE,$0FFE,$0FFC,$00F0,$81E0,$C1E0,$C1C0,$C1C0,$C1E0,$C1FC,$80FC,$007C,$0000 ; coverage
    .dw $0000,$0000,$0000,$007C,$0798,$0020,$0040,$0040,$0080,$8080,$8080,$8080,$0040,$0038,$0000,$0000 ; ink
T24_EarlyCell06: ; $CEC0
    .dw $0000,$0000,$1E03,$1FEF,$7FEF,$7FFF,$FFF7,$FFF3,$FFE7,$7FC7,$7FE7,$7FE0,$7FE0,$7F80,$3F80,$0000 ; coverage
    .dw $0000,$0000,$0000,$0C01,$04C4,$2303,$1E21,$43C1,$3F01,$0083,$1F80,$20C0,$2000,$1F00,$0000,$0000 ; ink
T24_EarlyCell07: ; $CF00
    .dw $0000,$0000,$C000,$FC00,$FC00,$FC0E,$FC7F,$FE7F,$FF7F,$EFFF,$87FF,$1FFF,$FF1F,$FE0E,$F80E,$0000 ; coverage
    .dw $0000,$0000,$0000,$8000,$B800,$C000,$0004,$3832,$C417,$0218,$0270,$0209,$0C04,$7004,$0000,$0000 ; ink
T24_EarlyCell08: ; $CF40
    .dw $0000,$0000,$0000,$0000,$0000,$0000,$0000,$81F8,$CFFC,$CFFC,$CF9C,$C03C,$80FC,$00F8,$00F0,$0000 ; coverage
    .dw $0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000,$00F0,$8708,$8008,$0008,$0010,$0060,$0000,$0000 ; ink
T24_EarlyCell09: ; $CF80
    .dw $0000,$0000,$1C00,$1F80,$FF80,$FF80,$FFE0,$7FEF,$7FEF,$71CF,$FE07,$FE00,$EFF0,$EFF0,$E7F0,$0000 ; coverage
    .dw $0000,$0000,$0000,$0800,$0B00,$7C00,$1000,$13C0,$2087,$2002,$2000,$4400,$4400,$43E0,$0000,$0000 ; ink
T24_EarlyCell10: ; $CFC0
    .dw $0000,$0000,$0000,$0000,$0000,$0000,$0000,$FF00,$FF00,$FF7C,$007C,$007C,$007C,$007C,$0000,$0000 ; coverage
    .dw $0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000,$FE00,$0000,$0038,$0028,$0038,$0000,$0000,$0000 ; ink
T24_EarlyCell11: ; $D000
    .dw $0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000 ; coverage
    .dw $0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000 ; ink
T24_EarlyCell12: ; $D040
    .dw $0000,$0770,$77F0,$7FF8,$FFF9,$FFF9,$FFFB,$7FFB,$FFFF,$FFFF,$FFFF,$FFFF,$FFFF,$FFFE,$EFFE,$0000 ; coverage
    .dw $0000,$0000,$0220,$2140,$27F0,$7940,$2FF0,$2951,$2FF1,$4953,$4FF2,$3142,$2B64,$4554,$0000,$0000 ; ink
T24_EarlyCell13: ; $D080
    .dw $0000,$000E,$F00E,$F0FF,$F0FF,$E0FF,$C03D,$E079,$F0F9,$F0FF,$F7FF,$7F1F,$7F1F,$7E1F,$3C0F,$0000 ; coverage
    .dw $0000,$0000,$0004,$6004,$407E,$8008,$8010,$0010,$C020,$2060,$2007,$2208,$2408,$1807,$0000,$0000 ; ink
T24_EarlyCell14: ; $D0C0
    .dw $0000,$0000,$0000,$0000,$E000,$F000,$F000,$F1F8,$FFFC,$CFFC,$EF9C,$F03C,$F0FC,$F0F8,$80F0,$0000 ; coverage
    .dw $0000,$0000,$0000,$0000,$0000,$C000,$2000,$6000,$80F0,$8708,$8008,$C008,$A010,$0060,$0000,$0000 ; ink
T24_EarlyCell15: ; $D100
    .dw $0000,$0000,$3C00,$FFC0,$FFC0,$FFC0,$7FC7,$3FE7,$7FF7,$7EFF,$787F,$01FF,$0FF1,$0FE0,$0F80,$0000 ; coverage
    .dw $0000,$0000,$0000,$1800,$4B80,$3C00,$1000,$1383,$1C41,$3021,$0027,$0020,$00C0,$0700,$0000,$0000 ; ink
T24_EarlyCell16: ; $D140
    .dw $0000,$001F,$001F,$001F,$000F,$E07F,$F07F,$F87D,$FC00,$FC01,$FC01,$FC03,$F80F,$E00F,$E00F,$0000 ; coverage
    .dw $0000,$0000,$000E,$0001,$0000,$0007,$4038,$2000,$7000,$8800,$0800,$9000,$4001,$4006,$0000,$0000 ; ink
T24_EarlyCell17: ; $D180
    .dw $0000,$00E0,$C0E0,$CFF0,$CFFE,$CFFF,$E3DF,$E79F,$EF9F,$EFFC,$EFFE,$C1FF,$C1FF,$81FF,$00F8,$0000 ; coverage
    .dw $0000,$0000,$0040,$8040,$07E0,$008C,$8102,$4106,$4208,$4608,$8078,$808C,$008A,$0070,$0000,$0000 ; ink
T24_EarlyCell18: ; $D1C0
    .dw $0000,$0001,$0001,$0001,$0007,$0007,$000F,$000F,$000F,$0007,$7003,$7803,$7803,$3801,$0000,$0000 ; coverage
    .dw $0000,$0000,$0000,$0000,$0000,$0003,$0000,$0004,$0003,$0000,$0001,$2001,$1000,$0000,$0000,$0000 ; ink
T24_EarlyCell19: ; $D200
    .dw $0000,$C01F,$E01F,$E01F,$E00F,$E07F,$E07F,$EE7D,$FF00,$FF01,$F701,$CF03,$FF0F,$FE0F,$FC0F,$0000 ; coverage
    .dw $0000,$0000,$800E,$4001,$4000,$8007,$C038,$8000,$8400,$E200,$0200,$0200,$8401,$7806,$0000,$0000 ; ink
T24_EarlyCell20: ; $D240
    .dw $0000,$0000,$C000,$C000,$C000,$C000,$E000,$E000,$E000,$E7C0,$E7C0,$C7C0,$C7C0,$87C0,$0000,$0000 ; coverage
    .dw $0000,$0000,$0000,$8000,$0000,$0000,$8000,$4000,$4000,$4000,$8380,$8280,$0380,$0000,$0000,$0000 ; ink
T24_EarlyCell21: ; $D280
    .dw $0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000 ; coverage
    .dw $0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000 ; ink
T24_EarlyCell22: ; $D2C0
    .dw $0000,$0000,$0F01,$EFE1,$FFEF,$FFEF,$7FEF,$7FE7,$7FE7,$7F07,$FF8F,$FFEF,$FFEE,$FFEE,$7E0E,$0000 ; coverage
    .dw $0000,$0000,$0000,$0600,$42C0,$3F07,$0201,$23C1,$1E02,$0202,$3E02,$4304,$42C4,$3C04,$0000,$0000 ; ink
T24_EarlyCell23: ; $D300
    .dw $0000,$0001,$C0FF,$F8FF,$F8FF,$F87F,$FE79,$FEF1,$FEF1,$1CE3,$E0E3,$E0F7,$FFFF,$FF7F,$7F3E,$0000 ; coverage
    .dw $0000,$0000,$0000,$804C,$B039,$C010,$0020,$3C20,$0840,$0040,$0041,$4041,$4022,$3E1C,$0000,$0000 ; ink
T24_EarlyCell24: ; $D340
    .dw $0000,$F000,$FF00,$FF80,$FF80,$C380,$E380,$F380,$F380,$F380,$C38E,$83BE,$83FE,$03FC,$01F0,$0000 ; coverage
    .dw $0000,$0000,$A000,$5200,$0100,$8100,$8100,$C100,$A100,$8100,$0100,$0104,$0118,$00E0,$0000,$0000 ; ink
T24_EarlyCell25: ; $D380
    .dw $0000,$0000,$000F,$000F,$000F,$1E07,$1FC7,$1FCF,$0FCF,$0F8E,$7F0E,$FF8F,$FFCF,$FFC7,$7DC3,$0000 ; coverage
    .dw $0000,$0000,$0000,$0004,$0003,$0001,$0C02,$0482,$0704,$0404,$0404,$3E04,$4502,$3881,$0000,$0000 ; ink
T24_EarlyCell26: ; $D3C0
    .dw $0000,$1F00,$FFF0,$FFF8,$FFF8,$FC38,$9E38,$1F38,$1F38,$3F38,$3C38,$783B,$F83F,$F03F,$E01F,$0000 ; coverage
    .dw $0000,$0000,$0A00,$C520,$9010,$0810,$0810,$0C10,$0A10,$0810,$1010,$1010,$2011,$C00E,$0000,$0000 ; ink
T24_EarlyCell27: ; $D400
    .dw $0000,$0000,$0000,$0000,$0000,$01E0,$01FC,$01FC,$00FC,$00F8,$E7F0,$EFF8,$EFFC,$CFFC,$07DC,$0000 ; coverage
    .dw $0000,$0000,$0000,$0000,$0000,$0000,$00C0,$0048,$0070,$0040,$0040,$43E0,$8450,$0388,$0000,$0000 ; ink
T24_EarlyCell28: ; $D440
    .dw $0000,$0000,$E000,$FFEF,$FFEF,$FFEF,$F1C3,$E007,$E00F,$E00F,$FE0F,$FFE1,$FFE1,$F7E1,$7000,$0000 ; coverage
    .dw $0000,$0000,$0000,$4000,$27C7,$2080,$4001,$4001,$4002,$4006,$4000,$5400,$63C0,$2000,$0000,$0000 ; ink
T24_EarlyCell29: ; $D480
    .dw $0000,$E000,$E000,$F000,$FE00,$FF00,$DF00,$9F1F,$9FFF,$FCFF,$FEF9,$FF03,$FF0F,$FF0F,$F80F,$0000 ; coverage
    .dw $0000,$0000,$4000,$4000,$E000,$8C00,$0200,$0600,$080F,$0870,$7800,$8C00,$8A01,$7006,$0000,$0000 ; ink
T24_EarlyCell30: ; $D4C0
    .dw $0000,$0000,$03C0,$0FFC,$0FFC,$0FFC,$07FC,$83FE,$C7FF,$C7EF,$C787,$C01F,$C0FF,$80FE,$00F8,$0000 ; coverage
    .dw $0000,$0000,$0000,$0180,$04B8,$03C0,$0100,$0138,$01C4,$8302,$8002,$8002,$000C,$0070,$0000,$0000 ; ink
T24_EarlyCell31: ; $D500
    .dw $0000,$0001,$0001,$0001,$0000,$0E07,$7F07,$7F87,$7FC0,$FFC0,$FFC0,$FFC0,$1F80,$0E00,$0E00,$0000 ; coverage
    .dw $0000,$0000,$0000,$0000,$0000,$0000,$0403,$3200,$1700,$1880,$7080,$0900,$0400,$0400,$0000,$0000 ; ink
T24_EarlyCell32: ; $D540
    .dw $0000,$F000,$FC00,$FC00,$FC00,$FC00,$FE00,$DE00,$0E00,$1E7C,$1E7C,$3C7C,$FC7C,$F87C,$F000,$0000 ; coverage
    .dw $0000,$0000,$E000,$1800,$0000,$7000,$8800,$0400,$0400,$0400,$0838,$0828,$1038,$6000,$0000,$0000 ; ink
T24_EarlyCell33: ; $D580
    .dw $0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000 ; coverage
    .dw $0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000 ; ink
T24_EarlyCell34: ; $D5C0
    .dw $0000,$7FF0,$7FF3,$FFFB,$FFFF,$FFFF,$7FFF,$7FFF,$7FFB,$7FFF,$7FFF,$7FFF,$7FFF,$7FFE,$7FF8,$0000 ; coverage
    .dw $0000,$0000,$3920,$0121,$7BF0,$0644,$3A43,$03F1,$3A41,$0241,$3BF2,$2A42,$2A44,$3BF0,$0000,$0000 ; ink
T24_EarlyCell35: ; $D600
    .dw $0000,$000F,$C01F,$DC3F,$FEFF,$FFFF,$FFFF,$FFFF,$FFFF,$BFFF,$F8FF,$F8FF,$F8FF,$F807,$7007,$0000 ; coverage
    .dw $0000,$0000,$0007,$8008,$8810,$E462,$9212,$926A,$1612,$106A,$1002,$907F,$7002,$2002,$0000,$0000 ; ink
T24_EarlyCell36: ; $D640
    .dw $0000,$839C,$C3FF,$E3FF,$FFFF,$FFFF,$FFFF,$FBFF,$FFFF,$FFFF,$FFFF,$FFFF,$FFBF,$07BF,$078F,$0000 ; coverage
    .dw $0000,$0000,$0108,$813E,$4108,$3788,$417F,$B102,$4182,$B37F,$0522,$F112,$0112,$0306,$0000,$0000 ; ink
T24_EarlyCell37: ; $D680
    .dw $0000,$0000,$0000,$000F,$000F,$800F,$8000,$9F81,$FFC1,$FFC1,$F9C1,$03C1,$0FC1,$0F80,$0F00,$0000 ; coverage
    .dw $0000,$0000,$0000,$0000,$0007,$0000,$0000,$0000,$0F00,$7080,$0080,$0080,$0100,$0600,$0000,$0000 ; ink
T24_EarlyCell38: ; $D6C0
    .dw $0000,$000E,$FE0E,$FEFF,$FEFF,$FCFF,$F03D,$E079,$E0F9,$C0FF,$C0FF,$E01F,$FC1F,$FC1F,$7C0F,$0000 ; coverage
    .dw $0000,$0000,$0004,$7C04,$987E,$2008,$4010,$4010,$8020,$8060,$8007,$8008,$4008,$3807,$0000,$0000 ; ink
T24_EarlyCell39: ; $D700
    .dw $0000,$0000,$0E00,$0F1C,$EF1E,$F71E,$F70F,$F70F,$F707,$C707,$E7E7,$F7E0,$F3E0,$F3C0,$81C0,$0000 ; coverage
    .dw $0000,$0000,$0000,$0400,$0208,$C204,$2204,$6202,$8202,$8202,$8200,$C140,$A180,$0080,$0000,$0000 ; ink
T24_EarlyCell40: ; $D740
    .dw $0000,$0000,$1F80,$3FC0,$7FE0,$7DE0,$7FE0,$7FE0,$3FC0,$0F80,$0F00,$0F00,$0F00,$0F00,$0F00,$0000 ; coverage
    .dw $0000,$0000,$0000,$0F00,$1080,$38C0,$38C0,$1180,$0300,$0600,$0600,$0000,$0600,$0600,$0000,$0000 ; ink
T24_EarlyCell41: ; $D780
    .dw $0000,$7FF0,$7FF0,$7FF0,$7FF0,$7FF1,$7FF3,$7FF3,$7FF3,$FFFB,$FFF9,$FFF8,$0700,$0700,$0700,$0000 ; coverage
    .dw $0000,$0000,$3FE0,$2020,$2020,$3FE0,$2020,$2021,$3FE1,$0200,$7FF0,$0200,$0200,$0200,$0000,$0000 ; ink
T24_EarlyCell42: ; $D7C0
    .dw $0000,$0000,$780F,$780F,$F80F,$F00F,$E00F,$C00F,$C00F,$E00F,$F00F,$F80F,$780F,$380F,$380F,$0000 ; coverage
    .dw $0000,$0000,$0000,$3006,$2006,$4006,$8006,$0006,$0006,$8006,$4000,$2000,$1006,$1006,$0000,$0000 ; ink
T24_EarlyCell43: ; $D800
    .dw $0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000 ; coverage
    .dw $0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000 ; ink
T24_EarlyCell44: ; $D840
    .dw $0000,$0700,$FFF8,$FFFF,$FFFF,$7FFF,$FFFB,$FFFF,$FFFF,$3FEF,$7FEF,$7FE1,$7FF9,$7FF9,$7FF8,$0000 ; coverage
    .dw $0000,$0000,$0200,$7FF0,$0507,$1540,$2521,$4B11,$0002,$0FC6,$1840,$2480,$0300,$3CF0,$0000,$0000 ; ink
T24_EarlyCell45: ; $D880
    .dw $0000,$E000,$E07F,$F07F,$FE7F,$FF07,$DF7F,$9F7F,$9F7F,$FC0F,$FE0F,$FF1F,$FFFF,$FFFC,$F8F8,$0000 ; coverage
    .dw $0000,$0000,$4000,$403F,$E002,$8C02,$0202,$063F,$0802,$0803,$7805,$8C04,$8A08,$7070,$0000,$0000 ; ink
T24_EarlyCell46: ; $D8C0
    .dw $0000,$0380,$F3FF,$F7FF,$FFFF,$0FFC,$FFFE,$F7FE,$F7FE,$83FE,$C3FF,$E3FF,$FFFF,$FFFF,$7F3F,$0000 ; coverage
    .dw $0000,$0000,$0100,$E1FE,$0200,$05F8,$0000,$E3FC,$0004,$0114,$00A4,$8045,$41A5,$3613,$0000,$0000 ; ink
T24_EarlyCell47: ; $D900
    .dw $0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000,$7C00,$FC00,$FC00,$FC00,$FC00,$8000,$0000 ; coverage
    .dw $0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000,$0000,$3800,$2800,$3800,$0000,$0000,$0000 ; ink
T24_EarlyCell48: ; $D940
    .dw $0000,$0000,$3C00,$3C00,$FFE0,$FFE0,$FFE0,$7F81,$3FCF,$7FEF,$7FEF,$79E0,$7F80,$3F80,$1F80,$0000 ; coverage
    .dw $0000,$0000,$0000,$1800,$0800,$44C0,$3F00,$0200,$0100,$1F87,$20C0,$2000,$1000,$0F00,$0000,$0000 ; ink
T24_EarlyCell49: ; $D980
    .dw $0000,$0000,$001E,$001F,$007F,$007F,$00FF,$F8FF,$FCFF,$FC7F,$9C7F,$3C7F,$FC7F,$F87F,$F03F,$0000 ; coverage
    .dw $0000,$0000,$0000,$000C,$0004,$0023,$001E,$0043,$F03F,$0800,$081F,$0820,$1020,$601F,$0000,$0000 ; ink
T24_EarlyCell50: ; $D9C0
    .dw $0000,$0000,$00F0,$EEFE,$EFFE,$FFFE,$F7FE,$F7FE,$E7FE,$C7F0,$EFF8,$EFFE,$EFFE,$8FFE,$87E0,$0000 ; coverage
    .dw $0000,$0000,$0000,$0060,$C42C,$03F0,$2020,$C23C,$01E0,$8020,$83E0,$C430,$042C,$03C0,$0000,$0000 ; ink
T24_EarlyCell51: ; $DA00
    .dw $0000,$0000,$0FEE,$FFEF,$FFFF,$FFFF,$0FFF,$1FFE,$1EEE,$1C0F,$1C0F,$1E0F,$1FCF,$0FCF,$07C7,$0000 ; coverage
    .dw $0000,$0000,$0000,$07C4,$7982,$0222,$0494,$0444,$0804,$0804,$0805,$0806,$0406,$0382,$0000,$0000 ; ink
T24_EarlyCell52: ; $DA40
    .dw $0000,$3801,$38FF,$3FFF,$FFFF,$FFFF,$FCFF,$1CFF,$1CFF,$FCFF,$FEFF,$FFFF,$FFFF,$FF07,$F807,$0000 ; coverage
    .dw $0000,$0000,$1000,$107F,$0E48,$784B,$0848,$087F,$084A,$084B,$784A,$8C7B,$8A02,$7002,$0000,$0000 ; ink
T24_EarlyCell53: ; $DA80
    .dw $0000,$C000,$FF80,$FFBC,$FFFE,$FFFE,$FFFE,$FFEE,$FFDE,$F79E,$FF9C,$FF9C,$FF9F,$F79F,$F38F,$0000 ; coverage
    .dw $0000,$0000,$8000,$F300,$8118,$E1E4,$87C4,$F184,$2104,$E308,$2308,$E508,$2308,$6106,$0000,$0000 ; ink
T24_EarlyCell54: ; $DAC0
    .dw $0000,$0000,$0FEE,$FFEF,$FFEF,$FFC7,$0F07,$1E07,$1E07,$1C07,$1C07,$1E07,$1FC3,$0FC3,$07C1,$0000 ; coverage
    .dw $0000,$0000,$0000,$07C4,$7982,$0202,$0402,$0402,$0802,$0802,$0802,$0801,$0401,$0380,$0000,$0000 ; ink
T24_EarlyCell55: ; $DB00
    .dw $0000,$0000,$001C,$1C1F,$1EFF,$1EFF,$0FFF,$0F7F,$077F,$0771,$E7FE,$E0FE,$E0EF,$C0EF,$C0E7,$0000 ; coverage
    .dw $0000,$0000,$0000,$0008,$080B,$047C,$0410,$0213,$0220,$0220,$0020,$4044,$8044,$8043,$0000,$0000 ; ink
T24_EarlyCell56: ; $DB40
    .dw $0000,$0000,$01F8,$83FC,$87FE,$87FE,$EFFF,$EFFF,$EEE7,$CFEF,$0FEF,$0FDE,$FFFE,$F7FC,$F078,$0000 ; coverage
    .dw $0000,$0000,$0000,$00F0,$0128,$0224,$0224,$C442,$8442,$0442,$0484,$0484,$0308,$E030,$0000,$0000 ; ink
T24_EarlyCell57: ; $DB80
    .dw $0000,$0000,$E000,$FFE0,$FFE0,$FFE0,$F1C0,$E000,$E000,$E000,$FE00,$FFE0,$FFE0,$F7E0,$7000,$0000 ; coverage
    .dw $0000,$0000,$0000,$4000,$27C0,$2080,$4000,$4000,$4000,$4000,$4000,$5400,$63C0,$2000,$0000,$0000 ; ink
T24_EarlyCell58: ; $DBC0
    .dw $0000,$0001,$3FC1,$3FC1,$3FC0,$1FF7,$1FF7,$FFF7,$FFC0,$FF80,$1E00,$1E00,$1FC0,$0FC0,$07C0,$0000 ; coverage
    .dw $0000,$0000,$0000,$1380,$0D00,$0200,$0463,$0F80,$7300,$0400,$0800,$0800,$0400,$0380,$0000,$0000 ; ink
T24_EarlyCell59: ; $DC00
    .dw $0000,$F000,$FCE0,$FCF1,$FCF1,$FC71,$FE70,$DE70,$0E70,$1E70,$1E7E,$3C7E,$FC3E,$F83C,$F01C,$0000 ; coverage
    .dw $0000,$0000,$E000,$1840,$0020,$7020,$8820,$0420,$0420,$0420,$0820,$0814,$1018,$6008,$0000,$0000 ; ink
T24_EarlyCell60: ; $DC40
    .dw $0000,$01C0,$01F0,$C1F0,$E7F8,$E7FC,$F7FC,$F3FC,$70F8,$71F0,$73F0,$07F0,$0FFF,$0F7F,$0E3F,$0000 ; coverage
    .dw $0000,$0000,$0080,$0060,$8000,$4230,$41C8,$2010,$2020,$2040,$00A0,$0120,$0220,$041E,$0000,$0000 ; ink
T24_EarlyCell61: ; $DC80
    .dw $0000,$03F0,$E3F8,$F3F8,$FFF8,$FFC0,$FFC0,$E1C0,$E1C0,$FFC0,$FFE7,$FFF7,$FFF7,$FFF3,$7F80,$0000 ; coverage
    .dw $0000,$0000,$01A0,$41D0,$2080,$2780,$4080,$4080,$4080,$4080,$5780,$68C2,$68A1,$2700,$0000,$0000 ; ink
T24_EarlyCell62: ; $DCC0
    .dw $0000,$0003,$00FF,$00FF,$00FF,$00FF,$00FF,$00FF,$00FD,$00FD,$00FD,$80FD,$80FD,$8001,$0001,$0000 ; coverage
    .dw $0000,$0000,$0001,$0079,$0049,$004A,$004C,$0078,$0048,$0048,$0048,$0078,$0000,$0000,$0000,$0000 ; ink
T24_EarlyCell63: ; $DD00
    .dw $0000,$8000,$87FF,$FFFF,$FFFF,$FF07,$FF07,$FFFF,$FFFF,$FFFF,$FF07,$FF07,$C7FF,$C7FF,$C7FF,$0000 ; coverage
    .dw $0000,$0000,$0000,$03FE,$F202,$8202,$8202,$F202,$83FE,$8202,$F202,$8202,$8202,$83FE,$0000,$0000 ; ink
T24_EarlyCell64: ; $DD40
    .dw $0000,$0380,$E381,$F3F7,$FFF7,$FFF7,$FFC3,$E1C3,$E1C7,$FFCF,$FFEF,$FFFF,$FFFF,$FFFF,$7F87,$0000 ; coverage
    .dw $0000,$0000,$0100,$4100,$20E2,$2781,$4080,$4080,$4081,$4082,$5784,$68C4,$68A5,$2702,$0000,$0000 ; ink
T24_EarlyCell65: ; $DD80
    .dw $0000,$0000,$C01F,$F83F,$F87F,$F87F,$FCFF,$FEFF,$FFEE,$FFFE,$F7FE,$FFFD,$FFFF,$FE7F,$FC07,$0000 ; coverage
    .dw $0000,$0000,$0000,$800F,$B012,$C022,$9022,$F844,$9444,$A244,$A248,$C248,$8430,$4803,$0000,$0000 ; ink
T24_EarlyCell66: ; $DDC0
    .dw $0000,$01DC,$8FFF,$CFFF,$EFFF,$E7FF,$F7FF,$FFFF,$7FFF,$FFFF,$FFFF,$E7FE,$E7FC,$C3F8,$83E0,$0000 ; coverage
    .dw $0000,$0000,$0088,$07FF,$8088,$43FE,$4252,$23FF,$2481,$24FD,$4184,$4248,$8030,$01C0,$0000,$0000 ; ink
T24_EarlyCell67: ; $DE00
    .dw $0000,$0003,$8003,$8003,$8003,$0003,$8003,$8003,$8003,$8003,$F003,$7803,$7807,$3807,$0007,$0000 ; coverage
    .dw $0000,$0000,$0001,$0001,$0001,$0001,$0001,$0001,$0001,$0001,$0001,$2000,$1000,$0003,$0000,$0000 ; ink
T24_EarlyCell68: ; $DE40
    .dw $0000,$FF0E,$FF0E,$FFFF,$FFFF,$FFFF,$FF3D,$FF79,$FFF9,$FFFF,$FFFF,$FF9F,$FF9F,$DF9F,$9F8F,$0000 ; coverage
    .dw $0000,$0000,$FE04,$0204,$027E,$FE08,$0210,$FE10,$0220,$0260,$FE07,$4808,$8908,$0F07,$0000,$0000 ; ink
T24_EarlyCell69: ; $DE80
    .dw $0000,$0000,$03C0,$03DC,$EFFE,$FFFF,$FFFF,$F7FF,$F3FF,$C7BF,$E7F8,$FFF8,$FFF8,$FEF8,$8070,$0000 ; coverage
    .dw $0000,$0000,$0000,$0180,$0088,$C4E4,$2392,$6192,$8116,$8110,$8210,$C290,$A470,$0020,$0000,$0000 ; ink
T24_EarlyCell70: ; $DEC0
    .dw $0000,$0000,$0001,$0001,$000F,$000F,$000F,$1F87,$FFC7,$FFC7,$F9CF,$03CF,$0FCE,$0F8E,$0F0E,$0000 ; coverage
    .dw $0000,$0000,$0000,$0000,$0000,$0007,$0001,$0001,$0F02,$7082,$0082,$0084,$0104,$0604,$0000,$0000 ; ink
T24_EarlyCell71: ; $DF00
    .dw $0000,$000E,$C00E,$F8FF,$F8FF,$F8FF,$FE3D,$FE79,$FEF9,$1CFF,$E0FF,$E01F,$FF1F,$FF1F,$7F0F,$0000 ; coverage
    .dw $0000,$0000,$0004,$8004,$B07E,$C008,$0010,$3C10,$0820,$0060,$0007,$4008,$4008,$3E07,$0000,$0000 ; ink
T24_EarlyCell72: ; $DF40
    .dw $0000,$0000,$0000,$0000,$E000,$F000,$F000,$F000,$F000,$C000,$E000,$F000,$F000,$F000,$8000,$0000 ; coverage
    .dw $0000,$0000,$0000,$0000,$0000,$C000,$2000,$6000,$8000,$8000,$8000,$C000,$A000,$0000,$0000,$0000 ; ink
.ends

.bank 56 slot 0
.org $0000
.section "M24_00C000_2000" force
M24_0C000:
    tii $A8F0,$5000,$0044
    tii $A016,$51BC,$0005
    tii $A01B,$5CC2,$0003
    rts
    jsr $5007
    nop
    nop
    jsr $503C
    cpy #$00
    bmi M24_0C033
    bne M24_0C027
    jmp $A106
M24_0C027:
    dey
    bne M24_0C02D
    jmp $A179
M24_0C02D:
    dey
    bne M24_0C048
    jmp $A14D
M24_0C033:
    bbr2 $F5,M24_0C039
    jsr $A423
M24_0C039:
    ldy #$10
    lda $29A9
    sta $29AB
    lda $29AA
    sta $29AC
    rts
M24_0C048:
    sty $A5A2
    tma #$40
    pha
    cpy #$01
    beq M24_0C05B
    lda $2420
    tam #$40
    lda #$D1
    bra M24_0C05D
M24_0C05B:
    lda #$C1
M24_0C05D:
    sta.b $06
    lda #$57
    sta.b $07
    jsr $7444
    lda $2444
    sta.b $04
    lda $2445
    sta.b $05
    lda $2873
    lsr
    lsr
    lsr
    lsr
    sta $A5A4
    stz.b $0C
    stz.b $0D
    lda #$10
    sta $A5A3
M24_0C083:
    clx
M24_0C084:
    lda $A5A2
    cmp #$01
    beq M24_0C095
    lda ($08)
    inc.b $08
    bne M24_0C0A4
    inc.b $09
    bra M24_0C0A4
M24_0C095:
    lda $2441
    and #$0F
    sta $A5A5
    asl
    asl
    asl
    asl
    ora $A5A5
M24_0C0A4:
    sta $A5A5
    lda.b $0C
    sta $A6B0,x
    inc.b $0C
    lda $A5A5
    asl
    asl
    asl
    asl
    ora $A5A4
    sta $A6B1,x
    lda.b $0C
    sta $A6B2,x
    inc.b $0C
    lda $A5A5
    and #$F0
    ora $A5A4
    sta $A6B3,x
    inx
    inx
    inx
    inx
    cpx #$20
    bne M24_0C084
    st0 #$00
    lda.b $04
    sta.w $0002
    lda.b $05
    sta.w $0003
    st0 #$02
    tia $A6B0,$0002,$0020
    clc
    lda.b $04
    adc $2870
    sta.b $04
    bcc M24_0C0F6
    inc.b $05
M24_0C0F6:
    dec $A5A3
    bne M24_0C083
    inc.b $0D
    lda #$02
    sta.b $33
    cly
    pla
    tam #$40
    rts
    php
    sei
    stz $503A
    stz $503B
    stz $A588
    stz $A589
    stz $A5A6
    stz $A5A8
    stz $A5A9
    stz $5043
    lda $2204
    sta $A58A
    lda $2205
    sta $A58B
    lda #$2E
    sta $2204
    lda #$50
    sta $2205
    stz $0C01
    lda #$70
    sta $0C00
    stz $1403
    lda #$01
    nop
    nop
    nop
    sta $A587
    smb2 $F5
    plp
    rts
    lda $A587
    bne M24_0C153
    rts
M24_0C153:
    php
    sei
    jsr $A1A8
    stz $A587
    rmb2 $F5
    stz $0C01
M24_0C160:
    stz $0C00
    stz $1403
    lda $A58A
    sta $2204
    lda $A58B
    sta $2205
    lda.b $33
    sta.w $0000
    plp
    rts
    lda $243A
    beq M24_0C181_clockBridge
    jmp $A14D
M24_0C181_clockBridge:
    dec $A1C2
    bne M24_0C19A_cachedCue
    tma #$40
    pha
    lda #$7F
    tam #$40
    jsr $DC00
    pla
    tam #$40
    lda #$00
    adc #$00
    sta $A1C3
M24_0C19A_cachedCue:
    ldx $A588
    lda $A1C3
    beq M24_0C1A5_blankBridge
    jmp $A1CD
M24_0C1A5_blankBridge:
    jmp $A1E0
M24_0C1A8_stopCdClock:
    tma #$40
    pha
    lda #$7F
    tam #$40
    jsr $DE2B
    tii $DFE8,$5000,$0007
    stz $DF86
    pla
    tam #$40
    jmp $A26C
T24_PollWait: .db $FF
T24_CachedVisible: .db 0
; Tail of the previous timer handler. The CD-DA hook branches according to display state.
; Continue at $A1CD while displaying or $A1E0 while waiting.
T24_OriginalTimerTail:
    and #$7F
    cmp $A998,x
    bcc M24_0C1CD
    bne M24_0C1E0
M24_0C1CD:
    txa
    ina
    cmp $A589
    bne M24_0C20E
    jsr $A2B6
    lda $5043
    beq M24_0C1DF
    jmp $A257
M24_0C1DF:
    rts
M24_0C1E0:
    lda $A589
    ora $A5A9
    beq M24_0C1EB
    jmp $A26C
M24_0C1EB:
    lda $A5A8
M24_0C1EE:
    bne M24_0C204
    lda $503B
    cmp $AA92,x
    bcc M24_0C204
    bne M24_0C205
    lda $503A
    cmp $AA60,x
    bcc M24_0C204
    bra M24_0C205
M24_0C204:
    rts
M24_0C205:
    txa
    ina
    sta $A5A8
    jsr $A23B
    rts
M24_0C20E:
    sta $A589
    stz $A5A9
    lda $A5A6
    sta $A5A7
    lda $A589
    cmp $A5A8
    stz $A5A8
    beq M24_0C228
    jsr $A23B
M24_0C228:
    jsr $A2B6
    lda $A5A1
    sta $A5A6
    cmp $A5A7
    bcs M24_0C25A
    lda $A5A7
    bra M24_0C25A
    tii $20E8,$A5AA,$0006
    lda $AAC4,x
    sta.b $E8
    lda $AAF6,x
    sta.b $E9
    jsr $A324
    tii $A5AA,$20E8,$0006
    rts
    lda $A5A6
M24_0C25A:
    pha
    stz $5043
    jsr $A2DB
    pla
    bra M24_0C265
M24_0C264:
    rts
M24_0C265:
    ldx #$B0
    ldy #$A5
    jmp $BFEB
    lda $A589
    beq M24_0C28B
    stz $A589
    lda $A5A6
    pha
    stz $A5A6
    jsr $A2E4
    jsr $A2DB
    pla
    jsr $A265
    inc $A5A9
    jmp $A2B6
M24_0C28B:
    lda $A5A9
    beq M24_0C264
    stz $A5A9
    lda #$71
    sta $0402
    lda #$01
    sta $0403
    tia $272D,$0404,$0002
    lda #$7F
    sta $0402
    lda #$01
    sta $0403
    tia $2749,$0404,$0002
    rts
    lda #$71
    sta $0402
    lda #$01
    sta $0403
    stz $0404
    stz $0405
    lda #$7F
    sta $0402
    lda #$01
    sta $0403
    lda #$FF
    sta $0404
    lda #$01
    sta $0405
    rts
    st0 #$00
    st1 #$80
    st2 #$0C
    st0 #$02
    rts
    stz $A5B0
    tii $A5B0,$A5B1,$00BF
    rts
    jsr $A2E4
    stz $A5A1
    stz $A59F
    jsr $A436
    sta $A58E
    rts
    jsr $A436
    sta $A58C
    jsr $A436
    sta $A58D
    jsr $A436
    sta $A59D
    jsr $A436
    sta $A59E
    jsr $A436
    sta $A59B
    jsr $A436
    sta $A59C
    rts
    jsr $A2EF
    jsr $A2FF
    stz $A58F
    stz $A590
    stz $A6B0
    tii $A6B0,$A6B1,$023F
    jsr $A423
    jsr $A3E0
    lda #$10
    clc
    adc $A58F
    sta.b $EC
    lda #$A7
    adc #$00
    sta.b $ED
    ldx #$0C
M24_0C350:
    cly
    lda ($EA),y
    sta $A591
    iny
    lda ($EA),y
    sta $A592
    stz $A593
    ldy $A590
    beq M24_0C370
M24_0C364:
    lsr $A591
    ror $A592
    ror $A593
    dey
    bne M24_0C364
M24_0C370:
    lda $A591
    ora ($EC),y
    sta ($EC),y
    iny
    lda $A592
    ora ($EC),y
    sta ($EC),y
    lda $A593
    beq M24_0C389
    iny
    ora ($EC),y
    sta ($EC),y
M24_0C389:
    clc
    lda.b $EA
    adc #$02
    sta.b $EA
    bcc M24_0C394
    inc.b $EB
M24_0C394:
    jsr $A43F
    dex
    bne M24_0C350
    lda $A590
    clc
    adc $A594
    pha
    and #$07
    sta $A590
    pla
    lsr
    lsr
    lsr
    clc
    adc $A58F
    sta $A58F
    dec $A58C
    beq M24_0C3BA
    jmp $A33A
M24_0C3BA:
    stz $A5A0
M24_0C3BD:
    jsr $A423
    jsr $A44B
    jsr $A4F6
    jsr $A500
    inc $A59F
    inc $A5A0
    inc $A5A0
    dec $A58D
    bne M24_0C3BD
    dec $A58E
    beq M24_0C3DF
    jmp $A327
M24_0C3DF:
    rts
    jsr $A436
    cmp #$80
    bcs M24_0C3F8
    tay
    ldx #$0D
    cmp #$20
    bne M24_0C3F0
    ldx #$06
M24_0C3F0:
    stx $A594
    lda $B014,y
    bra M24_0C400
M24_0C3F8:
    lda #$0C
    sta $A594
    jsr $A436
M24_0C400:
    sta.b $EA
    stz.b $EB
    asl
    rol.b $EB
    clc
    adc.b $EA
    bcc M24_0C40E
    inc.b $EB
M24_0C40E:
    asl
    rol.b $EB
    asl
    rol.b $EB
    asl
    rol.b $EB
    clc
    adc #$54
    sta.b $EA
    lda.b $EB
    adc #$B0
    sta.b $EB
    rts
    rts
    nop
    nop
    and #$04
    beq M24_0C435
    stz $1403
    inc $503A
    bne M24_0C435
    inc $503B
M24_0C435:
    rts
    lda ($E8)
    inc.b $E8
    bne M24_0C43E
    inc.b $E9
M24_0C43E:
    rts
    lda.b $EC
    clc
    adc #$20
    sta.b $EC
    bcc M24_0C44A
    inc.b $ED
M24_0C44A:
    rts
    lda #$AF
    clc
    adc $A5A0
    sta.b $EC
    lda #$A6
    adc #$00
    sta.b $ED
    clx
    clc
    lda $A5A0
    beq M24_0C46C
    cly
    lda ($EC),y
    ldy #$20
    ora ($EC),y
    ldy #$40
    ora ($EC),y
    lsr
M24_0C46C:
    ldy #$21
    lda ($EC),y
    sta $A691,x
    ldy #$01
    ora ($EC),y
    ldy #$41
    ora ($EC),y
    sta $A595
    ldy #$22
    lda ($EC),y
    sta $A690,x
    ldy #$02
    ora ($EC),y
    ldy #$42
    ora ($EC),y
    sta $A596
    lda $A595
    ror
    sta $A671,x
    lda $A596
    ror
    sta $A670,x
    clc
    lda $A58D
    cmp #$02
    bcc M24_0C4B3
    ldy #$03
    lda ($EC),y
    ldy #$23
    ora ($EC),y
    ldy #$43
    ora ($EC),y
    asl
M24_0C4B3:
    lda $A596
    rol
    ora $A596
    ora $A670,x
    sta $A670,x
    lda $A595
    rol
    ora $A595
    ora $A671,x
    sta $A671,x
    lda.b $EC
    clc
    adc #$20
    sta.b $EC
    bcc M24_0C4D8
    inc.b $ED
M24_0C4D8:
    inx
    inx
    cpx #$20
    beq M24_0C4E1
    jmp $A45A
M24_0C4E1:
    rts
    ldx $A59F
    st0 #$00
    lda $A53F,x
    sta.w $0002
    lda $A557,x
    sta.w $0003
    st0 #$02
    rts
    jsr $A4E2
    lda #$70
    ldy #$A6
    jmp $BFBD
    ldx $A59F
    ldy $A5A1
    lda $A59B
    sta $A5B0,y
    lda $A59C
    sta $A5B1,y
    lda $A59D
    sta $A5B2,y
    lda $A59E
    sta $A5B3,y
    lda $A59D
    clc
    adc #$10
    sta $A59D
    bcc M24_0C52C
    inc $A59E
M24_0C52C:
    lda $A56F,x
    sta $A5B4,y
    lda #$87
    sta $A5B6,y
    tya
    clc
    adc #$08
    sta $A5A1
    rts
T24_patternLow:
 .db 0,$40,$80,$C0,0,$40,$80,$C0,0,$40,$80,$C0,0,$40,$80,$C0,0,$40,$80,$C0,0,$40,$80,$C0
T24_patternHigh:
 .db $0D,$0D,$0D,$0D,$0E,$0E,$0E,$0E,$08,$08,$08,$08,$09,$09,$09,$09,$0A,$0A,$0A,$0A,$0B,$0B,$0B,$0B
T24_patternIndex:
 .db $68,$6A,$6C,$6E,$70,$72,$74,$76,$40,$42,$44,$46,$48,$4A,$4C,$4E,$50,$52,$54,$56,$58,$5A,$5C,$5E

T24_captionActive: .db 0
T24_nextCaption: .db 0
T24_visibleCaption: .db 0
T24_oldTimerVector: .dw 0
T24_glyphsRemaining: .db 0
T24_tilesRemaining: .db 0
T24_linesRemaining: .db 0
T24_glyphColumn: .db 0
T24_glyphShift: .db 0
T24_glyphLeft: .db 0
T24_glyphRight: .db 0
T24_shiftedGlyph: .db 0
T24_koreanAdvance: .db 0
T24_verticalHigh: .db 0
T24_verticalLow: .db 0
T24_leftOutlineRows: .dw 0
T24_rightOutlineRows: .dw 0
T24_spriteYLow: .db 0
T24_spriteYHigh: .db 0
T24_spriteX: .db 0
T24_spriteXHigh: .db 0
T24_tileNumber: .db 0
T24_tileColumn: .db 0
T24_slotOffset: .db 0
T24_batMode: .db 0
T24_batRows: .db 0
T24_batPatternHigh: .db 0
T24_batColors: .db 0
; Keep both slot counts so shorter captions can clear leftover sprites from the previous cue.
T24_usedCaptionSlots: .db 0
T24_previouslyUsedSlots: .db 0
T24_preparedCaption: .db 0
T24_restorePalettePending: .db 0
T24_savedZeroPage: .dsb 6,0
T24_captionSat: .dsb 24*8,0
T24_outlinePlane: .dsb 32,0
T24_inkPlane: .dsb 32,0
T24_inkRows: .dsb 576,0
; Copy this RAM hook to $5000.
M24_0C8F0_startBridge:
    cly
    jsr $5020
    jmp $E084
M24_0C8F7_frameBridge:
    bbr2 $F5,M24_0C902_restoreNativePort
    bbr5 $01,M24_0C902_restoreNativePort
    ldy #$01
    jsr $5020
M24_0C902_restoreNativePort:
    lda.b $33
    sta.w $0000
    rts
M24_0C908_stopBridge:
    ldy #$02
    jsr $5020
    jmp $5BE0
M24_0C910_callOverlay:
    tma #$20
    pha
    lda #$86
    tam #$20
    jsr $A01E
    pla
    tam #$20
    rts
M24_0C91E_workerBridge:
    pha
    tma #$40
    pha
    lda #$7F
    tam #$40
    jmp $DD7E
M24_0C929_timerReturn:
    rti
M24_0C92A_elapsed:
    .db $00, $00
M24_0C92C_markNativeSat:
    sta.w $0003
    inc $5043
    rts
M24_0C933_nativeSatDirty:
    .db $00
T24_ShowTimeLo:
    .db $7E, $26, $AA, $14, $85, $89, $1B, $60, $4F, $50, $AB, $F2, $89, $0F, $76, $C6
    .db $5D, $E9, $4B, $5C, $01, $C2, $A8, $6E, $48, $9F, $E0, $93, $9A, $6E, $D7, $97
    .db $23, $AD, $46, $2A, $DB, $84, $56, $DE, $36, $59, $82, $2E, $C3, $4D, $98, $82
    .db $F0, $FF
T24_ShowTimeHi:
    .db $03, $04, $04, $05, $05, $07, $08, $09, $0B, $0C, $0E, $0E, $0F, $10, $12, $12
    .db $13, $13, $14, $15, $16, $17, $18, $19, $1A, $1A, $1B, $1C, $1D, $1E, $1E, $20
    .db $21, $21, $22, $23, $23, $24, $26, $26, $28, $28, $29, $2B, $2D, $2F, $2F, $34
    .db $34, $FF, $45, $08, $32, $41, $39, $30, $34, $42, $0A, $0D, $4A, $54, $48, $6F
    .db $18, $03, $65, $0B, $31, $6F, $3A, $1C, $70, $44, $4A, $1E, $3A, $4B, $38, $51
    .db $60, $46, $5D, $08, $66, $4D, $62, $1D, $3E, $61, $38, $39, $2E, $56, $55, $03
    .db $6F, $4D, $50, $00
T24_HideTimeLo:
    .db $1E, $A3, $11, $83, $C8, $FE, $C1, $AD, $1F, $E3, $E2, $50, $FE, $B6, $B4, $3C
    .db $D3, $1F, $EA, $B0, $45, $83, $5D, $14, $85, $7C, $58, $EC, $3A, $A3, $0A, $F7
    .db $72, $13, $BB, $9E, $21, $04, $BD, $82, $55, $B0, $BA, $74, $85, $82, $CE, $D6
    .db $2F, $FF
T24_HideTimeHi:
    .db $04, $04, $05, $05, $05, $07, $08, $0A, $0C, $0C, $0E, $0F, $0F, $10, $12, $13
    .db $13, $14, $14, $15, $17, $18, $19, $1A, $1A, $1B, $1C, $1C, $1E, $1E, $20, $20
    .db $21, $22, $22, $23, $24, $25, $26, $27, $28, $28, $29, $2B, $2E, $2F, $2F, $34
    .db $35, $FF, $1F, $4A, $49, $3D, $4A, $18, $68, $3C, $2F, $0A, $15, $14, $30, $2E
    .db $3D, $5C, $51, $47, $0B, $4F, $4B, $6F, $05, $0A, $6F, $1C, $1F, $1B, $11, $1C
    .db $36, $02, $4C, $22, $52, $3D, $6C, $57, $54, $2B, $48, $11, $66, $60, $34, $3F
    .db $3A, $2C, $6D, $00
T24_PrepareTimeLo:
    .db $76, $1E, $A2, $0C, $7D, $81, $13, $58, $47, $48, $A3, $EA, $81, $07, $6E, $BE
    .db $55, $E1, $43, $54, $F9, $BA, $A0, $66, $40, $97, $D9, $8B, $92, $66, $CF, $8F
    .db $1B, $A5, $3E, $22, $D3, $7C, $4E, $D6, $2E, $51, $7B, $27, $BB, $45, $91, $7A
    .db $E8, $FF
T24_PrepareTimeHi:
    .db $03, $04, $04, $05, $05, $07, $08, $09, $0B, $0C, $0E, $0E, $0F, $10, $12, $12
    .db $13, $13, $14, $15, $15, $17, $18, $19, $1A, $1A, $1B, $1C, $1D, $1E, $1E, $20
    .db $21, $21, $22, $23, $23, $24, $26, $26, $28, $28, $29, $2B, $2D, $2F, $2F, $34
    .db $34, $FF
; Track 24 uses CPU $A000 for the bank at module offset $C000. Read both pointer arrays before repacking.
T24_CaptionPtrLo:
    .db $28, $49, $61, $7D, $9D, $B1, $C6, $E6, $19, $38, $55, $62, $75, $8F, $B3, $C1
    .db $E5, $FF, $12, $34, $44, $80, $A1, $CC, $F9, $06, $33, $48, $60, $82, $8C, $CA
    .db $DD, $F5, $03, $21, $3C, $4B, $65, $81, $AC, $B7, $C7, $D5, $E1, $FD, $07, $9C
    .db $A8, $00
T24_CaptionPtrHi:
    .db $AB, $AB, $AB, $AB, $AB, $AB, $AB, $AB, $AC, $AC, $AC, $AC, $AC, $AC, $AC, $AC
    .db $AC, $AC, $AD, $AD, $AD, $AD, $AD, $AD, $AD, $AE, $AE, $AE, $AE, $AE, $AE, $AE
    .db $AE, $AE, $AF, $AF, $AF, $AF, $AF, $AF, $AF, $AF, $AF, $AF, $AF, $AF, $B0, $BF
    .db $BF, $00
T24_Cue01_Text:
    .db 1, 12
    .dsb 31,0
T24_Cue02_Text:
    .db 1, 8
    .dsb 22,0
T24_Cue03_Text:
    .db 1, 9
    .dsb 26,0
T24_Cue04_Text:
    .db 1, 10
    .dsb 30,0
T24_Cue05_Text:
    .db 1, 6
    .dsb 18,0
T24_Cue06_Text:
    .db 1, 6
    .dsb 19,0
T24_Cue07_Text:
    .db 1, 10
    .dsb 30,0
T24_Cue08_Text:
    .db 2, 7, 9
    .dsb 48,0
T24_Cue09_Text:
    .db 1, 10
    .dsb 29,0
T24_Cue10_Text:
    .db 1, 9
    .dsb 27,0
T24_Cue11_Text:
    .db 1, 4
    .dsb 11,0
T24_Cue12_Text:
    .db 1, 6
    .dsb 17,0
T24_Cue13_Text:
    .db 1, 8
    .dsb 24,0
T24_Cue14_Text:
    .db 1, 12
    .dsb 34,0
T24_Cue15_Text:
    .db 1, 4
    .dsb 12,0
T24_Cue16_Text:
    .db 1, 12
    .dsb 34,0
T24_Cue17_Text:
    .db 1, 8
    .dsb 24,0
T24_Cue18_Text:
    .db 1, 6
    .dsb 17,0
T24_Cue19_Text:
    .db 1, 11
    .dsb 32,0
T24_Cue20_Text:
    .db 1, 4
    .dsb 14,0
T24_Cue21_Text:
    .db 2, 8, 12
    .dsb 57,0
T24_Cue22_Text:
    .db 1, 10
    .dsb 31,0
T24_Cue23_Text:
    .db 2, 5, 8
    .dsb 40,0
T24_Cue24_Text:
    .db 2, 5, 8
    .dsb 42,0
T24_Cue25_Text:
    .db 1, 3
    .dsb 11,0
T24_Cue26_Text:
    .db 2, 5, 9
    .dsb 42,0
T24_Cue27_Text:
    .db 1, 6
    .dsb 19,0
T24_Cue28_Text:
    .db 1, 7
    .dsb 22,0
T24_Cue29_Text:
    .db 1, 11
    .dsb 32,0
T24_Cue30_Text:
    .db 1, 2
    .dsb 8,0
T24_Cue31_Text:
    .db 2, 10, 10
    .dsb 59,0
T24_Cue32_Text:
    .db 1, 6
    .dsb 17,0
T24_Cue33_Text:
    .db 1, 7
    .dsb 22,0
T24_Cue34_Text:
    .db 1, 4
    .dsb 12,0
T24_Cue35_Text:
    .db 1, 10
    .dsb 28,0
T24_Cue36_Text:
    .db 1, 9
    .dsb 25,0
T24_Cue37_Text:
    .db 1, 4
    .dsb 13,0
T24_Cue38_Text:
    .db 1, 8
    .dsb 24,0
T24_Cue39_Text:
    .db 1, 9
    .dsb 26,0
T24_Cue40_Text:
    .db 2, 7, 6
    .dsb 40,0
T24_Cue41_Text:
    .db 1, 3
    .dsb 9,0
T24_Cue42_Text:
    .db 1, 5
    .dsb 14,0
T24_Cue43_Text:
    .db 1, 4
    .dsb 12,0
T24_Cue44_Text:
    .db 1, 3
    .dsb 10,0
T24_Cue45_Text:
    .db 1, 9
    .dsb 26,0
T24_Cue46_Text:
    .db 1, 2
    .dsb 8,0
T24_Cue47_Text:
    .db 1, 3
    .dsb 10,0
    .db $00
T24_SymbolIndices: .dsb 64,0
; The font starts at bank offset $1054. Keep its end at or below the exclusive limit $1FBD.
T24_GlyphAtlas: ; generated by indexed_captions
    .dsb 163*24,0
T24_Cue48_Text:
    .db 1, 3
    .dsb 10,0
T24_Cue49_Text:
    .db 1, 2
    .dsb 8,0
    .dsb 11, 0
    sta $BFD6
    sty $BFD7
    clc
    adc #$20
    sta $BFDD
    sta $BFE4
    tya
    adc #$00
    sta $BFDE
    sta $BFE5
    tia $FFFF,$0002,$0040
    tia $FFFF,$0002,$0020
    tia $FFFF,$0002,$0020
    rts
    cmp #$00
    beq M24_0DFFF
    sta $BFFD
    stx $BFF9
    sty $BFFA
    tia $FFFF,$0002,$0001
M24_0DFFF:
    rts
.ends

.bank 57 slot 0
.org $0800
.section "M24_03A800_0BBE" force
M24_3A800_prepareFifthBat:
    lda #$01
    sta $CA1F
    lda #$80
    sta $CA1E
    tii $CA20,$50A5,$0002
    tma #$20
    pha
    lda #$85
    tam #$20
    st0 #$00
    st1 #$C0
    st2 #$04
    st0 #$02
    tia $A000,$0002,$0400
    pla
    tam #$20
    st0 #$00
    st1 #$C0
    st2 #$06
    st0 #$02
    tia $D400,$0002,$0040
    st0 #$07
    st1 #$58
    st2 #$00
    jsr $C9EC
    tii $CE68,$5C61,$0003
    lda #$10
    sta $8022
    lda.b $33
    sta.w $0000
    rts
M24_3A854_stageFifthBat:
    stz.b $03
    stz.b $02
    tma #$20
    pha
    lda #$85
    tam #$20
    tii $A800,$8167,$0261
    st0 #$01
    st1 #$00
    st2 #$02
    st0 #$02
    tai $0002,$A000,$0400
    ldx #$00
    ldy #$04
M24_3A879_blankFifthSeedPage:
    txa
    and #$3F
    cmp #$0C
    bcc M24_3A88C_nextFifthSeedWord
    cmp #$20
    bcs M24_3A88C_nextFifthSeedWord
    lda #$FF
M24_3A886_stageFifthSeedWrite:
    sta $A000,x
M24_3A889_stageFifthSeedHigh:
    stz $A001,x
M24_3A88C_nextFifthSeedWord:
    inx
    inx
    bne M24_3A879_blankFifthSeedPage
    inc $C888
    inc $C88B
    dey
    bne M24_3A879_blankFifthSeedPage
    lda #$A0
    sta $C888
    sta $C88B
    pla
    tam #$20
    lda #$FF
    sta $D400
    stz $D401
    tii $D400,$D402,$003E
    jmp $C8B6
M24_3A8B6_loadFifthMaskPattern:
    st0 #$00
    st1 #$00
    st2 #$0F
    st0 #$02
    tia $CA70,$0002,$0080
    st0 #$00
    st1 #$80
    st2 #$0F
    st0 #$02
    tia $CA70,$0002,$0080
    lda.b $33
    sta.w $0000
    rts
M24_3A8DA_writeFifthSceneScrollInBank:
    lda $2431
    cmp $CA1E
    bne M24_3A8E5_fifthXChanged
    jmp $C96B
M24_3A8E5_fifthXChanged:
    sta $CA1E
    and #$07
    beq M24_3A8F8_leaveFifthColumn
    cmp #$07
    bne M24_3A96B_finishFifthScroll
    stz $CA1D
    jsr $C97D
    bra M24_3A905_updateFifthColumn
M24_3A8F8_leaveFifthColumn:
    lda #$01
    sta $CA1D
    jsr $C97D
    clc
    adc #$16
    and #$1F
M24_3A905_updateFifthColumn:
    sta $CA16
    ora #$C0
    sta $CA18
    lda #$02
    sta $CA17
    lda #$04
    sta $CA19
    lda #$10
    sta $CA1C
M24_3A91C_updateFifthColumnRow:
    lda $CA1D
    bne M24_3A93F_blankFifthColumnWord
    st0 #$01
    lda $CA16
    sta.w $0002
    lda $CA17
    sta.w $0003
    st0 #$02
    lda.w $0002
    sta $CA1A
    lda.w $0003
    sta $CA1B
    bra M24_3A947_writeFifthColumnWord
M24_3A93F_blankFifthColumnWord:
    lda #$FF
    sta $CA1A
    stz $CA1B
M24_3A947_writeFifthColumnWord:
    st0 #$00
    lda $CA18
    sta.w $0002
    lda $CA19
    sta.w $0003
    st0 #$02
    lda $CA1A
    sta.w $0002
    lda $CA1B
    sta.w $0003
    jsr $C984
    dec $CA1C
    bne M24_3A91C_updateFifthColumnRow
M24_3A96B_finishFifthScroll:
    st0 #$07
    lda $CA1E
    sec
    sbc #$28
    sta.w $0002
    cla
    sbc #$00
    sta.w $0003
    rts
M24_3A97D_getFifthSourceColumn:
    lda $CA1E
    lsr
    lsr
    lsr
    rts
M24_3A984_advanceFifthRows:
    clc
    lda $CA16
    adc #$20
    sta $CA16
    bcc M24_3A992_advanceFifthDestination
    inc $CA17
M24_3A992_advanceFifthDestination:
    clc
    lda $CA18
    adc #$20
    sta $CA18
    bcc M24_3A9A0_finishFifthRowAdvance
    inc $CA19
M24_3A9A0_finishFifthRowAdvance:
    rts
M24_3A9A1_prepareFifthSatSource:
    lda $CA1F
    beq M24_3A9C4_fifthSatSourceReady
    phx
    phy
    ldy #$05
M24_3A9AA_saveFifthSatByte:
    ldx $CA24,y
    lda $3800,x
    sta $CA2A,y
    cpy #$04
    bcc M24_3A9BB_hideFifthSatByte
    and #$FE
    bra M24_3A9BC_storeFifthSatByte
M24_3A9BB_hideFifthSatByte:
    cla
M24_3A9BC_storeFifthSatByte:
    sta $3800,x
    dey
    bpl M24_3A9AA_saveFifthSatByte
    ply
    plx
M24_3A9C4_fifthSatSourceReady:
    rts
M24_3A9C5_restoreFifthSatSource:
    lda $CA1F
    beq M24_3A9EB_fifthSatMaskDone
    phx
    phy
    ldy #$05
M24_3A9CE_restoreFifthSatByte:
    ldx $CA24,y
    lda $CA2A,y
    sta $3800,x
    dey
    bpl M24_3A9CE_restoreFifthSatByte
    ply
    plx
    st0 #$00
    st1 #$E0
    st2 #$0C
    st0 #$02
    tia $CA30,$0002,$0020
M24_3A9EB_fifthSatMaskDone:
    rts
M24_3A9EC_writeFifthTailMasks:
    st0 #$00
    st1 #$E0
    st2 #$0C
    st0 #$02
    tia $CA30,$0002,$0040
    rts
M24_3A9FC_disableFifthBat:
    lda $CA1F
    beq M24_3AA15_fifthBatDisabled
    stz $CA1F
    tii $CA22,$50A5,$0002
    tii $CE6E,$5C61,$0003
    stz $8022
M24_3AA15_fifthBatDisabled:
    rts
M24_3AA16_fifthRowSource:
    .db $00, $00
M24_3AA18_fifthRowDestination:
    .db $00, $00
M24_3AA1A_fifthColumnWord:
    .db $00, $00
M24_3AA1C_fifthRowCount:
    .db $00
M24_3AA1D_fifthClearColumn:
    .db $00
M24_3AA1E_fifthCachedX:
    .db $80
M24_3AA1F_fifthCutActive:
    .db $00
M24_3AA20_fifthScrollTarget:
    .db $38, $7E
M24_3AA22_normalScrollTarget:
    .db $15, $7E
M24_3AA24_fifthSatOffsets:
    .db $40, $50, $60, $70, $4F, $5F
M24_3AA2A_fifthSatSaved:
    .db $00, $00, $00, $00, $00, $00
M24_3AA30_fifthMaskSAT:
    ; Each SAT entry contains four words in order: Y, X, pattern and attributes.
    .dw $006F, $0038, $0078, $108D
    .dw $006F, $00F8, $0078, $108D
    .dw $008F, $0038, $0078, $108D
    .dw $008F, $00F8, $0078, $108D
    .dw $00AF, $0038, $0078, $108D
    .dw $00AF, $00F8, $0078, $108D
    .dw $00CF, $0038, $0078, $108D
    .dw $00CF, $00F8, $0078, $108D
    .dw $FFFF, $FFFF, $FFFF, $FFFF
    .dw $FFFF, $FFFF, $FFFF, $FFFF
    .dw $FFFF, $FFFF, $FFFF, $FFFF
    .dw $FFFF, $FFFF, $FFFF, $FFFF
    .dw $0000, $0000, $0000, $0000
    .dw $0000, $0000, $0000, $0000
    .dw $0000, $0000, $0000, $0000
    .dw $0000, $0000, $0000, $0000
    .dw $0000, $0000, $0000, $0000
    .dw $0000, $0000, $0000, $0000
    .dw $0000, $0000, $0000, $0000
    .dw $0000, $0000, $0000, $0000
    .dw $0000, $0000, $0000, $0000
    .dw $0000, $0000, $0000, $0000
    .dw $0000, $0000, $0000, $0000
    .dw $0000, $0000, $0000, $0000
M24_3AAF0_writeDynamicMaskPrefix:
    lda $7DA6
    cmp #$08
    bcc M24_3AB2D
    cmp #$0C
    bcs M24_3AB2D
    st0 #$00
    st1 #$00
    st2 #$0C
    st0 #$02
    cmp #$08
    beq M24_3AB16_dynamicCut16Sat
    cmp #$09
    beq M24_3AB21
    tia $CFBC,$0002,$0040
    lda #$20
    bra M24_3AB2A
M24_3AB16_dynamicCut16Sat:
    tia $D770,$0002,$0060
    lda #$30
    bra M24_3AB2A
M24_3AB21:
    tia $D7D0,$0002,$0060
    lda #$30
M24_3AB2A:
    sta $8022
M24_3AB2D:
    st0 #$00
    rts
    .db $82, $80, $7E, $00, $BF, $5D, $00, $CD
M24_3AB38_switchStaticBat:
    phx
    phy
    tsx
    txa
    clc
    adc #$08
    tax
    lda $2100,x
    sta $CC71
    inx
    lda $2100,x
    sta $CC72
    ldx #$00
M24_3AB4F_findStaticBatSite:
    lda $CC72
    cmp $CC74,x
    bne M24_3AB5F_nextStaticBatSite
    lda $CC71
    cmp $CC73,x
    beq M24_3AB67_selectStaticBatSite
M24_3AB5F_nextStaticBatSite:
    inx
    inx
    inx
    inx
    inx
    inx
    bra M24_3AB4F_findStaticBatSite
M24_3AB67_selectStaticBatSite:
    lda $CC77,x
    sta $5BF2
    lda $CC78,x
    sta $5BF3
    sei
    lda $CC76,x
    cmp #$84
    bne M24_3AB81_normalStaticAction
    jsr $C854
    jmp $CC43
M24_3AB81_normalStaticAction:
    lda $CC76,x
    cmp #$80
    bcc M24_3ABA8_prepareStaticSource
    cmp #$88
    bcc M24_3AB98_checkStaticRestore
    cmp #$FF
    beq M24_3ABA2_releaseStaticView
    and #$0F
    jsr $CE34
    jmp $CC43
M24_3AB98_checkStaticRestore:
    cmp #$FF
    beq M24_3ABA2_releaseStaticView
    jsr $CCEB
    jmp $CC43
M24_3ABA2_releaseStaticView:
    jsr $CC60
    jmp $CC43
M24_3ABA8_prepareStaticSource:
    sta $D394
    lda $CC75,x
    pha
    and #$7F
    sta $D393
    pla
    bpl M24_3ABC1_writeStaticBat
    tii $D38F,$7E16,$0002
    jmp $CC43
M24_3ABC1_writeStaticBat:
    lda $CA1F
    beq M24_3ABD8_publishStaticViewNow
    jsr $C9FC
    st0 #$00
    st1 #$C0
    st2 #$04
    st0 #$02
    tia $D400,$0002,$0040
M24_3ABD8_publishStaticViewNow:
    jsr $CBDD
    bra M24_3AC43_staticBatReady
M24_3ABDD_copyStationaryView:
    jsr $CBEF
    st0 #$07
    st1 #$C0
    st2 #$FF
    st0 #$08
    st1 #$01
    st2 #$01
    jmp $CC2C
M24_3ABEF_copyStaticRowsOnly:
    st0 #$00
    st1 #$E0
    st2 #$04
    ldy #$10
M24_3ABF7:
    st0 #$01
    lda $D393
    sta.w $0002
    lda $D394
    sta.w $0003
    st0 #$02
    tai $0002,$D3C0,$0020
    tia $D3C0,$0002,$0020
    ldx #$10
    jsr $D079
    clc
    lda $D393
    adc #$20
    sta $D393
    bcc M24_3AC28_nextStaticBatRow
    inc $D394
M24_3AC28_nextStaticBatRow:
    dey
    bne M24_3ABF7
    rts
M24_3AC2C_publishStaticScroll:
    jsr $D365
    tii $D385,$7D81,$0002
    tii $D387,$7D89,$0002
    lda #$06
    sta $7DA6
    rts
M24_3AC43_staticBatReady:
    ply
    plx
    rts
M24_3AC46_publishPendingStaticBat:
    lda $D393
    asl
    asl
    asl
    cmp $2431
    bne M24_3AC5F_pendingStaticBatDone
    phx
    phy
    jsr $CBEF
    tii $D38D,$7E16,$0002
    ply
    plx
M24_3AC5F_pendingStaticBatDone:
    rts
M24_3AC60_restoreStaticBat:
    tii $D389,$7D81,$0002
    tii $D38B,$7D89,$0002
    jmp $D280
M24_3AC71_staticBatCaller:
    .db $00, $00
M24_3AC73_staticBatSites:

  .dw $83CC, $8400, $523F ; stage the fifth cut during the 90-field wait
  .dw $850B, $0000, $76C3 ; $854E
  .dw $861B, $0200, $78BE ; $8637
  .dw $8749, $0000, $76C3 ; $8766
  .dw $8825, $0200, $548E ; $8832
  .dw $88B8, $0000, $76C3 ; $88D5
  .dw $895E, $0010, $76C3 ; $897B
  .dw $8997, $0080, $76C3 ; $89A7, retain prior projection until latch
  .dw $89CC, $0090, $76C3 ; $89DF
  .dw $8A67, $0080, $76C3 ; $8AAB
  .dw $8B60, $0090, $76C3 ; $8B91
  .dw $8C66, $8800, $76C3 ; $8CA4
  .dw $8DB1, $8900, $76C3 ; $8E01
  .dw $8F14, $8A00, $76C3 ; $8F37
  .dw $9027, $8B00, $76C3 ; $904D
  .dw $9222, $8000, $76C3 ; 176-pixel porch
  .dw $935D, $8100, $76C3 ; upper source and native backdrop
  .dw $96B4, $8200, $7E85 ; original full-window cut
  .dw $97F3, $8300, $76C3 ; final narrow cut
  .dw $98F9, $8200, $7E85 ; return to full window
M24_3ACEB_transitionLateBat:
    cmp #$80
    beq M24_3AD4A_prepareLateMediumBat
    cmp #$82
    beq M24_3AD1A_closeLateUpperBat
    cmp #$83
    bne M24_3ACFA_prepareOtherLateBat
    jmp $80C8
M24_3ACFA_prepareOtherLateBat:
    jsr $CC60
    jsr $CDE0
M24_3AD00_activateLateUpperBat:
    lda #$FF
    jsr $CDC9
    st0 #$07
    st1 #$C0
    st2 #$FF
    st0 #$08
    st1 #$C9
    st2 #$FF
    jsr $CC2C
    lda #$07
    sta $7DA6
    rts
M24_3AD1A_closeLateUpperBat:
    cla
    jsr $CDC9
    stz $2877
    stz $7DA6
    tii $D38F,$7E16,$0002
    tii $D389,$7D81,$0002
    tii $D38B,$7D89,$0002
    tii $D389,$7D95,$0002
    tii $D38B,$7D9D,$0002
    jmp $D396
M24_3AD4A_prepareLateMediumBat:
    jsr $CE4C
    stz $D391
    lda #$04
    sta $D392
    st0 #$01
    st1 #$00
    st2 #$04
    st0 #$02
    st0 #$00
    st1 #$C0
    st2 #$04
    st0 #$02
    stz $D393
    lda #$02
    sta $D394
    ldy #$10
M24_3AD6F:
    st0 #$01
    lda $D393
    sta.w $0002
    lda $D394
    sta.w $0003
    st0 #$02
    tai $0002,$D3C0,$0020
    tia $D3C0,$0002,$0020
    tai $0002,$D3C0,$000C
    tia $D3C0,$0002,$000C
    ldx #$0A
    jsr $D079
    clc
    lda $D393
    adc #$20
    sta $D393
    bcc M24_3ADAE_nextLateWideRow
    inc $D394
M24_3ADAE_nextLateWideRow:
    dey
    bne M24_3AD6F
    ldx #$20
    jsr $D079
    clx
    jsr $D079
    st0 #$07
    st1 #$D8
    st2 #$FF
    st0 #$08
    st1 #$01
    st2 #$01
    jmp $CC2C
M24_3ADC9_setLateBackdropPattern:
    sta $7E78
    st0 #$00
    st1 #$F0
    st2 #$0F
    st0 #$02
    ldx #$10
M24_3ADD6_lateBackdropPatternWord:
    sta.w $0002
    sta.w $0003
    dex
    bne M24_3ADD6_lateBackdropPatternWord
    rts
M24_3ADE0_writeLateUpperMargins:
    st0 #$00
    st1 #$20
    st2 #$07
    st0 #$02
    ldx #$E0
    jsr $CE2A
    st0 #$00
    st1 #$00
    st2 #$02
    st0 #$02
    clx
    jsr $CE2A
    lda #$10
    sta $CE32
    stz $CE33
    ldy #$10
M24_3AE03_lateMarginSideRow:
    st0 #$00
    lda $CE32
    sta.w $0002
    lda $CE33
    sta.w $0003
    st0 #$02
    ldx #$10
    jsr $CE2A
    clc
    lda $CE32
    adc #$20
    sta $CE32
    bcc M24_3AE26_lateMarginNextSide
    inc $CE33
M24_3AE26_lateMarginNextSide:
    dey
    bne M24_3AE03_lateMarginSideRow
    rts
M24_3AE2A_writeLateBackdropWords:
    st1 #$FF
    st2 #$F0
    dex
    bne M24_3AE2A_writeLateBackdropWords
    rts
M24_3AE32_lateMarginWord:
    .db $00, $00
M24_3AE34_selectDynamicViewport:
    tii $D38F,$7E16,$0002
    tii $CE65,$5C46,$0003
    tii $CE68,$5C61,$0003
    jmp $CE71
M24_3AE4C_stopDynamicBat:
    tii $CE6B,$5C46,$0003
    tii $CE6E,$5C61,$0003
    tii $D833,$5C77,$0003
    stz $8022
    rts
M24_3AE65_dynamicSatStartPatch:
    jmp $8000
M24_3AE68_dynamicSatCountPatch:
    jsr $800C
M24_3AE6B_originalSatStartPatch:
    jsr $7E90
M24_3AE6E_originalSatCountPatch:
    cly
    lda #$20
M24_3AE71_selectDynamicBat:
    sta $7DA6
    cmp #$0B
    bne M24_3AE7C_prepareDynamicBat
    stz $D839
    rts
M24_3AE7C_prepareDynamicBat:
    cmp #$08
    bne M24_3AE8C_dynamicAfterCut16
    jsr $CFA7
    tii $D830,$5C77,$0003
    bra M24_3AEB5_dynamicRowsReady
M24_3AE8C_dynamicAfterCut16:
    tii $D833,$5C77,$0003
    cmp #$09
    bne M24_3AE9F_dynamicLeaveWide
    st0 #$00
    st1 #$C0
    st2 #$06
    bra M24_3AEAC_dynamicClearEdgeRow
M24_3AE9F_dynamicLeaveWide:
    lda $CC71
    cmp #$14
    bne M24_3AEB5_dynamicRowsReady
    st0 #$00
    st1 #$C0
    st2 #$04
M24_3AEAC_dynamicClearEdgeRow:
    st0 #$02
    tia $D400,$0002,$0040
M24_3AEB5_dynamicRowsReady:
    lda #$FF
    sta $D838
    sta $D839
    lda $7DA6
    ldx #$00
    ldy #$00
    cmp #$09
    bne M24_3AECA_dynamicCopyInitialPage
    ldy #$02
M24_3AECA_dynamicCopyInitialPage:
    jsr $CF33
    lda.b $33
    sta.w $0000
    rts
M24_3AED3_writeDynamicBatScroll:
    lda $7DA6
    cmp #$09
    beq M24_3AEDE_dynamicWideScrollX
    st1 #$C0
    bra M24_3AEE0_dynamicScrollXHigh
M24_3AEDE_dynamicWideScrollX:
    st1 #$D8
M24_3AEE0_dynamicScrollXHigh:
    st2 #$FF
    lda $7DA6
    cmp #$08
    beq M24_3AEF1_dynamicFixedScrollY
    lda $2433
    and #$7F
    dea
    bra M24_3AEF3_dynamicSetScrollY
M24_3AEF1_dynamicFixedScrollY:
    lda #$01
M24_3AEF3_dynamicSetScrollY:
    cmp $D838
    beq M24_3AF02_dynamicCheckPage
    sta $D838
    st0 #$08
    sta.w $0002
    st2 #$01
M24_3AF02_dynamicCheckPage:
    lda $7DA6
    cmp #$0B
    bne M24_3AF32_dynamicScrollComplete
    phx
    phy
    lda $2431
    and #$80
    lsr
    lsr
    lsr
    tax
    lda $2433
    and #$80
    beq M24_3AF22_dynamicScrollTop
    ldy #$02
    txa
    ora #$20
    bra M24_3AF25_dynamicScrollPageKey
M24_3AF22_dynamicScrollTop:
    ldy #$00
    txa
M24_3AF25_dynamicScrollPageKey:
    cmp $D839
    beq M24_3AF30_dynamicPreserveSceneRegisters
    sta $D839
    jsr $CF7E
M24_3AF30_dynamicPreserveSceneRegisters:
    ply
    plx
M24_3AF32_dynamicScrollComplete:
    rts
M24_3AF33_copyDynamicBatPage:
    stx $D393
    sty $D394
    lda $7DA6
    cmp #$09
    beq M24_3AF43_copyDynamicWide
    jmp $CBEF
M24_3AF43_copyDynamicWide:
    stx $D836
    sty $D837
    st0 #$00
    st1 #$C0
    st2 #$04
    ldy #$10
M24_3AF51_copyDynamicWideRow:
    jsr $CF87
    tai $0002,$D3C0,$0020
    tia $D3C0,$0002,$0020
    tai $0002,$D3C0,$000C
    tia $D3C0,$0002,$000C
    tia $D400,$0002,$0014
    jsr $CF98
    dey
    bne M24_3AF51_copyDynamicWideRow
    rts
M24_3AF7E_copyDynamicVisibleRows:
    stx $D393
    sty $D394
    jmp $CBEF
M24_3AF87_selectDynamicReadRow:
    st0 #$01
    lda $D836
    sta.w $0002
    lda $D837
    sta.w $0003
    st0 #$02
    rts
M24_3AF98_advanceDynamicReadRow:
    clc
    lda $D836
    adc #$20
    sta $D836
    bcc M24_3AFA6_dynamicSourceReady
    inc $D837
M24_3AFA6_dynamicSourceReady:
    rts
M24_3AFA7_loadDynamicMaskPattern:
    st0 #$00
    st1 #$00
    st2 #$0A
    st0 #$02
    ldy #$08
M24_3AFB1_dynamicMaskTile:
    tia $CA70,$0002,$0080
    dey
    bne M24_3AFB1_dynamicMaskTile
    rts
M24_3AFBC_dynamicMasks18:
    .dw $0069, $0060, $0050, $0180
    .dw $0069, $0080, $0050, $0180
    .dw $0069, $00A0, $0050, $0180
    .dw $0069, $00C0, $0050, $0180
    .dw $00F5, $0060, $0050, $0180
    .dw $00F5, $0080, $0050, $0180
    .dw $00F5, $00A0, $0050, $0180
    .dw $00F5, $00C0, $0050, $0180
    .db $83, $FF, $47, $F4
M24_3B000_schoolOperation:
    bcc M24_3B027_scheduleSchoolViewport
    lda $7DA6
    cmp #$07
    beq M24_3B01E_releaseLateBat
    cmp #$08
    bcs M24_3B021_releaseDynamicBat
    cmp #$06
    beq M24_3B01B_releaseStaticBat
    cmp #$05
    bne M24_3B018_restoreExistingViewport
    jmp $D280
M24_3B018_restoreExistingViewport:
    jmp $D081
M24_3B01B_releaseStaticBat:
    jmp $CC60
M24_3B01E_releaseLateBat:
    jmp $CD1A
M24_3B021_releaseDynamicBat:
    jsr $CE4C
    jmp $CC60
M24_3B027_scheduleSchoolViewport:
    jsr $D400
    lda #$01
    sta $7DA6
    rts
M24_3B030_saveSchoolViewport:
    phx
    st0 #$01
    st1 #$20
    st2 #$01
    st0 #$02
    tai $0002,$D840,$07C0
    st0 #$00
    st1 #$20
    st2 #$01
    st0 #$02
    ldx #$E0
    jsr $D079
    st0 #$00
    st1 #$00
    st2 #$04
    st0 #$02
    clx
    jsr $D079
    jsr $D0D7
    st0 #$07
    st1 #$00
    st2 #$00
    st0 #$08
    st1 #$80
    st2 #$00
    lda #$37
    sta $7D54
    lda #$03
    sta $7DA6
    lda.b $33
    sta.w $0000
    plx
    rts
M24_3B079_blankSchoolRows:
    st1 #$FF
    st2 #$00
    dex
    bne M24_3B079_blankSchoolRows
    rts
M24_3B081_restoreSchoolViewport:
    lda $7DA6
    stz $7DA6
    cmp #$03
    bcc M24_3B0A3_schoolRestoreDone
    st0 #$05
    lda.b $F3
    and.b $24
    sta.w $0002
    st0 #$00
    st1 #$20
    st2 #$01
    st0 #$02
    tia $D840,$0002,$07C0
M24_3B0A3_schoolRestoreDone:
    lda.b $33
    sta.w $0000
    rts
M24_3B0A9_selectSchoolPage:
    lda $7DA6
    cmp #$01
    beq M24_3B030_saveSchoolViewport
    cmp #$08
    bcc M24_3B0B7
    jmp $CED3
M24_3B0B7:
    cmp #$06
    bne M24_3B0BE
    jmp $CC46
M24_3B0BE:
    cmp #$03
    bne M24_3B0D7_updateSchoolPage
    jsr $4A20
    bra M24_3B0D7_updateSchoolPage
    .db $00
    st0 #$0C
    st1 #$02
    st2 #$0F
    st0 #$0D
    st1 #$EF
    st2 #$00
    inc $7DA6
M24_3B0D7_updateSchoolPage:
    phx
    lda #$A6
    ldx $2434
    bne M24_3B0E8_schoolPageSelected
    lda #$A3
    bit $2433
    bmi M24_3B0E8_schoolPageSelected
    lda #$A0
M24_3B0E8_schoolPageSelected:
    cmp $D144
    beq M24_3B0F0_schoolPageReady
    jsr $D0F2
M24_3B0F0_schoolPageReady:
    plx
    rts
M24_3B0F2_uploadSchoolPage:
    sta $D144
    sta $D121
    lda #$02
    sta $D120
    tma #$20
    pha
    lda #$7E
    tam #$20
    lda #$04
    sta $D145
    ldx #$10
M24_3B10B_copySchoolRow:
    st0 #$00
    lda $D145
    sta.w $0002
    lda #$02
    cpx #$09
    bcs M24_3B11A_schoolRowAddress
    ina
M24_3B11A_schoolRowAddress:
    sta.w $0003
    st0 #$02
M24_3B11F_schoolRowTransfer:
    tia $A002,$0002,$0030
    clc
    lda $D145
    adc #$20
    sta $D145
    clc
    lda $D120
    adc #$30
    sta $D120
    bcc M24_3B13D_schoolRowDone
    inc $D121
M24_3B13D_schoolRowDone:
    dex
    bne M24_3B10B_copySchoolRow
    pla
    tam #$20
    rts
M24_3B144_displayedSchoolPage:
    .db $FF
M24_3B145_schoolRowWord:
    .db $00
M24_3B146_applySatProjection:
    bcs M24_3B18D_restoreSatOffsets
    st0 #$00
    tii $2052,$D19A,$0008
    phx
    ldx #$02
M24_3B154_projectSatOffsetPair:
    sec
    lda.b $52,x
    sbc $7D53
    sta.b $52,x
    lda.b $53,x
    sbc #$00
    sta.b $53,x
    sec
    lda.b $56,x
    sbc $7D54
    sta.b $56,x
    lda.b $57,x
    sbc #$00
    sta.b $57,x
    dex
    dex
    bpl M24_3B154_projectSatOffsetPair
    plx
    lda $7D54
    clc
    adc $7D56
    sta $7D57
    jsr $C9A1
    lda $7DA6
    cmp #$08
    bcc M24_3B18C_nativeSatStarts
    jmp $CAF0
M24_3B18C_nativeSatStarts:
    rts
M24_3B18D_restoreSatOffsets:
    jsr $C9C5
    st0 #$13
    tii $D19A,$2052,$0008
    rts
M24_3B19A_savedSatOffsets:
    .db $00, $00, $00, $00, $00, $00, $00, $00
M24_3B1A2_decodeScenePatternInBank:
    tii $D1B4,$644E,$0003
    jsr $6346
    tii $D1CD,$644E,$0003
    rts
M24_3B1B4_directVramCallback:
    jmp $647E
M24_3B1B7_decodeWithCallbackCallInBank:
    tii $D1C9,$644E,$0004
    jsr $6346
    tii $D1CD,$644E,$0004
    rts
M24_3B1C9_callVramCallback:
    jsr $647E
    rts
M24_3B1CD_nativeVramCallback:
    .db $A2, $64, $DA, $A2
M24_3B1D1:
    lda #$00
    sta.b $33
    sta.w $0000
    lda.b $D0
    sta.w $0002
    lda.b $D1
    sta.w $0003
    lda #$02
    sta.b $33
    sta.w $0000
M24_3B1E9_fillStartupSchoolBatWord:
    lda #$FF
    sta.w $0002
    lda #$00
    sta.w $0003
    sec
    lda.b $D4
    sbc #$01
    sta.b $D4
    bcs M24_3B1FE_fillStartupSchoolBatCount
    dec.b $D5
M24_3B1FE_fillStartupSchoolBatCount:
    lda.b $D4
    ora.b $D5
    bne M24_3B1E9_fillStartupSchoolBatWord
    jmp $7E10
M24_3B207_prepareFirstNarrowBat:
    php
    sei
    lda #$20
    sta $D391
    lda #$03
    sta $D392
    st0 #$01
    st1 #$20
    st2 #$03
    st0 #$02
    tai $0002,$D840,$07C0
    st0 #$00
    st1 #$20
    st2 #$03
    st0 #$02
    ldx #$E0
    jsr $D079
    cla
    ldy #$10
M24_3B232_firstNarrowRow:
    phy
    ldy #$10
M24_3B235_firstNarrowTile:
    sta.w $0002
    st2 #$95
    ina
    dey
    bne M24_3B235_firstNarrowTile
    ldx #$10
    jsr $D079
    ply
    dey
    bne M24_3B232_firstNarrowRow
    clx
    jsr $D079
    st0 #$08
    st1 #$C9
    st2 #$00
    jsr $D365
    plp
    lda #$80
    sta.b $38
    lda #$01
    sta.b $39
    jsr $76C3
    lda #$E0
    sta.b $F8
    rts
M24_3B265_finishFirstNarrowBat:
    php
    sei
    jsr $D280
    lda #$00
    jsr $D2E9
    plp
    stz.b $34
    stz.b $35
    stz.b $38
    stz.b $39
    jsr $76C3
    lda #$E9
    sta.b $F8
    rts
M24_3B280_restoreNarrowBat:
    jsr $C9FC
    stz $7DA6
    st0 #$00
    lda $D391
    sta.w $0002
    lda $D392
    sta.w $0003
    st0 #$02
    tia $D840,$0002,$07C0
    tii $D389,$7D95,$0002
    tii $D38B,$7D9D,$0002
    tii $D38F,$7E16,$0002
    lda.b $33
    sta.w $0000
    rts
M24_3B2B8_nextNarrowBat:
    php
    sei
    jsr $D280
    lda #$10
    jsr $D2E9
    plp
    lda #$80
    sta.b $34
    jsr $76C3
    lda #$F2
    sta.b $F8
    lda #$99
    sta.b $F9
    rts
M24_3B2D3_finishLaterNarrowBat:
    php
    sei
    jsr $C800
    plp
    jsr $7D68
    lda #$80
    sta.b $38
    jsr $76C3
    lda #$08
    sta $2AD9
    rts
M24_3B2E9_prepareLaterNarrowBat:
    sta $D393
    sta $D395
    stz $D394
    stz $D391
    lda #$04
    sta $D392
    st0 #$01
    st1 #$00
    st2 #$04
    st0 #$02
    tai $0002,$D840,$07C0
    st0 #$00
    st1 #$00
    st2 #$04
    st0 #$02
    ldx #$E0
    jsr $D079
    ldy #$10
M24_3B318:
    st0 #$01
    lda $D393
    sta.w $0002
    lda $D394
    sta.w $0003
    st0 #$02
    tai $0002,$D3C0,$0020
    ldx #$10
    lda $D395
    beq M24_3B339_writeLaterNarrowRow
    jsr $D079
M24_3B339_writeLaterNarrowRow:
    tia $D3C0,$0002,$0020
    ldx #$10
    lda $D395
    bne M24_3B34A
    jsr $D079
M24_3B34A:
    clc
    lda $D393
    adc #$20
    sta $D393
    bcc M24_3B358_nextLaterNarrowRow
    inc $D394
M24_3B358_nextLaterNarrowRow:
    dey
    bne M24_3B318
    clx
    jsr $D079
    st0 #$08
    st1 #$01
    st2 #$01
M24_3B365_publishNarrowBat:
    tii $D385,$7D95,$0002
    tii $D387,$7D9D,$0002
    tii $D38D,$7E16,$0002
    lda #$05
    sta $7DA6
    lda.b $33
    sta.w $0000
    rts
M24_3B385_narrowYStoreAddresses:
    .dw $7DEF, $7DF0
M24_3B389_nativeYStoreAddresses:
    .dw $0002, $0003
M24_3B38D_inactiveSchoolScrollPath:
    .dw $7DEE
M24_3B38F_nativeWindowScrollPath:
    .dw $7DA6
M24_3B391_narrowBatBase:
    .dw $0320
M24_3B393_narrowSource:
    .db $00, $00
M24_3B395_narrowSourceColumn:
    .db $00
M24_3B396_stopFinalBackdrop:
    lda $508E
    cmp #$4C
    bne M24_3B3B8
    stz $8153
    tii $80AB,$508E,$0003
    tii $D3E0,$50BD,$0003
    tii $814E,$50A5,$0002
    jsr $8157
M24_3B3B8:
    lda.b $33
    sta.w $0000
    rts
.ends

.bank 57 slot 0
.org $13E0
.section "M24_03B3E0_0003" force
M24_3B3E0:
    sta.w $0002
.ends

.bank 57 slot 0
.org $1400
.section "M24_03B400_043A" force
M24_3B400:
    tii $D531,$6488,$0029
    tii $D55A,$7D23,$0043
    tii $D59D,$7D68,$0038
    tii $D5D5,$7DAD,$0044
    tii $D619,$7E85,$0045
    tii $D65E,$696C,$0004
    tii $D662,$50C5,$0003
    tii $D665,$8000,$0048
    tii $D6AD,$50A4,$0005
    tii $D6B2,$5BD2,$000E
    tii $D6C0,$5C46,$0004
    tii $D6C4,$5C66,$000F
    tii $D6D3,$5CB9,$0004
    tii $D6D7,$6EE1,$0003
    tii $D6DA,$8182,$0003
    tii $D6DD,$81E3,$0003
    tii $D6E0,$8276,$0003
    tii $D6E3,$8292,$0003
    tii $D6E6,$8457,$0003
    tii $D6E9,$8473,$0003
    tii $D6EC,$8569,$0003
    tii $D6EF,$86A0,$0003
    tii $D6F2,$86FA,$0003
    tii $D6F5,$884D,$0003
    tii $D6F8,$8AC6,$0003
    tii $D6FB,$8AE2,$0003
    tii $D6FE,$8B08,$0003
    tii $D701,$90CB,$0003
    tii $D704,$92E8,$0003
    tii $D707,$9304,$0003
    tii $D70A,$9713,$0003
    tii $D70D,$9877,$0003
    tii $D710,$95E3,$0003
    tii $D713,$95FF,$0003
    tii $D716,$9771,$0003
    tii $D719,$98DF,$0003
    tii $D71C,$8185,$000F
    tii $D72B,$8234,$000F
    tii $D73A,$8319,$000F
    tii $D749,$83F1,$000F
    tii $D758,$5BE0,$0014
    tma #$20
    pha
    lda #$85
    tam #$20
    tii $A000,$8048,$0119
    pla
    tam #$20
    rts
M24_3B531_writeDecodedVramWord:
    pha
    sei
    st0 #$00
    lda $2444
    sta.w $0002
    lda $2445
    sta.w $0003
    st0 #$02
    lda $647D
    sta.w $0002
    pla
    sta.w $0003
    cli
    inc $2444
    bne M24_3B556
    inc $2445
M24_3B556:
    stz $2AD8
    rts
M24_3B55A_profile128:
    php
    sei
    lda #$40
    sta $7D53
    lda #$37
    sta $7D54
M24_3B566_setPhysicalWindow:
    lda #$C0
    sta $7D56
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
    lda #$0D
    sta.b $33
    plp
    cla
    rts
M24_3B58A_windowX:
    .db $00
M24_3B58B_windowY:
    .db $00
M24_3B58C_coordinateLow:
    .db $00
M24_3B58D_windowYLimit:
    .db 192
M24_3B58E_projectedYLimit: .db 0
M24_3B58F_decodeScenePattern:
    tma #$40
    pha
    lda #$7D
    tam #$40
    jsr $D1A2
    pla
    tam #$40
    rts
M24_3B59D_profile176:
    php
    sei
    lda #$28
    sta $7D53
    lda #$2F
    sta $7D54
    jmp $7D2F
M24_3B5AC_writeWindowScroll:
    st0 #$07
    lda $2431
    sec
    sbc $7D53
M24_3B5B5_backgroundScrollXStoreLow:
    sta.w $0002
    lda $2432
    sbc #$00
M24_3B5BD_backgroundScrollXStoreHigh:
    sta.w $0003
    st0 #$08
    lda $2433
    sec
    sbc $7D54
    sta.w $0002
    lda $2434
    sbc #$00
    sta.w $0003
    rts
M24_3B5D5_endSchoolWindowEnd:
    lda ($14),y
    sec
    sbc.b $56,x
    sta $7D55
    iny
    lda ($14),y
    sbc.b $57,x
    pha
    lda $7D54
    beq M24_3B5FD_writeProjectedY
    pla
    pha
    and #$03
    bne M24_3B60B
    lda $7D55
    cmp $7D54
    beq M24_3B60B
    bcc M24_3B60B
    cmp $7D57
    bcs M24_3B60B
M24_3B5FD_writeProjectedY:
    lda $7D55
    sta.w $0002
    pla
    sta.w $0003
    iny
    jmp $5C77
M24_3B60B:
    pla
    stz.w $0002
    stz.w $0003
    iny
    jmp $5C77
    .db $00, $00, $00
M24_3B619_keepFinalRasterEnabledEnd:
    php
    sei
    stz $7D53
    stz $7D54
    jmp $7D2F
M24_3B624_beginSatProjection:
    clc
    bra M24_3B628_mapSatProjection
M24_3B627_endSatProjection:
    sec
M24_3B628_mapSatProjection:
    tma #$40
    pha
    lda #$7D
    tam #$40
    jsr $D146
    pla
    tam #$40
    cla
    rts
M24_3B637_selectDeferredWindow:
    phy
    lda $2AD3
    ldy #$40
    cmp #$42
    bne M24_3B645_setDeferredOrigin
    ldy #$28
    dea
    dea
M24_3B645_setDeferredOrigin:
    sec
    sbc #$0F
    sty $7D53
    sta $7D54
    ply
    rts
    tma #$40
    pha
    lda #$7D
    tam #$40
    jsr $D1B7
    pla
    tam #$40
    rts
    jsr $82B1
    nop
    jmp $7E46
M24_3B665_dynamicSatStart:
    jsr $7E90
    lda $8022
    sta.w $0002
    jmp $5C4D
M24_3B671_dynamicSatCount:
    cly
    lda.b $1F
    cmp #$01
    bne M24_3B684_fullDynamicSatCount
    lda $8022
    lsr
    lsr
    eor #$FF
    ina
    clc
    adc #$20
    rts
M24_3B684_fullDynamicSatCount:
    lda #$20
    rts
M24_3B687_dynamicSatPrefixWords:
    .db $00
M24_3B688_writeDynamicSpriteX:
    lda ($14),y
    sec
    sbc.b $52,x
    pha
    iny
    lda ($14),y
    sbc.b $53,x
    bne M24_3B6A4
    pla
    cmp #$E0
    bcs M24_3B6A5
    sta.w $0002
    stz.w $0003
    iny
    jmp $5C88
M24_3B6A4:
    pla
M24_3B6A5:
    st1 #$20
    st2 #$01
    iny
    jmp $5C88
    jsr $7E15
    bra M24_3B6C0
    jsr $7EA3
    lda $2AD4
    clc
    adc #$41
    sta $7D56
    bra M24_3B6D6
M24_3B6C0:
    jsr $7E90
    nop
    jmp $7DAD
    dex
    jsr $523B
    st0 #$0D
    st1 #$B6
    inx
    jmp $523F
    jsr $7E93
M24_3B6D6:
    nop
    jsr $7DA7
    jsr $7DA0
    jsr $7D58
    jsr $7D58
    jsr $7EBC
    jsr $7D58
    jsr $7EBC
    jsr $7D58
    jsr $7D58
    jsr $7EBC
    jsr $7EBC
    jsr $7D58
    jsr $7D58
    jsr $7EBC
    jsr $7D58
    jsr $7D58
    jsr $7EBC
    jsr $81A4
    jsr $81F0
    jsr $7D58
    jsr $7EBC
    jsr $7EBC
    jsr $5C69
    tma #$40
    pha
    lda #$7D
    tam #$40
    jsr $D207
    pla
    tam #$40
    nop
    nop
    tma #$40
    pha
    lda #$7D
    tam #$40
    jsr $D265
    pla
    tam #$40
    nop
    nop
    tma #$40
    pha
    lda #$7D
    tam #$40
    jsr $D2B8
    pla
    tam #$40
    nop
    nop
    tma #$40
    pha
    lda #$7D
    tam #$40
    jsr $D2D3
    pla
    tam #$40
    nop
    nop
M24_3B758_staticBatBridge:
    php
    pha
    tma #$40
    pha
    lda #$7D
    tam #$40
    jsr $CB38
    pla
    tam #$40
    pla
    plp
    jmp $76C3
    .db $E0, $80, $ED, $00
T24_DynamicMasks16:
    .dw $006B, $0060, $0050, $0180
    .dw $006B, $0080, $0050, $0180
    .dw $006B, $00A0, $0050, $0180
    .dw $006B, $00C0, $0050, $0180
    .dw $006B, $00E0, $0050, $0180
    .dw $00F3, $0060, $0050, $0180
    .dw $00F3, $0080, $0050, $0180
    .dw $00F3, $00A0, $0050, $0180
    .dw $00F3, $00C0, $0050, $0180
    .dw $00F3, $00E0, $0050, $0180
    .dw $007B, $00E0, $0050, $3180
    .dw $00BB, $00E0, $0050, $3180
M24_3B7D0_dynamicMasks17:
    ; Each SAT entry contains four words in order: Y, X, pattern and attributes.
    .dw $0061, $0048, $0050, $0180
    .dw $0061, $0068, $0050, $0180
    .dw $0061, $0088, $0050, $0180
    .dw $0061, $00A8, $0050, $0180
    .dw $0061, $00C8, $0050, $0180
    .dw $0061, $00E8, $0050, $0080
    .dw $00ED, $0048, $0050, $0180
    .dw $00ED, $0068, $0050, $0180
    .dw $00ED, $0088, $0050, $0180
    .dw $00ED, $00A8, $0050, $0180
    .dw $00ED, $00C8, $0050, $0180
    .dw $00ED, $00E8, $0050, $0080
M24_3B830_JumpTemplate:
    jmp $8023
    .db $B1, $14, $38, $00, $00, $00, $00
.ends

.bank 58 slot 0
.org $1C00
.section "M24_03FC00_0400" force
M24_3FC00_captionCdFrame:
    stz $DF81
    ldx $A588
    lda $A9FC,x
    cmp #$FF
    bne M24_3FC14_serviceRequest
    lda #$FF
    sta $A1C2
    bra M24_3FC6B_updateCue
M24_3FC14_serviceRequest:
    lda #$01
    sta $A1C2
    lda $DF8A
    beq M24_3FC23_askDrive
    stz $DF8A
    bra M24_3FC4C_acceptPosition
M24_3FC23_askDrive:
    lda $DF88
    bne M24_3FC34_checkQueryDeadline
    lda $DF87
    bmi M24_3FC47_readWithBios
    beq M24_3FC47_readWithBios
    jsr $DD21
    bra M24_3FC6B_updateCue
M24_3FC34_checkQueryDeadline:
    dec $DF89
    bne M24_3FC6B_updateCue
    stz $0C01
    stz $1403
    jsr $DE2B
    stz $DF87
    bra M24_3FC6B_updateCue
M24_3FC47_readWithBios:
    jsr $DE8B
    bcc M24_3FC6B_updateCue
M24_3FC4C_acceptPosition:
    lda #$FF
    sta $A1C2
    inc $DF81
    lda $DF7D
    sta $503A
    clc
    adc #$03
    sta $DF7F
    lda $DF7E
    sta $503B
    adc #$00
    sta $DF80
M24_3FC6B_updateCue:
    ldx $A588
M24_3FC6E:
    lda $DF80
    cmp $A9FC,x
    bcc M24_3FC86
    bne M24_3FC80
    lda $DF7F
    cmp $A9CA,x
    bcc M24_3FC86
M24_3FC80:
    inx
    stx $A588
    bra M24_3FC6E
M24_3FC86:
    lda $DF80
    cmp $A966,x
    bcc M24_3FCAB_clockBlank
    bne M24_3FC98_clockVisible
    lda $DF7F
    cmp $A934,x
    bcc M24_3FCAB_clockBlank
M24_3FC98_clockVisible:
    lda $DF81
    beq M24_3FCA9_show
    lda $A9CA,x
    ldy $A9FC,x
    jsr $DCD6
    jsr $DCCC
M24_3FCA9_show:
    sec
    rts
M24_3FCAB_clockBlank:
    lda $DF81
    beq M24_3FCCA_blank
    lda $A966,x
    cmp #$FF
    beq M24_3FCCA_blank
    tay
    lda $A934,x
    jsr $DCD6
    lda $AA60,x
    ldy $AA92,x
    jsr $DCE1
    jsr $DCCC
M24_3FCCA_blank:
    clc
    rts
M24_3FCCC_pollNextFieldIfDue:
    lda $A1C2
    cmp #$01
    bne M24_3FD1E_pollPlanned
    jmp $DD21
M24_3FCD6_shortenDisplayPoll:
    sec
    sbc $DF7F
    pha
    tya
    sbc $DF80
    bra M24_3FCEA_boundPoll
M24_3FCE1_shortenStagePoll:
    sec
    sbc $503A
    pha
    tya
    sbc $503B
M24_3FCEA_boundPoll:
    bcc M24_3FD1F_distantEdge
    cmp #$02
    bcs M24_3FD1F_distantEdge
    sta $DF83
    lsr
    pla
    sta $DF82
    ror
    lsr
    sta $DF84
    lda $DF82
    sec
    sbc $DF84
    pha
    lda $DF83
    sbc #$00
    bne M24_3FD1F_distantEdge
    pla
    cmp #$04
    bcs M24_3FD15_subtractField
    lda #$01
    bra M24_3FD16_capPoll
M24_3FD15_subtractField:
    dea
M24_3FD16_capPoll:
    cmp $A1C2
    bcs M24_3FD1E_pollPlanned
    sta $A1C2
M24_3FD1E_pollPlanned:
    rts
M24_3FD1F_distantEdge:
    pla
    rts
M24_3FD21_beginCdQuery:
    lda $DF87
    bmi M24_3FD77_busUnavailable
    lda $DF88
    bne M24_3FD77_busUnavailable
    lda $22A4
    bne M24_3FD77_busUnavailable
    lda $1800
    bmi M24_3FD78_useBiosQueries
    lda $DF86
    bne M24_3FD44_selectDrive
    tii $DFE1,$5000,$0007
    inc $DF86
M24_3FD44_selectDrive:
    lda $1802
    and #$1F
    sta $DF8B
    sta $1802
    lda #$81
    sta $1801
    sta $1800
    stz $DF8D
    stz $DF8E
    stz $DF8F
    lda #$FF
    sta $DF90
    lda #$40
    sta $DF8C
    lda #$04
    sta $DF89
    inc $DF88
    lda #$18
    jmp $DE22
M24_3FD77_busUnavailable:
    rts
M24_3FD78_useBiosQueries:
    lda #$FF
    sta $DF87
    rts
M24_3FD7E_runCdWorker:
    phx
    phy
    stz $0C01
    stz $1403
    lda $DF88
    bne M24_3FD8E_processBus
    jmp $DE1F
M24_3FD8E_processBus:
    lda $1800
    and #$F8
    tax
    lda $DF8F
    beq M24_3FDA8_waitForRequest
    txa
    and #$40
    bne M24_3FDF8_noBusProgress
M24_3FD9E_releaseAck:
    lda #$80
    trb $1802
    stz $DF8F
    bra M24_3FDF1_busProgress
M24_3FDA8_waitForRequest:
    txa
    bpl M24_3FE03_completeTransfer
    and #$40
    beq M24_3FDF8_noBusProgress
    cpx #$D0
    bne M24_3FDC5_readReplyByte
    ldx $DF8E
    cpx #$0A
    bcs M24_3FE19_abandonSelection
    lda $DF91,x
    sta $1801
    inc $DF8E
    bra M24_3FDE2_acknowledgeByte
M24_3FDC5_readReplyByte:
    lda $1801
    cpx #$C8
    bne M24_3FDDB_readCommandStatus
    ldx $DF8D
    cpx #$0A
    bcs M24_3FE19_abandonSelection
    sta $DF9B,x
    inc $DF8D
    bra M24_3FDE2_acknowledgeByte
M24_3FDDB_readCommandStatus:
    cpx #$D8
    bne M24_3FDE2_acknowledgeByte
    sta $DF90
M24_3FDE2_acknowledgeByte:
    lda #$80
    tsb $1802
    inc $DF8F
    lda $1800
    and #$40
    beq M24_3FD9E_releaseAck
M24_3FDF1_busProgress:
    lda #$40
    sta $DF8C
    bra M24_3FDFD_continueTransfer
M24_3FDF8_noBusProgress:
    dec $DF8C
    beq M24_3FE19_abandonSelection
M24_3FDFD_continueTransfer:
    cla
    jsr $DE22
    bra M24_3FE1F_returnWorker
M24_3FE03_completeTransfer:
    lda $DF8D
    cmp #$0A
    bne M24_3FE19_abandonSelection
    lda $DF90
    bne M24_3FE19_abandonSelection
    jsr $DE3A
    bcc M24_3FE19_abandonSelection
    inc $DF8A
    bra M24_3FE1C_releaseSelection
M24_3FE19_abandonSelection:
    jsr $DD78
M24_3FE1C_releaseSelection:
    jsr $DE2B
M24_3FE1F_returnWorker:
    jmp $5000
M24_3FE22_armWorker:
    sta $0C00
    lda #$01
    sta $0C01
    rts
M24_3FE2B_restoreCdControl:
    lda $DF88
    beq M24_3FE39_alreadyReleased
    lda $DF8B
    sta $1802
    stz $DF88
M24_3FE39_alreadyReleased:
    rts
M24_3FE3A_decodePosition:
    lda $DF9B
    bne M24_3FE89_unavailable
    lda $DF9D
    cmp #$24
    bne M24_3FE89_unavailable
    lda $DFA1
    jsr $DEDF
    cmp #$4B
    bcs M24_3FE89_unavailable
    sta $DF85
    lda $DFA0
    jsr $DEDF
    cmp #$3C
    bcs M24_3FE89_unavailable
    tay
    lda $DF9F
    cmp #$04
    bcs M24_3FE89_unavailable
    tax
    lda $DEFD,y
    clc
    adc $DF85
    sta $DF85
    lda $DF39,y
    adc #$00
    tay
    lda $DF85
    clc
    adc $DF75,x
    sta $DF7D
    tya
    adc $DF79,x
    sta $DF7E
    sec
    rts
M24_3FE89_unavailable:
    clc
    rts
M24_3FE8B_queryCdPosition:
    lda $22A4
    bne M24_3FE89_unavailable
    lda $1802
    pha
    lda $229B
    pha
    tii $20F8,$DFA5,$0008
    tii $224C,$DFAD,$0034
    lda #$9B
    sta.b $FA
    lda #$DF
    sta.b $FB
    jsr $E01E
    pha
    tii $DFAD,$224C,$0034
    tii $DFA5,$20F8,$0008
    pla
    tax
    pla
    sta $229B
    pla
    and #$1F
    sta $1802
    cpx #$00
    bne M24_3FE89_unavailable
    jsr $DE3A
    bcc M24_3FE89_unavailable
    lda $DF87
    nop
    lda #$01
    sta $DF87
    rts
M24_3FEDF_decimalByte:
    pha
    lsr
    lsr
    lsr
    lsr
    tax
    pla
    and #$0F
    clc
    adc $DEED,x
    rts
M24_3FEED_tens:
    .db $00, $0A, $14, $1E, $28, $32, $3C, $46, $50, $5A, $FF, $FF, $FF, $FF, $FF, $FF
M24_3FEFD_secondLow:
    SectorLookup 60, 75
M24_3FF75_minuteLow:
    SectorLookup 4, 4500
    .dsb 20, $00
    .db $DD, $0A
    .dsb 78, $00
    ply
    plx
    pla
    tam #$40
    pla
    rti
    cly
    jsr $5020
    jmp $E084
    .db $2B, $85, $00, $3D, $01, $7E, $34, $FF, $F8, $E8, $F7, $F1, $FB, $83, $FF, $47
    .db $F4
.ends
