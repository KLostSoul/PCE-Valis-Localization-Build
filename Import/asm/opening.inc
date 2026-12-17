; Valis Korean v1.0.2 | Track 18 entry, display updates and CD position sampling
; graphics.insert rebuilds title and opening card assets from the original layout and Import artwork.
; Module 18 offsets are relative to Track 02 sector 2306.

; ===== Module 18 / sector 2306 =====

.bank 6 slot 0
.org $10A4
.section "M18_0010A4_0013" force
M18_010A4:
    jsr $6FF7
    nop
    nop
    nop
    nop
    lda #$08
    sta.w $0000
    jsr $700A
    nop
    nop
    nop
    nop
.ends

.bank 6 slot 0
.org $112F
.section "M18_00112F_0007" force
M18_0112F:
    jsr $7035
    nop
    nop
    nop
    nop
.ends

.bank 6 slot 0
.org $11BC
.section "M18_0011BC_0005" force
M18_011BC:
    jsr $7464
    nop
    nop
.ends

.bank 6 slot 0
.org $1896
.section "M18_001896_0003" force
M18_01896:
    jsr $8423
.ends

.bank 6 slot 0
.org $1CB4
.section "M18_001CB4_0003" force
M18_01CB4:
    jsr $7552
.ends

.bank 6 slot 0
.org $1D04
.section "M18_001D04_0034" force
M18_01D04:
    jmp $701D
    nop
    sta.w $0002
    lda #$0C
    sta.w $0003
    jmp $C5A0
    nop
    sta.b $14
    lda #$38
    sta.b $15
    clx
    lda #$02
    sta.b $1F
    cly
    lda #$20
    sta.b $1E
    jmp $C125
    sbc.b $56,x
    sta.w $0002
    iny
    lda ($14),y
    sbc.b $57,x
    sta.w $0003
    iny
    jmp $C15E
.ends

.bank 6 slot 0
.org $1D65
.section "M18_001D65_0016" force
M18_01D65:
    jmp $C1D0
    nop
    inc.b $15
    lda.b $68
    bne M18_01D72
    jmp $5D1F
M18_01D72:
    inx
    inx
    jmp $5D1F
    jmp $702B
    nop
.ends

.bank 7 slot 0
.org $060B
.section "M18_00260B_0003" force
M18_0260B:
    jsr $4001
.ends

.bank 7 slot 0
.org $06FE
.section "M18_0026FE_0003" force
M18_026FE:
    jsr $4050
.ends

.bank 7 slot 0
.org $0C16
.section "M18_002C16_0003" force
M18_02C16:
    jsr $7474
.ends

.bank 7 slot 0
.org $0FCD
.section "M18_002FCD_0085" force
M18_02FCD_roomBridge:
    php
    sei
    pha
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $C001
    pla
    tam #$40
    pla
    plp
    jmp $8177
M18_02FE2_closeupBridge:
    php
    sei
    pha
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $C184
    pla
    tam #$40
    pla
    plp
    jmp $7B13
M18_02FF7_scrollXBridge:
    php
    sei
    pha
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $C0D0
    pla
    tam #$40
    pla
    plp
    rts
M18_0300A_scrollYBridge:
    php
    sei
    pha
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $C0E7
    pla
    tam #$40
    pla
    plp
    rts
    tma #$40
    pha
    lda #$85
    tam #$40
    st0 #$00
    lda #$2C
    jmp $5D08
M18_0302B_satEndBridge:
    pla
    tam #$40
    st0 #$13
    lda #$00
    jmp $5D7B
M18_03035_captureScrollBridge:
    php
    sei
    pha
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $C1B2
    pla
    tam #$40
    pla
    plp
    rts
    tma #$40
    pha
    lda #$85
    tam #$40
    jmp $CD32
.ends

.bank 7 slot 0
.org $13C9
.section "M18_0033C9_0084" force
M18_033C9_doorMarginBridge:
    php
    sei
    pha
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $C2F7
    pla
    tam #$40
    pla
    plp
    jmp $7B13
M18_033DE_breadMarginBridge:
    php
    sei
    pha
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $C32D
    pla
    tam #$40
    pla
    plp
    rts
    nop
    nop
M18_033F3_entranceSetupBridge:
    php
    sei
    pha
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $C344
    pla
    tam #$40
    pla
    plp
    jmp $5606
M18_03408_entranceFrameBridge:
    php
    sei
    pha
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $C39B
    pla
    tam #$40
    pla
    plp
    lda $2066
    rts
M18_0341E_entranceIrqBridge:
    lda.w $0000
    sta.b $01
    bbr2 $01,M18_03443
    lda $744C
    beq M18_03443
    st0 #$05
    sta.w $0002
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $C3E4
    pla
    tam #$40
    lda.b $01
    and #$3F
    beq M18_03449
M18_03443:
    stz $22D2
    jmp $5096
M18_03449:
    jmp $51BC
    .db $00
.ends

.bank 7 slot 0
.org $1464
.section "M18_003464_0027" force
M18_03464:
    tma #$40
    pha
    lda #$85
    tam #$40
    jmp $CDA1
    pla
    tam #$40
    jmp $E084
    sei
    stz.b $F5
    stz $0C01
    stz $0C00
    stz $1403
    lda #$00
    sta $2204
    lda #$00
    sta $2205
    rts
.ends

.bank 7 slot 0
.org $14A4
.section "M18_0034A4_0011" force
M18_034A4:
    pla
    tam #$40
    lda.b $33
    sta.w $0000
    rts
    .db $FF
    pla
    tam #$40
    pla
    rti
    nop
    nop
.ends

.bank 7 slot 0
.org $14CD
.section "M18_0034CD_009A" force
M18_034CD_finish128Bridge:
    php
    sei
    pha
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $C469
    pla
    tam #$40
    pla
    plp
    rts
M18_034E0_finish176Bridge:
    php
    sei
    pha
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $C049
    pla
    tam #$40
    pla
    plp
    rts
M18_034F3_finish256Bridge:
    php
    sei
    pha
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $C05B
    pla
    tam #$40
    pla
    plp
    rts
M18_03506_finish96Bridge:
    php
    sei
    pha
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $C077
    pla
    tam #$40
    pla
    plp
    rts
M18_03519_finishFullBridge:
    php
    sei
    pha
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $C42F
    pla
    tam #$40
    pla
    plp
    rts
    php
    sei
    pha
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $D3C0
    pla
    tam #$40
    pla
    plp
    rts
M18_0353F_request116Bridge:
    php
    sei
    pha
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $C0A9
    pla
    tam #$40
    pla
    plp
    rts
M18_03552_applyDeferredBridge:
    php
    sei
    pha
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $C0BC
    pla
    tam #$40
    pla
    plp
    rts
    .db $00, $00
.ends

.bank 7 slot 0
.org $172D
.section "M18_00372D_0020" force
M18_0372D_trainSetupBridge:
    php
    sei
    pha
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $C442
    pla
    tam #$40
    pla
    plp
    jmp $8201
    pha
    tma #$40
    pha
    lda #$85
    tam #$40
    jmp $D8E0
.ends

.bank 7 slot 0
.org $1CFE
.section "M18_003CFE_0006" force
M18_03CFE:
    .db $04, $0C, $02, $0F, $0D, $EF
.ends

.bank 8 slot 0
.org $0183
.section "M18_004183_000E" force
M18_04183:
    lda #$02
    sta.w $0003
    lda #$0B
    sta.b $33
    sta.w $0000
    lda #$1F
.ends

.bank 8 slot 0
.org $01A5
.section "M18_0041A5_0031" force
M18_041A5:
    lda #$0F
    sta.w $0003
    lda #$0D
    sta.b $33
    sta.w $0000
    lda #$EF
    sta.w $0002
    lda #$00
    jmp $74CD
    rts
    lda #$0A
    sta.b $33
    sta.w $0000
    lda #$02
    sta.w $0002
    lda #$02
    sta.w $0003
    lda #$0B
    sta.b $33
    sta.w $0000
    lda #$1F
.ends

.bank 8 slot 0
.org $01EA
.section "M18_0041EA_0016" force
M18_041EA:
    lda #$0F
    sta.w $0003
    lda #$0D
    sta.b $33
    sta.w $0000
    lda #$EF
    sta.w $0002
    lda #$00
    jmp $74E0
.ends

.bank 8 slot 0
.org $022F
.section "M18_00422F_0016" force
M18_0422F:
    lda #$0F
    sta.w $0003
    lda #$0D
    sta.b $33
    sta.w $0000
    lda #$EF
    sta.w $0002
    lda #$00
    jmp $74F3
.ends

.bank 8 slot 0
.org $0274
.section "M18_004274_0016" force
M18_04274:
    lda #$0F
    sta.w $0003
    lda #$0D
    sta.b $33
    sta.w $0000
    lda #$EF
    sta.w $0002
    lda #$00
    jmp $7506
.ends

.bank 8 slot 0
.org $031A
.section "M18_00431A_0003" force
M18_0431A:
    jmp $7519
.ends

.bank 8 slot 0
.org $0423
.section "M18_004423_000E" force
M18_04423:
    tma #$20
    pha
    lda #$84
    tam #$20
    jsr $C950
    pla
    tam #$20
    rts
.ends

.bank 8 slot 0
.org $073C
.section "M18_00473C_0003" force
M18_0473C:
    jsr $7048
.ends

.bank 8 slot 0
.org $076C
.section "M18_00476C_0006" force
M18_0476C:
    lda #$69
    sta.b $F8
    lda #$AE
.ends

.bank 8 slot 0
.org $07AB
.section "M18_0047AB_0003" force
M18_047AB:
    jsr $D680
.ends

.bank 8 slot 0
.org $07E8
.section "M18_0047E8_0003" force
M18_047E8:
    jsr $6FCD
.ends

.bank 8 slot 0
.org $0878
.section "M18_004878_0002" force
M18_04878:
    ldx #$1D
.ends

.bank 8 slot 0
.org $093C
.section "M18_00493C_0003" force
M18_0493C:
    jsr $6FE2
.ends

.bank 8 slot 0
.org $09A3
.section "M18_0049A3_0006" force
M18_049A3:
    lda #$88
    sta.b $F8
    lda #$AB
.ends

.bank 8 slot 0
.org $0A67
.section "M18_004A67_0002" force
M18_04A67:
    ldx #$01
.ends

.bank 8 slot 0
.org $0B2B
.section "M18_004B2B_0006" force
M18_04B2B:
    lda #$19
    sta.b $F8
    lda #$AC
.ends

.bank 8 slot 0
.org $0BFE
.section "M18_004BFE_0004" force
M18_04BFE:
    ldy #$02
    ldx #$38
.ends

.bank 8 slot 0
.org $0C8C
.section "M18_004C8C_0004" force
M18_04C8C:
    jsr $CF00
    nop
.ends

.bank 8 slot 0
.org $0D0C
.section "M18_004D0C_0004" force
M18_04D0C:
    jsr $CF12
    nop
.ends

.bank 8 slot 0
.org $0D24
.section "M18_004D24_0006" force
M18_04D24:
    lda #$76
    sta.b $F8
    lda #$AC
.ends

.bank 8 slot 0
.org $0DFF
.section "M18_004DFF_0004" force
M18_04DFF:
    ldy #$02
    ldx #$3A
.ends

.bank 8 slot 0
.org $0FA9
.section "M18_004FA9_0006" force
M18_04FA9:
    lda #$0E
    sta.b $F8
    lda #$AD
.ends

.bank 8 slot 0
.org $0FE6
.section "M18_004FE6_0003" force
M18_04FE6:
    jsr $D620
.ends

.bank 8 slot 0
.org $103E
.section "M18_00503E_0003" force
M18_0503E:
    jsr $D600
.ends

.bank 8 slot 0
.org $1143
.section "M18_005143_0002" force
M18_05143:
    ldx #$15
.ends

.bank 8 slot 0
.org $1158
.section "M18_005158_0003" force
M18_05158:
    jsr $6FE2
.ends

.bank 8 slot 0
.org $11B8
.section "M18_0051B8_0006" force
M18_051B8:
    lda #$7B
    sta.b $F8
    lda #$AD
.ends

.bank 8 slot 0
.org $126D
.section "M18_00526D_0007" force
M18_0526D:
    jsr $73F3
    ldy #$03
    ldx #$1C
.ends

.bank 8 slot 0
.org $130E
.section "M18_00530E_0005" force
M18_0530E:
    jsr $CF30
    nop
    nop
.ends

.bank 8 slot 0
.org $1398
.section "M18_005398_0006" force
M18_05398:
    lda #$E4
    sta.b $F8
    lda #$AD
.ends

.bank 8 slot 0
.org $13D8
.section "M18_0053D8_0003" force
M18_053D8:
    jsr $D620
.ends

.bank 8 slot 0
.org $145C
.section "M18_00545C_0002" force
M18_0545C:
    ldx #$1B
.ends

.bank 8 slot 0
.org $14C9
.section "M18_0054C9_0021" force
M18_054C9:
    lda #$0F
    sta $2AD3
    lda #$EF
    sta $2AD4
    lda #$00
    sta $2AD5
    lda #$01
    jsr $752C
    stz.b $39
    lda #$46
    sta.b $F8
    lda #$A1
    sta.b $F9
    jsr $D612
.ends

.bank 8 slot 0
.org $15D0
.section "M18_0055D0_0003" force
M18_055D0:
    jsr $772D
.ends

.bank 8 slot 0
.org $15FA
.section "M18_0055FA_0004" force
M18_055FA:
    jsr $D6A8
    nop
.ends

.bank 8 slot 0
.org $165C
.section "M18_00565C_0002" force
M18_0565C:
    lda #$00
.ends

.bank 8 slot 0
.org $1685
.section "M18_005685_0002" force
M18_05685:
    lda #$00
.ends

.bank 8 slot 0
.org $16AB
.section "M18_0056AB_0002" force
M18_056AB:
    ldx #$1C
.ends

.bank 8 slot 0
.org $1757
.section "M18_005757_0002" force
M18_05757:
    lda #$20
.ends

.bank 8 slot 0
.org $1788
.section "M18_005788_0002" force
M18_05788:
    lda #$20
.ends

.bank 8 slot 0
.org $17B6
.section "M18_0057B6_0002" force
M18_057B6:
    ldx #$27
.ends

.bank 8 slot 0
.org $18BD
.section "M18_0058BD_0028" force
M18_058BD:
    lda #$02
    sta $2ACF
    lda #$1F
    sta $2AD0
    lda #$04
    sta $2AD1
    lda #$02
    sta $2AD2
    lda #$0F
    sta $2AD3
    lda #$EF
    sta $2AD4
    lda #$00
    sta $2AD5
    lda #$01
    jsr $753F
.ends

.bank 8 slot 0
.org $1912
.section "M18_005912_0004" force
M18_05912:
    jsr $D626
    nop
.ends

.bank 8 slot 0
.org $19B6
.section "M18_0059B6_0002" force
M18_059B6:
    ldx #$1C
.ends

.bank 8 slot 0
.org $1A92
.section "M18_005A92_0003" force
M18_05A92:
    jsr $73C9
.ends

.bank 8 slot 0
.org $1B4D
.section "M18_005B4D_0003" force
M18_05B4D:
    jsr $73C9
.ends

.bank 8 slot 0
.org $1BF1
.section "M18_005BF1_0003" force
M18_05BF1:
    jsr $73C9
.ends

.bank 8 slot 0
.org $1C1F
.section "M18_005C1F_0004" force
M18_05C1F:
    jsr $D639
    nop
.ends

.bank 8 slot 0
.org $1C5B
.section "M18_005C5B_000C" force
M18_05C5B:
    jsr $7048
    lda $2409
    jsr $6A5C
    jsr $7048
.ends

.bank 8 slot 0
.org $1CFF
.section "M18_005CFF_0003" force
M18_05CFF:
    jsr $73C9
.ends

.bank 8 slot 0
.org $1DDB
.section "M18_005DDB_0003" force
M18_05DDB:
    jsr $D640
.ends

.bank 8 slot 0
.org $1E49
.section "M18_005E49_0007" force
M18_05E49:
    lda #$00
    sta $2AE3
    lda #$C1
.ends

.bank 8 slot 0
.org $1EE4
.section "M18_005EE4_0013" force
M18_05EE4:
    tma #$40
    pha
    lda #$84
    tam #$40
    jsr $C900
    pla
    tam #$40
    jsr $CF60
    nop
    nop
    nop
.ends

.bank 8 slot 0
.org $1F95
.section "M18_005F95_0014" force
M18_05F95:
    .db $01, $01, $40, $A0, $40, $B8, $40, $D0, $40, $E8, $41, $00, $41, $18, $41, $30
    .db $41, $48, $41, $60
.ends

.bank 9 slot 0
.org $0900
.section "M18_008900_0197" force
M18_08900:
    lda #$95
    sta.b $04
    lda #$9F
    sta.b $05
    stz $2AE2
    tii $C920,$4001,$0177
    rts
    .db $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00
    phx
    phy
    ldx $2AE1
    lda.b $F9
    cmp #$01
    bne M18_08934
    sta $4FA0,x
    lda #$00
    ldy #$00
    bra M18_08955
M18_08934:
    asl
    lda #$00
    rol
    sta $4FA0,x
    lda.b $F8
    sta $402B
    lda.b $F9
    and #$7F
    sta $402C
    ldy #$00
M18_08949:
    lda $FFFF,y
    sta ($0A),y
    iny
    cpy #$18
    bne M18_08949
    lda #$00
M18_08955:
    sta ($0A),y
    iny
    cpy #$20
    bne M18_08955
    ply
    plx
    rts
    .db $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00
T18_BatGlyph: ; copied to or resident at $4050
    phx
    jsr $675B
    plx
    phx
    txa
    eor #$FF
    sec
    adc $2AE1
    tax
    lda $4FA0,x
    beq T18_FullAdvance
    dec $243D
T18_FullAdvance:
    plx
    rts
    .dsb 8,0 ; align center routine at $4070
    phx
    phy
    ldx #$00
    ldy #$00
M18_08995:
    lda ($04),y
    beq M18_089A5
    bmi M18_089A0
    cmp #$01
    beq M18_089A0
    inx
M18_089A0:
    inx
    iny
    iny
    bra M18_08995
M18_089A5:
    stx $243D
    lda #$20
    sec
    sbc $243D
    lsr
    sta $243D
    ply
    plx
    jmp $65B6
    .dsb 8,0 ; glyph 0 starts at $40A0 after relocation
T18_TitleGlyphs: .dsb 9*24,0 ; centered first row of Credits_Kor.csv
.ends

.bank 9 slot 0
.org $0B00
.section "M18_008B00_0443" force
M18_08B00:
; BAT command $04 takes X, Y and a tile list ending in $FF. A second $FF closes the card.
T18_PreviousLogo_Bat:
    .db 4, 7, 5
    .db $00, $01, $02, $03, $04, $05, $06, $07, $08, $09, $0A, $0B, $0C, $0D, $0E, $0F, $10, $11, $FF
    .db 4, 7, 6
    .db $12, $13, $14, $15, $16, $17, $18, $19, $1A, $1B, $1C, $1D, $1E, $1F, $20, $21, $22, $23, $FF
    .db 4, 14, 9
    .db $24, $25, $26, $27, $FF
    .db 4, 14, 10
    .db $28, $29, $2A, $29, $FF
    .db 4, 13, 15
    .db $2B, $2C, $2D, $2E, $2F, $2C, $FF
    .db 4, 13, 16
    .db $30, $31, $32, $33, $34, $35, $FF
    .db 4, 13, 17
    .db $36, $37, $38, $39, $3A, $3B, $FF
    .db 4, 14, 19
    .db $3C, $3D, $3E, $3F, $FF
    .db 4, 14, 20
    .db $40, $41, $42, $43, $FF
    .db 4, 14, 22
    .db $44, $45, $46, $47, $46, $FF
    .db 4, 13, 23
    .db $48, $49, $4A, $4B, $4C, $4D, $FF
    .db 4, 13, 24
    .db $4E, $4F, $50, $51, $52, $53, $FF
    .db $FF
T18_Card01_Bat:
    .db 4, 9, 38
    .db $54, $55, $56, $10, $57, $58, $59, $5A, $5B, $5C, $5D, $5E, $05, $5F, $FF
    .db 4, 9, 39
    .db $60, $22, $61, $62, $63, $64, $65, $22, $23, $66, $58, $67, $68, $67, $FF
    .db 4, 9, 42
    .db $69, $6A, $6B, $6C, $6D, $6E, $6F, $45, $70, $71, $72, $73, $74, $75, $FF
    .db 4, 9, 43
    .db $76, $77, $78, $79, $7A, $7B, $7C, $7D, $7E, $7F, $77, $80, $81, $82, $FF
    .db 4, 9, 46
    .db $83, $6C, $84, $85, $86, $87, $70, $88, $45, $89, $8A, $8B, $6A, $8C, $FF
    .db 4, 9, 47
    .db $76, $79, $8D, $8E, $8F, $7D, $7E, $90, $91, $92, $93, $7F, $77, $94, $FF
    .db 4, 9, 50
    .db $95, $96, $97, $58, $98, $8A, $99, $9A, $10, $9B, $6A, $9C, $9D, $9E, $FF
    .db 4, 9, 51
    .db $9F, $A0, $A1, $81, $A2, $93, $7C, $76, $77, $78, $77, $78, $77, $94, $FF
    .db $FF
T18_Card02_Bat:
    .db 4, 14, 40
    .db $A3, $A4, $A5, $A6, $FF
    .db 4, 14, 41
    .db $A7, $A8, $A9, $AA, $FF
    .db 4, 10, 44
    .db $69, $6A, $AB, $6A, $AC, $AD, $99, $AE, $9D, $AF, $B0, $B1, $FF
    .db 4, 10, 45
    .db $76, $77, $78, $77, $B2, $93, $7C, $76, $77, $B3, $7E, $8D, $FF
    .db 4, 7, 48
    .db $69, $6A, $B4, $8A, $B5, $B6, $89, $8A, $99, $B7, $B8, $B9, $45, $6D, $6A, $8C, $70, $B1, $FF
    .db 4, 7, 49
    .db $76, $77, $B2, $93, $BA, $BB, $92, $93, $7C, $76, $22, $B2, $91, $BC, $BD, $B3, $7E, $8D, $FF
    .db $FF
T18_Card03_Bat:
    .db 4, 9, 40
    .db $BE, $BF, $C0, $05, $C1, $54, $55, $56, $10, $C2, $C3, $C4, $C5, $C6, $FF
    .db 4, 9, 41
    .db $C7, $C8, $8D, $C9, $CA, $60, $22, $61, $62, $61, $22, $CB, $58, $67, $FF
    .db 4, 9, 44
    .db $CC, $CD, $CE, $8A, $B1, $CF, $D0, $D1, $D2, $D3, $B6, $D4, $9D, $9E, $FF
    .db 4, 9, 45
    .db $76, $77, $B2, $93, $8D, $D5, $BB, $BC, $22, $D6, $BB, $7F, $77, $94, $FF
    .db 4, 8, 48
    .db $D7, $D8, $D9, $02, $DA, $DB, $DC, $54, $55, $56, $10, $C2, $C3, $C4, $C5, $C6, $FF
    .db 4, 8, 49
    .db $DD, $DE, $DF, $14, $E0, $17, $E1, $60, $22, $61, $62, $61, $22, $CB, $58, $67, $FF
    .db 4, 9, 52
    .db $70, $99, $70, $E2, $E3, $B1, $E4, $E3, $E5, $B8, $E6, $10, $E7, $E8, $E9, $FF
    .db 4, 8, 53
    .db $7D, $7E, $EA, $7E, $BC, $79, $8D, $76, $79, $BC, $22, $78, $77, $80, $81, $82, $FF
    .db $FF
T18_Card04_Bat:
    .db 4, 10, 8
    .db $00, $01, $02, $03, $04, $00, $05, $06, $07, $08, $09, $04, $FF
    .db 4, 10, 9
    .db $0A, $0B, $0C, $0D, $0E, $0A, $0F, $10, $11, $0C, $12, $13, $FF
    .db 4, 9, 12
    .db $00, $14, $15, $16, $17, $00, $14, $18, $19, $1A, $1B, $1C, $1D, $04, $FF
    .db 4, 9, 13
    .db $0A, $0B, $1E, $1F, $20, $0A, $0B, $21, $22, $23, $24, $25, $26, $27, $FF
    .db 4, 8, 16
    .db $28, $29, $2A, $2B, $2C, $2D, $2E, $2F, $19, $30, $29, $31, $32, $33, $29, $34, $FF
    .db 4, 8, 17
    .db $35, $36, $37, $38, $39, $0F, $3A, $3B, $3C, $3D, $36, $3E, $3F, $40, $36, $41, $FF
    .db $FF
T18_Card05_Bat:
    .db 4, 9, 40
    .db $42, $43, $44, $45, $46, $47, $48, $00, $05, $06, $07, $08, $09, $04, $FF
    .db 4, 9, 41
    .db $49, $26, $4A, $24, $4B, $4C, $4D, $0A, $0F, $10, $11, $0C, $12, $13, $FF
    .db 4, 9, 44
    .db $4E, $2B, $4F, $50, $51, $2F, $19, $30, $29, $52, $53, $4F, $50, $34, $FF
    .db 4, 9, 45
    .db $54, $38, $55, $56, $57, $3B, $3C, $3D, $36, $37, $58, $55, $56, $41, $FF
    .db 4, 10, 48
    .db $59, $5A, $5B, $5C, $5D, $5E, $16, $17, $5F, $60, $1D, $04, $FF
    .db 4, 10, 49
    .db $0A, $1F, $61, $1F, $20, $0A, $1F, $62, $63, $64, $26, $27, $FF
    .db $FF
T18_Card06_Bat:
    .db 4, 10, 40
    .db $42, $43, $44, $45, $46, $47, $48, $65, $66, $67, $68, $69, $FF
    .db 4, 10, 41
    .db $49, $26, $4A, $24, $4B, $4C, $4D, $6A, $0D, $6B, $24, $4B, $FF
    .db 4, 8, 44
    .db $6C, $19, $6D, $19, $6E, $16, $6F, $19, $70, $71, $1D, $72, $73, $18, $19, $74, $FF
    .db 4, 8, 45
    .db $0A, $1F, $61, $1F, $61, $1F, $61, $1F, $20, $49, $26, $75, $63, $21, $1F, $20, $FF
    .db 4, 13, 48
    .db $76, $77, $78, $79, $7A, $7B, $FF
    .db 4, 13, 49
    .db $7C, $7D, $7E, $7F, $80, $81, $FF
    .db 4, 8, 52
    .db $82, $83, $84, $85, $86, $87, $88, $89, $8A, $8B, $8C, $8D, $8E, $8F, $90, $4D, $FF
    .db 4, 8, 53
    .db $91, $24, $25, $26, $92, $0F, $20, $49, $11, $1E, $0B, $93, $94, $95, $24, $4B, $FF
    .db $FF
T18_Card00_Bat:
    .db 4, 7, 5
    .db $00, $01, $02, $03, $04, $05, $06, $07, $08, $09, $0A, $0B, $0C, $0D, $0E, $0F, $10, $11, $FF
    .db 4, 7, 6
    .db $12, $13, $14, $15, $16, $17, $18, $19, $1A, $1B, $1C, $1D, $1E, $1F, $20, $21, $22, $23, $FF
    .db 4, 12, 9
    .db $24, $25, $26, $27, $28, $29, $2A, $2B, $FF
    .db 4, 12, 10
    .db $2C, $2D, $2E, $2F, $30, $31, $2E, $2F, $FF
    .db 4, 13, 15
    .db $32, $33, $34, $35, $36, $33, $FF
    .db 4, 13, 16
    .db $37, $38, $39, $3A, $3B, $3C, $FF
    .db 4, 13, 17
    .db $3D, $3E, $3F, $40, $41, $42, $FF
    .db 4, 14, 19
    .db $43, $44, $46, $47, $FF
    .db 4, 14, 20
    .db $48, $49, $4A, $4B, $FF
    .db 4, 14, 22
    .db $4C, $45, $4D, $4E, $4D, $FF
    .db 4, 13, 23
    .db $4F, $50, $51, $52, $53, $EB, $FF
    .db 4, 13, 24
    .db $EC, $ED, $EE, $EF, $F0, $F1, $FF
    .db $FF
    .db $FF, $FF, $FF, $FF, $FF, $FF, $FF
M18_08F00_enterAnimation:
    php
    sei
    lda #$00
    sta $5D25
    lda #$D3
    sta $5D26
    plp
    lda #$C0
    tsb.b $F3
    rts
M18_08F12_leaveAnimation:
    php
    sei
    lda #$25
    sta $5D25
    lda #$C1
    sta $5D26
    plp
    lda #$C0
    trb.b $F3
    rts
    .dsb 12,$FF ; gap before the next entry
M18_08F30_enterEntrance:
    php
    sei
    lda #$60
    sta $5D25
    lda #$D3
    sta $5D26
    plp
    lda #$02
    sta $2069
    rts
.ends

.bank 9 slot 0
.org $0F60
.section "M18_008F60_0065" force
M18_08F60_uploadTitle:
    st0 #$00
    st1 #$00
    st2 #$70
    st0 #$02
    tia $D000,$0002,$0500
    st0 #$00
    st1 #$E5
    st2 #$05
    st0 #$02
    tia $D500,$0002,$0026
    st0 #$00
    st1 #$05
    st2 #$06
    st0 #$02
    tia $D526,$0002,$0026
    lda #$02
    sta.b $33
    lda #$18
    sta $243D
    lda #$F6
    sta $2444
    lda #$05
    sta $2445
    lda #$16
    sta $2ADB
    lda #$06
    sta $2ADC
    lda #$80
    sta $2ADD
    sta $2ADF
    lda #$72
    sta $2ADE
    sta $2AE0
    lda #$0A
    sta $2AE1
    lda #$AA
    sta.b $04
    clx
    rts
.ends

.bank 9 slot 0
.org $1000
.section "M18_009000_054C" force
M18_09000:
; Upload 40 tiles from $D000 to VRAM word $7000. Each tile stores eight row pairs per plane pair.
T18_TitleTile00:
    .dw $0000, $0000, $0000, $0000, $0000, $0000, $0000, $0000
    .dw $0000, $0000, $0000, $0000, $0000, $0000, $0000, $0000
T18_TitleTile01:
    .dw $0000, $0000, $0000, $0000, $0000, $0000, $0000, $0000
    .dw $0000, $0000, $0000, $0000, $0000, $0000, $0000, $0000
T18_TitleTile02:
    .dw $0000, $0000, $0000, $0000, $0000, $0000, $0000, $0000
    .dw $0000, $0000, $0000, $0000, $0000, $0000, $0000, $0000
T18_TitleTile03:
    .dw $0000, $0000, $0000, $0000, $0000, $0000, $0000, $0000
    .dw $0000, $0000, $0000, $0000, $0000, $0000, $0000, $0000
T18_TitleTile04:
    .dw $0000, $0000, $0000, $0000, $0000, $0000, $0000, $0000
    .dw $0000, $0000, $0000, $0000, $0000, $0000, $0000, $0000
T18_TitleTile05:
    .dw $0000, $0000, $0000, $0000, $0000, $0000, $0000, $0000
    .dw $0000, $0000, $0000, $0000, $0000, $0000, $0000, $0000
T18_TitleTile06:
    .dw $0000, $0000, $0000, $0000, $0000, $0000, $0000, $0000
    .dw $0000, $0000, $0000, $0000, $0000, $0000, $0000, $0000
T18_TitleTile07:
    .dw $0000, $0000, $0000, $0000, $0000, $0000, $0000, $0000
    .dw $0000, $0000, $0000, $0000, $0000, $0000, $0000, $0000
T18_TitleTile08:
    .dw $0101, $0101, $0101, $0101, $0000, $0303, $0000, $0000
    .dw $0101, $0101, $0101, $0101, $0000, $0303, $0000, $0000
T18_TitleTile09:
    .dw $0101, $0101, $0000, $0000, $0000, $0000, $0000, $0000
    .dw $0101, $0101, $0000, $0000, $0000, $0000, $0000, $0000
T18_TitleTile10:
    .dw $FFFF, $0101, $0101, $FFFF, $1010, $FFFF, $0000, $FEFE
    .dw $FFFF, $0101, $0101, $FFFF, $1010, $FFFF, $0000, $FEFE
T18_TitleTile11:
    .dw $0101, $0101, $FEFE, $0000, $0000, $0000, $0000, $0000
    .dw $0101, $0101, $FEFE, $0000, $0000, $0000, $0000, $0000
T18_TitleTile12:
    .dw $0000, $0303, $0101, $0000, $0000, $8383, $0000, $0101
    .dw $0000, $0303, $0101, $0000, $0000, $8383, $0000, $0101
T18_TitleTile13:
    .dw $0101, $0101, $0101, $0000, $0000, $0000, $0000, $0000
    .dw $0101, $0101, $0101, $0000, $0000, $0000, $0000, $0000
T18_TitleTile14:
    .dw $4141, $FDFD, $0909, $F1F1, $4141, $FDFD, $0101, $0101
    .dw $4141, $FDFD, $0909, $F1F1, $4141, $FDFD, $0101, $0101
T18_TitleTile15:
    .dw $0000, $0000, $FFFF, $0000, $0000, $0000, $0000, $0000
    .dw $0000, $0000, $FFFF, $0000, $0000, $0000, $0000, $0000
T18_TitleTile16:
    .dw $0303, $0000, $0000, $8080, $0101, $0202, $0000, $0101
    .dw $0303, $0000, $0000, $8080, $0101, $0202, $0000, $0101
T18_TitleTile17:
    .dw $0101, $0101, $0101, $0000, $0000, $0000, $0000, $0000
    .dw $0101, $0101, $0101, $0000, $0000, $0000, $0000, $0000
T18_TitleTile18:
    .dw $F9F9, $4141, $4747, $A1A1, $1111, $0909, $0101, $0101
    .dw $F9F9, $4141, $4747, $A1A1, $1111, $0909, $0101, $0101
T18_TitleTile19:
    .dw $0000, $0000, $FFFF, $0000, $0000, $0000, $0000, $0000
    .dw $0000, $0000, $FFFF, $0000, $0000, $0000, $0000, $0000
T18_TitleTile20:
    .dw $0000, $0000, $0000, $0000, $0000, $0000, $0000, $0101
    .dw $0000, $0000, $0000, $0000, $0000, $0000, $0000, $0101
T18_TitleTile21:
    .dw $0101, $0202, $0000, $0000, $0000, $0000, $0000, $0000
    .dw $0101, $0202, $0000, $0000, $0000, $0000, $0000, $0000
T18_TitleTile22:
    .dw $4141, $4141, $4141, $4141, $4141, $A1A1, $A1A1, $1111
    .dw $4141, $4141, $4141, $4141, $4141, $A1A1, $A1A1, $1111
T18_TitleTile23:
    .dw $1111, $0909, $0101, $0000, $0000, $0000, $0000, $0000
    .dw $1111, $0909, $0101, $0000, $0000, $0000, $0000, $0000
T18_TitleTile24:
    .dw $0000, $0000, $0000, $0000, $0000, $8080, $0000, $0000
    .dw $0000, $0000, $0000, $0000, $0000, $8080, $0000, $0000
T18_TitleTile25:
    .dw $0000, $0000, $0000, $0000, $0000, $0000, $0000, $0000
    .dw $0000, $0000, $0000, $0000, $0000, $0000, $0000, $0000
T18_TitleTile26:
    .dw $0202, $0202, $0202, $0202, $0303, $0202, $0202, $0202
    .dw $0202, $0202, $0202, $0202, $0303, $0202, $0202, $0202
T18_TitleTile27:
    .dw $0202, $0303, $0000, $0000, $0000, $0000, $0000, $0000
    .dw $0202, $0303, $0000, $0000, $0000, $0000, $0000, $0000
T18_TitleTile28:
    .dw $0909, $0909, $0909, $0909, $F9F9, $0909, $0909, $0909
    .dw $0909, $0909, $0909, $0909, $F9F9, $0909, $0909, $0909
T18_TitleTile29:
    .dw $0909, $F9F9, $0101, $0000, $0000, $0000, $0000, $0000
    .dw $0909, $F9F9, $0101, $0000, $0000, $0000, $0000, $0000
T18_TitleTile30:
    .dw $0303, $0000, $0000, $0000, $0303, $8282, $0202, $0202
    .dw $0303, $0000, $0000, $0000, $0303, $8282, $0202, $0202
T18_TitleTile31:
    .dw $0202, $0303, $0000, $0000, $0000, $0000, $0000, $0000
    .dw $0202, $0303, $0000, $0000, $0000, $0000, $0000, $0000
T18_TitleTile32:
    .dw $F1F1, $1111, $1111, $1111, $F1F1, $0101, $0101, $0101
    .dw $F1F1, $1111, $1111, $1111, $F1F1, $0101, $0101, $0101
T18_TitleTile33:
    .dw $0101, $F9F9, $0101, $0000, $0000, $0000, $0000, $0000
    .dw $0101, $F9F9, $0101, $0000, $0000, $0000, $0000, $0000
T18_TitleTile34:
    .dw $0000, $0000, $0000, $0000, $0000, $0000, $0101, $0000
    .dw $0000, $0000, $0000, $0000, $0000, $0000, $0101, $0000
T18_TitleTile35:
    .dw $0000, $0303, $0000, $0000, $0000, $0000, $0000, $0000
    .dw $0000, $0303, $0000, $0000, $0000, $0000, $0000, $0000
T18_TitleTile36:
    .dw $1010, $1010, $1010, $2828, $4444, $8282, $0101, $0000
    .dw $1010, $1010, $1010, $2828, $4444, $8282, $0101, $0000
T18_TitleTile37:
    .dw $0000, $FFFF, $0000, $0000, $0000, $0000, $0000, $0000
    .dw $0000, $FFFF, $0000, $0000, $0000, $0000, $0000, $0000
T18_TitleTile38:
    .dw $0000, $0000, $0000, $0000, $0000, $0000, $0000, $0000
    .dw $0000, $0000, $0000, $0000, $0000, $0000, $0000, $0000
T18_TitleTile39:
    .dw $0000, $8080, $0000, $0000, $0000, $0000, $0000, $0000
    .dw $0000, $8080, $0000, $0000, $0000, $0000, $0000, $0000
M18_09500_titleBatTop:
    .db $00, $07, $04, $07, $06, $07, $08, $07, $0A, $07, $0C, $07, $0E, $07, $10, $07
    .db $12, $07, $14, $07, $16, $07, $18, $07, $1A, $07, $1C, $07, $1E, $07, $20, $07
    .db $22, $07, $24, $07, $26, $07
M18_09526_titleBatBottom:
    .db $01, $07, $05, $07, $07, $07, $09, $07, $0B, $07, $0D, $07, $0F, $07, $11, $07
    .db $13, $07, $15, $07, $17, $07, $19, $07, $1B, $07, $1D, $07, $1F, $07, $21, $07
    .db $23, $07, $25, $07, $27, $07
.ends

.bank 9 slot 0
.org $1600
.section "M18_009600_00BD" force
M18_09600:
    stz.b $03
    stz.b $02
M18_09604:
    lda.b $03
    beq M18_09604
    jsr $73DE
    inc.b $03
    inc.b $03
    jmp $523F
    jsr $D62E
    jmp $7D0E
    .dsb 8,$FF ; gap before the next entry
M18_09620:
    jsr $D62E
    jmp $7FF5
    jsr $D62E
    lda #$40
M18_0962B:
    tsb.b $F3
    rts
    php
    pha
    lda.b $03
M18_09632:
    cmp.b $03
    beq M18_09632
    pla
    plp
    rts
    jsr $D62E
    lda #$C0
    bra M18_0962B
M18_09640_handOffDoorWorkBank:
    php
    sei
    tma #$20
    pha
    lda #$85
    tam #$20
    lda #$4C
    sta $ADB8
    lda #$83
    sta $ADB9
    lda #$CE
    sta $ADBA
    tii $D666,$AEB0,$0008
    pla
    tam #$20
    plp
    jmp $9FAB
    tia $C1F7,$0002,$0058
    rts
    .dsb 18,$FF ; gap before the next entry
M18_09680_primeCdDuringFirstCredit:
    stz.b $03
    stz.b $02
    php
    sei
    pha
    phx
    phy
    tii $D69A,$5027,$000E
    jsr $5027
    ply
    plx
    pla
    plp
    jmp $523F
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $DA30
    pla
    tam #$40
    rts
    php
    sei
    lda #$C0
    tsb.b $F3
    st0 #$05
    lda.b $F3
    sta.w $0002
    lda.b $33
    sta.w $0000
    plp
    rts
    nop
.ends

.bank 10 slot 0
.org $0001
.section "M18_00A001_0B6C" force
M18_0A001:
    php
    sei
    phx
    st0 #$00
    st1 #$00
    st2 #$02
    ldx #$00
    jsr $C02D
    st0 #$00
    st1 #$00
    st2 #$03
    ldx #$20
    jsr $C02D
    st0 #$00
    st1 #$20
    st2 #$07
    ldx #$E0
    jsr $C02D
    lda.b $33
    sta.w $0000
    plx
    plp
    rts
M18_0A02D_clearLogoRecord:
    st0 #$02
M18_0A02F_clearLogoTiles:
    st1 #$FF
    st2 #$00
    dex
    bne M18_0A02F_clearLogoTiles
    rts
M18_0A037_finish128:
    sta.w $0003
    php
    pha
    lda #$40
    sta $C17F
    lda #$37
    sta $C180
    pla
    plp
    rts
M18_0A049_finish176:
    sta.w $0003
    php
    pha
    lda #$28
    sta $C17F
    lda #$2F
    sta $C180
    pla
    plp
    rts
M18_0A05B_finish256:
    pha
    lda $CD11
    beq M18_0A064_finishWideProfile
    jsr $CCF2
M18_0A064_finishWideProfile:
    pla
    sta.w $0003
    php
    pha
    lda #$00
    sta $C17F
    lda #$37
    sta $C180
    pla
    plp
    rts
M18_0A077_finish96:
    sta.w $0003
    php
    pha
    lda #$00
    sta $C17F
    lda #$47
    sta $C180
    pla
    plp
    rts
M18_0A089_finishFull:
    sta.w $0003
    php
    pha
    lda #$00
    sta $C17F
    lda #$00
    sta $C180
    pla
    plp
    rts
M18_0A09B_request192:
    stz $C181
    pha
    lda #$20
    sta $C182
    pla
    sta $828B
    rts
M18_0A0A9_request116:
    pha
    jsr $C5F3
    lda #$48
    sta $C181
    lda #$3B
    sta $C182
    pla
    sta $828B
    rts
M18_0A0BC_applyDeferred:
    php
    pha
    lda $C181
    sta $C17F
    lda $C182
    sta $C180
    stz $828B
    pla
    plp
    rts
M18_0A0D0_writeDisplayScrollX:
    php
    pha
    sec
    lda $2431
    sbc $C1CA
    sta.w $0002
    lda $2432
    sbc #$00
    sta.w $0003
    pla
    plp
    rts
M18_0A0E7_writeDisplayScrollY:
    php
    pha
    lda $CD11
    bne M18_0A101_projectTreeByr
    sec
    lda $2433
    sbc $C1CB
    jsr $C4BA
    lda $2434
    sbc #$00
    and #$01
    bra M18_0A104_compareDisplayByr
M18_0A101_projectTreeByr:
    jsr $CC8C
M18_0A104_compareDisplayByr:
    sta $C1CD
    cmp $C1CF
    bne M18_0A114_publishByr
    lda $C1CC
    cmp $C1CE
    beq M18_0A122_finishByr
M18_0A114_publishByr:
    tia $C1CC,$0002,$0002
    tii $C1CC,$C1CE,$0002
M18_0A122_finishByr:
    pla
    plp
    rts
M18_0A125_writeSpriteY:
    phy
    phx
    ldx #$08
M18_0A129_checkEmptySprite:
    lda ($14),y
    bne M18_0A13B
    iny
    dex
    bne M18_0A129_checkEmptySprite
    plx
    ply
    st1 #$00
    st2 #$00
    iny
    jmp $5D34
M18_0A13B:
    plx
    ply
    lda ($14),y
    sec
    sbc.b $56,x
    pha
    iny
    lda ($14),y
    sbc.b $57,x
    sta $C183
    pla
    clc
    adc $C180
    sta.w $0002
    lda $C183
    adc #$00
    sta.w $0003
    jmp $5D34
M18_0A15E_writeSpriteX:
    lda ($14),y
    sec
    sbc.b $52,x
    pha
    iny
    lda ($14),y
    sbc.b $53,x
    sta $C183
    pla
    clc
    adc $C17F
    sta.w $0002
    lda $C183
    adc #$00
    sta.w $0003
    jmp $5D45
M18_0A17F_displayX:
    .db $00
M18_0A180_displayY:
    .db $00
M18_0A181_pendingX:
    .db $00
M18_0A182_pendingY:
    .db $00
M18_0A183_projectedHigh:
    .db $00
M18_0A184_clearCloseupMargins:
    php
    sei
    phx
    phy
    ldy #$00
    jsr $C19B
    ldy #$01
    jsr $C19B
    lda.b $33
    sta.w $0000
    ply
    plx
    plp
    rts
    lda #$10
M18_0A19D:
    pha
    st0 #$00
    sta.w $0002
    sty.w $0003
    ldx #$10
    jsr $C02D
    pla
    clc
    adc #$20
    bcc M18_0A19D
    rts
M18_0A1B2_captureScroll:
    tii $2038,$2433,$0002
    php
    pha
    lda $C17F
    sta $C1CA
    lda $C180
    sta $C1CB
    pla
    plp
    rts
M18_0A1CA_capturedDisplayX:
    .db $00
M18_0A1CB_capturedDisplayY:
    .db $00
M18_0A1CC_nextByr:
    .db $00, $00
M18_0A1CE_lastByr:
    .db $FF, $FF
M18_0A1D0:
    lda $C52C
    beq M18_0A1EB
    cmp #$02
    beq M18_0A1E2
    tia $C1F7,$0002,$0068
    bra M18_0A1F2_finishSatTail
M18_0A1E2:
    tia $C1F7,$0002,$0048
    bra M18_0A1F2_finishSatTail
M18_0A1EB:
    tia $C1F7,$0002,$00A8
M18_0A1F2_finishSatTail:
    stz.b $1F
    jmp $5D77
T18_SatBuffer: .dsb 32*8,0 ; $C1F7
M18_0A2F7_prepareNarrowScene:
    lda $CD11
    bne M18_0A313_switchTreePage
M18_0A2FC_clearDoorRightMargin:
    php
    sei
    phx
    phy
    ldy #$02
    jsr $C316
    ldy #$03
    jsr $C316
    lda.b $33
    sta.w $0000
    ply
    plx
    plp
    rts
M18_0A313_switchTreePage:
    jmp $CC94
M18_0A316_clearDoorMarginPage:
    lda #$10
M18_0A318_clearDoorMarginRow:
    pha
    st0 #$00
    sta.w $0002
    sty.w $0003
    ldx #$08
    jsr $C02D
    pla
    clc
    adc #$20
    bcc M18_0A318_clearDoorMarginRow
    rts
M18_0A32D_clearBreadMargins:
    php
    sei
    phx
    phy
    ldy #$04
    jsr $C19B
    ldy #$05
    jsr $C19B
    lda.b $33
    sta.w $0000
    ply
    plx
    plp
    rts
M18_0A344_clearEntranceMargins:
    phx
    phy
    ldy #$00
    jsr $C19B
    ldy #$01
    jsr $C19B
    ldy #$02
    lda #$10
M18_0A354:
    pha
    st0 #$00
    sta.w $0002
    sty.w $0003
    ldx #$10
    jsr $C02D
    pla
    clc
    adc #$20
    cmp #$10
    bne M18_0A354
    st0 #$00
    st1 #$00
    st2 #$03
    ldx #$80
    jsr $C02D
    ldx #$80
    jsr $C02F
    lda.b $33
    sta.w $0000
    ply
    plx
    lda #$01
    sta $C42C
    tii $C395,$508E,$0003
    tii $C398,$50C0,$0003
    rts
; Install this IRQ branch on entry. Restore the saved nativeIrqEntry instructions on exit.
M18_0A395_entranceIrqJump:
    jmp $741E
M18_0A398_entranceFrameCall:
    jsr $7408
M18_0A39B_armEntranceRaster:
    lda.b $69
    cmp #$02
    bne M18_0A3E0_disableEntranceRaster
    lda.b $F3
    and.b $24
    sta $C42D
    bit #$C0
    beq M18_0A3E0_disableEntranceRaster
    stz $C42E
    clc
    lda $C1CE
    adc #$30
    sta $7565
    lda $C1CF
    adc #$00
    and #$01
    sta $7566
    st0 #$08
    st1 #$C0
    st2 #$00
    lda $C42D
    and #$3F
    ora #$04
    sta $744C
    st0 #$06
    st1 #$50
    st2 #$00
    ora #$80
    st0 #$05
    sta.w $0002
    rts
M18_0A3E0_disableEntranceRaster:
    stz $744C
    rts
M18_0A3E4_handleEntranceRaster:
    lda.b $01
    and #$FB
    sta.b $01
    lda $C42E
    beq M18_0A3F9_blankEntranceTop
    dea
    beq M18_0A3FE_prepareEntranceByr
    dea
    beq M18_0A415
    jmp $D10E
    rts
M18_0A3F9_blankEntranceTop:
    lda #$70
    jmp $C423
M18_0A3FE_prepareEntranceByr:
    st0 #$08
    tia $7565,$0002,$0002
    lda #$77
    jsr $C423
    lda $C42D
    ora #$04
    sta $744C
    rts
M18_0A415:
    lda #$F7
    jsr $C423
    lda $C42D
    and #$3B
    jsr $D103
    rts
M18_0A423_setEntranceCompare:
    inc $C42E
    st0 #$06
    sta.w $0002
    rts
M18_0A42C_entranceActive:
    .db $00
M18_0A42D_entranceControl:
    .db $00
M18_0A42E_entranceRasterPhase:
    .db $00
M18_0A42F_finishFullAndLeaveEntrance:
    pha
    lda $C42C
    beq M18_0A438_finishFullProfile
    jsr $C512
M18_0A438_finishFullProfile:
    pla
    jmp $C089
M18_0A43C_nativeIrqEntry:
    stz $22D2
M18_0A43F_nativeFrameLoad:
    lda $2066
M18_0A442_beginTrainPages:
    phx
    st0 #$00
    st1 #$00
    st2 #$02
    jsr $C461
    st0 #$00
    st1 #$00
    st2 #$06
    jsr $C461
    lda.b $33
    sta.w $0000
    lda #$01
    sta $C4D1
    plx
    rts
M18_0A461_clearTrainMargin:
    clx
    jsr $C02D
    clx
    jmp $C02F
M18_0A469_finish128AndPublishTrain:
    pha
    lda $C52C
    cmp #$02
    bne M18_0A477_checkTrainPage
    jsr $C5E8
    jsr $CC6D
M18_0A477_checkTrainPage:
    lda $C4D1
    beq M18_0A4B6_finish128Profile
    stz $C4D1
    inc $C52C
    phx
    st0 #$00
    st1 #$00
    st2 #$00
    st0 #$01
    st1 #$00
    st2 #$04
    st0 #$02
    ldx #$10
M18_0A493_copyTrainRow:
    tai $0002,$C4D2,$0040
    tia $C4D2,$0002,$0040
    dex
    bne M18_0A493_copyTrainRow
    st0 #$00
    st1 #$00
    st2 #$04
    jsr $C461
    jsr $C56F
    lda.b $33
    sta.w $0000
    plx
M18_0A4B6_finish128Profile:
    pla
    jmp $C037
M18_0A4BA_projectTrainByr:
    php
    sta $C1CC
    lda $C4D1
    beq M18_0A4CF
    lda $2433
    cmp #$80
    bne M18_0A4CF
    lda #$C9
    sta $C1CC
M18_0A4CF:
    plp
    rts
T18_TrainPagePending: .db 0
T18_NarrowBatRow: .dsw 32,0
    jsr $D340
    stz $744C
    lda #$FF
    sta $C1CF
    tii $C43C,$508E,$0003
    tii $C43F,$50C0,$0003
    rts
M18_0A52C_sceneClipMode:
    .db $00
M18_0A52D_streetClipSavedColor:
    .db $00, $00
M18_0A52F_streetClipSat:
    .dw $0077, $0020, $0040, $318F
    .dw $0077, $0040, $0040, $318F
    .dw $0077, $00E0, $0040, $318F
    .dw $0077, $0100, $0040, $318F
    .dw $00B7, $0020, $0040, $318F
    .dw $00B7, $0040, $0040, $318F
    .dw $00B7, $00E0, $0040, $318F
    .dw $00B7, $0100, $0040, $318F
M18_0A56F_prepareStreetClip:
    tii $282D,$C52D,$0002
    stz $282D
    stz $282E
    st0 #$00
    st1 #$00
    st2 #$08
    st0 #$02
    phx
    phy
    ldy #$08
M18_0A588_streetClipPattern:
    ldx #$10
M18_0A58A_streetClipPlane:
    st1 #$FF
    st2 #$FF
    dex
    bne M18_0A58A_streetClipPlane
    ldx #$30
M18_0A593_streetClipZero:
    st1 #$00
    st2 #$00
    dex
    bne M18_0A593_streetClipZero
    dey
    bne M18_0A588_streetClipPattern
    ply
    plx
    rts
M18_0A5A0_writeSceneClipPrefix:
    st0 #$02
    lda $C52C
    beq M18_0A5E4_finishSceneClipPrefix
    cmp #$02
    beq M18_0A5B4_writeFaceClipPrefix
    tia $C52F,$0002,$0040
    bra M18_0A5E4_finishSceneClipPrefix
M18_0A5B4_writeFaceClipPrefix:
    lda $3802
    bne M18_0A5BB_projectFaceClipX
    lda #$80
M18_0A5BB_projectFaceClipX:
    sec
    sbc #$20
    sta $C62F
    sta $C64F
    clc
    adc #$20
    sta $C637
    sta $C657
    adc #$20
    sta $C63F
    sta $C65F
    adc #$20
    sta $C647
    sta $C667
    tia $C60D,$0002,$0060
M18_0A5E4_finishSceneClipPrefix:
    cla
    jmp $5D14
M18_0A5E8_releaseSceneClip:
    tii $C52D,$282D,$0002
    stz $C52C
    rts
M18_0A5F3_prepareFaceClip:
    lda #$02
    sta $C52C
    st0 #$00
    st1 #$00
    st2 #$08
    st0 #$02
    tia $C66D,$0002,$0600
    lda.b $33
    sta.w $0000
    rts
M18_0A60D_faceClipSat:
    ; Each SAT entry contains four words in order: Y, X, pattern and attributes.
    .dw $007B, $005D, $0040, $308F
    .dw $007B, $00D8, $0040, $308F
    .dw $00AF, $005D, $0040, $308F
    .dw $00AF, $00D8, $0040, $308F
    .dw $006B, $0060, $0050, $018F
    .dw $006B, $0080, $0050, $018F
    .dw $006B, $00A0, $0050, $018F
    .dw $006B, $00C0, $0050, $018F
    .dw $00EF, $0060, $0054, $018F
    .dw $00EF, $0080, $0054, $018F
    .dw $00EF, $00A0, $0054, $018F
    .dw $00EF, $00C0, $0054, $018F
T18_MaskPatterns: ; TIA $C66D -> VRAM $0800, 12 sprites of 4 planes
    .rept 4
        .dsw 16,$FFE0 ; left 11 pixels in plane 0
        .dsw 48,0
        .dsw 64,0 ; transparent partner
    .endr
    .rept 2
        .dsw 12,0
        .dsw 4,$FFFF ; bottom four rows
        .dsw 48,0
    .endr
; Sprites 10 and 11 use 11 solid rows from the original data at $CB6D and $CBED.
.ends

.bank 10 slot 0
.org $0B83
.section "M18_00AB83_006A" force
M18_0AB83:
T18_Mask10_Tail:
    .dsw 5,0 ; remaining rows of plane 0
    .dsw 48,0 ; planes 1-3
.ends

.bank 10 slot 0
.org $0C03
.section "M18_00AC03_06BD" force
M18_0AC03:
T18_Mask11_Tail:
    .dsw 5,0 ; remaining rows of plane 0
    .dsw 48,0 ; planes 1-3
M18_0AC6D_prepareTreePage:
    phx
    st0 #$00
    st1 #$00
    st2 #$04
    jsr $C461
    st0 #$00
    st1 #$00
    st2 #$07
    jsr $C461
    plx
    lda #$01
    sta $CD11
    phy
    ldy #$80
    cla
    bra M18_0ACA0_copyNarrowRows
M18_0AC8C_selectTreeByr:
    lda #$09
    sta $C1CC
    lda #$01
    rts
M18_0AC94_copyNarrowPage:
    cla
    bit.b $38
    bpl M18_0AC9B_selectNarrowHalf
    lda #$02
M18_0AC9B_selectNarrowHalf:
    phy
    ldy.b $34
    bra M18_0ACA0_copyNarrowRows
M18_0ACA0_copyNarrowRows:
    phx
    pha
    st0 #$00
    st1 #$00
    st2 #$05
    st0 #$01
    st1 #$00
    pla
    sta.w $0003
    st0 #$02
    ldx #$10
    cpy #$80
    beq M18_0ACD2_copyRightNarrowRow
M18_0ACB8_copyLeftNarrowRow:
    tai $0002,$C4D2,$0040
    tia $C4D2,$0002,$0020
    tia $CD12,$0002,$0020
    dex
    bne M18_0ACB8_copyLeftNarrowRow
    bra M18_0ACEA_finishNarrowCopy
M18_0ACD2_copyRightNarrowRow:
    tai $0002,$C4D2,$0040
    tia $CD12,$0002,$0020
    tia $C4F2,$0002,$0020
    dex
    bne M18_0ACD2_copyRightNarrowRow
M18_0ACEA_finishNarrowCopy:
    lda.b $33
    sta.w $0000
    plx
    ply
    rts
M18_0ACF2_finishNarrowPages:
    stz $CD11
    phx
    st0 #$00
    st1 #$00
    st2 #$02
    clx
    jsr $C02D
    st0 #$00
    st1 #$00
    st2 #$07
    clx
    jsr $C02D
    lda.b $33
    sta.w $0000
    plx
    rts
    .db $00, $FF, $00, $FF, $00, $FF, $00, $FF, $00, $FF, $00, $FF, $00, $FF, $00, $FF
    .db $00, $FF, $00, $FF, $00, $FF, $00, $FF, $00, $FF, $00, $FF, $00, $FF, $00, $FF
    .db $00
    php
    sei
    tii $CFF3,$5000,$0026
    tii $D157,$5037,$0006
    lda #$45
    sta $7050
    lda #$D1
    sta $7051
    stz $D15F
    stz $D160
    stz $D162
    stz $D163
    stz $D15D
    stz $D15E
    stz $D264
    stz $D265
    jsr $D164
    jsr $CEA8
    lda $2204
    sta $7481
    lda $2205
    sta $7486
    lda #$42
    sta $2204
    lda #$77
    sta $2205
    stz $0C01
    lda #$70
    sta $0C00
    stz $1403
    lda #$00
    sta $0C01
    smb2 $F5
    plp
    jmp $746E
    inc $D15D
    bne M18_0AD9E
    inc $D15E
M18_0AD9E:
    jmp $74AE
    bbs5 $01,M18_0ADA7
    jmp $CE7D
M18_0ADA7:
    lda $243A
    beq M18_0ADAF
    jmp $CE83
M18_0ADAF:
    lda.b $F5
    and #$04
    bne M18_0ADB8
    jmp $CE7D
M18_0ADB8:
    jmp $D700
    lda #$86
    tam #$20
    jsr $D19A
    ldx $D15F
M18_0ADC5:
    lda $D15E
    cmp $A003,x
    bcc M18_0ADF4
    bne M18_0ADEA
    lda $D15D
    cmp $A002,x
    bcc M18_0ADF4
    bne M18_0ADEA
    jsr $D12F
    bcs M18_0ADC5
    lda $0C00
    and #$7F
    cmp $BE01,x
    bcc M18_0ADEA
    bne M18_0ADF4
M18_0ADEA:
    txa
    clc
    adc #$09
    tax
    stx $D15F
    bra M18_0ADC5
M18_0ADF4:
    lda $D15E
    cmp $A001,x
    bcs M18_0ADFF
    jmp $CE80
M18_0ADFF:
    bne M18_0AE1F
    lda $D15D
    cmp $A000,x
    bcc M18_0AE1C
    bne M18_0AE1F
    jsr $D12F
    bcs M18_0ADC5
    lda $0C00
    and #$7F
    cmp $BE00,x
    bcc M18_0AE1F
    beq M18_0AE1F
M18_0AE1C:
    jmp $CE80
M18_0AE1F:
    txa
    ina
    cmp $D160
    beq M18_0AE33
    cmp $D264
    bne M18_0AE1C
    lda $D265
    cmp $A008,x
    bne M18_0AE1C
M18_0AE33:
    jsr $CEC8
    txa
    ina
    cmp $D160
    bne M18_0AE40
    jmp $CE7A
M18_0AE40:
    sta $D160
    jmp $CE46
    lda #$68
    sta $CE5D
    sta $CE72
    lda #$D2
    sta $CE5E
    sta $CE74
    ldy #$06
    ldx #$0B
    lda #$8E
M18_0AE5C:
    sta $FFFF,y
    pha
    tya
    clc
    adc #$08
    tay
    pla
    dex
    bne M18_0AE5C
    st0 #$00
    st1 #$00
    st2 #$0C
    st0 #$02
    ldx #$FF
    ldy #$FF
    lda #$58
    jsr $BF2E
    pla
    tam #$20
M18_0AE7D:
    jmp $74A4
    pla
    tam #$20
    lda $D160
    beq M18_0AE7D
    stz $D160
    jsr $CEA8
    lda #$02
    sta $D163
    lda #$12
    sta $CE87
    bra M18_0AE7D
    dec $D163
    beq M18_0AEA2
    jmp $CE7D
M18_0AEA2:
    jsr $CF67
    jmp $CE7D
    st0 #$00
    st1 #$00
    st2 #$0C
    st0 #$02
    tma #$20
    pha
    lda #$86
    tam #$20
    phx
    phy
    ldx #$F7
    ldy #$C1
    lda #$58
    jsr $BF2E
    ply
    plx
    pla
    tam #$20
    rts
    stz $D163
    lda #$F5
    sta $CE87
    lda $D162
    beq M18_0AED8
    jmp $CF5E
M18_0AED8:
    inc $D162
    tii $CFDF,$50CB,$0007
    tii $CFE6,$50BD,$0003
    lda #$06
    sta $53B0
    sta $548F
    sta $5894
    sta $65B9
    sta $675C
    sta $503B
    lda #$50
    sta $53B1
    sta $5490
    sta $5895
    sta $65BA
    sta $675D
    sta $503C
    lda #$0C
    sta $53F8
    sta $54B6
    sta $58AC
    sta $6644
    sta $681A
    sta $7472
    lda #$50
    sta $53F9
    sta $54B7
    sta $58AD
    sta $6645
    sta $681B
    sta $7473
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
    phy
    ldy #$0E
M18_0AF61:
    dey
    bne M18_0AF61
    ply
    nop
    rts
    stz $D162
    lda #$E0
    sta $0402
    lda #$01
    sta $0403
    tia $280B,$0404,$0040
    tii $CFE9,$50CB,$0007
    tii $CFF0,$50BD,$0003
    lda #$87
    sta $53B0
    sta $548F
    sta $5894
    sta $65B9
    sta $675C
    sta $503B
    lda #$E0
    sta $53B1
    sta $5490
    sta $5895
    sta $65BA
    sta $675D
    sta $503C
    lda #$84
    sta $53F8
    sta $54B6
    sta $58AC
    sta $6644
    sta $681A
    sta $7472
    lda #$E0
    sta $53F9
    sta $54B7
    sta $58AD
    sta $6645
    sta $681B
    sta $7473
    lda #$F5
    sta $CE87
    rts
    jsr $5000
    nop
    nop
    nop
    nop
    jsr $5012
    tia $244B,$0404,$0400
    sta.w $0002
    pha
    phy
    ldy #$00
    bra M18_0B009
    pha
    phy
    ldy #$01
    bra M18_0B009
    pha
    phy
    ldy #$02
    bra M18_0B009
    pha
    phy
    ldy #$03
M18_0B009:
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $D019
    pla
    tam #$40
    ply
    pla
    rts
    tya
    beq M18_0B061
    dey
    beq M18_0B02F
    dey
    beq M18_0B033
    phx
    tsx
    lda $2106,x
    sta $D102
    jsr $D04B
    plx
    rts
M18_0B02F:
    rmb3 $F3
    bra M18_0B035
M18_0B033:
    smb3 $F3
M18_0B035:
    phx
    tsx
    lda.b $F3
    sta $2106,x
    sta $D102
    lda #$05
    sta.b $F7
    sta.w $0000
    jsr $D04B
    plx
    rts
    lda.b $F3
    and #$C0
    bne M18_0B05A
    lda $D102
    ora #$40
    sta.w $0002
    rts
M18_0B05A:
    lda $D102
    sta.w $0002
    rts
M18_0B061:
    phx
    lda.b $F3
    and #$C0
    beq M18_0B07A
    tia $244B,$0404,$03C0
    jsr $CF39
    ldy #$15
M18_0B074:
    dey
    bne M18_0B074
    nop
    plx
    rts
M18_0B07A:
    tia $244B,$0404,$0200
    lda $264B
    ldx $264C
    ldy #$0E
M18_0B089:
    sta $0404
    stx $0405
    sta $0404
    stx $0405
    sta $0404
    stx $0405
    sta $0404
    stx $0405
    sta $0404
    stx $0405
    sta $0404
    stx $0405
    sta $0404
    stx $0405
    sta $0404
    stx $0405
    sta $0404
    stx $0405
    sta $0404
    stx $0405
    sta $0404
    stx $0405
    sta $0404
    stx $0405
    sta $0404
    stx $0405
    sta $0404
    stx $0405
    sta $0404
    stx $0405
    sta $0404
    stx $0405
    dey
    bne M18_0B089
    stz $0402
    stz $0403
    sta $0404
    stx $0405
    jsr $CF39
    ldy #$4C
M18_0B0FD:
    dey
    bne M18_0B0FD
    plx
    rts
    .db $00
    ldx $D162
    beq M18_0B10A
    ora #$04
M18_0B10A:
    sta $744C
    rts
    lda $C42E
    cmp #$03
    bne M18_0B12B
    lda $744C
    bit #$04
    beq M18_0B12B
    and #$3B
    ora #$40
    sta $744C
    lda #$07
    jsr $C423
    st2 #$01
    rts
M18_0B12B:
    stz $744C
    rts
    lda $1403
    and #$04
    beq M18_0B143
    stz $1403
    inc $D15D
    bne M18_0B141
    inc $D15E
M18_0B141:
    sec
    rts
M18_0B143:
    clc
    rts
    lda $CDA1
    eor #$60
    sta $CDA1
    bit #$20
    bne M18_0B154
    jmp $746E
M18_0B154:
    jmp $5037
    pla
    tam #$40
    jmp $E087
    .db $00, $00, $00, $00, $00, $00, $00
    lda $2877
    and #$07
    sta $D263
    lda $2876
    lsr $D263
    ror
    lsr $D263
    ror
    ldx #$FF
    ldy $D263
    bne M18_0B196
    cmp #$34
    bcc M18_0B18B
    cmp #$3F
    bcs M18_0B196
    sbc #$33
    tax
    bra M18_0B196
M18_0B18B:
    cmp #$2C
    bcc M18_0B196
    cmp #$30
    bcs M18_0B196
    sbc #$20
    tax
M18_0B196:
    stx $D263
    rts
    ldx $D15F
    txa
    ina
    cmp $D160
    bne M18_0B1A9
    txa
    clc
    adc #$09
    tax
M18_0B1A9:
    lda $A003,x
    cmp #$FF
    beq M18_0B1C2
    lda $DAD3
    cmp $BE03,x
    bcc M18_0B1C2
    bne M18_0B1C3
    lda $DAD2
    cmp $BE02,x
    bcs M18_0B1C3
M18_0B1C2:
    rts
M18_0B1C3:
    txa
    ina
    cmp $D264
    beq M18_0B1EF
    sta $D264
    lda $A006,x
    sta $D1DA
    lda $A007,x
    sta $D1DB
    tii $FFFF,$D268,$0058
    lda $A004,x
    sta $D266
    lda $A005,x
    sta $D267
    stz $D265
M18_0B1EF:
    lda $D265
    cmp $A008,x
    bcs M18_0B1C2
    asl
    asl
    asl
    tay
    lda $D26C,y
    cmp $D263
    bcc M18_0B204
    ina
M18_0B204:
    tax
    lda $D236,x
    sta $D26C,y
    st0 #$00
    lda $D245,x
    sta.w $0002
    lda $D254,x
    sta.w $0003
    st0 #$02
    lda $D266
    ldy $D267
    jsr $BF00
    clc
    lda $D266
    adc #$40
    sta $D266
    bcc M18_0B232
    inc $D267
M18_0B232:
    inc $D265
    rts

T18_StagePatternId:
  .db $68,$6A,$6C,$6E,$70,$72,$74,$76,$78,$7A,$7C,$58,$5A,$5C,$5E
T18_StagePatternLow:
  .db $00,$40,$80,$C0,$00,$40,$80,$C0,$00,$40,$80,$00,$40,$80,$C0
T18_StagePatternHigh:
  .db $0D,$0D,$0D,$0D,$0E,$0E,$0E,$0E,$0F,$0F,$0F,$0B,$0B,$0B,$0B
T18_ExcludedCaptionCell: .db 0
T18_StagedCue: .db 0
T18_StagedTiles: .db 0
T18_StagePixelPointer: .dw 0
T18_StagedSat: .dsb 11*8,0
.ends

.bank 10 slot 0
.org $1300
.section "M18_00B300_0024" force
M18_0B300_fastSpriteY:
    phy
    lda ($14),y
    iny
    ora ($14),y
    bne M18_0B320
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
    bne M18_0B320
    ply
    jmp $C133
M18_0B320:
    ply
    jmp $C13D
.ends

.bank 10 slot 0
.org $1340
.section "M18_00B340_006C" force
M18_0B340_retireEntrance:
    php
    sei
    lda #$25
    sta $5D25
    lda #$C1
    sta $5D26
    stz $C42C
    plp
    rts
    .dsb 15,$FF ; gap before the next entry
M18_0B360_entranceSpriteY:
    phy
    phx
    ldx #$08
M18_0B364_checkRecord:
    lda ($14),y
    bne M18_0B371
    iny
    dex
    bne M18_0B364_checkRecord
    plx
    ply
    jmp $C133
M18_0B371:
    plx
    ply
    lda ($14),y
    sec
    sbc.b $56,x
    pha
    iny
    lda ($14),y
    sbc.b $57,x
    sta $C183
    pla
    clc
    adc $C180
    pha
    lda $C183
    adc #$00
    sta $C183
    and #$03
    bne M18_0B3A4
    pla
    cmp #$F7
    bcs M18_0B3A5
    sta.w $0002
    lda $C183
    sta.w $0003
    jmp $5D34
M18_0B3A4:
    pla
M18_0B3A5:
    st1 #$00
    st2 #$00
    jmp $5D34
.ends

.bank 10 slot 0
.org $13C0
.section "M18_00B3C0_0012" force
M18_0B3C0_project192BeforeDisplay:
    jsr $C09B
    stz $C17F
    stz $C1CA
    lda #$20
    sta $C180
    sta $C1CB
    rts
.ends

.bank 10 slot 0
.org $1700
.section "M18_00B700_0437" force
M18_0B700_readCdSchedule:
    dec $DAD6
    beq M18_0B72B_pollDue
; Use the cached cue state while waiting for the next CD response. Save MPR5 before mapping bank $86.
M18_0B705_useCachedPosition:
    lda $DADB
    bne M18_0B71F_prepareCached
    lda $D160
    beq M18_0B71C_clearResident
    tma #$20
    pha
    lda #$86
    tam #$20
    ldx $D15F
    jmp $CE1F
M18_0B71C_clearResident:
    jmp $CE83
M18_0B71F_prepareCached:
    tma #$20
    pha
    lda #$86
    tam #$20
    stz $DADC
    bra M18_0B799_updateSchedule
; Save MPR5 and look up the cue in bank $86.
; $FF ends the list. Both the lookup and end paths must restore the previous bank.
M18_0B72B_pollDue:
    tma #$20
    pha
    lda #$86
    tam #$20
    ldx $D15F
    lda $A003,x
    cmp #$FF
    bne M18_0B747_cueExists
    lda #$FF
    sta $DAD6
    jmp $D830
M18_0B744_returnWithoutUpdating:
    jmp $CE7A
M18_0B747_cueExists:
    lda $DAE0
    beq M18_0B751_pollForReply
    stz $DAE0
    bra M18_0B77E_acceptPosition
; Check the pending position response here. Only requestPosition initiates a new poll.
M18_0B751_pollForReply:
    lda #$01
    sta $DAD6
    lda $DADF
    bne M18_0B768_keepCached
    lda $DAD7
    beq M18_0B76D_requestPosition
    jsr $D87E
    bcs M18_0B76D_requestPosition
    dec $DAD7
M18_0B768_keepCached:
    pla
    tam #$20
    bra M18_0B705_useCachedPosition
M18_0B76D_requestPosition:
    lda $DADE
    bne M18_0B779_scheduleQuery
    jsr $D995
    bcc M18_0B744_returnWithoutUpdating
    bra M18_0B77E_acceptPosition
M18_0B779_scheduleQuery:
    jsr $D8A4
    bra M18_0B768_keepCached
M18_0B77E_acceptPosition:
    lda #$FF
    sta $DAD6
    lda #$01
    sta $DADC
    lda $DAD2
    clc
    adc #$03
    sta $DAD4
    lda $DAD3
    adc #$00
    sta $DAD5
M18_0B799_updateSchedule:
    jsr $D19A
    stz $DADB
    ldx $D264
    beq M18_0B7B0_restoreScheduleIndex
    dex
    lda $D265
    cmp $A008,x
    bcs M18_0B7B0_restoreScheduleIndex
    inc $DADB
M18_0B7B0_restoreScheduleIndex:
    ldx $D15F
; Compare the cue end before testing its start. An end high byte of $FF terminates the schedule.
M18_0B7B3_findCue:
    lda $A003,x
    cmp #$FF
    beq M18_0B830_clearAndReturn
    lda $DAD5
    cmp $A003,x
    bcc M18_0B7D6_checkStart
    bne M18_0B7CC_advanceCue
    lda $DAD4
    cmp $A002,x
    bcc M18_0B7D6_checkStart
M18_0B7CC_advanceCue:
    txa
    clc
    adc #$09
    tax
    stx $D15F
    bra M18_0B7B3_findCue
M18_0B7D6_checkStart:
    lda $DADC
    beq M18_0B81B_compareStart
    lda $A002,x
    ldy $A003,x
    jsr $D833
    lda $A000,x
    ldy $A001,x
    jsr $D833
    lda $BE02,x
    ldy $BE03,x
    jsr $D83E
    lda $A00C,x
    cmp #$FF
    beq M18_0B806_storePollSlack
    lda $BE0B,x
    ldy $BE0C,x
    jsr $D83E
M18_0B806_storePollSlack:
    lda $DAD6
    cmp #$01
    bne M18_0B813_deferNextQuery
    jsr $D8A4
    lda $DAD6
M18_0B813_deferNextQuery:
    lsr
    lsr
    lsr
    lsr
    lsr
    sta $DAD7
M18_0B81B_compareStart:
    lda $DAD5
    cmp $A001,x
    bcc M18_0B830_clearAndReturn
    bne M18_0B82D_showCue
    lda $DAD4
    cmp $A000,x
    bcc M18_0B830_clearAndReturn
M18_0B82D_showCue:
    jmp $CE1F
M18_0B830_clearAndReturn:
    jmp $CE80
M18_0B833_shortenDisplayPoll:
    sec
    sbc $DAD4
    pha
    tya
    sbc $DAD5
    bra M18_0B847_boundPoll
M18_0B83E_shortenPoll:
    sec
    sbc $DAD2
    pha
    tya
    sbc $DAD3
M18_0B847_boundPoll:
    bcc M18_0B87C_distantEdge
    cmp #$02
    bcs M18_0B87C_distantEdge
    sta $DAD9
    lsr
    pla
    sta $DAD8
    ror
    lsr
    sta $DADA
    lda $DAD8
    sec
    sbc $DADA
    pha
    lda $DAD9
    sbc #$00
    bne M18_0B87C_distantEdge
    pla
    cmp #$04
    bcc M18_0B871_pollNextField
    dea
    bra M18_0B873_useDistance
M18_0B871_pollNextField:
    lda #$01
M18_0B873_useDistance:
    cmp $DAD6
    bcs M18_0B87B_pollPlanned
    sta $DAD6
M18_0B87B_pollPlanned:
    rts
M18_0B87C_distantEdge:
    pla
    rts
M18_0B87E_interruptedWait:
    tsx
    lda $210C,x
    cmp #$52
    bne M18_0B891_checkTransferWait
    lda $210B,x
    cmp #$3F
    bcc M18_0B8A2_busyMainline
    cmp #$43
    bra M18_0B89E_classifyWait
M18_0B891_checkTransferWait:
    cmp #$62
    bne M18_0B8A2_busyMainline
    lda $210B,x
    cmp #$E3
    bcc M18_0B8A2_busyMainline
    cmp #$E6
M18_0B89E_classifyWait:
    bcs M18_0B8A2_busyMainline
    sec
    rts
M18_0B8A2_busyMainline:
    clc
    rts
M18_0B8A4_beginCdQuery:
    lda $22A4
    bne M18_0B8DC_cannotSelect
    lda $1800
    bmi M18_0B8DC_cannotSelect
    lda $1802
    sta $DAE1
    and #$1F
    sta $1802
    lda #$81
    sta $1801
    sta $1800
    stz $DAE3
    stz $DAE4
    stz $DAE5
    lda #$FF
    sta $DAE6
    lda #$40
    sta $DAE2
    inc $DADF
    lda #$18
    jmp $D98C
M18_0B8DC_cannotSelect:
    stz $DADE
    rts
M18_0B8E0_runCdWorker:
    phx
    phy
    stz $0C01
    stz $1403
    lda $DADF
    bne M18_0B8F0_processBus
    jmp $D987
M18_0B8F0_processBus:
    lda $1800
    and #$F8
    tax
    lda $DAE5
    beq M18_0B90A_waitForRequest
    txa
    and #$40
    bne M18_0B95A_noBusProgress
M18_0B900_releaseAck:
    lda #$80
    trb $1802
    stz $DAE5
    bra M18_0B953_busProgress
M18_0B90A_waitForRequest:
    txa
    bpl M18_0B965_completeTransfer
    and #$40
    beq M18_0B95A_noBusProgress
    cpx #$D0
    bne M18_0B927_readReplyByte
    ldx $DAE4
    cpx #$0A
    bcs M18_0B97B_abandonSelection
    lda $DAE7,x
    sta $1801
    inc $DAE4
    bra M18_0B944_acknowledgeByte
M18_0B927_readReplyByte:
    lda $1801
    cpx #$C8
    bne M18_0B93D_readCommandStatus
    ldx $DAE3
    cpx #$0A
    bcs M18_0B97B_abandonSelection
    sta $DAF1,x
    inc $DAE3
    bra M18_0B944_acknowledgeByte
M18_0B93D_readCommandStatus:
    cpx #$D8
    bne M18_0B944_acknowledgeByte
    sta $DAE6
M18_0B944_acknowledgeByte:
    lda #$80
    tsb $1802
    inc $DAE5
    lda $1800
    and #$40
    beq M18_0B900_releaseAck
M18_0B953_busProgress:
    lda #$40
    sta $DAE2
    bra M18_0B95F_continueTransfer
M18_0B95A_noBusProgress:
    dec $DAE2
    beq M18_0B97B_abandonSelection
M18_0B95F_continueTransfer:
    cla
    jsr $D98C
    bra M18_0B987_returnWorker
M18_0B965_completeTransfer:
    lda $DAE3
    cmp #$0A
    bne M18_0B97B_abandonSelection
    lda $DAE6
    bne M18_0B97B_abandonSelection
    jsr $D9DF
    bcc M18_0B97E_releaseSelection
    inc $DAE0
    bra M18_0B97E_releaseSelection
M18_0B97B_abandonSelection:
    stz $DADE
M18_0B97E_releaseSelection:
    lda $DAE1
    sta $1802
    stz $DADF
M18_0B987_returnWorker:
    ply
    plx
    jmp $74AE
M18_0B98C_armWorker:
    sta $0C00
    lda #$01
    sta $0C01
    rts
M18_0B995_queryCdPosition:
    lda $22A4
    beq M18_0B99C_readSubQ
    clc
    rts
M18_0B99C_readSubQ:
    lda $1802
    pha
    lda $229B
    pha
    tii $20F8,$DAFB,$0008
    tii $224C,$DB03,$0034
    lda #$F1
    sta.b $FA
    lda #$DA
    sta.b $FB
    jsr $E01E
    pha
    tii $DB03,$224C,$0034
    tii $DAFB,$20F8,$0008
    pla
    tax
    pla
    sta $229B
    pla
    sta $1802
    cpx #$00
    bne M18_0BA2E_unavailable
    lda #$01
    sta $DADE
M18_0B9DF_decodePosition:
    lda $DAF1
    bne M18_0BA2E_unavailable
    lda $DAF3
    cmp #$18
    bne M18_0BA2E_unavailable
    lda $DAF7
    jsr $DA36
    cmp #$4B
    bcs M18_0BA2E_unavailable
    sta $DADD
    lda $DAF6
    jsr $DA36
    cmp #$3C
    bcs M18_0BA2E_unavailable
    tay
    lda $DAF5
    cmp #$03
    bcs M18_0BA2E_unavailable
    tax
    lda $DA54,y
    clc
    adc $DADD
    sta $DADD
    lda $DA90,y
    adc #$00
    tay
    lda $DADD
    clc
    adc $DACC,x
    sta $DAD2
    tya
    adc $DACF,x
    sta $DAD3
    sec
    rts
M18_0BA2E_unavailable:
    clc
    rts
M18_0BA30_bootstrapCdClock:
    cli
    jsr $D995
    sei
    rts
M18_0BA36_decimalByte:
    pha
    lsr
    lsr
    lsr
    lsr
    tax
    pla
    and #$0F
    clc
    adc $DA44,x
    rts
M18_0BA44_tens:
    .db $00, $0A, $14, $1E, $28, $32, $3C, $46, $50, $5A, $FF, $FF, $FF, $FF, $FF, $FF
M18_0BA54_secondLow:
    SectorLookup 60, 75
M18_0BACC_minuteLow:
    SectorLookup 3, 4500
T18_cdPosition: .dw 0
T18_drawPosition: .dw 0
T18_pollWait: .db 255
T18_pollSlack: .db 0
T18_pollDistance: .db 0
T18_pollDistanceHigh: .db 0
T18_pollQuarter: .db 0
T18_stagePending: .db 0
T18_positionFresh: .db 0
T18_cdFrames: .db 0
T18_busInitialized: .db 0
T18_queryPending: .db 0
T18_positionReply: .db 0
T18_savedSelection: .db 0
T18_selectRetries: .db 0
T18_transferOffset: .db 0
T18_commandOffset: .db 0
T18_ackPending: .db 0
T18_commandStatus: .db 0
T18_commandBytes: .db $DD,10,0,0,0,0,0,0,0,0
T18_subQ: .dsb 10,0
T18_savedParameters: .dsb 8,0
T18_savedCdWorkspace: .dsb $34,0
.ends

.bank 11 slot 0
.org $0000
.section "M18_00C000_1F43" force
M18_0C000:
T18_Cue01_Timing:
    .dw $0435, $04D1, $A099, $A159
    .db $03
T18_Cue02_Timing:
    .dw $05A0, $0609, $A1B1, $A2F1
    .db $05
T18_Cue03_Timing:
    .dw $0844, $091B, $A349, $A5C9
    .db $0A
T18_Cue04_Timing:
    .dw $0932, $0993, $A621, $A7A1
    .db $06
T18_Cue05_Timing:
    .dw $0B20, $0BCF, $A7F9, $A979
    .db $06
T18_Cue06_Timing:
    .dw $0FA4, $0FF4, $A9D1, $AAD1
    .db $04
T18_Cue07_Timing:
    .dw $0FF8, $1035, $AB29, $AC69
    .db $05
T18_Cue08_Timing:
    .dw $1039, $109A, $ACC1, $AE41
    .db $06
T18_Cue09_Timing:
    .dw $1189, $1221, $AE99, $B019
    .db $06
T18_Cue10_Timing:
    .dw $1444, $14BD, $B071, $B2B1
    .db $09
T18_Cue11_Timing:
    .dw $16F9, $1790, $B309, $B4C9
    .db $07
T18_Cue12_Timing:
    .dw $2080, $20EA, $B521, $B5E1
    .db $03
T18_Cue13_Timing:
    .dw $224F, $230A, $B639, $B7F9
    .db $07
T18_Cue14_Timing:
    .dw $24CC, $256B, $B851, $B991
    .db $05
T18_Cue15_Timing:
    .dw $25E0, $2638, $B9E9, $BBA9
    .db $07
T18_Cue16_Timing:
    .dw $263D, $2691, $BC01, $BD01
    .db $04
T18_EndCues:
    .db $FF, $FF, $FF, $FF, $00, $00, $00, $00, $00
T18_Cue01_Pixels: ; generated by opening
    .dsb 3*64,0
T18_Cue01_Sprites:
    .dw $0108, $008C, $0000, $008E, $0108, $009C, $0001, $008E
    .dw $0108, $00AC, $0002, $008E, $0000, $0000, $0000, $0000
    .dw $0000, $0000, $0000, $0000, $0000, $0000, $0000, $0000
    .dw $0000, $0000, $0000, $0000, $0000, $0000, $0000, $0000
    .dw $0000, $0000, $0000, $0000, $0000, $0000, $0000, $0000
    .dw $0000, $0000, $0000, $0000
T18_Cue02_Pixels: ; generated by opening
    .dsb 5*64,0
T18_Cue02_Sprites:
    .dw $0108, $007D, $0000, $008E, $0108, $008D, $0001, $008E
    .dw $0108, $009D, $0002, $008E, $0108, $00AD, $0003, $008E
    .dw $0108, $00BD, $0004, $008E, $0000, $0000, $0000, $0000
    .dw $0000, $0000, $0000, $0000, $0000, $0000, $0000, $0000
    .dw $0000, $0000, $0000, $0000, $0000, $0000, $0000, $0000
    .dw $0000, $0000, $0000, $0000
T18_Cue03_Pixels: ; generated by opening
    .dsb 10*64,0
T18_Cue03_Sprites:
    .dw $0108, $0056, $0000, $008E, $0108, $0066, $0001, $008E
    .dw $0108, $0076, $0002, $008E, $0108, $0086, $0003, $008E
    .dw $0108, $0096, $0004, $008E, $0108, $00A6, $0005, $008E
    .dw $0108, $00B6, $0006, $008E, $0108, $00C6, $0007, $008E
    .dw $0108, $00D6, $0008, $008E, $0108, $00E6, $0009, $008E
    .dw $0000, $0000, $0000, $0000
T18_Cue04_Pixels: ; generated by opening
    .dsb 6*64,0
T18_Cue04_Sprites:
    .dw $0108, $0071, $0000, $008E, $0108, $0081, $0001, $008E
    .dw $0108, $0091, $0002, $008E, $0108, $00A1, $0003, $008E
    .dw $0108, $00B1, $0004, $008E, $0108, $00C1, $0005, $008E
    .dw $0000, $0000, $0000, $0000, $0000, $0000, $0000, $0000
    .dw $0000, $0000, $0000, $0000, $0000, $0000, $0000, $0000
    .dw $0000, $0000, $0000, $0000
T18_Cue05_Pixels: ; generated by opening
    .dsb 6*64,0
T18_Cue05_Sprites:
    .dw $0108, $0071, $0000, $008E, $0108, $0081, $0001, $008E
    .dw $0108, $0091, $0002, $008E, $0108, $00A1, $0003, $008E
    .dw $0108, $00B1, $0004, $008E, $0108, $00C1, $0005, $008E
    .dw $0000, $0000, $0000, $0000, $0000, $0000, $0000, $0000
    .dw $0000, $0000, $0000, $0000, $0000, $0000, $0000, $0000
    .dw $0000, $0000, $0000, $0000
T18_Cue06_Pixels: ; generated by opening
    .dsb 4*64,0
T18_Cue06_Sprites:
    .dw $0108, $0086, $0000, $008E, $0108, $0096, $0001, $008E
    .dw $0108, $00A6, $0002, $008E, $0108, $00B6, $0003, $008E
    .dw $0000, $0000, $0000, $0000, $0000, $0000, $0000, $0000
    .dw $0000, $0000, $0000, $0000, $0000, $0000, $0000, $0000
    .dw $0000, $0000, $0000, $0000, $0000, $0000, $0000, $0000
    .dw $0000, $0000, $0000, $0000
T18_Cue07_Pixels: ; generated by opening
    .dsb 5*64,0
T18_Cue07_Sprites:
    .dw $0108, $007D, $0004, $008E, $0108, $008D, $0005, $008E
    .dw $0108, $009D, $0006, $008E, $0108, $00AD, $0007, $008E
    .dw $0108, $00BD, $0008, $008E, $0000, $0000, $0000, $0000
    .dw $0000, $0000, $0000, $0000, $0000, $0000, $0000, $0000
    .dw $0000, $0000, $0000, $0000, $0000, $0000, $0000, $0000
    .dw $0000, $0000, $0000, $0000
T18_Cue08_Pixels: ; generated by opening
    .dsb 6*64,0
T18_Cue08_Sprites:
    .dw $0108, $0071, $0000, $008E, $0108, $0081, $0001, $008E
    .dw $0108, $0091, $0002, $008E, $0108, $00A1, $0003, $008E
    .dw $0108, $00B1, $0009, $008E, $0108, $00C1, $000A, $008E
    .dw $0000, $0000, $0000, $0000, $0000, $0000, $0000, $0000
    .dw $0000, $0000, $0000, $0000, $0000, $0000, $0000, $0000
    .dw $0000, $0000, $0000, $0000
T18_Cue09_Pixels: ; generated by opening
    .dsb 6*64,0
T18_Cue09_Sprites:
    .dw $0108, $0071, $0000, $008E, $0108, $0081, $0001, $008E
    .dw $0108, $0091, $0002, $008E, $0108, $00A1, $0003, $008E
    .dw $0108, $00B1, $0004, $008E, $0108, $00C1, $0005, $008E
    .dw $0000, $0000, $0000, $0000, $0000, $0000, $0000, $0000
    .dw $0000, $0000, $0000, $0000, $0000, $0000, $0000, $0000
    .dw $0000, $0000, $0000, $0000
T18_Cue10_Pixels: ; generated by opening
    .dsb 9*64,0
T18_Cue10_Sprites:
    .dw $0108, $005C, $0000, $008E, $0108, $006C, $0001, $008E
    .dw $0108, $007C, $0002, $008E, $0108, $008C, $0003, $008E
    .dw $0108, $009C, $0004, $008E, $0108, $00AC, $0005, $008E
    .dw $0108, $00BC, $0006, $008E, $0108, $00CC, $0007, $008E
    .dw $0108, $00DC, $0008, $008E, $0000, $0000, $0000, $0000
    .dw $0000, $0000, $0000, $0000
T18_Cue11_Pixels: ; generated by opening
    .dsb 7*64,0
T18_Cue11_Sprites:
    .dw $0108, $0068, $0000, $008E, $0108, $0078, $0001, $008E
    .dw $0108, $0088, $0002, $008E, $0108, $0098, $0003, $008E
    .dw $0108, $00A8, $0004, $008E, $0108, $00B8, $0005, $008E
    .dw $0108, $00C8, $0006, $008E, $0000, $0000, $0000, $0000
    .dw $0000, $0000, $0000, $0000, $0000, $0000, $0000, $0000
    .dw $0000, $0000, $0000, $0000
T18_Cue12_Pixels: ; generated by opening
    .dsb 3*64,0
T18_Cue12_Sprites:
    .dw $0108, $008C, $0000, $008E, $0108, $009C, $0001, $008E
    .dw $0108, $00AC, $0002, $008E, $0000, $0000, $0000, $0000
    .dw $0000, $0000, $0000, $0000, $0000, $0000, $0000, $0000
    .dw $0000, $0000, $0000, $0000, $0000, $0000, $0000, $0000
    .dw $0000, $0000, $0000, $0000, $0000, $0000, $0000, $0000
    .dw $0000, $0000, $0000, $0000
T18_Cue13_Pixels: ; generated by opening
    .dsb 7*64,0
T18_Cue13_Sprites:
    .dw $0108, $006E, $0000, $008E, $0108, $007E, $0001, $008E
    .dw $0108, $008E, $0002, $008E, $0108, $009E, $0003, $008E
    .dw $0108, $00AE, $0004, $008E, $0108, $00BE, $0005, $008E
    .dw $0108, $00CE, $0006, $008E, $0000, $0000, $0000, $0000
    .dw $0000, $0000, $0000, $0000, $0000, $0000, $0000, $0000
    .dw $0000, $0000, $0000, $0000
T18_Cue14_Pixels: ; generated by opening
    .dsb 5*64,0
T18_Cue14_Sprites:
    .dw $0108, $007A, $0000, $008E, $0108, $008A, $0001, $008E
    .dw $0108, $009A, $0002, $008E, $0108, $00AA, $0003, $008E
    .dw $0108, $00BA, $0004, $008E, $0000, $0000, $0000, $0000
    .dw $0000, $0000, $0000, $0000, $0000, $0000, $0000, $0000
    .dw $0000, $0000, $0000, $0000, $0000, $0000, $0000, $0000
    .dw $0000, $0000, $0000, $0000
T18_Cue15_Pixels: ; generated by opening
    .dsb 7*64,0
T18_Cue15_Sprites:
    .dw $0108, $006B, $0000, $008E, $0108, $007B, $0001, $008E
    .dw $0108, $008B, $0002, $008E, $0108, $009B, $0003, $008E
    .dw $0108, $00AB, $0004, $008E, $0108, $00BB, $0005, $008E
    .dw $0108, $00CB, $0006, $008E, $0000, $0000, $0000, $0000
    .dw $0000, $0000, $0000, $0000, $0000, $0000, $0000, $0000
    .dw $0000, $0000, $0000, $0000
T18_Cue16_Pixels: ; generated by opening
    .dsb 4*64,0
T18_Cue16_Sprites:
    .db $08, $01, $83, $00, $07, $00, $8E, $00, $08, $01, $93, $00, $08, $00, $8E, $00
    .db $08, $01, $A3, $00, $09, $00, $8E, $00, $08, $01, $B3, $00, $0A, $00, $8E
    .dsb 224, $00
    .db $49, $2E, $2C, $04, $00, $00, $00, $00, $00, $53, $62, $94, $05, $00, $00, $00
    .db $00, $00, $25, $33, $32, $08, $00, $00, $00, $00, $00, $5E, $17, $25, $09, $00
    .db $00, $00, $00, $00, $2E, $47, $12, $0B, $00, $00, $00, $00, $00, $63, $4E, $9A
    .db $0F, $00, $00, $00, $00, $00, $42, $67, $EC, $0F, $00, $00, $00, $00, $00, $5C
    .db $14, $2C, $10, $00, $00, $00, $00, $00, $4A, $3B, $7C, $11, $00, $00, $00, $00
    .db $00, $47, $23, $34, $14, $00, $00, $00, $00, $00, $4F, $48, $EC, $16, $00, $00
    .db $00, $00, $00, $21, $2C, $77, $20, $00, $00, $00, $00, $00, $49, $3F, $41, $22
    .db $00, $00, $00, $00, $00, $21, $6C, $C0, $24, $00, $00, $00, $00, $00, $58, $2C
    .db $D2, $25, $00, $00, $00, $00, $00, $1C, $6D, $33, $26
    .dsb 117, $00
M18_0DF00_sharedSubtitleTile:
    EmitSharedSubtitleOutput
.ends

.bank 12 slot 0
.org $0844
.section "M18_038844_08B0" force
M18_38844:
T18_CreditsCompressedTiles: ; generated by graphics.insert
    .dsb 2224,0
.ends
