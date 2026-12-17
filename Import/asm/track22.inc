; Valis Korean v1.0.2 | Track 22 CG transfers and CD-position captions
; Each template packet starts with its byte capacity followed by reserved VRAM word addresses.
; subtitles.update_track22 reads these before rebuilding the packet. The first word becomes SAT X.


; ===== Module 22 / sector 2434 =====

.bank 59 slot 0
.org $1017
.section "M22_001017_0005" force
M22_01017:
    jsr $7A5D
    nop
    nop
.ends

.bank 59 slot 0
.org $108E
.section "M22_00108E_0035" force
M22_0108E:
    jmp $7AF5
    lda.w $0000
    sta.b $01
    lda.b $01
    and #$20
    bne M22_0109F
    jmp $5195
M22_0109F:
    lda #$07
    sta.w $0000
    jsr $799A
    jmp $50B7
M22_010AA:
    ldx.b $03
    cpx #$11
    bcc M22_010AA
    ora #$80
    sta $22D2
    rts
    .db $00
M22_010B7:
    st0 #$05
    jsr $5BD2
    nop
    sta.w $0002
    jsr $5BC1
.ends

.bank 59 slot 0
.org $170A
.section "M22_00170A_00A0" force
M22_0170A:
    jsr $7092
    tii $2444,$2004,$0002
    stz.b $0C
    stz.b $0D
    lda $2874
    and #$FE
    sta $57A5
    lda $2872
    sta $57A6
    lda $2873
    sta $57A7
    ldx #$04
M22_0172E:
    lsr $57A7
    ror $57A6
    dex
    bne M22_0172E
    ldy $2875
    cli
M22_0173B:
    clx
M22_0173C:
    lda #$57
    pha
    lda #$44
    pha
    jmp ($2006)
    sei
    st0 #$00
    txa
    clc
    adc.b $04
    sta.w $0002
    lda.b $05
    adc #$00
    sta.w $0003
    lda #$02
    sta.b $33
    st0 #$02
    lda.b $10
    asl
    asl
    asl
    asl
    bsr M22_01783
    lda.b $10
    and #$F0
    bsr M22_01783
    cli
    inx
    inx
    cpx $57A5
    bcc M22_0173C
    clc
    lda.b $04
    adc $2870
    sta.b $04
    bcc M22_0177E
    inc.b $05
M22_0177E:
    dey
    bne M22_0173B
    clx
    rts
M22_01783:
    pha
    clc
    lda $57A6
    adc.b $0C
    sta.b $0E
    sta.w $0002
    lda $57A7
    adc.b $0D
    sta.b $0F
    pla
    ora.b $0F
    sta.b $0F
    sta.w $0003
    inc.b $0C
    bne M22_017A4
    inc.b $0D
M22_017A4:
    rts
    .db $00, $00, $00, $00, $00
.ends

.bank 59 slot 0
.org $1BBB
.section "M22_001BBB_0023" force
M22_01BBB:
    jsr $798C
    jmp $5BDF
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $C48F
    pla
    tam #$40
    lda $2066
    rts
    lda $5BDD
    bpl M22_01BDB
    lda.b $F3
    and.b $24
M22_01BDB:
    rts
    .db $00, $80
.ends

.bank 59 slot 0
.org $1C2F
.section "M22_001C2F_0004" force
M22_01C2F:
    jsr $7AD8
    nop
.ends

.bank 59 slot 0
.org $1C98
.section "M22_001C98_000E" force
M22_01C98:
    beq M22_01C9C
    inx
    inx
M22_01C9C:
    ldy #$00
    lda #$20
    bra <($1C4D-$1CA2)
    jsr $7AE9
    nop
.ends

.bank 60 slot 0
.org $0444
.section "M22_002444_0021" force
M22_02444:
    beq M22_02449
    ora #$00
    rts
M22_02449:
    inc.b $D3
    pha
    lda.b $D3
    cmp #$A0
    bne M22_02463
    lda #$80
    sta.b $D3
    inc $2ADA
    phy
    ldy $2ADA
    lda $2401,y
    tam #$10
    ply
M22_02463:
    pla
    rts
.ends

.bank 60 slot 0
.org $14FC
.section "M22_0034FC_0006" force
M22_034FC:
    .db $04, $0C, $02, $0F, $0D, $EF
.ends

.bank 60 slot 0
.org $1971
.section "M22_003971_010F" force
M22_03971:
    lda #$00
    jmp $7976
M22_03976_CaptionBankBridge:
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
    jsr $C3E6
    pla
    tam #$40
    rts
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $C453
    pla
    tam #$40
    rts
    tii $20D2,$2444,$0002
    lda #$D1
    sta.b $D6
    lda #$79
    sta.b $D7
    stz $2AD8
    stz $7A3C
    inc $2272
    jmp $636C
    ldx #$01
    stx $2272
    ldx $2AD8
    beq M22_03A0C
    pha
    sei
    lda $7A3C
    bne M22_039F5
    st0 #$00
    lda $2444
    sta.w $0002
    lda $2445
    sta.w $0003
    st0 #$02
    inc $7A3C
M22_039F5:
    lda $6466
    sta.w $0002
    pla
    sta.w $0003
    cli
    inc $2444
    bne M22_03A08
    inc $2445
M22_03A08:
    stz $2AD8
    rts
M22_03A0C:
    sta $6466
    dec $2AD8
    rts
    jsr $5477
    php
    pha
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $C6DE
    pla
    tam #$40
    pla
    plp
    rts
    php
    pha
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $CA24
    pla
    tam #$40
    pla
    plp
    jmp $7971
    sta.w $0003
    rts
    phx
    tsx
    lda $2102,x
    cmp #$3A
    beq M22_03A59
    cmp #$FB
    bne M22_03A53
    plx
    jsr $570A
    bra M22_03A5D
M22_03A53:
    plx
    jsr $56FB
    bra M22_03A5D
M22_03A59:
    plx
    jsr $E084
M22_03A5D:
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $DE9A
    pla
    tam #$40
    rts
    sta.w $0002
    lda #$20
    ora ($73),y
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $CD21
    pla
    tam #$40
    rts
.ends

.bank 60 slot 0
.org $1AD3
.section "M22_003AD3_003D" force
M22_03AD3:
    lda #$03
    jmp $7976
    tma #$40
    sta $7B0F
    lda #$85
    tam #$40
    jsr $C41E
    st0 #$00
    lda.b $1E
    rts
    jsr $C448
    lda $7B0F
    tam #$40
    st0 #$13
    cla
    rts
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $C4FB
    pla
    tam #$40
    lda.b $01
    beq M22_03B0C
    stz $22D2
    jmp $5096
M22_03B0C:
    jmp $519E
    .db $00
.ends

.bank 60 slot 0
.org $1C42
.section "M22_003C42_0018" force
M22_03C42:
    lda #$35
    sta.b $FC
    lda #$24
    sta.b $FD
    lda #$62
    sta.b $FE
    lda #$40
    sta.b $FB
    lda #$42
    sta.b $FA
    sta.b $FF
    pha
    pla
.ends

.bank 60 slot 0
.org $1C72
.section "M22_003C72_0008" force
M22_03C72:
    jsr $CB95
    nop
    nop
    nop
    nop
    nop
.ends

.bank 60 slot 0
.org $1E67
.section "M22_003E67_0003" force
M22_03E67:
    jsr $79B6
.ends

.bank 60 slot 0
.org $1E83
.section "M22_003E83_0003" force
M22_03E83:
    jsr $79B6
.ends

.bank 60 slot 0
.org $1E9F
.section "M22_003E9F_0003" force
M22_03E9F:
    jsr $79B6
.ends

.bank 60 slot 0
.org $1F30
.section "M22_003F30_0003" force
M22_03F30:
    jsr $885D
.ends

.bank 60 slot 0
.org $1F4C
.section "M22_003F4C_0003" force
M22_03F4C:
    jsr $885D
.ends

.bank 60 slot 0
.org $1F68
.section "M22_003F68_0003" force
M22_03F68:
    jsr $885D
.ends

.bank 60 slot 0
.org $1F84
.section "M22_003F84_0003" force
M22_03F84:
    jsr $885D
.ends

.bank 60 slot 0
.org $1FBF
.section "M22_003FBF_0003" force
M22_03FBF:
    jsr $798C
.ends

.bank 61 slot 0
.org $0000
.section "M22_004000_006F" force
M22_04000:
    jsr $79B6
    lda #$D5
    ldx #$BF
    ldy #$20
    jsr $8577
    lda #$09
    sta $2AD9
    bra M22_0401C
    ldx #$2C
    jsr $802F
    inc $22D2
    rts
M22_0401C:
    jsr $79B6
    lda #$14
    ldx #$A6
    ldy #$30
    jsr $8577
    lda #$0A
    sta $2AD9
    bra M22_04038
    tma #$40
    pha
    lda #$85
    tam #$40
    bra M22_0403D
M22_04038:
    jsr $632F
    bra M22_04045
M22_0403D:
    stx $C565
    pla
    tam #$40
    rts
    nop
M22_04045:
    lda #$08
    sta $2441
    stz $243D
    stz $243E
    lda #$10
    sta $2874
    sta $2875
    stz $2872
    sta $2873
    lda #$AA
    sta.b $06
    lda #$57
    sta.b $07
    jsr $570A
    lda #$C0
    trb.b $F3
    lda #$81
.ends

.bank 61 slot 0
.org $0088
.section "M22_004088_0028" force
M22_04088:
    jsr $8013
M22_0408B:
    lda $22D2
    bne M22_0408B
    jsr $80A2
    nop
    lda #$05
    ldx #$A3
    ldy #$70
    jsr $8577
    dec $2AD9
    bra M22_040AD
    ldx #$20
    jsr $802F
    jmp $798C
    nop
    nop
    nop
M22_040AD:
    jsr $798C
.ends

.bank 61 slot 0
.org $0107
.section "M22_004107_007C" force
M22_04107:
    stz $29A8
    nop
    nop
    jsr $7846
    ldy #$00
    ldx #$01
    jsr $5224
    jsr $8164
    nop
    nop
    lda #$03
    sta $29AE
    lda #$FF
    sta $29B0
    lda #$01
    sta $29A8
    sta $29B1
    sta $29A9
    sta $29B7
    lda #$0E
    sta $29AA
    jsr $78ED
    lda #$A8
    sta.b $96
    lda #$29
    sta.b $97
    jsr $620E
    lda #$B7
    sta.b $96
    jsr $620E
    jsr $816F
    nop
    lda #$01
    sta $22D2
M22_04156:
    lda $22D2
    bne M22_04156
    tii $8179,$2ACE,$0008
    bra <($4183-$4164)
    sei
    jsr $5FDF
    lda #$85
    sta $3F75
    cli
    rts
    lda #$0B
    sta $3F75
    lda #$C0
    trb.b $F3
    rts
    .db $02, $06, $17, $04, $02, $4F, $7F, $00, $EA, $EA
.ends

.bank 61 slot 0
.org $01A4
.section "M22_0041A4_0007" force
M22_041A4:
    jsr $798C
    nop
    jsr $79B6
.ends

.bank 61 slot 0
.org $01E0
.section "M22_0041E0_002E" force
M22_041E0:
    stz $29B7
    nop
    nop
    jsr $7896
    lda #$10
    sta $299F
    lda #$FF
    sta $29A1
    lda #$1F
    sta $299B
    lda #$01
    sta $29A2
    sta $299A
    sta $29A8
    jsr $77EF
    lda #$01
    sta $29B7
    sta $2066
    nop
.ends

.bank 61 slot 0
.org $0238
.section "M22_004238_0012" force
M22_04238:
    jsr $7A40
    lda #$01
    sta $22D2
M22_04240:
    lda $22D2
    bne M22_04240
    lda #$01
    jsr $CBFA
.ends

.bank 61 slot 0
.org $026C
.section "M22_00426C_0019" force
M22_0426C:
    jsr $79B6
    lda #$A8
    sta.b $96
    lda #$29
    sta.b $97
    jsr $CBA0
    lda #$B7
    sta.b $96
    lda #$29
    sta.b $97
    jsr $CBA0
.ends

.bank 61 slot 0
.org $029E
.section "M22_00429E_0006" force
M22_0429E:
    jsr $79B6
    jsr $3E96
.ends

.bank 61 slot 0
.org $02D2
.section "M22_0042D2_0003" force
M22_042D2:
    jsr $885D
.ends

.bank 61 slot 0
.org $02EA
.section "M22_0042EA_000E" force
M22_042EA:
    jsr $3E96
    and #$80
    beq M22_042EA
    stz $204B
    jsr $877F
    nop
.ends

.bank 61 slot 0
.org $0335
.section "M22_004335_0003" force
M22_04335:
    jsr $7A13
.ends

.bank 61 slot 0
.org $0362
.section "M22_004362_0003" force
M22_04362:
    jsr $BB1B
.ends

.bank 61 slot 0
.org $037E
.section "M22_00437E_0003" force
M22_0437E:
    jsr $BB37
.ends

.bank 61 slot 0
.org $03AF
.section "M22_0043AF_001E" force
M22_043AF:
    jsr $7A40
M22_043B2:
    jsr $3E96
    and #$80
    beq M22_043B2
    stz $204B
    jsr $798C
    nop
    lda #$01
    sta $22D2
M22_043C5:
    lda $22D2
    bne M22_043C5
    jsr $7A28
.ends

.bank 61 slot 0
.org $0409
.section "M22_004409_0003" force
M22_04409:
    jsr $BB1B
.ends

.bank 61 slot 0
.org $0425
.section "M22_004425_0003" force
M22_04425:
    jsr $BB37
.ends

.bank 61 slot 0
.org $0456
.section "M22_004456_0016" force
M22_04456:
    jsr $7A40
M22_04459:
    jsr $3E96
    and #$80
    beq M22_04459
    jsr $97D6
    jsr $798C
    nop
    lda #$01
    jsr $798C
.ends

.bank 61 slot 0
.org $0492
.section "M22_004492_0006" force
M22_04492:
    jsr $798C
    jsr $97DF
.ends

.bank 61 slot 0
.org $04AF
.section "M22_0044AF_0003" force
M22_044AF:
    jsr $BB1B
.ends

.bank 61 slot 0
.org $04CB
.section "M22_0044CB_0003" force
M22_044CB:
    jsr $BB37
.ends

.bank 61 slot 0
.org $04F9
.section "M22_0044F9_0016" force
M22_044F9:
    jsr $7A40
M22_044FC:
    jsr $3EB1
    and #$80
    beq M22_044FC
    jsr $97D6
    jsr $798C
    nop
    lda #$01
    jsr $798C
.ends

.bank 61 slot 0
.org $0531
.section "M22_004531_00A9" force
M22_04531:
    jsr $97EC
    nop
    lda #$82
    ldx #$A5
    ldy #$30
    jsr $8577
    inc $2AD9
    lda $79BE
    pha
    bra M22_0454E
    lda #$76
    sta $63C6
    rts
    nop
M22_0454E:
    jsr $79B6
    lda #$AF
    ldx #$A9
    ldy #$40
    jsr $8577
    jsr $8547
    nop
    lda #$D6
    sta $79BE
    bra M22_0456A
M22_04565:
    stz.b $D4
    stz.b $D5
    rts
M22_0456A:
    jsr $79B6
    lda #$71
    ldx #$BC
    ldy #$50
    bsr M22_04577
    bra M22_04586
M22_04577:
    sta.b $D0
    stx.b $D1
    sty.b $D3
    stz.b $D2
    lda #$0D
    sta $2AD9
    bra M22_04565
M22_04586:
    jsr $79B6
    pla
    sta $79BE
    lda #$70
    sta $63C6
    lda #$10
    sta $243D
    sta $243E
    sta $2874
    sta $2875
    stz $2872
    lda #$60
    sta $2873
    lda #$BA
    sta.b $06
    lda #$57
    sta.b $07
    stz.b $08
    nop
    lda #$C0
    sta.b $09
    jsr $56FB
M22_045BA:
    jsr $3E96
    and #$80
    beq M22_045BA
    stz $204B
    jsr $877F
    nop
    lda #$01
    jsr $798C
M22_045CD:
    lda $22D2
    bne M22_045CD
    inc $7A85
    stz.b $38
    jsr $7A6F
.ends

.bank 61 slot 0
.org $05F2
.section "M22_0045F2_0020" force
M22_045F2:
    jsr $798C
    nop
    jsr $85FB
    bra M22_0460F
    lda #$2A
    ldx #$B0
    ldy #$60
    jsr $8577
    inc $2AD9
    rts
    nop
    nop
    nop
    nop
    nop
    nop
    nop
M22_0460F:
    jsr $885D
.ends

.bank 61 slot 0
.org $062B
.section "M22_00462B_0011" force
M22_0462B:
    jsr $885D
M22_0462E:
    jsr $3E96
    and #$80
    beq M22_0462E
    jsr $97D6
    jsr $798C
    nop
.ends

.bank 61 slot 0
.org $066A
.section "M22_00466A_0017" force
M22_0466A:
    jsr $97EC
    nop
M22_0466E:
    jsr $3E96
    and #$80
    beq M22_0466E
    stz $204B
    jsr $798C
    nop
    lda #$01
    jsr $798C
.ends

.bank 61 slot 0
.org $06A8
.section "M22_0046A8_0004" force
M22_046A8:
    jsr $798C
    nop
.ends

.bank 61 slot 0
.org $06C5
.section "M22_0046C5_0003" force
M22_046C5:
    jsr $79B6
.ends

.bank 61 slot 0
.org $06E1
.section "M22_0046E1_0003" force
M22_046E1:
    jsr $79B6
.ends

.bank 61 slot 0
.org $0715
.section "M22_004715_000E" force
M22_04715:
    jsr $3EB1
    and #$80
    beq M22_04715
    stz $204B
    jsr $877F
    nop
.ends

.bank 61 slot 0
.org $077D
.section "M22_00477D_000A" force
M22_0477D:
    bra <($4787-$477F)
    pha
    inc $22D2
    jmp $884C
    nop
.ends

.bank 61 slot 0
.org $07A4
.section "M22_0047A4_0003" force
M22_047A4:
    jsr $885D
.ends

.bank 61 slot 0
.org $07C0
.section "M22_0047C0_0003" force
M22_047C0:
    jsr $885D
.ends

.bank 61 slot 0
.org $07F4
.section "M22_0047F4_000E" force
M22_047F4:
    jsr $3E96
    and #$80
    beq M22_047F4
    stz $204B
    jsr $877F
    nop
.ends

.bank 61 slot 0
.org $084A
.section "M22_00484A_0094" force
M22_0484A:
    bra M22_04854
M22_0484C:
    lda $22D2
    bne M22_0484C
    pla
    bra M22_0486D
M22_04854:
    lda #$C0
    tsb.b $F3
    jsr $8876
    bra M22_04871
    jsr $8547
    jsr $79B6
    php
    pha
    lda #$70
    sta $63C6
    pla
    plp
    rts
M22_0486D:
    jmp $798C
    nop
M22_04871:
    jsr $885D
    bra M22_04886
    tma #$20
    pha
    lda #$86
    tam #$20
    jmp $B0D7
    pla
    tam #$20
    jmp $85FB
M22_04886:
    lda #$0F
    sta $2AD9
    tii $88B4,$20D0,$0006
    jsr $885D
    stz $243D
    lda #$10
    sta $243E
    sta $2874
    sta $2875
    stz $2872
    lda #$60
    sta $2873
    tii $88BA,$2006,$0004
    bra M22_048BE
; Copy six bytes from $88B4 to $20D0 and four from $88BA to $2006.
M22_048B4_transferArgs: .dw $A20F,$7000,$0000
M22_048BA_irqVectors: .dw $57BA,$C000
M22_048BE:
    jsr $56FB
M22_048C1:
    jsr $3EB1
    and #$80
    beq M22_048C1
    jsr $3FDB
    jsr $798C
    nop
    lda #$01
    jsr $798C
M22_048D4:
    lda $22D2
    bne M22_048D4
    stz.b $34
    jsr $7A6F
.ends

.bank 61 slot 0
.org $0900
.section "M22_004900_0006" force
M22_04900:
    jsr $798C
    jsr $3FB0
.ends

.bank 61 slot 0
.org $091D
.section "M22_00491D_0016" force
M22_0491D:
    jsr $885D
M22_04920:
    jsr $3E96
    and #$80
    beq M22_04920
    jsr $97D6
    jsr $877F
    nop
    lda #$01
    jsr $798C
.ends

.bank 61 slot 0
.org $095E
.section "M22_00495E_0006" force
M22_0495E:
    jsr $798C
    jsr $97E3
.ends

.bank 61 slot 0
.org $097B
.section "M22_00497B_0003" force
M22_0497B:
    jsr $885D
.ends

.bank 61 slot 0
.org $0997
.section "M22_004997_0003" force
M22_04997:
    jsr $79B6
.ends

.bank 61 slot 0
.org $09B3
.section "M22_0049B3_0003" force
M22_049B3:
    jsr $79B6
.ends

.bank 61 slot 0
.org $0A00
.section "M22_004A00_000E" force
M22_04A00:
    jsr $3E96
    and #$80
    beq M22_04A00
    stz $204B
    jsr $798C
    nop
.ends

.bank 61 slot 0
.org $0A6A
.section "M22_004A6A_0003" force
M22_04A6A:
    jsr $79B6
.ends

.bank 61 slot 0
.org $0A86
.section "M22_004A86_0003" force
M22_04A86:
    jsr $79B6
.ends

.bank 61 slot 0
.org $0AB4
.section "M22_004AB4_0023" force
M22_04AB4:
    jsr $3F43
M22_04AB7:
    jsr $3E96
    and #$80
    beq M22_04AB7
    stz $204B
    lda #$C0
    trb.b $F3
    lda #$01
    jsr $798C
    stz $22D2
    nop
    nop
    inc $7A85
    stz.b $38
    jsr $7A6F
.ends

.bank 61 slot 0
.org $0BB2
.section "M22_004BB2_000E" force
M22_04BB2:
    jsr $3E96
    and #$80
    beq M22_04BB2
    stz $204B
    jsr $798C
    nop
.ends

.bank 61 slot 0
.org $0C26
.section "M22_004C26_0003" force
M22_04C26:
    jsr $CBB8
.ends

.bank 61 slot 0
.org $0C42
.section "M22_004C42_0003" force
M22_04C42:
    jsr $9294
.ends

.bank 61 slot 0
.org $0C5E
.section "M22_004C5E_0003" force
M22_04C5E:
    jsr $9294
.ends

.bank 61 slot 0
.org $0D57
.section "M22_004D57_001F" force
M22_04D57:
    jsr $CBCF
    ldy #$1E
    ldx #$00
    jsr $798C
    lda #$C0
    trb.b $F3
    lda #$01
    sta $22D2
M22_04D6A:
    lda $22D2
    bne M22_04D6A
    lda #$80
    sta.b $34
    jsr $7A6F
.ends

.bank 61 slot 0
.org $0DC4
.section "M22_004DC4_0024" force
M22_04DC4:
    jsr $798C
M22_04DC7:
    lda $22D2
    bne M22_04DC7
    jsr $798C
    nop
    lda #$00
    sta $243D
    lda #$20
    sta $243E
    lda #$04
    sta.b $04
    lda #$D6
    sta.b $05
    jsr $3F43
    jsr $3E96
.ends

.bank 61 slot 0
.org $0E6D
.section "M22_004E6D_0054" force
M22_04E6D:
    lda #$00
    jsr $9038
    jsr $CBB8
    lda #$04
    jsr $9038
    jsr $9294
    lda #$08
    jsr $9038
    jsr $9294
    bra <($4EC1-$4E87)

; Read source bank, source pointer and destination high byte from the record at $8E87,X.
.macro T22_LoadRecord
    .db \1
    .dw \2
    .db \3
.endm
T22_TransferRecords:
    T22_LoadRecord $1A, $BE49, $50
    T22_LoadRecord $1B, $ABAD, $60
    T22_LoadRecord $1B, $B4AB, $70
    T22_LoadRecord $1D, $A817, $20
    T22_LoadRecord $1D, $B92D, $30
    T22_LoadRecord $1C, $B4FA, $40
    T22_LoadRecord $09, $ABC9, $10
    T22_LoadRecord $09, $B4E7, $20
    T22_LoadRecord $0A, $A4D9, $30
    T22_LoadRecord $0A, $B22B, $40
    T22_LoadRecord $0B, $A4D2, $50
    T22_LoadRecord $0B, $A9B7, $60
    T22_LoadRecord $0B, $BA63, $70
    nop
    nop
    nop
    nop
    nop
    nop
.ends

.bank 61 slot 0
.org $0EE4
.section "M22_004EE4_0015" force
M22_04EE4:
    jsr $CBE5
    nop
    lda #$57
    sta.b $07
    jsr $570A
M22_04EEF:
    jsr $3E96
    and #$80
    beq M22_04EEF
    jsr $94AF
.ends

.bank 61 slot 0
.org $0F3A
.section "M22_004F3A_0004" force
M22_04F3A:
    jsr $94C6
    nop
.ends

.bank 61 slot 0
.org $0F52
.section "M22_004F52_0004" force
M22_04F52:
    jsr $94BA
    nop
.ends

.bank 61 slot 0
.org $0F8C
.section "M22_004F8C_0003" force
M22_04F8C:
    jsr $7A72
.ends

.bank 61 slot 0
.org $0FBD
.section "M22_004FBD_0016" force
M22_04FBD:
    jsr $7A72
M22_04FC0:
    jsr $3E96
    and #$80
    beq M22_04FC0
    jsr $3FBD
    jsr $798C
    nop
    lda #$01
    jsr $798C
.ends

.bank 61 slot 0
.org $0FFF
.section "M22_004FFF_0003" force
M22_04FFF:
    jsr $3FCF
.ends

.bank 61 slot 0
.org $101A
.section "M22_00501A_008C" force
M22_0501A:
    jsr $3FD5
    nop
    lda #$0C
    jsr $9038
    jsr $9294
    lda #$10
    jsr $9038
    jsr $9294
    lda #$14
    jsr $9038
    jsr $9294
    bra M22_05072
    phx
    tax
    lda $8E87,x
    sta $2AD9
    lda $8E88,x
    sta.b $D0
    lda $8E89,x
    sta.b $D1
    lda $8E8A,x
    sta.b $D3
    stz.b $D2
    stz.b $D4
    stz.b $D5
    plx
    ora #$00
    rts
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    lda $AFF9,x
    pha
    inx
    stx.b $06
    clc
    adc.b $06
    tax
    pla
    jmp $91B0
    nop
    nop
    nop
M22_05072:
    stz $243D
    stz $243E
    lda #$10
    sta $2874
    sta $2875
    stz $2872
    lda #$40
    sta $2873
    lda #$BA
    sta.b $06
    lda #$57
    sta.b $07
    stz.b $08
    lda #$C2
    sta.b $09
    tma #$20
    pha
    lda #$86
    tam #$20
    jsr $B0BB
    pla
    tam #$20
    jsr $3E96
.ends

.bank 61 slot 0
.org $10F7
.section "M22_0050F7_0003" force
M22_050F7:
    jsr $3E96
.ends

.bank 61 slot 0
.org $1126
.section "M22_005126_0008" force
M22_05126:
    jsr $798C
    jsr $798C
    nop
    nop
.ends

.bank 61 slot 0
.org $1142
.section "M22_005142_0003" force
M22_05142:
    jsr $9294
.ends

.bank 61 slot 0
.org $115E
.section "M22_00515E_0003" force
M22_0515E:
    jsr $9294
.ends

.bank 61 slot 0
.org $118E
.section "M22_00518E_0070" force
M22_0518E:
    lda #$18
    jsr $9038
    jsr $9294
    lda #$1C
    jsr $9038
    jsr $9294
    lda #$20
    jsr $9038
    jsr $9294
    lda #$24
    jsr $9038
    jsr $9294
    bra <($51FE-$51B0)
T22_AliasCopyEntry:
    .assert T22_AliasCopyEntry - M22_0518E == $91B0 - $918E
    sta $91B8
T22_AliasCopyOp:
    tii $0000,$4300,$0000
    ; $91B4, $91B6 and $91B8 are the source, destination and byte count operands of TII.
    .assert T22_AliasCopyOp - T22_AliasCopyEntry == $91B3 - $91B0
    clc
    lda $91B6
    adc $91B8
    sta $91B6
    bcc M22_051C9
    inc $91B7
M22_051C9:
    rts
    inx
    txa
    clc
    adc #$FA
    sta $91B4
    lda #$AF
    adc #$00
    sta $91B5
    jmp $9060
    tii $8101,$4300,$0006
    tii $AFFB,$4306,$0005
    tii $810C,$430B,$000A
    tii $B002,$4315,$0009
    jmp $92A6
    nop
    nop
    nop
.ends

.bank 61 slot 0
.org $1217
.section "M22_005217_0023" force
M22_05217:
    tma #$20
    pha
    lda #$86
    tam #$20
    jmp $AF9C
    pla
    tam #$20
    lda #$57
    jsr $570A
    nop
    nop
    nop
M22_0522C:
    jsr $3E96
    and #$80
    beq M22_0522C
    jsr $4A10
    jsr $798C
    nop
.ends

.bank 61 slot 0
.org $127A
.section "M22_00527A_0095" force
M22_0527A:
    lda #$28
    jsr $9038
    jsr $9294
    lda #$2C
    jsr $9038
    jsr $9294
    lda #$30
    jsr $9038
    jsr $9294
    bra M22_052CE
    lda #$47
    sta $63F5
    jsr $885D
    php
    pha
    lda #$41
    sta $63F5
    pla
    plp
    rts
    tii $811F,$431E,$0002
    tii $B00D,$4320,$0003
    tii $8124,$4323,$0004
    tii $B012,$4327,$0022
    cld
    ldx #$3B
    lda #$49
    sta $91B6
    jmp $AFA2
    nop
M22_052CE:
    lda #$41
    sta $63F5
    lda #$0E
    sta $2441
    stz $243D
    stz $243E
    lda #$10
    sta $2874
    sta $2875
    stz $2872
    nop
    nop
    nop
    lda #$50
    sta $2873
    lda #$AA
    sta.b $06
    lda #$57
    sta.b $07
    jsr $570A
M22_052FC:
    jsr $3E96
    and #$80
    beq M22_052FC
    jsr $97D6
    jsr $798C
    nop
    lda #$01
    jsr $798C
.ends

.bank 61 slot 0
.org $1329
.section "M22_005329_002F" force
M22_05329:
    jsr $798C
M22_0532C:
    lda $22D2
    bne M22_0532C
    jsr $3FB6
    nop
M22_05335:
    jsr $3E96
    and #$80
    beq M22_05335
    stz $204B
    jsr $798C
    nop
    lda #$01
    jsr $798C
M22_05348:
    lda $22D2
    bne M22_05348
    jsr $7AD3
    jsr $7311
    jsr $3F3B
    nop
    nop
.ends

.bank 61 slot 0
.org $13A1
.section "M22_0053A1_0003" force
M22_053A1:
    jsr $CB95
.ends

.bank 61 slot 0
.org $13DB
.section "M22_0053DB_0003" force
M22_053DB:
    jsr $798C
.ends

.bank 61 slot 0
.org $14AF
.section "M22_0054AF_0023" force
M22_054AF:
    stz $204B
    php
    pha
    sei
    lda #$04
    jmp $97F5
    lda #$C0
    tsb.b $F3
    php
    pha
    sei
    lda #$05
    jmp $97F5
    lda #$E9
    sta.b $F8
    php
    pha
    sei
    lda #$06
    jmp $97F5
.ends

.bank 61 slot 0
.org $17D6
.section "M22_0057D6_00AB" force
M22_057D6:
    stz $204B
    php
    pha
    sei
    cla
    bra M22_057F5
    lda #$10
    bra M22_057F0
    lda #$14
    php
    pha
    sei
    lda #$02
    bra M22_057F5
    lda #$C0
    tsb.b $F3
M22_057F0:
    php
    pha
    sei
    lda #$01
M22_057F5:
    phx
    phy
    tax
    tma #$20
    pha
    lda #$86
    tam #$20
    txa
    jsr $AE86
    pla
    tam #$20
    ply
    plx
    pla
    plp
    rts
    php
    pha
    and #$C0
    bne M22_0584D
    lda $987F
    cmp #$02
    bcs M22_05843
    inc $987F
    pla
    pha
    ora #$40
    sta.w $0002
    phx
    phy
    tma #$20
    pha
    lda #$86
    tam #$20
    lda #$0E
    jsr $A409
    pla
    tam #$20
    ply
    plx
    st0 #$05
    pla
    plp
    rts
    php
    pha
    lda $987F
    cmp #$02
    bcc M22_0584D
M22_05843:
    pla
    pha
    ora #$40
    sta.w $0002
    pla
    plp
    rts
M22_0584D:
    pla
    sta.w $0002
    plp
    rts
    php
    pha
    sta $9880
    lda $987F
    cmp #$03
    bcs M22_05867
    lda #$0E
    sta.w $0003
    pla
    plp
    rts
M22_05867:
    sei
    lda #$01
    bra M22_057F5
    php
    pha
    tst #$04,$987F
    beq M22_0584D
    pla
    pha
    and #$7F
    ora #$40
    sta.w $0002
    bra M22_05867
    .db $00, $00
.ends

.bank 62 slot 0
.org $0148
.section "M22_006148_000B" force
M22_06148:
    .db $21, $04, $02, $05, $07, $04, $07, $05, $1A, $04, $33
.ends

.bank 62 slot 0
.org $1160
.section "M22_007160_0001" force
M22_07160:
    .db $22
.ends

.bank 62 slot 0
.org $1B1B
.section "M22_007B1B_0039" force
M22_07B1B:
    php
    sei
    pha
    tma #$40
    pha
    lda #$86
    tam #$40
    lda #$20
    sta $CDDF
    lda #$04
    sta $CDE4
    pla
    tam #$40
    pla
    plp
    jmp $885D
    jsr $885D
    php
    sei
    pha
    tma #$40
    pha
    lda #$86
    tam #$40
    lda #$18
    sta $CDDF
    lda #$03
    sta $CDE4
    pla
    tam #$40
    pla
    plp
    rts
.ends

.bank 63 slot 0
.org $02F4
.section "M22_0082F4_0001" force
M22_082F4:
    .db $28
.ends

.bank 63 slot 0
.org $0B95
.section "M22_008B95_146B" force
M22_08B95:
    tma #$20
    pha
    lda #$86
    tam #$20
    jmp $BF70
    .db $FF
M22_08BA0:
    php
    pha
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
    pla
    plp
    jmp $620E
    php
    sei
    pha
    tma #$20
    pha
    lda #$86
    tam #$20
    lda #$01
    sta $AE4C
    pla
    tam #$20
    pla
    plp
    jmp $9294
    jsr $634B
    php
    sei
    pha
    tma #$20
    pha
    lda #$86
    tam #$20
    stz $AE4C
    pla
    tam #$20
    pla
    plp
    rts
    php
    sei
    pha
    tma #$20
M22_08BEA:
    pha
    lda #$86
    tam #$20
    stz $AE4C
    pla
    tam #$20
    pla
    plp
    jmp $798C
    sta $22D2
M22_08BFD:
    lda $22D2
    bne M22_08BFD
    jmp $798C
    ; Last byte before dictionary column 1 at $CC06. Column 0 uses the blank entry at $CB8C.
    .db $00
T22_ColumnDictionary: ; generated by update_track22
    .dsb 649*6,0
T22_Cue01_Packet:
    .dw 47 ; template bytes, replaced by SAT X
    .dw $2F00, $2F40, $2F80, $2FC0
    .dsb 37,0
T22_Cue02_Packet:
    .dw 127 ; template bytes, replaced by SAT X
    .dw $6B80, $6BC0, $6D80, $6DC0, $6E00, $6E40, $6E80, $6EC0, $6F00, $6F40, $6F80, $6FC0
    .dsb 101,0
T22_Cue03_Packet:
    .dw 97 ; template bytes, replaced by SAT X
    .dw $3DC0, $3E00, $3E40, $3E80, $3EC0, $3F00, $3F40, $3F80, $3FC0
    .dsb 77,0
T22_Cue04_Packet:
    .dw 47 ; template bytes, replaced by SAT X
    .dw $6F00, $6F40, $6F80, $6FC0
    .dsb 37,0
T22_Cue05_Packet:
    .dw 77 ; template bytes, replaced by SAT X
    .dw $7E40, $7E80, $7EC0, $7F00, $7F40, $7F80, $7FC0
    .dsb 61,0
T22_Cue06_Packet:
    .dw 67 ; template bytes, replaced by SAT X
    .dw $5D00, $5D40, $5E00, $5E40, $5F00, $5F40
    .dsb 53,0
T22_Cue07_Packet:
    .dw 107 ; template bytes, replaced by SAT X
    .dw $7C00, $7C40, $7C80, $7CC0, $7D00, $7D40, $7D80, $7DC0, $7E00, $7E40
    .dsb 85,0
T22_Cue08_Packet:
    .dw 27 ; template bytes, replaced by SAT X
    .dw $7100, $7300
    .dsb 21,0
T22_Cue09_Packet:
    .dw 37 ; template bytes, replaced by SAT X
    .dw $7DC0, $7E00, $7E40
    .dsb 29,0
T22_Cue10_Packet:
    .dw 37 ; template bytes, replaced by SAT X
    .dw $7D00, $7D40, $7D80
    .dsb 29,0
T22_Cue11_Packet:
    .dw 77 ; template bytes, replaced by SAT X
    .dw $7C00, $7C40, $7C80, $7CC0, $7DC0, $7E00, $7E40
    .dsb 61,0
T22_Cue12_Packet:
    .dw 67 ; template bytes, replaced by SAT X
    .dw $5D00, $5D40, $5E00, $5E40, $5F00, $5F40
    .dsb 53,0
T22_Cue13_Packet:
    .dw 47 ; template bytes, replaced by SAT X
    .dw $7D80, $7DC0, $7E00, $7E40
    .dsb 37,0
T22_Cue14_Packet:
    .dw 67 ; template bytes, replaced by SAT X
    .dw $7C00, $7C40, $7C80, $7CC0, $7D00, $7D40
    .dsb 53,0
T22_Cue15_Packet:
    .dw 17 ; template bytes, replaced by SAT X
    .dw $7E40
    .dsb 13,0
T22_Cue16_Packet:
    .dw 107 ; template bytes, replaced by SAT X
    .dw $7000, $7C00, $7C40, $7C80, $7CC0, $7D00, $7D40, $7D80, $7DC0, $7E00
    .dsb 85,0
T22_Cue17_Packet:
    .dw 47 ; template bytes, replaced by SAT X
    .dw $7040, $7100, $7300, $7E40
    .dsb 37,0
T22_Cue18_Packet:
    .dw 47 ; template bytes, replaced by SAT X
    .dw $7D40, $7D80, $7DC0, $7E00
    .dsb 37,0
T22_Cue20_Packet:
    .dw 37 ; template bytes, replaced by SAT X
    .dw $7D80, $7DC0, $7E00
    .dsb 29,0
T22_Cue33_Packet:
    .dw 27 ; template bytes, replaced by SAT X
    .dw $7140, $7240
    .dsb 21,0
    .db $26, $D0, $7A, $D3, $FC, $CF, $8C, $CB, $00, $CC
.ends

.bank 64 slot 0
.org $0000
.section "M22_00A000_16F6" force
M22_0A000_CaptionDispatch:
    jsr $DD9B
    jsr $DFC2
    jsr $C025
    tax
    lda $C69E,x
    sta $C486
    lda $C69F,x
    sta $C487
    lda $C6A0,x
    sta $C488
    jsr $C3CD
    lda #$0D
    sta.b $33
    cla
    rts
    pha
    tsx
    lda $210A,x
    cmp #$86
    bcc M22_0A042
    jsr $CC77
    lda $210A,x
    cmp #$8F
    bne M22_0A042
    lda $2109,x
    cmp #$0C
    bne M22_0A042
    jsr $C6A4
M22_0A042:
    pla
    rts
    phx
    tsx
    lda $2106,x
    cmp #$83
    bne M22_0A057
    lda $2105,x
    cmp #$BE
    beq M22_0A067
    jmp $C3A3
M22_0A057:
    cmp #$84
    bne M22_0A085
    lda $2105,x
    cmp #$65
    beq M22_0A067
    lda $2106,x
    bra M22_0A085
M22_0A067:
    plx
    lda.b $F3
    and #$C0
    sta $DFD9
    lda #$C0
    trb.b $F3
    rts
    bra M22_0A085
    plx
    lda.b $F3
    eor #$C0
    and #$C0
    sta $DFD9
    lda #$C0
    tsb.b $F3
    rts
M22_0A085:
    cmp #$82
    bne M22_0A0A6
    lda $2105,x
    cmp #$49
    bne M22_0A09C
    plx
    php
    sei
    jsr $CAAD
    plp
    lda #$C0
    tsb.b $F3
    rts
M22_0A09C:
    cmp #$F6
    bne M22_0A0A3
    jmp $C067
M22_0A0A3:
    lda $2106,x
M22_0A0A6:
    cmp #$84
    bne M22_0A0B7
    lda $2105,x
    cmp #$94
    bne M22_0A0B4
    jmp $C076
M22_0A0B4:
    lda $2106,x
M22_0A0B7:
    cmp #$85
    bne M22_0A0D6
    lda $2105,x
    cmp #$08
    bne M22_0A0C5
    jmp $C067
M22_0A0C5:
    cmp #$C6
    bne M22_0A0CC
    jmp $C067
M22_0A0CC:
    cmp #$F4
    bne M22_0A0D3
    jmp $C076
M22_0A0D3:
    lda $2106,x
M22_0A0D6:
    cmp #$86
    bne M22_0A0F5
    lda $2105,x
    cmp #$3A
    bne M22_0A0E4
    jmp $C067
M22_0A0E4:
    cmp #$7A
    bne M22_0A0EB
    jmp $C067
M22_0A0EB:
    cmp #$AA
    bne M22_0A0F2
    jmp $C076
M22_0A0F2:
    lda $2106,x
M22_0A0F5:
    cmp #$87
    bne M22_0A106
    lda $2105,x
    cmp #$21
    bne M22_0A103
    jmp $C067
M22_0A103:
    lda $2106,x
M22_0A106:
    cmp #$88
    bne M22_0A11E
    lda $2105,x
    cmp #$00
    bne M22_0A114
    jmp $C067
M22_0A114:
    cmp #$CD
    bne M22_0A11B
    jmp $C067
M22_0A11B:
    lda $2106,x
M22_0A11E:
    cmp #$89
    bne M22_0A13D
    lda $2105,x
    cmp #$02
    bne M22_0A12C
    jmp $C076
M22_0A12C:
    cmp #$2C
    bne M22_0A133
    jmp $C067
M22_0A133:
    cmp #$60
    bne M22_0A13A
    jmp $C076
M22_0A13A:
    lda $2106,x
M22_0A13D:
    cmp #$8A
    bne M22_0A14E
    lda $2105,x
    cmp #$0C
    bne M22_0A14B
    jmp $C067
M22_0A14B:
    lda $2106,x
M22_0A14E:
    cmp #$8B
    bne M22_0A15F
    lda $2105,x
    cmp #$BE
    bne M22_0A15C
    jmp $C067
M22_0A15C:
    lda $2106,x
M22_0A15F:
    cmp #$8F
    bne M22_0A170
    lda $2105,x
    cmp #$CC
    bne M22_0A16D
    jmp $C067
M22_0A16D:
    lda $2106,x
M22_0A170:
    cmp #$93
    bne M22_0A188
    lda $2105,x
    cmp #$08
    bne M22_0A17E
    jmp $C067
M22_0A17E:
    cmp #$41
    bne M22_0A185
    jmp $C067
M22_0A185:
    lda $2106,x
M22_0A188:
    cmp #$84
    bne M22_0A199
    lda $2105,x
    cmp #$6B
    bne M22_0A196
    jmp $C323
M22_0A196:
    jmp $C3A3
M22_0A199:
    cmp #$85
    bne M22_0A1B1
    lda $2105,x
    cmp #$0E
    bne M22_0A1A7
    jmp $C323
M22_0A1A7:
    cmp #$CC
    bne M22_0A1AE
    jmp $C323
M22_0A1AE:
    jmp $C3A3
M22_0A1B1:
    cmp #$88
    bne M22_0A1C2
    lda $2105,x
    cmp #$D3
    bne M22_0A1BF
    jmp $C323
M22_0A1BF:
    jmp $C3A3
M22_0A1C2:
    cmp #$89
    bne M22_0A1D3
    lda $2105,x
    cmp #$32
    bne M22_0A1D0
    jmp $C323
M22_0A1D0:
    jmp $C3A3
M22_0A1D3:
    cmp #$8A
    bne M22_0A1E4
    lda $2105,x
    cmp #$C9
    bne M22_0A1E1
    jmp $C323
M22_0A1E1:
    jmp $C3A3
M22_0A1E4:
    cmp #$8F
    bne M22_0A1F5
    lda $2105,x
    cmp #$D2
    bne M22_0A1F2
    jmp $C323
M22_0A1F2:
    jmp $C3A3
M22_0A1F5:
    cmp #$8E
    bne M22_0A227
    lda $2105,x
    cmp #$E6
    bne M22_0A224
    plx
    php
    sei
    lda #$25
    sta $C50D
    st0 #$06
    bit.b $00
    bit.b $00
    st0 #$05
    lda.b $F3
    and.b $24
    ora #$00
    sta.w $0002
    lda.b $33
    sta.w $0000
    plp
    lda #$AA
    sta.b $06
    rts
M22_0A224:
    jmp $C3A3
M22_0A227:
    cmp #$8D
    bne M22_0A298
    lda $2105,x
    cmp #$60
    bne M22_0A243
    plx
    lda.b $03
M22_0A235:
    cmp.b $03
    beq M22_0A235
    tii $D762,$C573,$0002
    jmp $5224
M22_0A243:
    cmp #$C6
    bne M22_0A25E
    plx
    php
    sei
    tma #$20
    pha
    lda #$86
    tam #$20
    jsr $A000
    pla
    tam #$20
    plp
    lda #$01
    sta $22D2
    rts
M22_0A25E:
    cmp #$CE
    bne M22_0A295
    plx
    php
    sei
    lda #$D0
    sta $C4A2
    lda #$C0
    tsb.b $F3
    st0 #$07
    sec
    lda $2431
    sbc $C486
    sta.w $0002
    lda $2432
    sbc #$00
    sta.w $0003
    lda #$01
    sta $C69D
    lda $C487
    dea
    jsr $C4EB
    lda.b $33
    sta.w $0000
    plp
    rts
M22_0A295:
    jmp $C3A3
M22_0A298:
    cmp #$91
    bne M22_0A2BF
    lda $2105,x
    cmp #$28
    bne M22_0A2AC
    plx
    lda #$D6
    sta $79BE
    jmp $79B6
M22_0A2AC:
    cmp #$2B
    bne M22_0A2BC
    plx
    lda #$D1
    sta $79BE
    lda #$08
    sta $2AD9
    rts
M22_0A2BC:
    jmp $C3A3
M22_0A2BF:
    cmp #$92
    bne M22_0A2E4
    lda $2105,x
    cmp #$38
    bne M22_0A2E1
    plx
    php
    sei
    lda #$C0
    trb.b $F3
    lda.b $F3
    ora #$04
    st0 #$05
    sta.w $0002
    lda.b $33
    sta.w $0000
    plp
    rts
M22_0A2E1:
    jmp $C3A3
M22_0A2E4:
    cmp #$86
    bne M22_0A2F5
    lda $2105,x
    cmp #$80
    bne M22_0A2F2
    jmp $C323
M22_0A2F2:
    jmp $C3A3
M22_0A2F5:
    cmp #$93
    bne M22_0A32A
    lda $2105,x
    cmp #$DD
    bne M22_0A30E
    plx
    php
    sei
    st0 #$06
    st1 #$00
    st2 #$01
    jsr $7C50
    plp
    rts
M22_0A30E:
    cmp #$0E
    bne M22_0A315
    jmp $C323
M22_0A315:
    cmp #$2B
    bne M22_0A31C
    jmp $C323
M22_0A31C:
    cmp #$47
    beq M22_0A323
    jmp $C3A3
M22_0A323:
    plx
    lda #$81
    sta $22D2
    rts
M22_0A32A:
    cmp #$81
    bne M22_0A343
    lda $2105,x
    cmp #$A7
    beq M22_0A338
    jmp $C3A3
M22_0A338:
    plx
    lda #$D6
    sta $79BE
    stz.b $D4
    stz.b $D5
    rts
M22_0A343:
    cmp #$7F
    bne M22_0A360
    lda $2105,x
    cmp #$C1
    beq M22_0A351
    jmp $C3A3
M22_0A351:
    plx
    lda #$53
    sta $5C50
    lda #$C4
    sta $5C51
    stz $204B
    rts
M22_0A360:
    cmp #$80
    beq M22_0A367
    jmp $C3A3
M22_0A367:
    lda $2105,x
    cmp #$E3
    bne M22_0A37F
    plx
    lda.b $02
    cmp #$0B
    bne M22_0A37B
M22_0A375:
    lda.b $03
    cmp #$27
    bcc M22_0A375
M22_0A37B:
    inc $204B
    rts
M22_0A37F:
    cmp #$AF
    bne M22_0A38C
    plx
    lda #$D6
    sta $79BE
    jmp $79B6
M22_0A38C:
    cmp #$92
    beq M22_0A393
    jmp $C3A3
M22_0A393:
    plx
    lda #$A8
    sta $5C50
    lda #$79
    sta $5C51
    lda #$C0
    tsb.b $F3
    rts
    plx
    lda $2ACF
    sec
    sbc #$02
    asl
    asl
    asl
    sta $C486
    lda $2AD3
    sec
    sbc #$0F
    sta $C487
    clc
    adc $2AD4
    ina
    sta $C488
    lda $2AD4
    cmp #$EF
    bcc M22_0A3CD
    lda #$F0
    sta $C488
M22_0A3CD:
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
    jsr $CCFC
    bcs M22_0A41D
    jsr $D0F9
    bcs M22_0A41D
    jsr $DF3E
    bcs M22_0A41D
    st0 #$07
    sec
    lda $2431
    sbc $C486
    sta.w $0002
    lda $2432
    sbc #$00
    sta.w $0003
    st0 #$08
    sec
    lda $2433
    sbc $C487
    sta.w $0002
    lda $2434
    sbc #$00
    sta.w $0003
M22_0A41D:
    rts
    jsr $D672
    tii $2052,$C489,$0004
    sec
    lda.b $52
    sbc $C486
    sta.b $52
    lda.b $53
    sbc #$00
    sta.b $53
    sec
    lda.b $54
    sbc $C486
    sta.b $54
    lda.b $55
    sbc #$00
    sta.b $55
    jsr $CE7E
    rts
    tii $C489,$2052,$0004
    jsr $D589
    rts
    lda ($14),y
    sec
    sbc.b $56,x
    sta $C48D
    iny
    lda ($14),y
    sbc.b $57,x
    and #$03
    sta $C48E
    ora $C48D
    beq M22_0A47E
    lda $C48D
    clc
    adc $C487
    sta.w $0002
    lda $C48E
    adc #$00
    sta.w $0003
    iny
    rts
M22_0A47E:
    stz.w $0002
    stz.w $0003
    iny
    rts
    .db $00, $00, $F0, $00, $00, $00, $00, $00, $00
    jsr $CEE6
    lda $5BDC
    bne M22_0A4EA
    lda $29C0
    bne M22_0A4E5
    lda.b $F3
    and.b $24
    bit #$C0
    bne M22_0A4B0
    lda $C488
    cmp #$F0
    bcs M22_0A4E5
    jsr $C624
    bra M22_0A4DF
M22_0A4B0:
    lda $C487
    bne M22_0A4D0
    lda $C488
    cmp #$F0
    bcs M22_0A4E5
    lda #$02
    sta $C69D
    lda $C488
    dea
    jsr $C4EB
    lda.b $F3
    and.b $24
    ora #$04
    bra M22_0A4DF
M22_0A4D0:
    stz $C69D
    cla
    jsr $C4EB
    lda.b $F3
    and.b $24
    and #$3F
    ora #$44
M22_0A4DF:
    st0 #$05
    sta.w $0002
    rts
M22_0A4E5:
    lda #$04
    sta $C69D
M22_0A4EA:
    rts
    clc
    adc #$40
    st0 #$06
    sta.w $0002
    lda #$00
    adc #$00
    sta.w $0003
    rts
    stz $7A3C
    lda.w $0000
    sta $C69C
    jsr $C64D
    lda $C69C
    and #$04
    bne M22_0A533
    jmp $C5B7
    lda #$25
    sta $C50D
    st0 #$08
    tia $2433,$0002,$0002
    st0 #$05
    lda.b $F3
    and.b $24
    sta.w $0002
    lda $C69C
    and #$FB
    sta $C69C
    jmp $C5B7
M22_0A533:
    lda $C69D
    cmp #$04
    bcs M22_0A5B7
    inc $C69D
    cmp #$03
    bcs M22_0A585
    cmp #$01
    beq M22_0A55A
    cmp #$02
    beq M22_0A575
    lda $C487
    dea
    jsr $C4EB
    lda.b $F3
    and.b $24
    and #$3F
    ora #$04
    bra M22_0A5AC
M22_0A55A:
    lda $C488
    dea
    jsr $C4EB
    lda.b $F3
    and.b $24
    jsr $DD76
    eor $DFD9
    and.b $24
    stz $DFD9
    ora #$04
    jmp $C5AC
M22_0A575:
    lda $C488
    jsr $C4EB
    lda.b $F3
    and.b $24
    and #$3F
    ora #$04
    bra M22_0A5AC
M22_0A585:
    lda #$04
    sta $C69D
    lda $C69C
    and #$20
    bne M22_0A5A6
    lda #$80
    sta $5BDC
    jsr $D5C1
    lda $C69C
    ora #$20
    sta $C69C
    jsr $C5F1
    bra M22_0A5AC
M22_0A5A6:
    lda.b $F3
    and.b $24
    and #$3B
M22_0A5AC:
    jsr $C4DF
    lda $C69C
    and #$FB
    sta.b $01
    rts
M22_0A5B7:
    lda $C69C
    and #$20
    beq M22_0A5DC
    lda $5BDC
    beq M22_0A5DC
    stz $5BDC
    lda #$80
    sta $5BDD
    jsr $C48F
    lda $C69C
    and #$DF
    bit $22D2
    bpl M22_0A5D9
    cla
M22_0A5D9:
    sta.b $01
    rts
M22_0A5DC:
    bit $22D2
    bpl M22_0A5EB
    lda $C69C
    cmp #$08
    bne M22_0A5EB
    stz.b $01
    rts
M22_0A5EB:
    lda $C69C
    sta.b $01
    rts
    lda.b $F3
    and.b $24
    jsr $DD87
    bit #$C0
    beq M22_0A613
    tst #$FF,$C487
    beq M22_0A649
    stz $C69D
    lda #$01
    sta $C69B
    cla
    jsr $C4EB
    jsr $C638
    bra M22_0A641
M22_0A613:
    lda $C488
    cmp #$F0
    bcs M22_0A645
    lda #$02
    sta $C69B
    jsr $C624
    bra M22_0A641
    lda #$03
    sta $C69D
    lda $C488
    jsr $C4EB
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
M22_0A641:
    sta $5BDD
    rts
M22_0A645:
    lda.b $F3
    and.b $24
M22_0A649:
    and #$3B
    bra M22_0A641
    lda $C69B
    beq M22_0A69A
    lda $C69C
    and #$20
    beq M22_0A69A
    lda $C69B
    cmp #$02
    bne M22_0A687
    lda.b $F3
    and.b $24
    bit #$C0
    beq M22_0A687
    tst #$C0,$DFD9
    beq M22_0A673
    stz $DFD9
    bra M22_0A687
M22_0A673:
    lda $C487
    beq M22_0A687
    dea
    jsr $C4EB
    lda #$01
    sta $C69D
    jsr $C638
    jsr $C4DF
M22_0A687:
    stz $C69B
    stz $5BDC
    lda #$80
    sta $5BDD
    lda $C69C
    and #$DF
    sta $C69C
M22_0A69A:
    rts
    .db $00, $00, $04, $40, $37, $B7, $00, $00
T22_ClockTail: .db $F0
T22_ClockReturnEntry:
    php
    sei
    pha
    phx
    phy
    lda #$00
    sta $C6DD
    ldx #$10
    ldy #$20
M22_0A6B2:
    st0 #$00
    stx.w $0002
    lda $C6DD
    sta.w $0003
    st0 #$02
    tia $D696,$0002,$0020
    txa
    clc
    adc #$20
    tax
    bcc M22_0A6D0
    inc $C6DD
M22_0A6D0:
    dey
    bne M22_0A6B2
    lda.b $33
    sta.w $0000
    ply
    plx
    pla
    plp
    rts
    .db $00
    lda #$D1
    sta $79BE
    jsr $C9D0
    stz $CA22
    inc $CA23
    jsr $CC5D
    php
    sei
    st0 #$01
    st1 #$18
    lda $CA22
    nop
    sta.w $0003
    st0 #$02
    tai $0002,$D776,$0010
    st0 #$00
    st1 #$18
    php
    plp
    sta.w $0003
    st0 #$02
    tia $D696,$0002,$0010
    lda.b $33
    sta.w $0000
    plp
    php
    sei
    st0 #$01
    st1 #$38
    lda $CA22
    nop
    sta.w $0003
    st0 #$02
    tai $0002,$D786,$0010
    st0 #$00
    st1 #$38
    php
    plp
    sta.w $0003
    st0 #$02
    tia $D696,$0002,$0010
    lda.b $33
    sta.w $0000
    plp
    php
    sei
    st0 #$01
    st1 #$58
    lda $CA22
    nop
    sta.w $0003
    st0 #$02
    tai $0002,$D796,$0010
    st0 #$00
    st1 #$58
    php
    plp
    sta.w $0003
    st0 #$02
    tia $D696,$0002,$0010
    lda.b $33
    sta.w $0000
    plp
    php
    sei
    st0 #$01
    st1 #$78
    lda $CA22
    nop
    sta.w $0003
    st0 #$02
    tai $0002,$D7A6,$0010
    st0 #$00
    st1 #$78
    php
    plp
    sta.w $0003
    st0 #$02
    tia $D696,$0002,$0010
    lda.b $33
    sta.w $0000
    plp
    php
    sei
    st0 #$01
    st1 #$98
    lda $CA22
    nop
    sta.w $0003
    st0 #$02
    tai $0002,$D7B6,$0010
    st0 #$00
    st1 #$98
    php
    plp
    sta.w $0003
    st0 #$02
    tia $D696,$0002,$0010
    lda.b $33
    sta.w $0000
    plp
    php
    sei
    st0 #$01
    st1 #$B8
    lda $CA22
    nop
    sta.w $0003
    st0 #$02
    tai $0002,$D7C6,$0010
    st0 #$00
    st1 #$B8
    php
    plp
    sta.w $0003
    st0 #$02
    tia $D696,$0002,$0010
    lda.b $33
    sta.w $0000
    plp
    php
    sei
    st0 #$01
    st1 #$D8
    lda $CA22
    nop
    sta.w $0003
    st0 #$02
    tai $0002,$D7D6,$0010
    st0 #$00
    st1 #$D8
    php
    plp
    sta.w $0003
    st0 #$02
    tia $D696,$0002,$0010
    lda.b $33
    sta.w $0000
    plp
    php
    sei
    st0 #$01
    st1 #$F8
    lda $CA22
    nop
    sta.w $0003
    st0 #$02
    tai $0002,$D7E6,$0010
    st0 #$00
    st1 #$F8
    php
    plp
    sta.w $0003
    st0 #$02
    tia $D696,$0002,$0010
    lda.b $33
    sta.w $0000
    plp
    php
    sei
    st0 #$01
    st1 #$18
    lda $CA22
    ina
    sta.w $0003
    st0 #$02
    tai $0002,$D7F6,$0010
    st0 #$00
    st1 #$18
    php
    plp
    sta.w $0003
    st0 #$02
    tia $D696,$0002,$0010
    lda.b $33
    sta.w $0000
    plp
    php
    sei
    st0 #$01
    st1 #$38
    lda $CA22
    ina
    sta.w $0003
    st0 #$02
    tai $0002,$D806,$0010
    st0 #$00
    st1 #$38
    php
    plp
    sta.w $0003
    st0 #$02
    tia $D696,$0002,$0010
    lda.b $33
    sta.w $0000
    plp
    php
    sei
    st0 #$01
    st1 #$58
    lda $CA22
    ina
    sta.w $0003
    st0 #$02
    tai $0002,$D816,$0010
    st0 #$00
    st1 #$58
    php
    plp
    sta.w $0003
    st0 #$02
    tia $D696,$0002,$0010
    lda.b $33
    sta.w $0000
    plp
    php
    sei
    st0 #$01
    st1 #$78
    lda $CA22
    ina
    sta.w $0003
    st0 #$02
    tai $0002,$D826,$0010
    st0 #$00
    st1 #$78
    php
    plp
    sta.w $0003
    st0 #$02
    tia $D696,$0002,$0010
    lda.b $33
    sta.w $0000
    plp
    php
    sei
    st0 #$01
    st1 #$98
    lda $CA22
    ina
    sta.w $0003
    st0 #$02
    tai $0002,$D836,$0010
    st0 #$00
    st1 #$98
    php
    plp
    sta.w $0003
    st0 #$02
    tia $D696,$0002,$0010
    lda.b $33
    sta.w $0000
    plp
    php
    sei
    st0 #$01
    st1 #$B8
    lda $CA22
    ina
    sta.w $0003
    st0 #$02
    tai $0002,$D846,$0010
    st0 #$00
    st1 #$B8
    php
    plp
    sta.w $0003
    st0 #$02
    tia $D696,$0002,$0010
    lda.b $33
    sta.w $0000
    plp
    php
    sei
    st0 #$01
    st1 #$D8
    lda $CA22
    ina
    sta.w $0003
    st0 #$02
    tai $0002,$D856,$0010
    st0 #$00
    st1 #$D8
    php
    plp
    sta.w $0003
    st0 #$02
    tia $D696,$0002,$0010
    lda.b $33
    sta.w $0000
    plp
    php
    sei
    st0 #$01
    st1 #$F8
    lda $CA22
    ina
    sta.w $0003
    st0 #$02
    tai $0002,$D866,$0010
    st0 #$00
    st1 #$F8
    php
    plp
    sta.w $0003
    st0 #$02
    tia $D696,$0002,$0010
    lda.b $33
    sta.w $0000
    plp
    rts
    lda $CA23
    bne M22_0A9D6
    rts
M22_0A9D6:
    stz $CA23
    php
    phx
    lda #$76
    sta $C9FE
    lda #$D7
    sta $C9FF
    clx
M22_0A9E6:
    php
    sei
    st0 #$00
    lda $DFA2,x
    ora #$18
    sta.w $0002
    lda $DFB2,x
    ora $CA22
    sta.w $0003
    st0 #$02
    tia $D776,$0002,$0010
    lda.b $33
    sta.w $0000
    plp
    clc
    lda $C9FE
    adc #$10
    sta $C9FE
    bcc M22_0AA18
    inc $C9FF
M22_0AA18:
    inx
    cpx #$10
    bcc M22_0A9E6
    plx
    lda.b $33
    plp
    rts
    .db $00, $00
    jsr $C9D0
    php
    sei
    st0 #$01
    st1 #$00
    st2 #$00
    st0 #$02
    tai $0002,$D776,$0040
    st0 #$00
    st1 #$00
    st2 #$00
    st0 #$02
    tia $D696,$0002,$0040
    lda.b $33
    sta.w $0000
    inc $CA71
    plp
    rts
    lda $CA71
    beq M22_0AA70
    php
    sei
    st0 #$00
    st1 #$00
    st2 #$00
    st0 #$02
    tia $D776,$0002,$0040
    lda.b $33
    sta.w $0000
    stz $CA71
    plp
M22_0AA70:
    rts
    .db $00
    cpy #$06
    bne M22_0AAA7
    lda $29B6
    cmp #$08
    bne M22_0AAA7
    jsr $60EF
    phx
    phy
    stz $0402
    lda #$01
    sta $0403
    ldx #$47
    ldy #$05
M22_0AA8E:
    dex
    bne M22_0AA8E
    dey
    bne M22_0AA8E
    nop
    nop
    tia $264B,$0404,$0002
    tii $7508,$60BB,$0003
    ply
    plx
    rts
M22_0AAA7:
    jmp $60EF
    jsr $60EF
    tst #$FF,$CA22
    beq M22_0AAC1
    tii $CAC2,$C4E1,$0003
    tii $CAC5,$C641,$0003
M22_0AAC1:
    rts
    jsr $CACE
    jsr $CAD5
    sta.w $0002
    sta $5BDD
    jsr $CC23
    sta.w $0002
    rts
    jsr $CBBA
    jsr $CAE2
    jsr $CC23
    sta $5BDD
    rts
    pha
    tst #$80,$20F3
    beq M22_0AB0F
    lda $CBB9
    cmp #$0E
    bne M22_0AB0F
    tst #$FF,$29AF
    bne M22_0AB0F
    lda $29B6
    cmp #$08
    bcs M22_0AB0F
    cmp #$02
    bcc M22_0AB0F
    tii $CB16,$5C9C,$0006
    tii $CB11,$CE81,$0002
M22_0AB0F:
    pla
    rts
M22_0AB11_ProjectionPatch:
    .dw $CB15
M22_0AB13_ProjectionRestore:
    .dw $5C9F
M22_0AB15_ProjectionByte:
    .db $00 ; byte preceding the six-byte transfer from $CB16
M22_0AB16:
    jsr $CB2A
    jmp $5C4D
    ldy #$00
    lda #$20
    bra <($5C4D-$5CA2)
    jsr $CB46
    nop
    dec.b $1F
    beq <($5CA2-$5C94)
    tii $CB22,$5C90,$0004
    cly
    lda $29B6
    cmp #$05
    beq M22_0AB43
    cmp #$01
    beq M22_0AB40
    lda #$18
    rts
M22_0AB40:
    lda #$17
    rts
M22_0AB43:
    lda #$17
    rts
    tii $CB26,$5C90,$0004
    phx
    ldx $29B6
    lda $CBB2,x
    sta $CB5F
    lda $CBAC,x
    tax
M22_0AB5B:
    dex
    bne M22_0AB5B
    bra M22_0AB66
    nop
    nop
    sax
    nop
    nop
    nop
M22_0AB66:
    plx
    lda $29B6
    cmp #$06
    beq M22_0AB75
    cmp #$01
    beq M22_0AB75
    cla
    bra M22_0AB77
M22_0AB75:
    lda #$01
M22_0AB77:
    jsr $D716
    nop
    nop
    nop
    nop
    nop
    tii $CB1C,$5C9C,$0006
    tii $CB13,$CE81,$0002
    tya
    lsr
    lsr
    lsr
    sta.b $1E
    lda #$20
    sec
    sbc.b $1E
    sta.b $1E
    pla
    pla
    jmp $5C4F
    stz $0402
    sta $0403
    tia $264B,$0404,$0002
    rts
; $29B6 is one-based. Index the tables relative to $CBAC and $CBB2.
M22_0ABAD_DelayCounts:
    .db $33, $16, $17, $1B, $14, $10
M22_0ABB3_DelayBranches:
    .db $04, $02, $04, $02, $02, $00
M22_0ABB9_Row: .db 0
M22_0ABBA_UpdateRows:
    pha
    tst #$FF,$CA22
    beq M22_0AC11
    tst #$FF,$CA23
    beq M22_0AC11
    tst #$80,$20F3
    beq M22_0AC11
    lda.b $F9
    cmp #$95
    bne M22_0AC11
    lda.b $F8
    cmp #$10
    beq M22_0AC13
    cmp #$19
    bne M22_0AC11
    lda $CBB9
    cmp #$0E
    bcs M22_0AC11
    cmp #$08
    lda #$01
    bcc M22_0ABEC
    lda #$04
M22_0ABEC:
    st0 #$00
    pha
    lda $CBB9
    and #$07
    asl
    asl
    asl
    asl
    asl
    sta.w $0002
    pla
    sta.w $0003
    st0 #$02
    tia $D696,$0002,$0040
    inc $CBB9
    lda.b $33
    sta.w $0000
M22_0AC11:
    pla
    rts
M22_0AC13:
    tii $CAC8,$C4E1,$0003
    tii $CACB,$C641,$0003
    pla
    rts
    pha
    lda $CBB9
    cmp #$0E
    bne M22_0AC5B
    lda $264B
    ora $264C
    beq M22_0AC39
    tst #$FF,$29AF
    bne M22_0AC5B
M22_0AC39:
    tst #$FF,$CA22
    beq M22_0AC5B
    tst #$FF,$CA23
    beq M22_0AC5B
    lda.b $F9
    cmp #$95
    bne M22_0AC5B
    lda.b $F8
    cmp #$19
    bne M22_0AC5B
    tst #$80,$20F3
    beq M22_0AC5B
    pla
    ora #$80
    rts
M22_0AC5B:
    pla
    rts
    lda $CA22
    beq M22_0AC73
    php
    sei
    tii $CA72,$74D0,$003B
    tii $CC74,$60BB,$0003
    plp
M22_0AC73:
    rts
    jsr $74D0
    lda $2109,x
    cmp #$48
    beq M22_0AC9D
    cmp #$0E
    beq M22_0AC9D
    cmp #$20
    bne M22_0AC95
    inc $CF15
    stz $D0F8
    tii $D0F2,$5C4A,$0003
    bra M22_0AC99
M22_0AC95:
    cmp #$D2
    bne M22_0ACFB
M22_0AC99:
    lda #$00
    bra M22_0AC9F
M22_0AC9D:
    lda #$10
M22_0AC9F:
    sta $CF11
    lda #$02
    sta $CF12
    phx
    phy
    ldy #$10
    ldx #$00
M22_0ACAD:
    php
    sei
    st0 #$01
    lda $CF11
    sta.w $0002
    lda $CF12
    sta.w $0003
    st0 #$02
    tai $0002,$CF47,$0020
    st0 #$00
    stx.w $0002
    lda $CF12
    clc
    adc #$02
    sta.w $0003
    st0 #$02
    tia $CF37,$0002,$0040
    lda.b $33
    sta.w $0000
    plp
    txa
    clc
    adc #$20
    tax
    lda $CF11
    clc
    adc #$20
    sta $CF11
    bcc M22_0ACF6
    inc $CF12
M22_0ACF6:
    dey
    bne M22_0ACAD
    ply
    plx
M22_0ACFB:
    rts
    lda $CF13
    cmp #$01
    bne M22_0AD1F
    lda $C486
    cmp #$40
    bne M22_0AD1F
    lda $C487
    cmp #$37
    bne M22_0AD1F
    st0 #$07
    st1 #$00
    st2 #$00
    st0 #$08
    st1 #$C9
    st2 #$00
    sec
    rts
M22_0AD1F:
    clc
    rts
    tsx
    lda $2104,x
    cmp #$75
    beq M22_0AD74
    cmp #$DD
    bne M22_0AD30
    jmp $CC99
M22_0AD30:
    cmp #$D6
    bne M22_0AD42
    stz $CF15
    tii $D0F5,$5C4A,$0003
    inc $CF14
    rts
M22_0AD42:
    cmp #$8E
    beq M22_0ADB2
    cmp #$BF
    bne M22_0AD4D
    jmp $CDE2
M22_0AD4D:
    jsr $CA51
    php
    sei
    st0 #$00
    st1 #$00
    st2 #$0A
    st0 #$02
    phx
    ldx #$08
M22_0AD5D:
    jsr $D747
    nop
    nop
    nop
    nop
    dex
    bne M22_0AD5D
    plx
    lda.b $33
    sta.w $0000
    lda #$01
    sta $CF13
    plp
    rts
M22_0AD74:
    lda #$02
    sta $CF13
    php
    sei
    pha
    phx
    phy
    lda #$02
    sta $C6DD
    ldx #$00
    ldy #$10
M22_0AD87:
    st0 #$00
    stx.w $0002
    lda $C6DD
    sta.w $0003
    st0 #$02
    tia $D696,$0002,$0020
    txa
    clc
    adc #$20
    tax
    bcc M22_0ADA5
    inc $C6DD
M22_0ADA5:
    dey
    bne M22_0AD87
    lda.b $33
    sta.w $0000
    ply
    plx
    pla
    plp
    rts
M22_0ADB2:
    phx
    phy
    ldx #$00
    ldy #$04
M22_0ADB8:
    sei
    st0 #$00
    stx.w $0002
    sty.w $0003
    lda #$02
    sta.b $33
    st0 #$02
    tia $D696,$0002,$0020
    cli
    txa
    clc
    adc #$10
    tax
    bcc M22_0ADB8
    iny
    cpy #$08
    bne M22_0ADB8
    stz.b $D4
    stz.b $D5
    ply
    plx
    rts
    jsr $7092
    tii $2444,$2004,$0002
    stz $CF16
    ldy #$10
    lda $CF16
    sta $CF17
    ina
    sta $CF19
    ina
    sta $CF1B
    ina
    sta $CF1D
    ina
    sta $CF1F
    ina
    sta $CF21
    ina
    sta $CF23
    ina
    sta $CF25
    ina
    sta $CF27
    ina
    sta $CF29
    ina
    sta $CF2B
    ina
    sta $CF2D
    ina
    sta $CF2F
    ina
    sta $CF31
    ina
    sta $CF33
    ina
    sta $CF35
    ina
    sta $CF16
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
    tia $CF17,$0002,$0020
    cli
    clc
    lda.b $04
    adc $2870
    sta.b $04
    bcc M22_0AE60
    inc.b $05
M22_0AE60:
    dey
    beq M22_0AE66
    jmp $CDF1
M22_0AE66:
    stz.b $0C
    lda #$01
    sta.b $0D
    lda #$FF
    sta.b $0E
    lda #$71
    sta.b $0F
    lda #$77
    sta.b $10
    lda #$80
    sta.b $08
    clx
    rts
    lda #$20
    sta $5C9F
    stz.b $1E
    lda $CF13
    cmp #$01
    bne M22_0AEE5
    lda $C486
    cmp #$20
    beq M22_0AEBB
    cmp #$40
    bne M22_0AEE5
    jsr $CEF4
    lda $CF15
    beq M22_0AEAA
    lda $5C37
    cmp $D0F8
    beq M22_0AEB1
    sta $D0F8
M22_0AEAA:
    tia $D017,$0002,$0040
M22_0AEB1:
    lda #$20
    sta.b $1E
    lda #$18
    sta $5C9F
    rts
M22_0AEBB:
    jsr $CEF4
    tst #$FF,$CF14
    beq M22_0AED5
    tia $CF77,$0002,$00A0
    lda #$50
    sta.b $1E
    lda #$0C
    sta $5C9F
    rts
M22_0AED5:
    tia $CF77,$0002,$0060
    lda #$30
    sta.b $1E
    lda #$14
    sta $5C9F
M22_0AEE5:
    rts
    lda $CF13
    cmp #$01
    bne M22_0AEF3
    stz $276D
    stz $276E
M22_0AEF3:
    rts
    lda #$91
    sta $0402
    lda #$01
    sta $0403
    stz $0404
    stz $0405
    st0 #$00
    st1 #$00
    lda $5C37
    sta.w $0003
    st0 #$02
    rts

; $CF11/$CF12 hold the VRAM word address for reading each BAT row.
T22_ReadRowAddress: .dw 0
T22_WindowMode: .db 0
T22_MaskPhase: .db 0
T22_Scene20Count: .db 0
T22_NextTile: .db 0
; The low bytes starting at $CF17 receive the tile counter immediately before TIA.
T22_TileRow:
    .rept 16
        .dw $7100
    .endr
; At $CF37, clear eight words on each side and read only the middle 16 words with TAI.
T22_CenteredRow:
    .dsw 8, $00FF
T22_RowCapture:
    .dsw 16, 0
    .dsw 8, $00FF
; The transfer length selects 12 or 20 sprite records at $CF77.
; A separate set of eight bottom-edge records starts at $D017.
T22_MaskSides:
    .rept 2 index row
        .dw $80 + row * $40, $0020, $0050, $3189
        .dw $80 + row * $40, $0100, $0050, $3189
    .endr
T22_MaskBelow:
    .rept 8 index col
        .dw $0100, $20 + col * $20, $0050, $3189
    .endr
T22_MaskAbove:
    .rept 8 index col
        .dw $0040, $20 + col * $20, $0050, $3189
    .endr
T22_MaskBottom:
    .rept 8 index col
        .dw $00F7, $20 + col * $20, $0050, $3189
    .endr
M22_0B057:
    cly
    lda $CF13
    cmp #$01
    bne M22_0B07D
    lda $CF15
    beq M22_0B07D
    lda.b $56,x
    ora.b $57,x
    bne M22_0B07D
    lda.b $52,x
    cmp #$C0
    bne M22_0B07D
    lda.b $53,x
    cmp #$FF
    bne M22_0B07D
    lda $C487
    cmp #$37
    beq M22_0B080
M22_0B07D:
    lda #$20
    rts
M22_0B080:
    lda $3800,y
    ora $3801,y
    beq M22_0B099
    lda $3800,y
    clc
    adc #$37
    sta $3800,y
    lda $3801,y
    adc #$00
    sta $3801,y
M22_0B099:
    lda $3802,y
    clc
    adc #$40
    sta $3802,y
    lda $3803,y
    adc #$00
    sta $3803,y
    tya
    clc
    adc #$08
    tay
    cmp #$A0
    bcc M22_0B080
    tia $3800,$0002,$00A0
    ldy #$00
M22_0B0BC:
    lda $3800,y
    ora $3801,y
    beq M22_0B0D5
    lda $3800,y
    sec
    sbc #$37
    sta $3800,y
    lda $3801,y
    sbc #$00
    sta $3801,y
M22_0B0D5:
    lda $3802,y
    sec
    sbc #$40
    sta $3802,y
    lda $3803,y
    sbc #$00
    sta $3803,y
    tya
    clc
    adc #$08
    tay
    cmp #$A0
    bcc M22_0B0BC
    lda #$0C
    rts
M22_0B0F2_install5C4A:
    jsr $D057
M22_0B0F5_restore5C4A:
    cly
    lda #$20
M22_0B0F8_previousPhase:
    .db $00
    lda $D68F
    beq M22_0B101
    jmp $D39B
M22_0B101:
    lda $C487
    cmp #$37
    bne M22_0B10F
    lda $C486
    cmp #$40
    beq M22_0B11E
M22_0B10F:
    lda $D687
    cmp #$03
    bne M22_0B11C
    inc $D68F
    stz $D687
M22_0B11C:
    clc
    rts
M22_0B11E:
    lda $2871
    cmp #$40
    bne M22_0B128
    jmp $D1B6
M22_0B128:
    lda $298F
    cmp #$08
    beq M22_0B13A
    lda $298E
    cmp #$E1
    bne M22_0B15E
    lda #$01
    bra M22_0B143
M22_0B13A:
    lda $298E
    cmp #$0B
    bne M22_0B15E
    lda #$02
M22_0B143:
    cmp $D687
    beq M22_0B153
    sta $D687
    lda #$FF
    sta $D688
    jsr $D55E
M22_0B153:
    lda $2431
    lsr
    lsr
    lsr
    cmp $D688
    bne M22_0B160
M22_0B15E:
    clc
    rts
M22_0B160:
    sta $D689
    jsr $D420
    ldx #$00
M22_0B168:
    txa
    sec
    sbc $D689
    and #$1F
    cmp #$11
    bcs M22_0B182
    lda $D688
    bmi M22_0B1A6
    jsr $D439
    bcc M22_0B1A6
    jsr $D443
    bra M22_0B1A6
M22_0B182:
    lda $D688
    bmi M22_0B18C
    jsr $D439
    bcs M22_0B1A6
M22_0B18C:
    jsr $D42F
    lda $D687
    cmp #$02
    beq M22_0B19F
    tia $D696,$0002,$0020
    bra M22_0B1A6
M22_0B19F:
    tia $D696,$0002,$0040
M22_0B1A6:
    inx
    cpx #$20
    bcc M22_0B168
    jsr $D425
    lda $D689
    sta $D688
    clc
    rts
    jsr $D235
    lda $D687
    cmp #$03
    beq M22_0B1E3
    cmp #$02
    bne M22_0B1D9
    jsr $D420
    ldx #$00
M22_0B1C9:
    jsr $D439
    bcc M22_0B1D1
    jsr $D443
M22_0B1D1:
    inx
    cpx #$20
    bcc M22_0B1C9
    jsr $D425
M22_0B1D9:
    lda #$03
    sta $D687
    lda #$FF
    sta $D68B
M22_0B1E3:
    lda $2433
    ora $2434
    beq M22_0B1ED
    clc
    rts
M22_0B1ED:
    lda $2431
    cmp $D68B
    beq M22_0B21C
    pha
    cmp #$80
    beq M22_0B20F
    lda $D68B
    cmp #$80
    beq M22_0B207
    lda #$76
    ldy #$D7
    bra M22_0B20B
M22_0B207:
    lda #$76
    ldy #$DB
M22_0B20B:
    ldx #$04
    bra M22_0B215
M22_0B20F:
    lda #$76
    ldy #$D9
    ldx #$06
M22_0B215:
    jsr $D506
    pla
    sta $D68B
M22_0B21C:
    st0 #$07
    st1 #$00
    st2 #$00
    st0 #$08
    lda $D68B
    bmi M22_0B22F
    st1 #$C9
    st2 #$00
    sec
    rts
M22_0B22F:
    st1 #$49
    st2 #$01
    sec
    rts
    lda $29A9
    cmp #$01
    bne M22_0B259
    lda $29AA
    cmp #$0E
    bne M22_0B259
    lda $50CB
    cmp #$E3
    bne M22_0B267
    tii $D268,$74C0,$000E
    tii $D276,$50CB,$0007
    rts
M22_0B259:
    lda $50CB
    cmp #$E3
    beq M22_0B267
    tii $D393,$50CB,$0007
M22_0B267:
    rts
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $D27D
    pla
    tam #$40
    rts
    jsr $74C0
    jmp $50D2
    nop
    lda $C486
    cmp #$40
    beq M22_0B287
    jmp $D335
M22_0B287:
    lda $D694
    sta $0404
    lda $D695
    sta $0405
    tia $244D,$0404,$01A0
    stz $0402
    stz $0403
    phx
    lda $264B
    and #$07
    tax
    phx
    lda $D2FD,x
    jsr $D305
    tia $264B,$0404,$0002
    plx
    lda $D32D,x
    jsr $D305
    tii $264B,$D694,$0002
    plx
    stz $0402
    lda #$01
    sta $0403
    lda $D694
    sta $0404
    lda $D695
    sta $0405
    lda #$D1
    sta $0402
    stz $0403
    tia $25ED,$0404,$005E
    lda #$01
    sta $0402
    sta $0403
    tia $264D,$0404,$01E6
    stz $0402
    stz $0403
    rts
; Use the low three bits of $264B to select delays around the transfer. $D305 patches the BRA offset at $D309.
; Both tables are relative to $D30A, the next PC. Initialization can replace entries 4-7.
M22_0B2FD_backdropLead:
T22_DefaultLeadOffsets:
    .db T22_DelayD325-T22_DelayBase, T22_DelayD315-T22_DelayBase
    .db T22_DelayD316-T22_DelayBase, T22_DelayD325-T22_DelayBase
    .db T22_DelayD310-T22_DelayBase, T22_DelayD321-T22_DelayBase
    .db T22_DelayD310-T22_DelayBase, T22_DelayD310-T22_DelayBase
M22_0B305_backdropDelay:
    sta $D309
    bra M22_0B32C
T22_DelayBase:
    nop
    nop
    nop
T22_DelayD30D:
    nop
T22_DelayD30E:
    nop
    nop
T22_DelayD310:
    nop
    nop
    nop
T22_DelayD313:
    nop
    nop
T22_DelayD315:
    nop
T22_DelayD316:
    nop
    nop
    nop
    bra M22_0B32C
; Allow IRQs between CLI and SEI while filling a BAT row, then continue at $DF34.
T22_EdgeBatWriteYield:
    cli
    nop
    sei
T22_DelayD31E:
    jmp $DF34
T22_DelayD321:
    nop
    nop
    nop
    nop
T22_DelayD325:
    nop
    nop
T22_DelayD327:
    nop
T22_DelayD328:
    nop
    sax
    bra M22_0B32C
M22_0B32C:
    rts
M22_0B32D_backdropTail:
T22_DefaultTailOffsets:
    .db T22_DelayD321-T22_DelayBase, T22_DelayD30E-T22_DelayBase
    .db T22_DelayD30D-T22_DelayBase, T22_DelayD321-T22_DelayBase
    .db T22_DelayD313-T22_DelayBase, T22_DelayD325-T22_DelayBase
    .db T22_DelayD313-T22_DelayBase, T22_DelayD313-T22_DelayBase
    lda $D694
    sta $0404
    lda $D695
    sta $0405
    tia $244D,$0404,$01AA
    stz $0402
    stz $0403
    lda $264B
    sta $0404
    sta $D694
    lda $264C
    sta $0405
    sta $D695
    stz $0402
    lda #$01
    sta $0403
    lda $D694
    sta $0404
    lda $D695
    sta $0405
    lda #$D6
    sta $0402
    stz $0403
    tia $25F7,$0404,$0054
    lda #$01
    sta $0402
    sta $0403
    tia $264D,$0404,$01FE
    rts
    tia $244B,$0404,$0400
    rts
    lda $D690
    cmp #$08
    bcs M22_0B3DF
    jsr $D235
    lda $D690
    lsr
    clc
    adc #$04
    tay
    st0 #$00
    lda $D690
    and #$01
    ror
    ror
    sta.w $0002
    sty.w $0003
    st0 #$02
    jsr $D75D
    jsr $D75D
    jsr $D75D
    jsr $D75D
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
    inc $D690
    bra M22_0B419
M22_0B3DF:
    ldx $D68E
    beq M22_0B41E
    dex
    stx $D68E
    txa
    lsr
    clc
    adc #$0E
    tay
    st0 #$00
    txa
    and #$01
    ror
    ror
    sta.w $0002
    sty.w $0003
    st0 #$02
    tia $D6F6,$0002,$0020
    tia $D6F6,$0002,$0020
    tia $D6F6,$0002,$0020
    tia $D6F6,$0002,$0020
M22_0B419:
    lda.b $33
    sta.w $0000
M22_0B41E:
    clc
    rts
    st0 #$05
    st2 #$08
    rts
    st0 #$05
    st2 #$00
    lda.b $33
    sta.w $0000
    rts
    st0 #$00
    stx.w $0002
    st2 #$00
    st0 #$02
    rts
    txa
    sec
    sbc $D688
    and #$1F
    cmp #$11
    rts
    jsr $D42F
    txa
    and #$0F
    sta $D68A
    lda $D687
    cmp #$02
    beq M22_0B461
    cpx #$10
    bcc M22_0B45B
    ldy #$04
    bra M22_0B45D
M22_0B45B:
    ldy #$03
M22_0B45D:
    jsr $D475
    rts
M22_0B461:
    cpx #$10
    bcc M22_0B46E
    ldy #$16
    jsr $D475
    ldy #$17
    bra M22_0B475
M22_0B46E:
    ldy #$17
    jsr $D475
    ldy #$16
M22_0B475:
    lda $D68A
    sta.w $0002
    sty.w $0003
    clc
    adc #$10
    sta.w $0002
    sty.w $0003
    clc
    adc #$10
    sta.w $0002
    sty.w $0003
    clc
    adc #$10
    sta.w $0002
    sty.w $0003
    clc
    adc #$10
    sta.w $0002
    sty.w $0003
    clc
    adc #$10
    sta.w $0002
    sty.w $0003
    clc
    adc #$10
    sta.w $0002
    sty.w $0003
    clc
    adc #$10
    sta.w $0002
    sty.w $0003
    clc
    adc #$10
    sta.w $0002
    sty.w $0003
    clc
    adc #$10
    sta.w $0002
    sty.w $0003
    clc
    adc #$10
    sta.w $0002
    sty.w $0003
    clc
    adc #$10
    sta.w $0002
    sty.w $0003
    clc
    adc #$10
    sta.w $0002
    sty.w $0003
    clc
    adc #$10
    sta.w $0002
    sty.w $0003
    clc
    adc #$10
    sta.w $0002
    sty.w $0003
    clc
    adc #$10
    sta.w $0002
    sty.w $0003
    rts
    sta $D52C
    sty $D52D
    stx $D68D
    stz $D68C
    ldy #$10
M22_0B514:
    st0 #$00
    lda $D68C
    sta.w $0002
    lda $D68D
    sta.w $0003
    st0 #$02
    tia $D696,$0002,$0010
    tia $D776,$0002,$0020
    tia $D696,$0002,$0010
    clc
    lda $D68C
    adc #$20
    sta $D68C
    bcc M22_0B547
    inc $D68D
M22_0B547:
    clc
    lda $D52C
    adc #$20
    sta $D52C
    bcc M22_0B555
    inc $D52D
M22_0B555:
    dey
    bne M22_0B514
    lda.b $33
    sta.w $0000
    rts
    lda $D68E
    bne M22_0B588
    ldy #$0E
    ldx #$00
M22_0B567:
    st0 #$00
    stx.w $0002
    sty.w $0003
    st0 #$02
    jsr $D747
    nop
    nop
    nop
    nop
    txa
    eor #$80
    tax
    bne M22_0B567
    iny
    cpy #$10
    bne M22_0B567
    lda #$04
    sta $D68E
M22_0B588:
    rts
    lda $D691
    beq M22_0B594
    lda $5C37
    sta $D693
M22_0B594:
    lda $D687
    cmp #$01
    beq M22_0B59F
    cmp #$02
    bne M22_0B5C0
M22_0B59F:
    lda $C486
    cmp #$40
    bne M22_0B5C0
    lda $C487
    cmp #$37
    bne M22_0B5C0
    st0 #$00
    st1 #$F0
    lda $5C37
    sta.w $0003
    st0 #$02
    tia $D6D6,$0002,$0020
M22_0B5C0:
    rts
    lda $D687
    cmp #$03
    beq M22_0B5D5
    cmp #$01
    bne M22_0B5FC
    lda $298E
    cmp #$E1
    bne M22_0B5FC
    bra M22_0B5DA
M22_0B5D5:
    lda $D692
    beq M22_0B5FC
M22_0B5DA:
    lda $D691
    bne M22_0B5E9
    lda #$0C
    sta $D693
    lda #$01
    sta $D691
M22_0B5E9:
    lda $D693
    sta $5CAA
    st0 #$13
    st1 #$00
    sta.w $0003
    lda.b $33
    sta.w $0000
    rts
M22_0B5FC:
    lda $D687
    cmp #$02
    bne M22_0B60F
    lda.b $F9
    cmp #$94
    bne M22_0B60F
    lda.b $F8
    cmp #$EC
    beq M22_0B5DA
M22_0B60F:
    lda $D68F
    beq M22_0B661
    lda $CF13
    cmp #$01
    bne M22_0B622
    lda $CF15
    beq M22_0B5DA
    bra M22_0B661
M22_0B622:
    cmp #$02
    bne M22_0B63F
    lda.b $F9
    cmp #$96
    beq M22_0B636
    cmp #$95
    bne M22_0B661
    lda.b $F8
    cmp #$F1
    bne M22_0B661
M22_0B636:
    lda $C488
    cmp #$F0
    bcc M22_0B5DA
    bra M22_0B661
M22_0B63F:
    lda $DFA1
    bne M22_0B5DA
    lda $CA23
    beq M22_0B661
    lda $CA22
    beq M22_0B5DA
    lda.b $F9
    cmp #$95
    bne M22_0B661
    lda.b $F8
    cmp #$10
    beq M22_0B5DA
    cmp #$19
    bne M22_0B661
    jmp $D5DA
M22_0B661:
    lda $D691
    beq M22_0B671
    stz $D691
    lda #$0C
    sta $5CAA
    sta $5C37
M22_0B671:
    rts
    lda $D691
    beq M22_0B671
    lda $C488
    cmp #$F0
    bcs M22_0B661
    lda $D693
    eor #$01
    sta $5C37
    rts

T22_WindowState_D687:
    .db $00, $FF, $00, $00, $FF, $00, $00, $00
    .db $00, $00, $00, $00, $0C
T22_Saved264B: .dw 0
T22_WideMarginBlank: .dsw 32, $00FF
T22_WideMaskSat:
    .dw $0077, $0050, $0070, $3081
    .dw $0077, $00E0, $0070, $3081
    .dw $00B7, $0050, $0070, $3081
    .dw $00B7, $00E0, $0070, $3081
.ends

.bank 64 slot 0
.org $1716
.section "M22_00B716_08EA" force
M22_0B716:
    pha
    lda $29B6
    cmp #$04
    bne M22_0B73E
    st0 #$0B
    st1 #$17
    pla
    jsr $CB9F
    phx
    ldx #$42
M22_0B729:
    dex
    bne M22_0B729
    plx
    eor #$01
    jsr $CB9F
    st0 #$0B
    st1 #$1F
    pha
    lda.b $33
    sta.w $0000
    pla
    rts
M22_0B73E:
    pla
    jsr $CB9F
    eor #$01
    jmp $CB9F
    tia $D6F6,$0002,$0020
    phy
    ldy #$06
M22_0B751:
    tia $D766,$0002,$0010
    dey
    bne M22_0B751
    ply
    rts
    phy
    ldy #$04
    bra M22_0B751

; On a field change, TII copies this pointer to $C573.
T22_FieldHookPointer: .dw $DFDA
    .dw 0
T22_ZeroTransfer: .dsw 8, 0
; $D776 reuses the first 32 words as scratch space.
T22_Bat3100:
    .rept 256 index tile
        .dw $3100 + tile
    .endr
T22_Bat4700:
    .rept 128 index tile
        .dw $4700 + tile
    .endr
    .rept 5 index tile
        .dw $7780 + tile
    .endr
    .rept 9 index tile
        .dw $4785 + tile
    .endr
    .dw $578E, $578F
    .rept 7 index tile
        .dw $7790 + tile
    .endr
    .dw $4797
    .dw $6798, $6799
    .rept 4 index tile
        .dw $479A + tile
    .endr
    .dw $579E, $579F
    .rept 7 index tile
        .dw $77A0 + tile
    .endr
    .dw $47A7
    .rept 3 index tile
        .dw $67A8 + tile
    .endr
    .rept 3 index tile
        .dw $47AB + tile
    .endr
    .dw $57AE, $57AF
    .rept 8 index tile
        .dw $77B0 + tile
    .endr
    .rept 3 index tile
        .dw $67B8 + tile
    .endr
    .rept 3 index tile
        .dw $47BB + tile
    .endr
    .dw $57BE, $57BF
    .rept 9 index tile
        .dw $77C0 + tile
    .endr
    .rept 4 index tile
        .dw $47C9 + tile
    .endr
    .rept 3 index tile
        .dw $57CD + tile
    .endr
    .rept 10 index tile
        .dw $77D0 + tile
    .endr
    .dw $47DA, $47DB
    .rept 4 index tile
        .dw $57DC + tile
    .endr
    .rept 10 index tile
        .dw $77E0 + tile
    .endr
    .dw $47EA
    .rept 5 index tile
        .dw $57EB + tile
    .endr
    .rept 10 index tile
        .dw $77F0 + tile
    .endr
    .dw $47FA
    .rept 5 index tile
        .dw $57FB + tile
    .endr
T22_Bat8100:
    .rept 256 index tile
        .dw $8100 + tile
    .endr
    tst #$FF,$D68F
    bne M22_0BD85
    tst #$FF,$D687
    beq M22_0BD85
    lda $DD86
M22_0BD85:
    rts
    .db $00
    bit #$C0
    bne M22_0BD96
    tst #$FF,$DD9A
    beq M22_0BD96
    stz $DD9A
    ora #$C0
M22_0BD96:
    sta $DD86
    rts
    .db $00
    pha
    lda $7D9C
    cmp #$CE
    beq M22_0BDBF
    tii $DDC1,$74CE,$0010
    tii $DDD1,$7D9B,$0003
    tii $DDD1,$7FB5,$0003
    tii $DDD1,$8066,$0003
M22_0BDBF:
    pla
    rts
    sei
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $DDD4
    pla
    tam #$40
    cli
    rts
    jsr $74CE
    lda $243E
    beq M22_0BE0A
    stz $DE79
    stz $DE77
    lda #$02
    sta $DE78
    ldy #$10
M22_0BDE6:
    jsr $DE57
    lda $DE79
    ldx #$00
M22_0BDEE:
    sta $DE7A,x
    ina
    inx
    inx
    cpx #$20
    bcc M22_0BDEE
    sta $DE79
    tia $DE7A,$0002,$0020
    jsr $DE68
    dey
    bne M22_0BDE6
    bra M22_0BE52
M22_0BE0A:
    lda $243D
    beq M22_0BE15
    lda #$76
    ldx #$D9
    bra M22_0BE1C
M22_0BE15:
    inc $DD9A
    lda #$76
    ldx #$DB
M22_0BE1C:
    ldy #$00
    sta $DE33
    stx $DE34
    sty $DE78
    lda $243D
    sta $DE77
    ldy #$10
M22_0BE2F:
    jsr $DE57
    tia $DE7A,$0002,$0020
    clc
    lda $DE33
    adc #$20
    sta $DE33
    bcc M22_0BE47
    inc $DE34
M22_0BE47:
    cli
    jsr $DE68
    sei
    dey
    bne M22_0BE2F
    inc $D692
M22_0BE52:
    lda #$02
    sta.b $33
    rts
    st0 #$00
    lda $DE77
    sta.w $0002
    lda $DE78
    sta.w $0003
    st0 #$02
    rts
    clc
    lda $DE77
    adc #$20
    sta $DE77
    bcc M22_0BE76
    inc $DE78
M22_0BE76:
    rts
    .db $00, $00, $00, $00, $16, $00, $16, $00, $16, $00, $16, $00, $16, $00, $16, $00
    .db $16, $00, $16, $00, $16, $00, $16, $00, $16, $00, $16, $00, $16, $00, $16, $00
    .db $16, $00, $16, $DA, $BA
    lda $2105,x
    cmp #$19
    beq M22_0BEAA
    cmp #$3A
    beq M22_0BEB9
    plx
    bra M22_0BEC7
M22_0BEAA:
    plx
    stz.b $F3
    stz $243A
    jsr $C3CD
    lda.b $33
    sta.w $0000
    rts
M22_0BEB9:
    plx
    php
    pha
    lda #$02
    sta $CA22
    jsr $C6E9
    pla
    plp
    rts
M22_0BEC7:
    php
    pha
    phx
    phy
    lda $243D
    beq M22_0BED6
    lda #$04
    ldx #$02
    bra M22_0BEDA
M22_0BED6:
    lda #$06
    ldx #$01
M22_0BEDA:
    sta $DF9F
    stx $DF9E
    cly
M22_0BEE1:
    php
    sei
    st0 #$01
    lda $DFA2,y
    tax
    ora $243D
    sta.w $0002
    lda $DFB2,y
    ora #$02
    sta.w $0003
    st0 #$02
    tai $0002,$CF47,$0020
    plp
    txa
    php
    sei
    st0 #$00
    sta.w $0002
    lda $DFB2,y
    ora $DF9F
    sta.w $0003
    bsr M22_0BF34
    tia $CF47,$0002,$0020
    jsr $D31B
    lda.b $33
    sta.w $0000
    plp
    iny
    cpy #$10
    bcc M22_0BEE1
    lda $DF9E
    tsb $DFA0
    ply
    plx
    pla
    plp
    rts
M22_0BF34:
    st0 #$02
    tia $D696,$0002,$0010
    rts
    lda $C486
    cmp #$40
    beq M22_0BF52
    lda $DFA1
    beq M22_0BF9C
    stz $DFA1
    stz $DFA0
    clc
    rts
M22_0BF52:
    lda $C487
    cmp #$37
    bne M22_0BF9C
    lda $2432
    ora $2434
    bne M22_0BF9C
    lda $2433
    cmp #$80
    bne M22_0BF9C
    lda $2431
    beq M22_0BF7D
    cmp #$80
    bne M22_0BF9C
    tst #$02,$DFA0
    beq M22_0BF9C
    lda #$C9
    ldx #$00
    bra M22_0BF87
M22_0BF7D:
    tst #$01,$DFA0
    beq M22_0BF9C
    lda #$49
    ldx #$01
M22_0BF87:
    ldy #$01
    sty $DFA1
    st0 #$07
    st1 #$00
    st2 #$00
    st0 #$08
    sta.w $0002
    stx.w $0003
    sec
    rts
M22_0BF9C:
    clc
    rts
    .db $00, $00, $00, $00, $00, $20, $40, $60, $80, $A0, $C0, $E0, $00, $20, $40, $60
    .db $80, $A0, $C0, $E0, $00, $00, $00, $00, $00, $00, $00, $00, $01, $01, $01, $01
    .db $01, $01, $01, $01
    pha
    lda $5C4F
    cmp #$B1
    bne M22_0BFD1
    tii $DFD3,$5C4F,$0006
M22_0BFD1:
    pla
    rts
    jsr $79A8
    jmp $5C60
    .db $00
    pha
    lda.b $02
    cmp #$1D
    bne M22_0BFF7
    lda.b $03
    cmp #$3B
    bne M22_0BFF7
    lda #$AC
    sta $C573
    lda #$C5
    sta $C574
    pla
    and #$3F
    jmp $C5AC
M22_0BFF7:
    pla
    jmp $C5AC
    .db $FF, $FF, $FF, $FF, $FF
.ends

.bank 65 slot 0
.org $0000
.section "M22_00C000_1FFD" force
M22_0C000:
    lda #$F0
    sta $C4A2
    phx
    st0 #$00
    st1 #$00
    st2 #$0D
    st0 #$02
    ldx #$20
    jsr $A02C
    tia $A034,$0002,$0040
    ldx #$C0
    jsr $A02C
    st0 #$13
    st1 #$00
    st2 #$0D
    lda.b $33
    sta.w $0000
    plx
    rts
M22_0C02C:
    st1 #$00
    st2 #$00
    dex
    bne M22_0C02C
    rts
T22_InitialSat:
    .dw $00A7, $00A0, $0118, $0080
    .dw $0097, $00A0, $0114, $0080
    .dw $00B7, $0080, $0130, $0180
    .dw $00B7, $0070, $0112, $0080
    .dw $00A7, $0090, $012E, $0080
    .dw $00B7, $00A0, $0150, $0180
    .dw $0097, $00A0, $0148, $1180
    .dw $0087, $00A0, $0144, $0180
M22_0C074:
    php
    sei
    phx
    phy
    stz $0403
    lda #$F0
    sta $0402
    lda $0404
    pha
    lda $0405
    pha
    lda #$F0
    sta $0402
    lda #$01
    sta $0405
    lda #$F0
    sta $0402
    stz $0404
    lda $0405
    and #$01
    tax
    lda #$F0
    sta $0402
    pla
    tay
    pla
    sta $0404
    sty $0405
    stz $0402
    tma #$40
    pha
    lda #$85
    tam #$40
    txa
    bne M22_0C0D2
    tii $BC40,$3F70,$003B
    tii $A0E8,$D2AB,$0003
    tii $A0EB,$D287,$0005
    bra M22_0C0E1
M22_0C0D2:
    tii $A0F0,$D301,$0004
    tii $A0F4,$D331,$0004
    nop
M22_0C0E1:
    pla
    tam #$40
    ply
    plx
    plp
    rts
    jsr $3F70
    jsr $3F7B
    bra <($D293-$D28C)
T22_NativeBackdropLead:
    .db T22_DelayD328-T22_DelayBase, T22_DelayD316-T22_DelayBase
    .db T22_DelayD315-T22_DelayBase, T22_DelayD327-T22_DelayBase
; The last displacement copied from $A0F4 to $D331 is $15. $D30A + $15 enters the operand of JMP $DF34.
; That entry decodes the bytes $34 $DF as an instruction. Preserve both paths if the JMP target changes.
.define T22_DelayD31F T22_DelayD31E+1
T22_NativeBackdropTail:
    .db T22_DelayD31E-T22_DelayBase, T22_DelayD30D-T22_DelayBase
    .db T22_DelayD30E-T22_DelayBase, T22_DelayD31F-T22_DelayBase
    tii $BEA4,$3F3B,$0033
    rts
    php
    sei
    tii $A80A,$5000,$0033
    lda #$E3
    sta $5031
    lda #$04
    sta $5032
    tii $A12D,$519E,$0005
    tma #$40
    pha
    lda #$85
    tam #$40
    tii $A139,$C504,$0003
    pla
    tam #$40
    plp
    rts
    jsr $5000
    nop
    nop
    jsr $7C1D
    jmp $7C30
    nop
    jsr $5018
    stz $5030
    jsr $A24B
    jsr $3E90
    jsr $A2C6
    stz $AE48
    tst #$FF,$A623
    bne M22_0C184
    tst #$FF,$A622
    beq M22_0C1CD
    inc $A623
    tii $A83D,$7C1D,$0047
    tii $A132,$5C2F,$0003
    tii $A135,$5C90,$0004
    tma #$40
    pha
    lda #$85
    tam #$40
    lda #$44
    sta $CF07
    stz $D0F8
    pla
    tam #$40
    jsr $AF80
M22_0C184:
    lda $A61D
    bne M22_0C191
    lda $A61E
    bne M22_0C1CD
    jmp $A1CE
M22_0C191:
    tay
    dey
    lda $AC7A,y
    cmp $A624
    beq M22_0C1CD
    pha
    jsr $A1CE
    pla
    sta $A624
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
M22_0C1CD:
    rts
    lda $A624
    beq M22_0C1CD
    stz $A624
    cmp #$05
    beq M22_0C201
    cmp #$08
    beq M22_0C224
    lda #$A1
    sta $0402
    lda #$01
    sta $0403
    tia $278D,$0404,$0002
    lda #$AF
    sta $0402
    lda #$01
    sta $0403
    tia $27A9,$0404,$0002
    rts
M22_0C201:
    lda #$51
    sta $0402
    lda #$01
    sta $0403
    tia $26ED,$0404,$0002
    lda #$5F
    sta $0402
    lda #$01
    sta $0403
    tia $2709,$0404,$0002
    rts
M22_0C224:
    lda #$81
    sta $0402
    lda #$01
    sta $0403
    tia $274D,$0404,$0002
    lda #$8F
    sta $0402
    lda #$01
    sta $0403
    tia $2769,$0404,$0002
    rts
    sty $C582
    rts
    lda $A61D
    cmp $A61E
    beq M22_0C26D
    sta $A61E
    cmp #$00
    beq M22_0C25E
    ldy #$44
    bra M22_0C260
M22_0C25E:
    ldy #$04
M22_0C260:
    tma #$40
    pha
    lda #$85
    tam #$40
    jsr $A247
    pla
    tam #$40
M22_0C26D:
    rts
M22_0C26E:
    ldx $A61F
    cpx #$65
    bcs M22_0C2BA
    lda $3EF3
    cmp $A9B7,x
    bcc M22_0C28C
    bne M22_0C287
    lda $3EF2
    cmp $A952,x
    bcc M22_0C28C
M22_0C287:
    inc $A61F
    bra M22_0C26E
M22_0C28C:
    lda $3EF3
    cmp $A8ED,x
    bcc M22_0C2BA
    bne M22_0C29E
    lda $3EF2
    cmp $A888,x
    bcc M22_0C2BA
M22_0C29E:
    txa
    ina
    cmp $A61D
    beq M22_0C2C5
    cmp $A621
    bne M22_0C2C5
    sta $A61D
    jsr $B651
    nop
    nop
    nop
    nop
    jsr $A24B
    jmp $A3ED
M22_0C2BA:
    lda $A61D
    beq M22_0C2C5
    stz $A61D
    jmp $A3ED
M22_0C2C5:
    rts
    ldx $A61F
    txa
    ina
    cmp $A61D
    bne M22_0C2D1
    inx
M22_0C2D1:
    cpx #$65
    bcc M22_0C2D6
    rts
M22_0C2D6:
    txa
    ina
    cmp $A621
    beq M22_0C357
    cmp $A620
    beq M22_0C304
    sta $A620
    lda $AAE6,x
    sta $A625
    lda $AB4B,x
    sta $A626
    lda $ABB0,x
    sta $A627
    stz $A622
    stz $A6FA
    tii $A6FA,$A6FB,$0087
M22_0C304:
    lda $5032
    cmp $AA81,x
    bcc M22_0C357
    bne M22_0C316
    lda $5031
    cmp $AA1C,x
    bcc M22_0C357
M22_0C316:
    lda $A622
    cmp $AC15,x
    bcs M22_0C351
    lda $AE48
    beq M22_0C341
    jmp $BB80
    sec
    sbc $5031
    tay
    lda $BCE5,x
    sbc $5032
    bcc M22_0C341
    bne M22_0C357
    tya
    clc
    adc $A622
    cmp $AC15,x
    bcc M22_0C341
    bne M22_0C357
M22_0C341:
    jmp $BD50
    nop
    plx
    inc $A622
    lda $A622
    cmp $AC15,x
    bcc M22_0C357
M22_0C351:
    lda $A620
    sta $A621
M22_0C357:
    rts
    tii $20E8,$A62E,$0004
    tma #$40
    pha
    lda $A627
    tam #$40
    lda $A625
    sta.b $E8
    lda $A626
    sta.b $E9
    cly
    jsr $A3A7
    tya
    clc
    adc $A625
    sta $A625
    bcc M22_0C382
    inc $A626
M22_0C382:
    pla
    tam #$40
    st0 #$00
    lda $A62C
    sta.w $0002
    lda $A62D
    sta.w $0003
    st0 #$02
    lda #$32
    ldy #$A6
    jsr $BF00
    jsr $A3AA
    tii $A62E,$20E8,$0004
    rts
    jmp $A425
    lda $A622
    asl
    asl
    asl
    tax
    lda $A62A
    sta $A6FA,x
    lda $A62B
    sta $A6FB,x
    lda $A628
    sta $A6FC,x
    lda $A629
    sta $A6FD,x
    ldy #$05
M22_0C3CB:
    lsr $A62D
    ror $A62C
    dey
    bne M22_0C3CB
    lda $A62C
    sta $A6FE,x
    lda $A62D
    sta $A6FF,x
    ldy $A620
    dey
    lda $AC7A,y
    ora #$80
    sta $A700,x
    rts
    jsr $A3F2
    bra M22_0C3F7
    clx
M22_0C3F3:
    dex
    bne M22_0C3F3
    rts
M22_0C3F7:
    lda #$0C
    jsr $A409
    lda #$0D
    jsr $A409
    tst #$FF,$987F
    beq M22_0C424
    lda #$0E
    st0 #$00
    st1 #$00
    sta.w $0003
    st0 #$02
    ldx #$72
    ldy #$A6
    lda $A61D
    bne M22_0C41F
    ldx #$82
    ldy #$A7
M22_0C41F:
    lda #$88
    jmp $BF2E
M22_0C424:
    rts
    lda $A622
    beq M22_0C455
    lda $A5EF
    beq M22_0C455
    clc
    lda $A628
    adc #$10
    sta $A628
    lda $A629
    adc #$00
    and #$03
    sta $A629
    lda $A5F0
    bne M22_0C48D
    lda $A510
    sta $A4F8
    lda $A511
    sta $A4F9
    bra M22_0C48D
M22_0C455:
    lda ($E8),y
    sta $A628
    iny
    lda ($E8),y
    sta $A629
    iny
    lda ($E8),y
    sta $A62A
    iny
    lda ($E8),y
    sta $A62B
    iny
    lda ($E8),y
    pha
    and #$80
    sta $A5F0
    pla
    and #$7F
    sta $A5EF
    iny
    lda $A5F0
    bne M22_0C48D
    lda ($E8),y
    sta $A4F8
    iny
    lda ($E8),y
    sta $A4F9
    iny
M22_0C48D:
    lda ($E8),y
    sta $A62C
    iny
    lda ($E8),y
    sta $A62D
    iny
    lda $A5F0
    beq M22_0C4BC
    tya
    clc
    adc.b $E8
    sta $A4AD
    lda.b $E9
    adc #$00
    sta $A4AE
    tii $FFFF,$A632,$0040
    tya
    clc
    adc #$40
    tay
    dec $A5EF
    rts
M22_0C4BC:
    lda ($E8),y
    sta $A4FE
    iny
    lda ($E8),y
    sta $A4FF
    iny
    lda ($E8),y
    sta $A504
    iny
    lda ($E8),y
    sta $A505
    iny
    lda ($E8),y
    sta $A50A
    iny
    lda ($E8),y
    sta $A50B
    iny
    lda ($E8),y
    sta $A510
    iny
    lda ($E8),y
    sta $A511
    iny
    phy
    tma #$40
    pha
    lda #$84
    tam #$40
    cly
    ldx #$04
    lda $FFFF,y
    sta $A5F1
    lda $FFFF,y
    sta $A5F2
    lda $FFFF,y
    sta $A5F3
    lda $FFFF,y
    sta $A5F4
    lda $FFFF,y
    sta $A5F5
    lda $A5F1
    lsr
    lsr
    lsr
    lsr
    sta $A5F8
    lda $A5F3
    lsr
    lsr
    lsr
    lsr
    sta $A5F7
    lda $A5F2
    and #$F0
    ora $A5F7
    sta $A5F7
    lda $A5F5
    lsr
    lsr
    lsr
    lsr
    sta $A5F6
    lda $A5F4
    and #$F0
    ora $A5F6
    sta $A5F6
    jsr $A5A4
    lda $A5F1
    and #$0F
    sta $A5F8
    lda $A5F2
    asl
    asl
    asl
    asl
    sta $A5F7
    lda $A5F3
    and #$0F
    ora $A5F7
    sta $A5F7
    lda $A5F4
    asl
    asl
    asl
    asl
    sta $A5F6
    lda $A5F5
    and #$0F
    ora $A5F6
    sta $A5F6
    jsr $A5A4
    iny
    cpy #$06
    bcs M22_0C589
    jmp $A4F7
M22_0C589:
    ldx #$00
M22_0C58B:
    lda $A5F9,x
    ora $A5FB,x
    ora $A5FD,x
    sta $A632,x
    inx
    cpx #$20
    bcc M22_0C58B
    pla
    tam #$40
    ply
    dec $A5EF
    rts
    lda $A5F6
    sta $A5FB,x
    lda $A5F7
    sta $A5FC,x
    lsr $A5F8
    ror $A5F7
    ror $A5F6
    lda $A5F6
    sta $A652,x
    ora $A5FB,x
    sta $A5FB,x
    lda $A5F7
    sta $A653,x
    ora $A5FC,x
    sta $A5FC,x
    lsr $A5F8
    ror $A5F7
    ror $A5F6
    lda $A5F6
    ora $A5FB,x
    sta $A5FB,x
    lda $A5F7
    ora $A5FC,x
    sta $A5FC,x
    inx
    inx
    rts

T22_LineCellsLeft: .db 0
T22_LineFlag: .db 0
T22_ColumnWorkspace: .dsb $A61D-$A5F1,0
T22_CueState: .dsb $A628-$A61D,0
T22_TileX: .dw 0
T22_TileY: .dw 0
T22_TilePattern: .dw 0
T22_PreviousPointers: .dsb 4,0
T22_TilePlanes: .dsb 64,0
T22_CaptionSat: .dsb 17*8,0
T22_QueuedSat: .dsb 17*8,0
T22_BlankSat: .dsb 17*8,0
    lda $5030
    beq M22_0C81C
    tma #$20
    pha
    lda #$86
    tam #$20
    jsr $A13C
    pla
    tam #$20
M22_0C81C:
    lda.b $33
    sta.w $0000
    rts
    bit #$20
    bne M22_0C82C
    rts
    nop
    nop
    nop
    nop
    nop
M22_0C82C:
    sta $5030
    inc $5031
    bne M22_0C837
    inc $5032
M22_0C837:
    jmp $C64D
    .db $00, $00, $00
    jsr $7AD8
    tma #$20
    pha
    lda #$86
    tam #$20
    jsr $ACDF
    pla
    tam #$20
    lda.b $1E
    rts
    dec.b $1F
    beq M22_0C85E
    lda $5C4C
    cmp #$20
    bne M22_0C85E
    jmp $5C94
M22_0C85E:
    tma #$20
    pha
    lda #$86
    tam #$20
    jsr $AD73
    pla
    tam #$20
    jmp ($7C4E)
    .db $00, $5C
    sec
    bra M22_0C874
    clc
M22_0C874:
    tma #$20
    pha
    lda #$86
    tam #$20
    jsr $AE4D
    pla
    tam #$20
    lda #$01
    rts
T22_BeforeShowTime:
    .db $00, $00, $00, $00
T22_ShowTimeLo:
    .db $4F, $00, $FF, $BA, $2F, $E7, $98, $B3, $28, $8C, $62, $42, $98, $13, $87, $C2
    .db $B3, $7A, $15, $94, $10, $06, $64, $E7, $49, $BD, $27, $96, $16, $07, $6E, $0D
    .db $A8, $55, $E9, $C6, $79, $07, $7C, $EC, $8D, $9E, $89, $44, $1D, $53, $D7, $DF
    .db $82, $ED, $B9, $6F, $25, $F2, $41, $C0, $4F, $17, $BF, $BC, $B4, $BD, $67, $50
    .db $F0, $71, $CE, $25, $62, $1C, $BA, $7F, $34, $29, $B3, $5A, $BC, $9E, $00, $B7
    .db $E6, $86, $21, $59, $CF, $72, $40, $B6, $BA, $2E, $AC, $C0, $98, $FB, $C8, $53
    .db $EA, $71, $28, $F4, $A8
T22_ShowTimeHi:
    .db $06, $07, $07, $08, $09, $09, $0A, $0B, $0C, $0C, $0D, $0E, $0E, $0F, $0F, $0F
    .db $10, $11, $12, $12, $13, $14, $15, $15, $16, $16, $17, $17, $18, $19, $1A, $1B
    .db $1B, $1C, $1C, $1D, $1E, $1F, $1F, $1F, $20, $21, $22, $23, $24, $25, $26, $27
    .db $28, $28, $29, $2A, $2B, $2B, $2C, $2C, $2D, $2E, $2E, $2F, $30, $31, $32, $33
    .db $33, $34, $34, $36, $37, $39, $39, $3B, $3C, $3D, $3D, $3E, $3F, $40, $42, $42
    .db $43, $44, $45, $48, $4B, $4C, $4D, $4D, $4F, $50, $50, $51, $52, $52, $53, $54
    .db $54, $55, $59, $59, $5A
T22_HideTimeLo:
    .db $BB, $AB, $90, $F7, $B9, $4B, $30, $0E, $71, $D4, $CA, $80, $FC, $67, $B6, $57
    .db $22, $C6, $70, $DE, $9F, $A0, $B1, $33, $B0, $04, $87, $0A, $9F, $63, $D8, $7B
    .db $E4, $92, $32, $2D, $B6, $45, $C4, $3B, $06, $23, $E5, $F8, $C0, $3D, $62, $58
    .db $DD, $4C, $5C, $AC, $BB, $2D, $A8, $36, $93, $57, $71, $52, $4F, $0C, $1C, $C1
    .db $36, $B4, $5F, $BB, $D5, $6A, $89, $C4, $9E, $7D, $00, $E7, $39, $45, $46, $0F
    .db $6A, $E7, $B1, $FE, $5B, $1E, $85, $BD, $18, $A2, $7C, $8D, $F9, $86, $32, $CA
    .db $5B, $2B, $86, $81, $25
T22_HideTimeHi:
    .db $06, $07, $08, $08, $09, $0A, $0B, $0C, $0C, $0C, $0D, $0E, $0E, $0F, $0F, $10
    .db $11, $11, $12, $12, $13, $14, $15, $16, $16, $17, $17, $18, $18, $19, $1A, $1B
    .db $1B, $1C, $1D, $1E, $1E, $1F, $1F, $20, $21, $22, $22, $23, $24, $26, $27, $28
    .db $28, $29, $2A, $2A, $2B, $2C, $2C, $2D, $2D, $2E, $2F, $30, $31, $32, $33, $33
    .db $34, $34, $35, $36, $37, $39, $3A, $3B, $3C, $3D, $3E, $3E, $40, $41, $42, $43
    .db $44, $44, $45, $48, $4C, $4D, $4D, $4E, $50, $50, $51, $52, $52, $53, $54, $54
    .db $55, $56, $59, $5A, $5B
; These split tables schedule CG preparation. SRT timing controls caption display separately.
T22_PrepareTimeLo: ; $AA1C, 101 cues
    .db $F6, $76, $41, $D7, $34, $C7, $54, $36, $93, $E3, $8D, $40, $85, $E7, $43, $72
    .db $33, $D1, $4D, $B2, $15, $D9, $F1, $59, $A7, $04, $59, $B1, $17, $D7, $F5, $75
    .db $F0, $7A, $F0, $A1, $2F, $A0, $FE, $57, $D8, $B2, $6D, $02, $AF, $A2, $DC, $AE
    .db $30, $86, $29, $B9, $4B, $EE, $2D, $91, $04, $A4, $25, $F4, $B5, $8D, $12, $CE
    .db $4F, $B6, $00, $00, $03, $62, $DA, $4B, $D6, $9D, $0A, $8D, $AA, $5C, $79, $0C
    .db $FD, $7B, $F6, $82, $3A, $B1, $56, $B3, $4F, $AB, $10, $EC, $98, $E7, $8B, $FA
    .db $72, $DD, $AA, $4D, $DD
T22_PrepareTimeHi: ; $AA81, 101 cues
    .db $04, $05, $06, $06, $07, $07, $08, $09, $09, $09, $0A, $0B, $0B, $0B, $0C, $0C
    .db $0D, $0D, $0E, $0E, $0F, $0F, $10, $11, $11, $12, $12, $12, $13, $13, $14, $15
    .db $15, $16, $16, $17, $18, $18, $18, $19, $19, $1A, $1B, $1C, $1C, $1D, $1E, $1F
    .db $20, $20, $21, $21, $22, $22, $23, $23, $24, $24, $25, $25, $26, $27, $28, $28
    .db $29, $29, $2A, $2B, $2C, $2D, $2D, $2F, $2F, $30, $31, $31, $32, $33, $34, $35
    .db $35, $36, $36, $39, $3C, $3C, $3D, $3D, $3F, $3F, $40, $40, $41, $41, $42, $42
    .db $43, $43, $46, $47, $47
; Index the 101 packet pointers, bank bytes and capacities together. Cue numbers in labels are one-based.
T22_CaptionPtrLo:
    .db $3C, $6B, $EA, $4B, $7A, $C7, $0A, $75, $90, $B5, $DA, $27, $6A, $99, $DC, $ED
    .db $58, $87, $00, $B6, $4D, $90, $DD, $16, $4F, $9C, $C1, $F0, $33, $80, $CD, $10
    .db $DB, $53, $78, $C5, $08, $41, $70, $A9, $BA, $E9, $5E, $A1, $EE, $4F, $DF, $36
    .db $79, $B2, $FF, $56, $85, $D2, $01, $30, $87, $CA, $EF, $75, $CC, $52, $77, $E2
    .db $61, $90, $A1, $F8, $63, $9C, $D5, $40, $5B, $B2, $E1, $1A, $67, $A0, $ED, $1C
    .db $41, $70, $9F, $D8, $39, $00, $7C, $6B, $90, $D3, $16, $A6, $11, $68, $C9, $16
    .db $63, $BA, $FD, $4A, $83
T22_CaptionPtrHi:
    .db $DB, $DB, $DB, $DC, $DC, $DC, $DD, $DD, $DD, $DD, $DD, $DE, $DE, $DE, $DE, $DE
    .db $DF, $DF, $CE, $DF, $CE, $CE, $CE, $CF, $CF, $CF, $CF, $CF, $D0, $D0, $D0, $D1
    .db $DF, $D1, $D1, $D1, $D2, $D2, $D2, $D2, $D2, $D2, $D3, $D3, $D3, $D4, $D4, $D5
    .db $D5, $D5, $D5, $D6, $D6, $D6, $D7, $D7, $D7, $D7, $D7, $D8, $D8, $D9, $D9, $D9
    .db $DA, $DA, $DA, $DA, $DB, $DB, $DB, $DC, $DC, $DC, $DC, $DD, $DD, $DD, $DD, $DE
    .db $DE, $DE, $DE, $DE, $DF, $D5, $DF, $D5, $D6, $D6, $D7, $D7, $D8, $D8, $D8, $D9
    .db $D9, $D9, $D9, $DA, $DA
T22_CaptionBank:
    .dsb 18, $84
    .db $87, $84, $87, $87, $87, $87, $87, $87, $87, $87, $87, $87, $87, $87, $84
    .dsb 52, $87
    .db $86, $87, $86, $86, $86, $86, $86, $86, $86, $86, $86, $86, $86, $86, $86, $86
; The builder reads slot budgets here before replacing them with the number of cells actually used.
T22_CaptionCapacity:
    .db $04, $0C, $09, $04, $07, $06, $0A, $02, $03, $03, $07, $06, $04, $06, $01, $0A
    .db $04, $04, $07, $03, $06, $07, $05, $05, $07, $03, $04, $06, $07, $07, $06, $06
    .db $02, $03, $07, $06, $05, $04, $05, $01, $04, $0B, $06, $07, $09, $0D, $08, $06
    .db $05, $07, $08, $04, $07, $04, $04, $08, $06, $03, $0C, $08, $0C, $03, $0A, $0C
    .db $04, $01, $08, $0A, $05, $05, $0A, $02, $08, $04, $05, $07, $05, $07, $04, $03
    .db $04, $04, $05, $09, $06, $0A, $06, $11, $06, $06, $0D, $0A, $08, $09, $07, $07
    .db $08, $06, $07, $05, $05, $0A
    .dsb 63, $08
    .dsb 16, $05
    .dsb 21, $08
    phy
    phx
    tst #$FF,$5030
    beq M22_0CCEC
    lda #$01
    sta $AE48
M22_0CCEC:
    stz $AE44
    stz $AE47
    lda.b $1E
    beq M22_0CD10
    cmp #$20
    beq M22_0CD04
    cmp #$30
    beq M22_0CD0A
    lda #$14
    ldy #$07
    bra M22_0CD19
M22_0CD04:
    lda #$15
    ldy #$12
    bra M22_0CD19
M22_0CD0A:
    lda #$20
    ldy #$03
    bra M22_0CD19
M22_0CD10:
    lda #$04
    sta $AE47
    lda #$20
    ldy #$0B
M22_0CD19:
    tax
    asl
    asl
    clc
    adc.b $1E
    adc #$44
    sta $AE45
    lda.b $1E
    clc
    adc #$44
    sta.b $1E
    lda $5C4A
    cmp #$C2
    bne M22_0CD37
    stx $5C4C
    bra M22_0CD44
M22_0CD37:
    stx $D07E
    txa
    sec
    sbc #$14
    bne M22_0CD41
    ina
M22_0CD41:
    sta $D0F0
M22_0CD44:
    stx $AE43
    lda #$20
    sec
    sbc $AE43
    sta $AE43
    lda $5C9F
    sta $AE46
    tya
    cmp $AE46
    bcc M22_0CD5F
    lda $AE46
M22_0CD5F:
    sta $5C9F
    lda $AE46
    sec
    sbc $5C9F
    sec
    sbc $AE47
    sta $AE46
    plx
    ply
    rts
    lda.b $1F
    beq M22_0CDAC
    lda $AE43
    beq M22_0CD9B
    cmp #$0B
    bne M22_0CD90
    tst #$FF,$AE4C
    beq M22_0CD90
    pha
    tya
    clc
    adc #$30
    tay
    pla
    sec
    sbc #$06
M22_0CD90:
    stz $AE43
    inc $AE44
    inc.b $1F
    jmp $AE25
M22_0CD9B:
    lda $AE44
    beq M22_0CDA6
    lda $AE45
    jsr $AE35
M22_0CDA6:
    lda #$94
    sta $7C4E
    rts
M22_0CDAC:
    lda $AE46
    beq M22_0CDEC
    tst #$FF,$AE47
    beq M22_0CDE5
    tst #$FF,$AE4C
    beq M22_0CDC7
    pha
    tya
    clc
    adc #$18
    tay
    pla
    sec
    sbc #$03
M22_0CDC7:
    pha
    lda $C4A2
    cmp #$F0
    bne M22_0CDDA
    tya
    clc
    adc #$10
    tay
    pla
    sec
    sbc #$02
    bra M22_0CDDB
M22_0CDDA:
    pla
M22_0CDDB:
    pha
    tya
    clc
    adc #$18
    tay
    pla
    sec
    sbc #$03
M22_0CDE5:
    stz $AE46
    inc.b $1F
    bra M22_0CE25
M22_0CDEC:
    lda $AE47
    beq M22_0CDFF
    stz $AE47
    inc.b $1F
    sta.b $1E
    lda #$F0
    jsr $AE35
    bra M22_0CE2F
M22_0CDFF:
    lda $AE49
    cmp #$03
    beq M22_0CE1F
    phx
    phy
    ldx $5C37
    lda $AE3E,x
    bit $AE49
    bne M22_0CE1D
    ora $AE49
    sta $AE49
    txa
    jsr $A409
M22_0CE1D:
    ply
    plx
M22_0CE1F:
    lda #$A2
    sta $7C4E
    rts
M22_0CE25:
    sta.b $1E
    st0 #$00
    st1 #$00
    st2 #$80
    st0 #$02
M22_0CE2F:
    lda #$4F
    sta $7C4E
    rts
    st0 #$00
    sta.w $0002
    lda $5C37
    sta.w $0003
    st0 #$02
    rts
M22_0CE43_transferState: .dsb 6,$00
; $5C37 values $0C and $0D select masks 1 and 2 via $AE3E,X. Stop when both bits are set.
M22_0CE49_completedMask: .db $00
M22_0CE4A_pageMasks: .db $01,$02
M22_0CE4C_transferFlag: .db $00
M22_0CE4D_checkCarry:
    bcs M22_0CE78
    lda $AE85
    beq M22_0CE63
    stz $AE85
    st0 #$05
    lda.b $F3
    ora #$40
    sta.w $0002
    jmp $51BB
M22_0CE63:
    jsr $51A7
    lda $A61D
    ora $A61E
    beq M22_0CE77
    inc $AE85
    st0 #$06
    st1 #$02
    st2 #$01
M22_0CE77:
    rts
M22_0CE78:
    tii $AE82,$519B,$0003
    jmp $6263
M22_0CE82_restore519B:
    jsr $7C53
M22_0CE85_pendingRestore:
    .db $00
    bne M22_0CE8B
    jmp $AEF9
M22_0CE8B:
    cmp #$04
    bne M22_0CE92
    jmp $AF45
M22_0CE92:
    tst #$FF,$987F
    beq M22_0CEF8
    cmp #$05
    bne M22_0CEA2
    lda #$04
    sta $987F
    rts
M22_0CEA2:
    cmp #$06
    bne M22_0CEA9
    jmp $AF6F
M22_0CEA9:
    cmp #$02
    bne M22_0CEB3
    lda #$03
    sta $987F
    rts
M22_0CEB3:
    tii $AF3F,$50BD,$0003
    tii $AF42,$5CAB,$0003
    tma #$40
    pha
    lda #$85
    tam #$40
    tii $AF3F,$C4E1,$0003
    tii $AF42,$D5F3,$0003
    tst #$04,$987F
    beq M22_0CEE3
    tii $AF3F,$C525,$0003
M22_0CEE3:
    stz $987F
    pla
    tam #$40
    st0 #$13
    st1 #$00
    lda $9880
    sta.w $0003
    lda.b $33
    sta.w $0000
M22_0CEF8:
    rts
    lda $A61D
    ora $A61E
    beq M22_0CEF8
    lda #$01
    sta $987F
    lda $5CAA
    sta $9880
    tii $AF33,$50BD,$0003
    tii $AF39,$5CAB,$0003
    tma #$40
    pha
    lda #$85
    tam #$40
    tii $AF36,$C4E1,$0003
    tii $AF39,$D5F3,$0003
    pla
    tam #$40
    rts
    jsr $980B
    jsr $983A
    jsr $9853
    jsr $986C
    sta.w $0002
    sta.w $0003
    jsr $AEF9
    tst #$FF,$987F
    beq M22_0CF7F
    lda #$0E
    jsr $A409
    inc $987F
    st0 #$13
    st1 #$00
    st2 #$0D
    tma #$40
    pha
    lda #$85
    tam #$40
    tii $AF3C,$C525,$0003
    pla
    tam #$40
    bra M22_0CF7A
    st0 #$05
    lda.b $F3
    and.b $24
    ora #$40
    sta.w $0002
M22_0CF7A:
    lda.b $33
    sta.w $0000
M22_0CF7F:
    rts
    st0 #$00
    st1 #$44
    st2 #$0E
    st0 #$02
    jsr $AF90
    nop
    nop
    nop
    nop
    rts
    phx
    ldx #$BC
M22_0CF93:
    st1 #$00
    st2 #$00
    dex
    bne M22_0CF93
    plx
    rts
    php
    sei
    phy
    jmp $91DC
    lda #$43
    sta $91B7
M22_0CFA7:
    lda $91B6
    clc
    adc #$01
    sta $91B4
    lda $91B7
    adc #$3E
    sta $91B5
    lda $AFF9,x
    cmp #$FF
    beq M22_0CFC7
    jsr $91B0
    jsr $91CA
    bra M22_0CFA7
M22_0CFC7:
    tii $82F8,$44F7,$0431
    nop
    nop
    nop
    nop
    nop
    tii $BED7,$4A10,$0027
    tii $AFF6,$59EB,$0003
    stz $2872
    lda #$10
    sta $2873
    lda #$AA
    sta.b $06
    lda #$57
    sta.b $07
    ply
    plp
    jmp $9221
; After the JSR installed at $59EB, apply records relative to $4300: skip count, write count, bytes.
; Decode partial instructions together with the operand or opcode bytes retained in RAM.
M22_0CFF6_aliasHook:
    jsr $4A1E
M22_0CFF9_aliasEdit01_RAM4306:
    .db $06, M22_0D000_aliasEdit02_RAM4315 - M22_0CFF9_aliasEdit01_RAM4306 - 2
    lda #$01
    sta $29A8
M22_0D000_aliasEdit02_RAM4315:
    .db $0A, M22_0D00B_aliasEdit03_RAM4320 - M22_0D000_aliasEdit02_RAM4315 - 2
    lda #$03
    sta $29AE
    lda #$FF
    .db $8D, <$29B0 ; STA, high byte retained at $431E
M22_0D00B_aliasEdit03_RAM4320:
    .db $02, M22_0D010_aliasEdit04_RAM4327 - M22_0D00B_aliasEdit03_RAM4320 - 2
    .db $01, $8D, <$29B1 ; immediate and STA prefix
M22_0D010_aliasEdit04_RAM4327:
    .db $04, M22_0D034_aliasEdit05_RAM434C - M22_0D010_aliasEdit04_RAM4327 - 2
    .dw $29A9 ; STA operand
    lda #$0E
    sta $29AA
    lda #$01
    sta $29B7
    .db $22 ; byte in the renderer cache copy at $4333
    .dw $78ED
    lda #$A8
    sta.b $96
    lda #$29
    sta.b $97
    jsr $620E
    lda #$B7
    sta.b $96
    lda #$29
    sta.b $97
M22_0D034_aliasEdit05_RAM434C:
    .db $03, M22_0D03A_aliasEdit06_RAM435A - M22_0D034_aliasEdit05_RAM434C - 2
    lda #$C0
    trb.b $F3
M22_0D03A_aliasEdit06_RAM435A:
    .db $0A, M22_0D03F_aliasEdit07_RAM435F - M22_0D03A_aliasEdit06_RAM435A - 2
    lda #$02
    .db $8D ; STA operand $2ACE retained at $435D
M22_0D03F_aliasEdit07_RAM435F:
    .db $02, M22_0D064_aliasEdit08_RAM43A3 - M22_0D03F_aliasEdit07_RAM435F - 2
    lda #$06
    sta $2ACF
    lda #$17
    sta $2AD0
    lda #$04
    sta $2AD1
    lda #$02
    sta $2AD2
    lda #$4F
    sta $2AD3
    lda #$7F
    sta $2AD4
    lda #$00
    sta $2AD5
M22_0D064_aliasEdit08_RAM43A3:
    .db $21, M22_0D06D_aliasEdit09_RAM43DF - M22_0D064_aliasEdit08_RAM43A3 - 2
    stz.b $D4
    stz.b $D5
    jsr $632F
M22_0D06D_aliasEdit09_RAM43DF:
    .db $35, M22_0D074_aliasEdit10_RAM43F2 - M22_0D06D_aliasEdit09_RAM43DF - 2
    lda #$01
    sta $29B7
M22_0D074_aliasEdit10_RAM43F2:
    .db $0E, M22_0D079_aliasEdit11_RAM43F9 - M22_0D074_aliasEdit10_RAM43F2 - 2
    .db $01, $8D, <$29A2 ; immediate and STA prefix
M22_0D079_aliasEdit11_RAM43F9:
    .db $04, M22_0D08F_aliasEdit12_RAM4438 - M22_0D079_aliasEdit11_RAM43F9 - 2
    .dw $299A ; STA operand
    lda #$1F
    sta $299B
    lda #$01
    sta $29A8
    jsr $77EF
    lda #$01
    sta $2066
M22_0D08F_aliasEdit12_RAM4438:
    .db $2B, M22_0D093_aliasEdit13_RAM4446 - M22_0D08F_aliasEdit12_RAM4438 - 2
    .dw $E084 ; JSR operand
M22_0D093_aliasEdit13_RAM4446:
    .db $0C, M22_0D098_aliasEdit14_RAM446C - M22_0D093_aliasEdit13_RAM4446 - 2
    sta $22D2
M22_0D098_aliasEdit14_RAM446C:
    .db $23, M22_0D09C_aliasEdit15_RAM4477 - M22_0D098_aliasEdit14_RAM446C - 2
    .dw $632F
M22_0D09C_aliasEdit15_RAM4477:
    .db $09, M22_0D0A0_aliasEdit16_RAM4482 - M22_0D09C_aliasEdit15_RAM4477 - 2
    .dw $620E
M22_0D0A0_aliasEdit16_RAM4482:
    .db $09, M22_0D0A4_aliasEdit17_RAM449E - M22_0D0A0_aliasEdit16_RAM4482 - 2
    .dw $620E
M22_0D0A4_aliasEdit17_RAM449E:
    .db $1A, M22_0D0AB_aliasEdit18_RAM44D2 - M22_0D0A4_aliasEdit17_RAM449E - 2
    .dw $632F
    lda $297A
M22_0D0AB_aliasEdit18_RAM44D2:
    .db $2F, M22_0D0AF_aliasEdit19_RAM44E9 - M22_0D0AB_aliasEdit18_RAM44D2 - 2
    .dw $632F
M22_0D0AF_aliasEdit19_RAM44E9:
    .db $15, M22_0D0B4_aliasEdit20_RAM44F3 - M22_0D0AF_aliasEdit19_RAM44E9 - 2
    lda $297A
M22_0D0B4_aliasEdit20_RAM44F3:
    .db $07, M22_0D0BA_aliasTerminator - M22_0D0B4_aliasEdit20_RAM44F3 - 2
    lda #$C0
    trb.b $F3
M22_0D0BA_aliasTerminator:
    ; Transfer the first four records directly. The remaining loop uses X = $3B and an eight-bit index.
    .assert M22_0D034_aliasEdit05_RAM434C - M22_0CFF9_aliasEdit01_RAM4306 == $3B
    .assert M22_0D0BA_aliasTerminator - M22_0CFF9_aliasEdit01_RAM4306 < $100
    .db $FF
; Replace CLI at $573A and $576A with NOP during $56FB. Restore both opcodes before PLP restores the flags.
M22_0D0BB_nativeBatWindow:
    php
    sei
    lda #$EA
    sta $573A
    sta $576A
    jsr $B209
    st2 #$00
    jsr $56FB
    lda #$58
    sta $573A
    sta $576A
    plp
    rts
M22_0D0D7_installLowerCut:
    php
    sei
    tma #$40
    pha
    lda #$85
    tam #$40
    tii $B0F5,$C4DB,$0003
    tii $B0F8,$D3CA,$0010
    pla
    tam #$40
    plp
    jmp $8880
M22_0D0F5_lowerCutJump:
    jmp $D3CC
M22_0D0F8_lowerCutImage:
    bra M22_0D108
    and #$3F
    ora #$04
    tii $C63C,$C4DB,$0004
    jmp $C4DF
M22_0D108:
    tii $BE3E,$3E90,$0066
    jsr $BD76
    nop
    nop
    nop
    nop
    stz $BE3D
    inc $BE3D
    stz $3EF6
    lda #$01
    sta $3EF7
    sta $BDE4
    sta $BDE0
    php
    sei
    tii $B14C,$519E,$0005
    tma #$40
    pha
    lda #$85
    tam #$40
    tii $B151,$CC51,$0003
    pla
    tam #$40
    plp
    jsr $B17D
    inc $3EF7
    rts
    jsr $3ECC
    nop
    nop
    jmp $3F57
    jsr $A100
    lda $BDE6
    beq M22_0D16F
    lda $BD81
    sec
    sbc $3EF6
    clc
    adc $5031
    sta $BD81
    lda #$10
    sta $BE3D
M22_0D16F:
    stz $3EF7
    rts
    jsr $B2A8
    stz $BDE0
    stz $3EF4
    rts
    lda #$80
    sta $3EF4
    jsr $B308
    bcc M22_0D1A3
    ldx $3EF7
    beq M22_0D191
    lda $3EF6
    bra M22_0D194
M22_0D191:
    lda $5031
M22_0D194:
    sta $BD81
    lda #$01
    sta $BD80
    inc $BDE6
    sta $3EF4
    rts
M22_0D1A3:
    stz $3EF4
    rts
    lda $BDE0
    bne M22_0D1AD
    rts
M22_0D1AD:
    lda $BD80
    bne M22_0D1C1
    lda $BDE9
    beq M22_0D1C1
    lda $5031
    dea
    sta $BD81
    inc $BD80
M22_0D1C1:
    lda $BDE6
    beq M22_0D226
    cmp #$02
    bne M22_0D1CF
    jsr $B2B7
    bcc M22_0D220
M22_0D1CF:
    stz $BDE6
    lda #$00
    ldx $BD80
    beq M22_0D1E0
    lda $5031
    sec
    sbc $BD81
M22_0D1E0:
    tay
    and #$1F
    tax
    tya
    lsr
    lsr
    lsr
    lsr
    lsr
    tay
    lda $BD84,x
    clc
    adc $BDC4,y
    sta $B68F
    lda $BDA4,x
    adc $BDCC,y
    sta $BDDC
    lda $BDD4,y
    adc #$00
    sta $BDDD
    jmp $B65E
M22_0D209_installBeforeNativePace:
    tma #$40
    pha
    lda #$87
    tam #$40
    jmp $CDA0
    pla
    tam #$40
    jmp $BF43
    lda #$01
    sta $BD82
    bra M22_0D241
M22_0D220:
    stz $BDE6
    stz $BDE4
M22_0D226:
    lda $BD82
    beq M22_0D241
    lda $BD83
    clc
    adc #$41
    sta $BD83
    lda $3EF0
    adc #$01
    sta $3EF0
    bcc M22_0D241
    inc $3EF1
M22_0D241:
    jsr $BBD4
    lda $3EF0
    clc
    adc #$02
    sta $3EF2
    lda $3EF1
    adc #$00
    sta $3EF3
    rts
    lda $BDE4
    bmi M22_0D2A0
    lda $3EF5
    bne M22_0D2A0
    lda $22A4
    bne M22_0D2A0
    lda $1800
    bmi M22_0D2A1
    stz $BD80
    lda $1802
    and #$1F
    sta $BDE7
    sta $1802
    lda #$81
    sta $1801
    sta $1800
    stz $BDE9
    stz $BDEA
    stz $BDEB
    lda #$FF
    sta $BDEC
    lda #$40
    sta $BDE8
    lda #$30
    sta $BDE5
    inc $3EF5
    lda #$18
    jmp $B2A7
M22_0D2A0:
    rts
M22_0D2A1:
    lda #$FF
    sta $BDE4
    rts
    rts
    lda $3EF5
    beq M22_0D2B6
    lda $BDE7
    sta $1802
    stz $3EF5
M22_0D2B6:
    rts
    lda $BDF7
    bne M22_0D306
    lda $BDF9
    cmp #$22
    bne M22_0D306
    lda $BDFD
    jsr $B364
    cmp #$4B
    bcs M22_0D306
    sta $BDE1
    lda $BDFC
    jsr $B364
    cmp #$3C
    bcs M22_0D306
    tay
    lda $BDFB
    cmp #$06
    bcs M22_0D306
    tax
    lda $B372,y
    clc
    adc $BDE1
    sta $BDE1
    lda $B3AE,y
    adc #$00
    tay
    lda $BDE1
    clc
    adc $BFF1,x
    sta $BDDE
    tya
    adc $BFF7,x
    sta $BDDF
    sec
    rts
M22_0D306:
    clc
    rts
    lda $22A4
    bne M22_0D306
    lda $1802
    pha
    lda $229B
    pha
    tii $20F8,$BE01,$0008
    ldx #$33
M22_0D31E:
    lda $224C,x
    sta $BE09,x
    dex
    bpl M22_0D31E
    lda #$F7
    sta.b $FA
    lda #$BD
    sta.b $FB
    jsr $E01E
    pha
    ldx #$33
M22_0D335:
    lda $BE09,x
    sta $224C,x
    dex
    bpl M22_0D335
    tii $BE01,$20F8,$0008
    pla
    tax
    pla
    sta $229B
    pla
    and #$1F
    sta $1802
    cpx #$00
    bne M22_0D306
    jsr $B2B7
    bcc M22_0D306
    lda $BDE4
    nop
    lda #$01
    sta $BDE4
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
    adc $BFE1,x
    rts
T22_SecondsToSectors:
    SectorLookup 60, 75
    lda $3EF5
    bne M22_0D3F6
    ldx #$0F
M22_0D3F1:
    dex
    bne M22_0D3F1
    nop
    rts
M22_0D3F6:
    lda $1800
    and #$F8
    tax
    lda $BDEB
    beq M22_0D41D
    txa
    and #$40
    beq M22_0D40D
    ldx #$0B
M22_0D408:
    dex
    bne M22_0D408
    nop
    rts
M22_0D40D:
    lda #$80
    trb $1802
    stz $BDEB
    ldx #$08
M22_0D417:
    dex
    bne M22_0D417
    nop
    nop
    rts
M22_0D41D:
    txa
    bmi M22_0D481
    lda $BDEA
    bne M22_0D42F
    lda $BDE2
    ldx #$09
M22_0D42A:
    dex
    bne M22_0D42A
    nop
    rts
M22_0D42F:
    lda $BDE9
    cmp #$0A
    bne M22_0D448
    lda $BDEC
    bne M22_0D457
    lda #$02
    sta $BDE6
    ldx #$01
M22_0D442:
    dex
    bne M22_0D442
    nop
    bra M22_0D472
M22_0D448:
    stz $BDE4
    lda $BDE2
    ldx #$01
M22_0D450:
    dex
    bne M22_0D450
    nop
    nop
    bra M22_0D472
M22_0D457:
    stz $BDE4
    ldx #$01
M22_0D45C:
    dex
    bne M22_0D45C
    nop
    bra M22_0D472
M22_0D462:
    stz $BDE4
    ldx #$02
M22_0D467:
    dex
    bne M22_0D467
    bra M22_0D472
M22_0D46C:
    stz $BDE4
    lda $BDE2
M22_0D472:
    lda $BDE7
    sta $1802
    stz $3EF5
    lda $BDE2
    nop
    nop
    rts
M22_0D481:
    and #$40
    bne M22_0D48C
    ldx #$0A
M22_0D487:
    dex
    bne M22_0D487
    nop
    rts
M22_0D48C:
    cpx #$D0
    bne M22_0D4AF
    ldx $BDEA
    cpx #$0A
    bcs M22_0D462
    lda $BDED,x
    sta $1801
    inc $BDEA
    lda #$80
    tsb $1802
    inc $BDEB
    ldx #$02
M22_0D4AA:
    dex
    bne M22_0D4AA
    nop
    rts
M22_0D4AF:
    lda $1801
    cpx #$C8
    bne M22_0D4D2
    ldx $BDE9
    cpx #$0A
    bcs M22_0D46C
    sta $BDF7,x
    inc $BDE9
    lda #$80
    tsb $1802
    inc $BDEB
    ldx #$01
M22_0D4CD:
    dex
    bne M22_0D4CD
    nop
    rts
M22_0D4D2:
    cpx #$D8
    bne M22_0D4E7
    sta $BDEC
    lda #$80
    tsb $1802
    inc $BDEB
    ldx #$03
M22_0D4E3:
    dex
    bne M22_0D4E3
    rts
M22_0D4E7:
    lda #$80
    tsb $1802
    inc $BDEB
    lda $BDE2
    ldx #$02
M22_0D4F4:
    dex
    bne M22_0D4F4
    nop
    nop
    rts
    ; Pad up to the packet at module offset $D500.
    .db $00, $00, $00, $00, $00, $00
T22_Cue86_Packet:
    .dw 107 ; template bytes, replaced by SAT X
    .dw $7D80, $7DC0, $7E00, $7E40, $7E80, $7EC0, $7F00, $7F40, $7F80, $7FC0
    .dsb 85,0
T22_Cue88_Packet:
    .dw 184 ; template bytes, replaced by SAT X
    .dw $2D80, $2DC0, $2E00, $2E40, $40C0, $41C0, $42C0, $43C0, $7DC0, $7E00, $7E40, $7E80, $7EC0, $7F00, $7F40, $7F80, $7FC0
    .dsb 148,0
    .db $00, $DE, $00, $DE, $00, $DE, $00, $DE, $00, $00, $00, $00, $00, $00, $00, $00
    .db $00, $80, $00, $80, $00, $80, $00, $80, $00, $80, $00, $80, $00, $80, $00, $80
    .db $00, $00, $00, $0C, $00, $8C, $00, $00, $00, $00, $00, $00, $80, $64
; Copy the prepared 17-entry SAT only when A matches the cue at $A620.
M22_0D651_copyPreparedCaption:
    cmp $A620
    bne M22_0D65D
    tii $A6FA,$A672,$0088
M22_0D65D:
    rts
; Add the words at $BDDE and $BDDC. Once $BD82 is set, reject positions below $3EF1:$3EF0.
M22_0D65E_acceptForwardCaptionPosition:
    lda $BDDE
    clc
    adc $BDDC
    tax
    lda $BDDF
    adc $BDDD
    ldy $BD82
    beq M22_0D67D
    cmp $3EF1
    bcc M22_0D68C
    bne M22_0D67D
    cpx $3EF0
    bcc M22_0D68C
M22_0D67D:
    stx $3EF0
    sta $3EF1
    lda $B68F
    sta $BD83
    jmp $B219
M22_0D68C:
    jmp $B226
    ; Last byte before the next caption packet.
    .db $00
T22_Cue89_Packet:
    .dw 67 ; template bytes, replaced by SAT X
    .dw $7C40, $7C80, $7CC0, $7D00, $7D40, $7D80
    .dsb 53,0
T22_Cue90_Packet:
    .dw 67 ; template bytes, replaced by SAT X
    .dw $7E80, $7EC0, $7F00, $7F40, $7F80, $7FC0
    .dsb 53,0
T22_Cue91_Packet:
    .dw 144 ; template bytes, replaced by SAT X
    .dw $7B40, $7B80, $7BC0, $7C00, $7C40, $7C80, $7CC0, $7D00, $7D40, $7D80, $7DC0, $7E00, $7E40
    .dsb 116,0
T22_Cue92_Packet:
    .dw 107 ; template bytes, replaced by SAT X
    .dw $7A40, $7A80, $7AC0, $7B00, $7E80, $7EC0, $7F00, $7F40, $7F80, $7FC0
    .dsb 85,0
T22_Cue93_Packet:
    .dw 87 ; template bytes, replaced by SAT X
    .dw $7C80, $7CC0, $7D00, $7D40, $7D80, $7DC0, $7E00, $7E40
    .dsb 69,0
T22_Cue94_Packet:
    .dw 97 ; template bytes, replaced by SAT X
    .dw $7BC0, $7C00, $7C40, $7E80, $7EC0, $7F00, $7F40, $7F80, $7FC0
    .dsb 77,0
T22_Cue95_Packet:
    .dw 77 ; template bytes, replaced by SAT X
    .dw $7CC0, $7D00, $7D40, $7D80, $7DC0, $7E00, $7E40
    .dsb 61,0
T22_Cue96_Packet:
    .dw 77 ; template bytes, replaced by SAT X
    .dw $7C80, $7E80, $7EC0, $7F00, $7F40, $7F80, $7FC0
    .dsb 61,0
T22_Cue97_Packet:
    .dw 87 ; template bytes, replaced by SAT X
    .dw $7C40, $7CC0, $7D00, $7D40, $7D80, $7DC0, $7E00, $7E40
    .dsb 69,0
T22_Cue98_Packet:
    .dw 67 ; template bytes, replaced by SAT X
    .dw $7480, $74C0, $7500, $7540, $7580, $75C0
    .dsb 53,0
T22_Cue99_Packet:
    .dw 77 ; template bytes, replaced by SAT X
    .dw $7E40, $7E80, $7EC0, $7F00, $7F40, $7F80, $7FC0
    .dsb 61,0
T22_Cue100_Packet:
    .dw 57 ; template bytes, replaced by SAT X
    .dw $7D00, $7D40, $7D80, $7DC0, $7E00
    .dsb 45,0
T22_Cue101_Packet:
    .dw 57 ; template bytes, replaced by SAT X
    .dw $7EC0, $7F00, $7F40, $7F80, $7FC0
    .dsb 45,0
    .db $CB, $40, $7E, $E4, $D8, $E8, $DA, $66, $CF, $88, $D1, $80, $7E, $9E, $D3, $6A
    .db $CE, $8C, $CB, $EE, $DA, $C0, $7E, $F4, $DA, $FA, $DA, $00, $DB, $52, $D7, $00
    .db $7F, $58, $D7, $8C, $CB, $8C, $CB, $18, $D5, $40, $7F, $1E, $D5, $24, $D5, $8C
    .db $CB, $C4, $D1, $80, $7F, $CA, $D1, $D0, $D1, $28, $D4, $08, $CD, $C0, $7F, $8C
    .db $CB, $8C, $CB, $8C, $CB, $8C, $CB, $7D, $00, $08, $01, $05, $8C, $CB, $00, $7D
    .db $26, $D0, $2C, $D0, $32, $D0, $8C, $CB, $40, $7D, $96, $CC, $06, $DB, $54, $D5
    .db $0C, $DB, $80, $7D, $54, $CC, $54, $CC, $12, $DB, $52, $D7, $C0, $7D, $52, $CE
    .db $20, $D0, $20, $D0, $20, $D0, $00, $7E, $8C, $CB, $8C, $CB, $8C, $CB, $8C, $CB
    .db $7D, $00, $08, $01, $05, $8C, $CB, $C0, $7E, $3C, $CC, $64, $CE, $6A, $CE, $8C
    .db $CB, $00, $7F, $18, $DB, $1E, $DB, $24, $DB, $2A, $DB, $40, $7F, $1C, $DA, $22
    .db $DA, $28, $DA, $1E, $D8, $80, $7F, $78, $D2, $BA, $CC, $FA, $D1, $8C, $CB, $C0
    .db $7F, $8C, $CB, $8C, $CB, $8C, $CB, $8C, $CB, $00, $00, $00, $00, $00, $00, $00
    .db $00, $00, $00, $00
    cpx #$54
    bcc M22_0DBAE
    lda $A888,x
    sec
    sbc $3EF2
    tay
    lda $A8ED,x
    sbc $3EF3
    bcc M22_0DBAB
    bne M22_0DBA8
    cpy #$20
    bcs M22_0DBA8
    lda $BBB4,y
    clc
    adc $A622
    cmp $AC15,x
    bcc M22_0DBAB
    beq M22_0DBAB
M22_0DBA8:
    jmp $A357
M22_0DBAB:
    jmp $A341
M22_0DBAE:
    lda $BC80,x
    jmp $A326
    .db $00, $00, $00, $01, $02, $03, $03, $04, $05, $06, $07, $07, $08, $09, $0A, $0B
    .db $0B, $0C, $0D, $0E, $0F, $0F, $10, $11, $12, $13, $13, $14, $15, $16, $17, $17
    lda $3EF5
    bne M22_0DC01
    lda $BE3D
    beq M22_0DBE3
    dec $BE3D
    bne M22_0DC1F
M22_0DBE3:
    lda $22A4
    bne M22_0DC1F
    lda $1800
    bmi M22_0DC1F
    lda #$01
    sta $BDE4
    lda #$10
    ldx $BD82
    bne M22_0DBFB
    lda #$01
M22_0DBFB:
    sta $BE3D
    jmp $B256
M22_0DC01:
    lda $BDE5
    beq M22_0DC0A
    dec $BDE5
    rts
M22_0DC0A:
    lda $BDEA
    bne M22_0DC1F
    lda $1800
    bmi M22_0DC1F
    jsr $B2A8
    stz $BDE4
    lda #$01
    sta $BE3D
M22_0DC1F:
    rts
    lda $5031
    sec
    sbc $3EF4
    cmp #$0C
    bcc M22_0DC3E
    lda $5031
    cmp $BDE3
    beq M22_0DC3E
    sta $BDE3
    php
    sei
    phx
    jsr $B3EA
    plx
    plp
M22_0DC3E:
    rts
    .db $00
    jsr $D305
    phx
    ldx #$0B
M22_0DC46:
    dex
    bne M22_0DC46
    plx
    rts
    stz $0403
    stz $0402
    lda $0404
    cmp $D694
    bne M22_0DC6B
    lda $0405
    eor $D695
    lsr
    bcs M22_0DC6B
    lda #$01
    sta $0402
    lda $D695
    rts
M22_0DC6B:
    stz $0402
    lda $D694
    sta $0404
    lda $D695
    sta $0405
    rts

    .dsb 5, 0
T22_PrepareDeadlineLo:
    .db $08, $94, $5F, $F5, $52, $E5, $72, $54, $B1, $01, $AB, $5E, $A3, $05, $61, $90
    .db $51, $EF, $6B, $D0, $33, $F7, $0F, $77, $C5, $22, $77, $CF, $35, $F5, $13, $93
    .db $0E, $98, $0E, $BF, $4D, $BE, $1C, $75, $F6, $D0, $8B, $20, $CD, $C4, $FA, $CC
    .db $4E, $A4, $47, $D7, $69, $0C, $4B, $B1, $22, $C2, $49, $12, $D8, $AB, $33, $EC
    .db $6D, $D4, $1E, $2F, $2C, $8C, $0A, $73, $04, $C8, $35, $BB, $D5, $89, $A4, $36
    .db $27, $A7, $21, $B3, $75, $F7, $9C, $F9, $95, $F1, $56, $32, $DE, $2D, $D1, $40
    .db $B8, $23, $F0, $93, $23
T22_PrepareDeadlineHi:
    .db $05, $05, $06, $06, $07, $07, $08, $09, $09, $0A, $0A, $0B, $0B, $0C, $0C, $0C
    .db $0D, $0D, $0E, $0E, $0F, $0F, $11, $11, $11, $12, $12, $12, $13, $13, $15, $15
    .db $16, $16, $17, $17, $18, $18, $19, $19, $19, $1A, $1B, $1C, $1C, $1D, $1E, $1F
    .db $20, $20, $21, $21, $22, $23, $23, $23, $24, $24, $25, $26, $26, $27, $28, $28
    .db $29, $29, $2A, $2B, $2C, $2D, $2E, $2F, $30, $30, $31, $31, $32, $33, $34, $35
    .db $36, $36, $37, $39, $3C, $3C, $3D, $3D, $3F, $3F, $40, $41, $41, $42, $42, $43
    .db $43, $44, $46, $47, $48
    .dsb 6,0
    lda $A620
    cmp #$55
    bne M22_0DD6E
    lda $A622
    cmp #$04
    bcc M22_0DD6E
    lda $5032
    cmp #$3C
    bcc M22_0DD75
    bne M22_0DD6E
    lda $5031
    cmp #$56
    bcc M22_0DD75
M22_0DD6E:
    phx
    jsr $A358
    jmp $A345
M22_0DD75:
    rts
    tii $BDF7,$3FB0,$0044
    jmp $A0F8
phaseStamped: .db 0
phaseField: .db 0
clockValid: .db 0
positionFraction: .db 0
elapsedFraction:
 .REPT 32 INDEX age
 .db <(age*321+128)
 .ENDR
elapsedSectors:
 .REPT 32 INDEX age
 .db >(age*321+128)
 .ENDR
elapsedGroupFraction:
 .REPT 8 INDEX group
 .db group*32
 .ENDR
elapsedGroupLow:
 .REPT 8 INDEX group
 .db <(group*40)
 .ENDR
elapsedGroupHigh:
 .REPT 8 INDEX group
 .db >(group*40)
 .ENDR
ageLow: .db 0
ageHigh: .db 0
sampledPosition: .dw 0
pollWait: .db 1
cdFrames: .db 0
workerBudget: .db 0
    .dsb 10,0
T22_SubQCommand: .db $DD,10,0,0,0,0,0,0,0,0
M22_0DDF7_afterNarrowWindow:
    jsr $97E3
    lda #$13
    rts
M22_0DDFD_restoreNarrowLayers:
    lda #$C0
    tsb.b $F3
    jmp $97E3
M22_0DE04_beginBiosWindow:
    jsr $94AF
    php
    pha
    lda $987F
    cmp #$02
    bne M22_0DE13_returnBiosWindow
    dec $987F
M22_0DE13_returnBiosWindow:
    pla
    plp
    rts
; Finish the BIOS copy through $5477 before handing control to $94CA.
M22_0DE16_publishAfterBiosCopy:
    jsr $5477
    jmp $94CA
M22_0DE1C_restoreBiosWindow:
    jsr $94BA
    jmp $97F0
M22_0DE22_reserveNarrowCaptionPage:
    php
    sei
    pha
    tma #$20
    pha
    lda #$86
    tam #$20
    inc $A61E
    jsr $97D6
    dec $A61E
    pla
    tam #$20
    pla
    plp
    rts
    .db $00, $00, $01
    jsr $B1A7
    jmp $A26E
    lda $297A
    bmi M22_0DE5E
    lda $3EF5
    beq M22_0DE5B
    tma #$20
    pha
    lda #$86
    tam #$20
    jsr $BC20
    pla
    tam #$20
M22_0DE5B:
    lda $297A
M22_0DE5E:
    rts
    lda $297A
    bmi M22_0DE5E
    lda $3EF5
    beq M22_0DE5B
    phx
    tma #$20
    pha
    lda #$86
    tam #$20
    jsr $BF5C
    pla
    tam #$20
    plx
    bra M22_0DE5B
    bbr5 $01,M22_0DE80
    inc $3EF6
M22_0DE80:
    lda.b $33
    sta.w $0000
    rts
    php
    sei
    tma #$20
    pha
    lda #$86
    tam #$20
    jsr $B173
    pla
    tam #$20
    plp
    rts
; Wait for the VDC status condition before entering the native transfer.
M22_0DE97_nativeBatWaitRaster:
    tst #$24,$0000.w
    beq M22_0DE97_nativeBatWaitRaster
    st1 #$C8
    st0 #$06
    st1 #$F7
    rts
    jsr $3ED8
    lda #$0C
    jmp $E02D
    tma #$40
    pha
    lda #$85
    tam #$40
M22_0DEB3:
    lda $C69D
    cmp #$01
    beq M22_0DEB3
    pla
    tam #$40
    jmp $55EF
    bbr7 $F3,M22_0DED5
    lda $C69D
    cmp #$01
    bne M22_0DED1
    bbr6 $F3,M22_0DED1
    pla
    ora #$C0
    rts
M22_0DED1:
    pla
    ora #$80
    rts
M22_0DED5:
    pla
    rts
M22_0DED7_aliasRamImage:
    php
    sei
    tii $4A34,$59EB,$0003
    stz $204B
    plp
    rts
    lda.b $3C
    cmp #$01
    bne M22_0DEF7
    lda.b $3D
    cmp #$81
    bne M22_0DEF7
    stz.b $3C
    lda #$43
    sta.b $3D
M22_0DEF7:
    clc
    lda.b $40
    rts
    clc
    lda.b $40
    .db $00, $00
M22_0DF00_sharedSubtitleTile:
    EmitSharedSubtitleOutput
M22_0DF43_nativeBatPace:
    st0 #$06
    st1 #$2B
    st2 #$01
    st0 #$05
M22_0DF4B:
    st1 #$CC
    jmp $BE97
    lda.b $96
    cmp #$A8
    bne M22_0DF59
    jmp $B108
M22_0DF59:
    jmp $B154
    lda $5031
    cmp $BDE3
    beq M22_0DF6D
    sta $BDE3
    jsr $B3EA
    jsr $B3EA
M22_0DF6D:
    rts
    .dsb 2,$FF
M22_0DF70:
    phx
    tsx
    lda $2103,x
    cmp #$A3
    bne M22_0DFA5
    plx
    phx
    ldx #$16
M22_0DF7D:
    dex
    bne M22_0DF7D
    bit.b $F3
    plx
    sei
    st0 #$00
    st1 #$00
    st2 #$00
    st0 #$02
    tia $BFB9,$0002,$0028
    lda #$14
    sta.b $D0
    lda #$EC
    sta.b $D4
    dec.b $D5
    jsr $57F5
    stz.b $D0
    jmp $6407
M22_0DFA5:
    plx
    jsr $A074
    phx
    ldx #$0E
M22_0DFAC:
    dex
    bne M22_0DFAC
    plx
    stz.b $04
    lda #$C0
    sta.b $05
    jmp $6407

T22_Blank20: .dsw 20,$00FF
T22_BcdTens:
    BcdTens
T22_Minutes:
    SectorLookup 6,4500
.ends

.bank 66 slot 0
.org $0DA0
.section "M22_00EDA0_1258" force
M22_0EDA0_installLowerEdge:
    tma #$10
    pha
    lda #$85
    tam #$10
    tii $CDC9,$8533,$0003
    tii $CDCC,$50BD,$0003
    tii $CDCF,$3F29,$000D
    tii $CDDC,$3DC0,$0024
    pla
    tam #$10
    jmp $B213
M22_0EDC9_rasterHook:
    jmp $3DC0
M22_0EDCC_controlHook:
    jsr $3F29
M22_0EDCF_armTemplate:
    st0 #$08
    st1 #$35
    st0 #$06
    st1 #$FF
    st0 #$05
    st1 #$CC
    rts
M22_0EDDC_maskTemplate:
    st0 #$06
    st1 #$F7
    st0 #$05
    st1 #$48
    tii $3DDE,$C533,$0003
    tii $3DE1,$50BD,$0003
    lda #$04
    trb $C69C
    jmp $C5B7
    lda $C69D
    sta.w $0002
T22_Cue19_Packet:
    .dw 77 ; template bytes, replaced by SAT X
    .dw $7300, $7C00, $7C40, $7C80, $7CC0, $7D00, $7E40
    .dsb 61,0
T22_Cue21_Packet:
    .dw 67 ; template bytes, replaced by SAT X
    .dw $7C40, $7C80, $7CC0, $7D00, $7D40, $7E40
    .dsb 53,0
T22_Cue22_Packet:
    .dw 77 ; template bytes, replaced by SAT X
    .dw $5C40, $5D00, $5D40, $5E00, $5E40, $5F00, $5F40
    .dsb 61,0
T22_Cue23_Packet:
    .dw 57 ; template bytes, replaced by SAT X
    .dw $7EC0, $7F00, $7F40, $7F80, $7FC0
    .dsb 45,0
T22_Cue24_Packet:
    .dw 57 ; template bytes, replaced by SAT X
    .dw $7D80, $7DC0, $7E00, $7E40, $7E80
    .dsb 45,0
T22_Cue25_Packet:
    .dw 77 ; template bytes, replaced by SAT X
    .dw $7D00, $7D40, $7EC0, $7F00, $7F40, $7F80, $7FC0
    .dsb 61,0
T22_Cue26_Packet:
    .dw 37 ; template bytes, replaced by SAT X
    .dw $7E00, $7E40, $7E80
    .dsb 29,0
T22_Cue27_Packet:
    .dw 47 ; template bytes, replaced by SAT X
    .dw $7F00, $7F40, $7F80, $7FC0
    .dsb 37,0
T22_Cue28_Packet:
    .dw 67 ; template bytes, replaced by SAT X
    .dw $7D80, $7DC0, $7E00, $7E40, $7E80, $7EC0
    .dsb 53,0
T22_Cue29_Packet:
    .dw 77 ; template bytes, replaced by SAT X
    .dw $5C40, $5D00, $5D40, $5E00, $5E40, $5F00, $5F40
    .dsb 61,0
T22_Cue30_Packet:
    .dw 77 ; template bytes, replaced by SAT X
    .dw $5A40, $5B00, $5B40, $5C00, $7040, $7140, $7240
    .dsb 61,0
T22_Cue31_Packet:
    .dw 67 ; template bytes, replaced by SAT X
    .dw $5D00, $5D40, $5E00, $5E40, $5F00, $5F40
    .dsb 53,0
T22_Cue32_Packet:
    .dw 67 ; template bytes, replaced by SAT X
    .dw $2E00, $2E40, $2E80, $2EC0, $2F00, $2F40
    .dsb 53,0
T22_Cue34_Packet:
    .dw 37 ; template bytes, replaced by SAT X
    .dw $5F00, $5F40, $7040
    .dsb 29,0
T22_Cue35_Packet:
    .dw 77 ; template bytes, replaced by SAT X
    .dw $5C40, $5D00, $5D40, $5E00, $5E40, $7140, $7240
    .dsb 61,0
T22_Cue36_Packet:
    .dw 67 ; template bytes, replaced by SAT X
    .dw $5B00, $5B40, $5C00, $5F00, $5F40, $7040
    .dsb 53,0
T22_Cue37_Packet:
    .dw 57 ; template bytes, replaced by SAT X
    .dw $5D40, $5E00, $5E40, $7140, $7240
    .dsb 45,0
T22_Cue38_Packet:
    .dw 47 ; template bytes, replaced by SAT X
    .dw $5F40, $7040, $7100, $7200
    .dsb 37,0
T22_Cue39_Packet:
    .dw 57 ; template bytes, replaced by SAT X
    .dw $5E00, $5E40, $5F00, $7140, $7240
    .dsb 45,0
T22_Cue40_Packet:
    .dw 17 ; template bytes, replaced by SAT X
    .dw $5F40
    .dsb 13,0
T22_Cue41_Packet:
    .dw 47 ; template bytes, replaced by SAT X
    .dw $7F00, $7F40, $7F80, $7FC0
    .dsb 37,0
T22_Cue42_Packet:
    .dw 117 ; template bytes, replaced by SAT X
    .dw $7C40, $7C80, $7CC0, $7D00, $7D40, $7D80, $7DC0, $7E00, $7E40, $7E80, $7EC0
    .dsb 93,0
T22_Cue43_Packet:
    .dw 67 ; template bytes, replaced by SAT X
    .dw $7BC0, $7C00, $7F00, $7F40, $7F80, $7FC0
    .dsb 53,0
T22_Cue44_Packet:
    .dw 77 ; template bytes, replaced by SAT X
    .dw $7D40, $7D80, $7DC0, $7E00, $7E40, $7E80, $7EC0
    .dsb 61,0
T22_Cue45_Packet:
    .dw 97 ; template bytes, replaced by SAT X
    .dw $7C00, $7C40, $7C80, $7CC0, $7D00, $7F00, $7F40, $7F80, $7FC0
    .dsb 77,0
T22_Cue46_Packet:
    .dw 144 ; template bytes, replaced by SAT X
    .dw $7A80, $7AC0, $7B00, $7B40, $7B80, $7BC0, $7D40, $7D80, $7DC0, $7E00, $7E40, $7E80, $7EC0
    .dsb 116,0
T22_Cue47_Packet:
    .dw 87 ; template bytes, replaced by SAT X
    .dw $7C40, $7C80, $7CC0, $7D00, $7F00, $7F40, $7F80, $7FC0
    .dsb 69,0
T22_Cue48_Packet:
    .dw 67 ; template bytes, replaced by SAT X
    .dw $7D80, $7DC0, $7E00, $7E40, $7E80, $7EC0
    .dsb 53,0
T22_Cue49_Packet:
    .dw 57 ; template bytes, replaced by SAT X
    .dw $7D40, $7F00, $7F40, $7F80, $7FC0
    .dsb 45,0
T22_Cue50_Packet:
    .dw 77 ; template bytes, replaced by SAT X
    .dw $7D00, $7D80, $7DC0, $7E00, $7E40, $7E80, $7EC0
    .dsb 61,0
T22_Cue51_Packet:
    .dw 87 ; template bytes, replaced by SAT X
    .dw $7800, $7840, $7880, $78C0, $7900, $7940, $7980, $79C0
    .dsb 69,0
T22_Cue52_Packet:
    .dw 47 ; template bytes, replaced by SAT X
    .dw $7F00, $7F40, $7F80, $7FC0
    .dsb 37,0
T22_Cue53_Packet:
    .dw 77 ; template bytes, replaced by SAT X
    .dw $7D40, $7D80, $7DC0, $7E00, $7E40, $7E80, $7EC0
    .dsb 61,0
T22_Cue54_Packet:
    .dw 47 ; template bytes, replaced by SAT X
    .dw $7F00, $7F40, $7F80, $7FC0
    .dsb 37,0
T22_Cue55_Packet:
    .dw 47 ; template bytes, replaced by SAT X
    .dw $5E00, $5E40, $5F00, $5F40
    .dsb 37,0
T22_Cue56_Packet:
    .dw 87 ; template bytes, replaced by SAT X
    .dw $5A40, $5B00, $5B40, $5C00, $5C40, $5D00, $5D40, $7740
    .dsb 69,0
T22_Cue57_Packet:
    .dw 67 ; template bytes, replaced by SAT X
    .dw $5940, $5A00, $5E00, $5E40, $5F00, $5F40
    .dsb 53,0
T22_Cue58_Packet:
    .dw 37 ; template bytes, replaced by SAT X
    .dw $5D00, $5D40, $7740
    .dsb 29,0
T22_Cue59_Packet:
    .dw 134 ; template bytes, replaced by SAT X
    .dw $5900, $5940, $5A00, $5A40, $5B00, $5B40, $5C00, $5C40, $5E00, $5E40, $5F00, $5F40
    .dsb 108,0
T22_Cue60_Packet:
    .dw 87 ; template bytes, replaced by SAT X
    .dw $5640, $5700, $5740, $5800, $5840, $5D00, $5D40, $7740
    .dsb 69,0
T22_Cue61_Packet:
    .dw 134 ; template bytes, replaced by SAT X
    .dw $5900, $5940, $5A00, $5A40, $5B00, $5B40, $5C00, $5C40, $5E00, $5E40, $5F00, $5F40
    .dsb 108,0
T22_Cue62_Packet:
    .dw 37 ; template bytes, replaced by SAT X
    .dw $5D00, $5D40, $7740
    .dsb 29,0
T22_Cue63_Packet:
    .dw 107 ; template bytes, replaced by SAT X
    .dw $0800, $0840, $0880, $08C0, $0900, $0940, $0980, $09C0, $0F00, $0F40
    .dsb 85,0
T22_Cue64_Packet:
    .dw 127 ; template bytes, replaced by SAT X
    .dw $4D40, $4D80, $4DC0, $4E00, $4E40, $4E80, $4EC0, $4F00, $4F40, $4F80, $4FC0, $7740
    .dsb 101,0
T22_Cue65_Packet:
    .dw 47 ; template bytes, replaced by SAT X
    .dw $7D00, $7D40, $7D80, $7DC0
    .dsb 37,0
T22_Cue66_Packet:
    .dw 17 ; template bytes, replaced by SAT X
    .dw $7EC0
    .dsb 13,0
T22_Cue67_Packet:
    .dw 87 ; template bytes, replaced by SAT X
    .dw $5E00, $5E40, $5E80, $5EC0, $5F00, $5F40, $5F80, $5FC0
    .dsb 69,0
T22_Cue68_Packet:
    .dw 107 ; template bytes, replaced by SAT X
    .dw $7D80, $7DC0, $7E00, $7E40, $7E80, $7EC0, $7F00, $7F40, $7F80, $7FC0
    .dsb 85,0
T22_Cue69_Packet:
    .dw 57 ; template bytes, replaced by SAT X
    .dw $7C40, $7C80, $7CC0, $7D00, $7D40
    .dsb 45,0
T22_Cue70_Packet:
    .dw 57 ; template bytes, replaced by SAT X
    .dw $7EC0, $7F00, $7F40, $7F80, $7FC0
    .dsb 45,0
T22_Cue71_Packet:
    .dw 107 ; template bytes, replaced by SAT X
    .dw $4D80, $4DC0, $4E00, $4E40, $4E80, $4EC0, $4F00, $4F40, $4F80, $4FC0
    .dsb 85,0
T22_Cue72_Packet:
    .dw 27 ; template bytes, replaced by SAT X
    .dw $7F80, $7FC0
    .dsb 21,0
T22_Cue73_Packet:
    .dw 87 ; template bytes, replaced by SAT X
    .dw $7D80, $7DC0, $7E00, $7E40, $7E80, $7EC0, $7F00, $7F40
    .dsb 69,0
T22_Cue74_Packet:
    .dw 47 ; template bytes, replaced by SAT X
    .dw $7D00, $7D40, $7F80, $7FC0
    .dsb 37,0
T22_Cue75_Packet:
    .dw 57 ; template bytes, replaced by SAT X
    .dw $7E40, $7E80, $7EC0, $7F00, $7F40
    .dsb 45,0
T22_Cue76_Packet:
    .dw 77 ; template bytes, replaced by SAT X
    .dw $7D00, $7D40, $7D80, $7DC0, $7E00, $7F80, $7FC0
    .dsb 61,0
T22_Cue77_Packet:
    .dw 57 ; template bytes, replaced by SAT X
    .dw $7E40, $7E80, $7EC0, $7F00, $7F40
    .dsb 45,0
T22_Cue78_Packet:
    .dw 77 ; template bytes, replaced by SAT X
    .dw $7D00, $7D40, $7D80, $7DC0, $7E00, $7F80, $7FC0
    .dsb 61,0
T22_Cue79_Packet:
    .dw 47 ; template bytes, replaced by SAT X
    .dw $7E80, $7EC0, $7F00, $7F40
    .dsb 37,0
T22_Cue80_Packet:
    .dw 37 ; template bytes, replaced by SAT X
    .dw $5D80, $5DC0, $5E00
    .dsb 29,0
T22_Cue81_Packet:
    .dw 47 ; template bytes, replaced by SAT X
    .dw $7F00, $7F40, $7F80, $7FC0
    .dsb 37,0
T22_Cue82_Packet:
    .dw 47 ; template bytes, replaced by SAT X
    .dw $7E00, $7E40, $7E80, $7EC0
    .dsb 37,0
T22_Cue83_Packet:
    .dw 57 ; template bytes, replaced by SAT X
    .dw $7DC0, $7F00, $7F40, $7F80, $7FC0
    .dsb 45,0
T22_Cue84_Packet:
    .dw 97 ; template bytes, replaced by SAT X
    .dw $7C80, $7CC0, $7D00, $7D40, $7D80, $7E00, $7E40, $7E80, $7EC0
    .dsb 77,0
T22_Cue85_Packet:
    .dw 67 ; template bytes, replaced by SAT X
    .dw $40C0, $41C0, $42C0, $43C0, $6440, $6480
    .dsb 53,0
T22_Cue87_Packet:
    .dw 67 ; template bytes, replaced by SAT X
    .dw $7C00, $7C40, $7C80, $7CC0, $7D00, $7D40
    .dsb 53,0
    .db $40, $7D, $8C, $CB, $8C, $CB, $8C, $CB, $8C, $CB, $D0, $2C, $D0, $32, $D0, $00
    .db $CC, $40, $7D, $96, $CC, $FA, $DA, $54, $D5, $00, $DB, $80, $7D, $54, $CC, $54
    .db $CC, $06, $DB, $46, $D7, $C0, $7D, $52, $CE, $20, $D0, $20, $D0, $20, $D0, $00
    .db $7E, $00, $CC, $00, $CC, $00, $CC, $00, $CC
.ends
