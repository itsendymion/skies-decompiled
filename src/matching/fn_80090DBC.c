typedef int s32;

extern unsigned char pad_record_table[];
extern int camera_both_triggers_latch;
extern const float lbl_80348B58;
extern const float lbl_80348B5C;
extern const float lbl_80348B60;
extern const float lbl_80348B64;
extern const float lbl_80348B68;
extern unsigned char event_flag_bits[];
extern const double lbl_80348B70;
extern const float lbl_80348B6C;

/* Whole-function asm: the stick and trigger values
   convert through the GQR5 s16 / GQR3 u16 fast casts (psq_l, qr5/qr3), which
   C cannot emit. */
asm s32 camera_input_step(s32 mode) {
    nofralloc
    stwu r1, -0x20(r1)
    lis r4, pad_record_table@ha
    li r6, 0x0
    lwz r5, pad_record_table@l(r4)
    lwz r4, 0x0(r5)
    rlwinm. r0, r4, 0, 25, 25
    beq L_80090DEC
    rlwinm. r0, r4, 0, 26, 26
    beq L_80090DEC
    li r0, 0x1
    lis r6, 0x1
    stw r0, camera_both_triggers_latch
L_80090DEC:
    lwz r0, camera_both_triggers_latch
    cmpwi r0, 0x0
    beq L_80090E1C
    lhz r0, 0x12(r5)
    cmplwi r0, 0x0
    bne L_80090EDC
    lhz r0, 0x10(r5)
    cmplwi r0, 0x0
    bne L_80090EDC
    li r0, 0x0
    stw r0, camera_both_triggers_latch
    b L_80090EDC
L_80090E1C:
    lha r0, 0x18(r5)
    lfs f1, lbl_80348B58
    cmpwi r0, 0x0
    beq L_80090E3C
    psq_l f1, 0x18(r5), 1, 5
    lfs f0, lbl_80348B5C
    fdivs f1, f1, f0
    b L_80090E70
L_80090E3C:
    lhz r0, 0x12(r5)
    cmplwi r0, 0x0
    beq L_80090E58
    psq_l f1, 0x12(r5), 1, 3
    lfs f0, lbl_80348B60
    fdivs f1, f1, f0
    b L_80090E70
L_80090E58:
    lhz r0, 0x10(r5)
    cmplwi r0, 0x0
    beq L_80090E70
    psq_l f1, 0x10(r5), 1, 3
    lfs f0, lbl_80348B64
    fdivs f1, f1, f0
L_80090E70:
    lfs f0, lbl_80348B58
    fcmpu cr0, f1, f0
    beq L_80090EDC
    lfs f0, lbl_80348B68
    cmpwi r3, 0x0
    fmuls f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r6, 0xc(r1)
    beq L_80090EDC
    lis r3, event_flag_bits@ha
    addi r3, r3, event_flag_bits@l
    lwz r0, 0x84(r3)
    rlwinm. r0, r0, 0, 3, 3
    beq L_80090EDC
    xoris r3, r6, 0x8000
    lis r0, 0x4330
    stw r3, 0xc(r1)
    lfd f2, lbl_80348B70
    stw r0, 0x8(r1)
    lfs f0, lbl_80348B6C
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x10(r1)
    lwz r6, 0x14(r1)
L_80090EDC:
    mr r3, r6
    addi r1, r1, 0x20
    blr
}
