typedef float f32;

extern int pad_status_previous;
extern int pad_status_current;
extern void fn_8024084C();
extern void fn_8023FAC4();
extern unsigned char pad_records[];
extern unsigned char event_flag_bits[];
extern unsigned char rumble_state[];
extern int pad_swap_start_z;
extern const float lbl_8034BDF0;
extern const float lbl_8034BDE8;
extern const float lbl_8034BDEC;
extern void OSGetTick();
extern void fn_80240BF8();
extern unsigned char rumble_level_strengths[];
extern void fn_80240430();
extern void memset();

/* Whole-function asm: the stick axes convert through
   the GQR4 s8 fast casts (psq_l/psq_st, qr4), which C cannot emit.
   */
asm void controller_read_pads(void) {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stmw r24, 0x20(r1)
    lwz r3, pad_status_previous
    lwz r0, pad_status_current
    stw r3, pad_status_current
    stw r0, pad_status_previous
    bl fn_8024084C
    mr r29, r3
    lwz r3, pad_status_current
    bl fn_8023FAC4
    lis r3, pad_records@ha
    lis r4, event_flag_bits@ha
    addi r0, r3, pad_records@l
    lis r3, rumble_state@ha
    lwz r28, pad_status_current
    mr r25, r0
    lwz r27, pad_status_previous
    addi r30, r4, event_flag_bits@l
    addi r31, r3, rumble_state@l
    li r26, 0x0
L_801D6EB0:
    lbz r3, 0xa(r28)
    extsb. r0, r3
    bne L_801D7168
    lhz r3, 0x0(r28)
    lwz r0, pad_swap_start_z
    stw r3, 0x0(r25)
    cmpwi r0, 0x0
    lwz r0, 0x0(r25)
    nor r0, r0, r0
    stw r0, 0x4(r25)
    lhz r3, 0x0(r28)
    lhz r0, 0x0(r27)
    xor r0, r0, r3
    and r0, r3, r0
    clrlwi r0, r0, 16
    stw r0, 0x8(r25)
    lhz r3, 0x0(r27)
    lhz r0, 0x0(r28)
    xor r0, r3, r0
    and r0, r3, r0
    clrlwi r0, r0, 16
    stw r0, 0xc(r25)
    beq L_801D6FC0
    cmpwi r26, 0x0
    bne L_801D6FC0
    lwz r3, 0x0(r25)
    cmplwi r3, 0x1600
    beq L_801D6FC0
    rlwinm. r0, r3, 0, 19, 19
    beq L_801D6F34
    ori r0, r3, 0x10
    stw r0, 0x0(r25)
    b L_801D6F44
L_801D6F34:
    rlwinm. r0, r3, 0, 27, 27
    beq L_801D6F44
    ori r0, r3, 0x1000
    stw r0, 0x0(r25)
L_801D6F44:
    lwz r4, 0x4(r25)
    addi r3, r25, 0x4
    rlwinm. r0, r4, 0, 19, 19
    beq L_801D6F60
    ori r0, r4, 0x10
    stw r0, 0x0(r3)
    b L_801D6F70
L_801D6F60:
    rlwinm. r0, r4, 0, 27, 27
    beq L_801D6F70
    ori r0, r4, 0x1000
    stw r0, 0x0(r3)
L_801D6F70:
    lwzu r4, 0x4(r3)
    rlwinm. r0, r4, 0, 19, 19
    beq L_801D6F88
    ori r0, r4, 0x10
    stw r0, 0x0(r3)
    b L_801D6F98
L_801D6F88:
    rlwinm. r0, r4, 0, 27, 27
    beq L_801D6F98
    ori r0, r4, 0x1000
    stw r0, 0x0(r3)
L_801D6F98:
    lwzu r4, 0x4(r3)
    rlwinm. r0, r4, 0, 19, 19
    beq L_801D6FB0
    ori r0, r4, 0x10
    stw r0, 0x0(r3)
    b L_801D6FC0
L_801D6FB0:
    rlwinm. r0, r4, 0, 27, 27
    beq L_801D6FC0
    ori r0, r4, 0x1000
    stw r0, 0x0(r3)
L_801D6FC0:
    psq_l f0, 0x2(r28), 1, 4
    stfs f0, 0x10(r1)
    psq_l f5, 0x3(r28), 1, 4
    frsp f0, f0
    lfs f2, lbl_8034BDF0
    frsp f4, f5
    lfs f1, lbl_8034BDE8
    fdivs f0, f0, f2
    lfs f3, lbl_8034BDEC
    stfs f5, 0x14(r1)
    fmuls f4, f4, f1
    fmuls f1, f3, f0
    fdivs f0, f4, f2
    stfs f4, 0x14(r1)
    stfs f1, 0x10(r1)
    fmuls f0, f3, f0
    stfs f0, 0x14(r1)
    psq_st f1, 0xc(r1), 1, 4
    lbz r0, 0xc(r1)
    psq_st f0, 0x8(r1), 1, 4
    lbz r4, 0x8(r1)
    extsb r3, r0
    sth r3, 0x14(r25)
    cmpwi r26, 0x0
    clrlwi r0, r4, 24
    extsb r0, r0
    sth r0, 0x16(r25)
    lbz r0, 0x4(r28)
    extsb r0, r0
    sth r0, 0x18(r25)
    lbz r0, 0x5(r28)
    extsb r0, r0
    sth r0, 0x1a(r25)
    lbz r0, 0x6(r28)
    sth r0, 0x12(r25)
    lbz r0, 0x7(r28)
    sth r0, 0x10(r25)
    bne L_801D7190
    lis r0, 0x8000
    srw r0, r0, r26
    and. r0, r29, r0
    beq L_801D714C
    lwz r3, 0x164(r30)
    lis r4, rumble_state@ha
    lwz r0, 0x4(r31)
    li r5, 0x1
    ori r3, r3, 0x1000
    stw r5, rumble_state@l(r4)
    cmpwi r0, 0x0
    li r24, 0x0
    stw r3, 0x164(r30)
    beq L_801D70F0
    lwz r0, 0x14(r31)
    cmplwi r0, 0x0
    beq L_801D70EC
    bl OSGetTick
    lwz r4, 0x10(r31)
    lwz r0, 0x14(r31)
    subf r3, r4, r3
    cmplw r3, r0
    blt L_801D70E4
    mr r3, r26
    li r4, 0x0
    bl fn_80240BF8
    li r0, 0x0
    stw r0, 0x14(r31)
    stw r0, 0x4(r31)
    stw r0, 0x8(r31)
    stw r0, 0xc(r31)
    stw r0, 0x10(r31)
    stw r0, 0x14(r31)
    stw r0, 0x18(r31)
    b L_801D70F0
L_801D70E4:
    li r24, 0x1
    b L_801D70F0
L_801D70EC:
    li r24, 0x1
L_801D70F0:
    cmpwi r24, 0x0
    beq L_801D7190
    lwz r0, 0x18(r31)
    lis r3, rumble_level_strengths@ha
    addi r4, r3, rumble_level_strengths@l
    lwz r3, 0x8(r31)
    slwi r0, r0, 2
    lwzx r0, r4, r0
    mullw r0, r0, r0
    add r0, r3, r0
    cmpwi r0, 0xe10
    stw r0, 0x8(r31)
    blt L_801D713C
    li r0, 0x0
    mr r3, r26
    stw r0, 0x8(r31)
    li r4, 0x1
    bl fn_80240BF8
    b L_801D7190
L_801D713C:
    mr r3, r26
    li r4, 0x0
    bl fn_80240BF8
    b L_801D7190
L_801D714C:
    lwz r0, 0x164(r30)
    lis r3, rumble_state@ha
    li r4, 0x0
    rlwinm r0, r0, 0, 20, 18
    stw r4, rumble_state@l(r3)
    stw r0, 0x164(r30)
    b L_801D7190
L_801D7168:
    extsb r0, r3
    cmpwi r0, -0x1
    bne L_801D7190
    lis r0, 0x8000
    srw r3, r0, r26
    bl fn_80240430
    mr r3, r25
    li r4, 0x0
    li r5, 0x1c
    bl memset
L_801D7190:
    addi r26, r26, 0x1
    addi r27, r27, 0xc
    cmpwi r26, 0x4
    addi r25, r25, 0x1c
    addi r28, r28, 0xc
    blt L_801D6EB0
    lmw r24, 0x20(r1)
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}
