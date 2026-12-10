extern void *pad_record_table[];
extern int stick_input_locked;
extern const float lbl_8034BDF8;
extern const float lbl_8034BDE8;
extern const float lbl_8034BDFC;
extern const float lbl_8034BE00;
extern const double lbl_8034BE08;
extern double fn_802629B0(double y, double x);

/* Whole-function asm: the stick coordinates convert
   through the GQR5 s16 fast cast (psq_l, qr5), which C cannot emit.
   */
asm float controller_stick_degrees(int index, int dead_zone) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r5, pad_record_table@ha
    stw r0, 0x24(r1)
    slwi r0, r3, 2
    addi r3, r5, pad_record_table@l
    lwzx r3, r3, r0
    lha r5, 0x14(r3)
    extsh. r0, r5
    bne check_busy
    lha r0, 0x16(r3)
    cmpwi r0, 0x0
    beq invalid
check_busy:
    lwz r0, stick_input_locked
    cmpwi r0, 0x0
    beq ready
invalid:
    li r0, -0x1
    b convert
ready:
    lha r0, 0x16(r3)
    extsh. r6, r5
    sth r5, 0x8(r1)
    sth r0, 0xa(r1)
    bge abs_x_done
    neg r6, r6
abs_x_done:
    cmpw r6, r4
    bge compute
    lha r0, 0xa(r1)
    cmpwi r0, 0x0
    bge abs_y_done
    neg r0, r0
abs_y_done:
    cmpw r0, r4
    bge compute
    li r0, -0x2
    b convert
compute:
    psq_l f1, 0x8(r1), 1, 5
    psq_l f2, 0xa(r1), 1, 5
    bl fn_802629B0
    frsp f1, f1
    lfs f0, lbl_8034BDF8
    fmuls f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x10(r1)
    lwz r3, 0x14(r1)
    addi r0, r3, -0x8000
    clrlwi r0, r0, 16
convert:
    cmpwi r0, -0x1
    bne not_invalid
    lfs f1, lbl_8034BDE8
    b done
not_invalid:
    cmpwi r0, -0x2
    bne to_degrees
    lfs f1, lbl_8034BDFC
    b done
to_degrees:
    clrlwi r3, r0, 16
    lis r0, 0x4330
    xoris r3, r3, 0x8000
    stw r0, 0x10(r1)
    lfd f1, lbl_8034BE08
    stw r3, 0x14(r1)
    lfs f2, lbl_8034BE00
    lfd f0, 0x10(r1)
    fsubs f0, f0, f1
    fmuls f1, f2, f0
done:
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}
