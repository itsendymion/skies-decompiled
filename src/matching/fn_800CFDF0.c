extern unsigned char field_ship_steering_base[];
extern void controller_stick_magnitude();
extern void controller_stick_angle();
extern const float lbl_80349310;
extern const float lbl_8034932C;
extern void angle_difference_wrapped();
extern const double lbl_80349308;
extern const float lbl_80349368;
extern unsigned char pad_record_table[];
extern const float lbl_8034936C;
extern const float lbl_80349338;
extern const float lbl_80349318;
extern void ship_forward_speed_step();
extern const float lbl_80349350;
extern void angle_ease_toward();
extern void ship_reverse_speed_step();
extern void ship_vertical_speed_step();
extern float ship_collision_offset[];
extern float ship_push_velocity[];
extern unsigned char party_route[];
extern void ship_steer_barrier_dispatch();
extern void field_ship_climb_rate_eased();
extern const float lbl_80349370;
extern void math_signed_sqrt();

/* Whole-function asm: the triggers and C-stick are
   read through the GQR3 u16 / GQR5 s16 fast casts (psq_l qr3/qr5), which C
   cannot emit. */
asm void field_ship_steering_step(void *ship) {
    nofralloc
    stwu r1, -0x60(r1)
    mflr r0
    stw r0, 0x64(r1)
    stfd f31, 0x50(r1)
    psq_st f31, 0x58(r1), 0, 0
    stfd f30, 0x40(r1)
    psq_st f30, 0x48(r1), 0, 0
    stw r31, 0x3c(r1)
    stw r30, 0x38(r1)
    stw r29, 0x34(r1)
    stw r28, 0x30(r1)
    lis r4, field_ship_steering_base@ha
    mr r28, r3
    addi r7, r4, field_ship_steering_base@l
    li r3, 0x5
    lwz r6, 0x0(r7)
    li r4, 0x0
    lwz r5, 0x4(r7)
    lwz r0, 0x8(r7)
    stw r6, 0x8(r1)
    stw r5, 0xc(r1)
    stw r0, 0x10(r1)
    lwz r31, 0x25c(r28)
    bl controller_stick_magnitude
    fmr f31, f1
    li r3, 0x5
    li r4, 0x0
    bl controller_stick_angle
    lfs f0, lbl_80349310
    lis r4, 0x1
    subi r0, r4, 0x4000
    li r30, 0x0
    stfs f0, 0x14(r31)
    cmpw r0, r3
    li r29, 0x0
    stfs f0, 0xc(r31)
    blt L_800CFE8C
    cmpwi r3, 0x4000
    bge L_800CFED8
L_800CFE8C:
    lfs f0, lbl_8034932C
    fcmpo cr0, f0, f31
    bge L_800CFED8
    mr r4, r3
    li r30, 0x1
    li r3, 0x0
    li r29, 0x1
    bl angle_difference_wrapped
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x1c(r1)
    lfd f2, lbl_80349308
    stw r0, 0x18(r1)
    lfs f0, lbl_80349368
    lfd f1, 0x18(r1)
    fsubs f1, f1, f2
    fdivs f0, f1, f0
    stfs f0, 0xc(r31)
    b L_800CFF60
L_800CFED8:
    cmpwi r3, 0x7000
    ble L_800CFF04
    lis r4, 0x1
    subi r0, r4, 0x7000
    cmpw r0, r3
    ble L_800CFF04
    lfs f0, lbl_8034932C
    fcmpo cr0, f0, f31
    bge L_800CFF04
    li r30, 0x2
    b L_800CFF60
L_800CFF04:
    cmpwi r3, 0x7000
    ble L_800CFF1C
    lis r4, 0x1
    subi r0, r4, 0x7000
    cmpw r0, r3
    bgt L_800CFF60
L_800CFF1C:
    lfs f0, lbl_8034932C
    fcmpo cr0, f0, f31
    bge L_800CFF60
    mr r4, r3
    li r3, 0x0
    li r29, 0x1
    bl angle_difference_wrapped
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x1c(r1)
    lfd f2, lbl_80349308
    stw r0, 0x18(r1)
    lfs f0, lbl_80349368
    lfd f1, 0x18(r1)
    fsubs f1, f1, f2
    fdivs f0, f1, f0
    stfs f0, 0xc(r31)
L_800CFF60:
    lfs f0, lbl_80349310
    lis r3, pad_record_table@ha
    li r5, 0x0
    stfs f0, 0x10(r31)
    lwz r4, pad_record_table@l(r3)
    lha r3, 0x1a(r4)
    extsh. r0, r3
    beq L_800CFFA8
    neg r0, r3
    andc r0, r0, r3
    srawi r3, r0, 31
    addi r0, r3, 0x2
    mr r5, r0
    psq_l f1, 0x1a(r4), 1, 5
    lfs f0, lbl_8034936C
    fdivs f0, f1, f0
    stfs f0, 0x10(r31)
    b L_800D0008
L_800CFFA8:
    lhz r3, 0x12(r4)
    cmplwi r3, 0x0
    bne L_800CFFC0
    lhz r0, 0x10(r4)
    cmplwi r0, 0x0
    beq L_800D0008
L_800CFFC0:
    lhz r0, 0x10(r4)
    cmplwi r0, 0x0
    beq L_800CFFD4
    li r5, 0x1
    psq_l f30, 0x10(r4), 1, 3
L_800CFFD4:
    cmplwi r3, 0x0
    beq L_800CFFEC
    ori r5, r5, 0x2
    psq_l f1, 0x12(r4), 1, 3
    lfs f0, lbl_80349338
    fmuls f30, f1, f0
L_800CFFEC:
    cmpwi r5, 0x1
    beq L_800CFFFC
    cmpwi r5, 0x2
    bne L_800D0008
L_800CFFFC:
    lfs f0, lbl_80349318
    fdivs f0, f30, f0
    stfs f0, 0x10(r31)
L_800D0008:
    cmpwi r30, 0x1
    li r3, 0x0
    bne L_800D001C
    li r3, 0x1
    b L_800D0084
L_800D001C:
    cmpwi r30, 0x2
    bne L_800D002C
    li r3, 0x3
    b L_800D0084
L_800D002C:
    cmpwi r29, 0x0
    beq L_800D0070
    subi r3, r5, 0x1
    li r4, 0x1
    subfic r0, r3, 0x1
    orc r3, r4, r3
    srwi r0, r0, 1
    subf r0, r0, r3
    srwi. r0, r0, 31
    bne L_800D0058
    li r4, 0x0
L_800D0058:
    cmpwi r4, 0x0
    li r0, 0x2
    beq L_800D0068
    li r0, 0x5
L_800D0068:
    mr r3, r0
    b L_800D0084
L_800D0070:
    cmpwi r5, 0x1
    beq L_800D0080
    cmpwi r5, 0x2
    bne L_800D0084
L_800D0080:
    li r3, 0x4
L_800D0084:
    lha r0, 0x0(r31)
    cmpwi r0, 0x0
    bne L_800D0094
    sth r3, 0x0(r31)
L_800D0094:
    lha r0, 0x0(r31)
    cmpwi r0, 0x3
    beq L_800D0284
    bge L_800D00B4
    cmpwi r0, 0x1
    beq L_800D00C4
    bge L_800D0124
    b L_800D068C
L_800D00B4:
    cmpwi r0, 0x5
    beq L_800D0494
    bge L_800D068C
    b L_800D02E0
L_800D00C4:
    extsh r0, r3
    cmpwi r0, 0x1
    bne L_800D00E8
    fmr f1, f31
    mr r4, r28
    mr r5, r31
    addi r3, r1, 0x8
    bl ship_forward_speed_step
    b L_800D06B4
L_800D00E8:
    extsh. r0, r3
    mr r4, r28
    mr r5, r31
    addi r3, r1, 0x8
    bne L_800D0104
    lfs f1, lbl_80349310
    b L_800D0108
L_800D0104:
    fneg f1, f31
L_800D0108:
    bl ship_forward_speed_step
    lfs f0, lbl_80349310
    fcmpu cr0, f0, f1
    bne L_800D06B4
    li r0, 0x0
    sth r0, 0x0(r31)
    b L_800D06B4
L_800D0124:
    extsh r0, r3
    sth r3, 0x0(r31)
    cmpwi r0, 0x3
    beq L_800D01B8
    bge L_800D0148
    cmpwi r0, 0x1
    beq L_800D0158
    bge L_800D0170
    b L_800D0258
L_800D0148:
    cmpwi r0, 0x5
    beq L_800D01FC
    bge L_800D0258
    b L_800D01D0
L_800D0158:
    fmr f1, f31
    mr r4, r28
    mr r5, r31
    addi r3, r1, 0x8
    bl ship_forward_speed_step
    b L_800D06B4
L_800D0170:
    lfs f0, 0xc(r31)
    lwz r0, 0x48(r28)
    fctiwz f0, f0
    lfs f1, lbl_80349350
    stfd f0, 0x18(r1)
    lwz r3, 0x1c(r1)
    subf r0, r3, r0
    stw r0, 0x48(r28)
    lfs f0, 0xc(r31)
    lwz r4, 0x6c(r28)
    fneg f0, f0
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x20(r1)
    lwz r3, 0x24(r1)
    bl angle_ease_toward
    stw r3, 0x6c(r28)
    b L_800D06B4
L_800D01B8:
    fneg f1, f31
    mr r4, r28
    mr r5, r31
    addi r3, r1, 0x8
    bl ship_reverse_speed_step
    b L_800D06B4
L_800D01D0:
    fmr f1, f31
    mr r4, r28
    mr r5, r31
    addi r3, r1, 0x8
    bl ship_vertical_speed_step
    lwz r4, 0x6c(r28)
    li r3, 0x0
    lfs f1, lbl_80349350
    bl angle_ease_toward
    stw r3, 0x6c(r28)
    b L_800D06B4
L_800D01FC:
    lfs f0, 0xc(r31)
    lwz r0, 0x48(r28)
    fctiwz f0, f0
    lfs f1, lbl_80349350
    stfd f0, 0x20(r1)
    lwz r3, 0x24(r1)
    subf r0, r3, r0
    stw r0, 0x48(r28)
    lfs f0, 0xc(r31)
    lwz r4, 0x6c(r28)
    fneg f0, f0
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r3, 0x1c(r1)
    bl angle_ease_toward
    fmr f1, f31
    stw r3, 0x6c(r28)
    mr r4, r28
    mr r5, r31
    addi r3, r1, 0x8
    bl ship_vertical_speed_step
    b L_800D06B4
L_800D0258:
    lwz r4, 0x44(r28)
    li r3, 0x0
    lfs f1, lbl_80349350
    bl angle_ease_toward
    stw r3, 0x44(r28)
    li r3, 0x0
    lfs f1, lbl_80349350
    lwz r4, 0x6c(r28)
    bl angle_ease_toward
    stw r3, 0x6c(r28)
    b L_800D06B4
L_800D0284:
    extsh r0, r3
    cmpwi r0, 0x3
    bne L_800D02A8
    fneg f1, f31
    mr r4, r28
    mr r5, r31
    addi r3, r1, 0x8
    bl ship_reverse_speed_step
    b L_800D06B4
L_800D02A8:
    extsh. r0, r3
    bne L_800D02B4
    lfs f31, lbl_80349310
L_800D02B4:
    fmr f1, f31
    mr r4, r28
    mr r5, r31
    addi r3, r1, 0x8
    bl ship_reverse_speed_step
    lfs f0, lbl_80349310
    fcmpu cr0, f0, f1
    bne L_800D06B4
    li r0, 0x0
    sth r0, 0x0(r31)
    b L_800D06B4
L_800D02E0:
    extsh r0, r3
    cmpwi r0, 0x4
    bne L_800D0318
    lwz r4, 0x6c(r28)
    li r3, 0x0
    lfs f1, lbl_80349350
    bl angle_ease_toward
    stw r3, 0x6c(r28)
    mr r4, r28
    lfs f1, lbl_80349310
    mr r5, r31
    addi r3, r1, 0x8
    bl ship_vertical_speed_step
    b L_800D06B4
L_800D0318:
    cmpwi r0, 0x1
    beq L_800D0328
    cmpwi r0, 0x3
    bne L_800D0370
L_800D0328:
    lfs f0, lbl_80349310
    li r3, 0x0
    lfs f1, lbl_80349350
    stfs f0, 0x10(r31)
    lwz r4, 0x6c(r28)
    bl angle_ease_toward
    fmr f1, f31
    stw r3, 0x6c(r28)
    mr r4, r28
    mr r5, r31
    addi r3, r1, 0x8
    bl ship_vertical_speed_step
    lfs f0, lbl_80349310
    fcmpu cr0, f0, f1
    bne L_800D06B4
    li r0, 0x0
    sth r0, 0x0(r31)
    b L_800D06B4
L_800D0370:
    cmpwi r0, 0x2
    bne L_800D03E8
    lfs f0, 0xc(r31)
    lwz r0, 0x48(r28)
    fctiwz f0, f0
    lfs f1, lbl_80349350
    stfd f0, 0x20(r1)
    lwz r3, 0x24(r1)
    subf r0, r3, r0
    stw r0, 0x48(r28)
    lfs f0, 0xc(r31)
    lwz r4, 0x6c(r28)
    fneg f0, f0
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r3, 0x1c(r1)
    bl angle_ease_toward
    stw r3, 0x6c(r28)
    mr r4, r28
    lfs f1, lbl_80349310
    mr r5, r31
    addi r3, r1, 0x8
    bl ship_vertical_speed_step
    lfs f0, lbl_80349310
    fcmpu cr0, f0, f1
    bne L_800D06B4
    li r0, 0x2
    sth r0, 0x0(r31)
    b L_800D06B4
L_800D03E8:
    cmpwi r0, 0x5
    bne L_800D0454
    lfs f0, 0xc(r31)
    lwz r0, 0x48(r28)
    fctiwz f0, f0
    lfs f1, lbl_80349350
    stfd f0, 0x20(r1)
    lwz r3, 0x24(r1)
    subf r0, r3, r0
    stw r0, 0x48(r28)
    lfs f0, 0xc(r31)
    lwz r4, 0x6c(r28)
    fneg f0, f0
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r3, 0x1c(r1)
    bl angle_ease_toward
    fmr f1, f31
    stw r3, 0x6c(r28)
    mr r4, r28
    mr r5, r31
    addi r3, r1, 0x8
    bl ship_vertical_speed_step
    li r0, 0x5
    sth r0, 0x0(r31)
    b L_800D06B4
L_800D0454:
    lwz r4, 0x6c(r28)
    li r3, 0x0
    lfs f1, lbl_80349350
    bl angle_ease_toward
    stw r3, 0x6c(r28)
    mr r4, r28
    lfs f1, lbl_80349310
    mr r5, r31
    addi r3, r1, 0x8
    bl ship_vertical_speed_step
    lfs f0, lbl_80349310
    fcmpu cr0, f0, f1
    bne L_800D06B4
    li r0, 0x0
    sth r0, 0x0(r31)
    b L_800D06B4
L_800D0494:
    extsh r0, r3
    cmpwi r0, 0x5
    bne L_800D04FC
    lfs f0, 0xc(r31)
    lwz r0, 0x48(r28)
    fctiwz f0, f0
    lfs f1, lbl_80349350
    stfd f0, 0x20(r1)
    lwz r3, 0x24(r1)
    subf r0, r3, r0
    stw r0, 0x48(r28)
    lfs f0, 0xc(r31)
    lwz r4, 0x6c(r28)
    fneg f0, f0
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r3, 0x1c(r1)
    bl angle_ease_toward
    fmr f1, f31
    stw r3, 0x6c(r28)
    mr r4, r28
    mr r5, r31
    addi r3, r1, 0x8
    bl ship_vertical_speed_step
    b L_800D06B4
L_800D04FC:
    cmpwi r0, 0x1
    beq L_800D050C
    cmpwi r0, 0x3
    bne L_800D0598
L_800D050C:
    lfs f0, lbl_80349310
    li r3, 0x0
    lfs f1, lbl_80349350
    stfs f0, 0x10(r31)
    lwz r4, 0x6c(r28)
    bl angle_ease_toward
    stw r3, 0x6c(r28)
    lfs f1, lbl_80349350
    lfs f0, 0xc(r31)
    lwz r0, 0x48(r28)
    fctiwz f0, f0
    stfd f0, 0x20(r1)
    lwz r3, 0x24(r1)
    subf r0, r3, r0
    stw r0, 0x48(r28)
    lfs f0, 0xc(r31)
    lwz r4, 0x6c(r28)
    fneg f0, f0
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r3, 0x1c(r1)
    bl angle_ease_toward
    fmr f1, f31
    stw r3, 0x6c(r28)
    mr r4, r28
    mr r5, r31
    addi r3, r1, 0x8
    bl ship_vertical_speed_step
    lfs f0, lbl_80349310
    fcmpu cr0, f0, f1
    bne L_800D06B4
    li r0, 0x0
    sth r0, 0x0(r31)
    b L_800D06B4
L_800D0598:
    cmpwi r0, 0x2
    bne L_800D0610
    lfs f0, 0xc(r31)
    lwz r0, 0x48(r28)
    fctiwz f0, f0
    lfs f1, lbl_80349350
    stfd f0, 0x20(r1)
    lwz r3, 0x24(r1)
    subf r0, r3, r0
    stw r0, 0x48(r28)
    lfs f0, 0xc(r31)
    lwz r4, 0x6c(r28)
    fneg f0, f0
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r3, 0x1c(r1)
    bl angle_ease_toward
    stw r3, 0x6c(r28)
    mr r4, r28
    lfs f1, lbl_80349310
    mr r5, r31
    addi r3, r1, 0x8
    bl ship_vertical_speed_step
    lfs f0, lbl_80349310
    fcmpu cr0, f0, f1
    bne L_800D06B4
    li r0, 0x2
    sth r0, 0x0(r31)
    b L_800D06B4
L_800D0610:
    cmpwi r0, 0x4
    bne L_800D064C
    lwz r4, 0x6c(r28)
    li r3, 0x0
    lfs f1, lbl_80349350
    bl angle_ease_toward
    stw r3, 0x6c(r28)
    mr r4, r28
    lfs f1, lbl_80349310
    mr r5, r31
    addi r3, r1, 0x8
    bl ship_vertical_speed_step
    li r0, 0x4
    sth r0, 0x0(r31)
    b L_800D06B4
L_800D064C:
    lwz r4, 0x6c(r28)
    li r3, 0x0
    lfs f1, lbl_80349350
    bl angle_ease_toward
    stw r3, 0x6c(r28)
    mr r4, r28
    lfs f1, lbl_80349310
    mr r5, r31
    addi r3, r1, 0x8
    bl ship_vertical_speed_step
    lfs f0, lbl_80349310
    fcmpu cr0, f0, f1
    bne L_800D06B4
    li r0, 0x0
    sth r0, 0x0(r31)
    b L_800D06B4
L_800D068C:
    lwz r4, 0x44(r28)
    li r3, 0x0
    lfs f1, lbl_80349350
    bl angle_ease_toward
    stw r3, 0x44(r28)
    li r3, 0x0
    lfs f1, lbl_80349350
    lwz r4, 0x6c(r28)
    bl angle_ease_toward
    stw r3, 0x6c(r28)
L_800D06B4:
    lis r3, ship_collision_offset@ha
    lis r4, ship_push_velocity@ha
    addi r5, r3, ship_collision_offset@l
    lfsu f2, ship_push_velocity@l(r4)
    lfs f3, 0x0(r5)
    lis r3, party_route@ha
    lfs f1, 0x4(r5)
    addi r3, r3, party_route@l
    fadds f4, f3, f2
    lfs f0, 0x4(r4)
    lfs f3, 0xc(r1)
    fadds f2, f1, f0
    lfs f1, 0x8(r5)
    lfs f0, 0x8(r4)
    lfs f5, 0x8(r1)
    fadds f3, f3, f2
    lwz r0, 0x4(r3)
    fadds f4, f5, f4
    lfs f2, 0x10(r1)
    fadds f0, f1, f0
    cmpwi r0, 0x63
    stfs f4, 0x8(r1)
    fadds f0, f2, f0
    stfs f3, 0xc(r1)
    stfs f0, 0x10(r1)
    bne L_800D073C
    lwz r6, 0x1b8(r28)
    mr r5, r28
    addi r3, r1, 0x8
    addi r4, r28, 0x38
    bl ship_steer_barrier_dispatch
    addi r3, r1, 0x8
    addi r4, r28, 0x38
    bl field_ship_climb_rate_eased
L_800D073C:
    lfs f1, 0x8(r1)
    lfs f0, 0xc(r1)
    fmuls f2, f1, f1
    lfs f3, 0x10(r1)
    fmuls f1, f0, f0
    lfs f0, lbl_80349370
    fmuls f3, f3, f3
    fadds f1, f2, f1
    fadds f1, f3, f1
    fcmpo cr0, f1, f0
    ble L_800D0798
    bl math_signed_sqrt
    lfs f0, lbl_80349350
    lfs f2, 0x8(r1)
    fdivs f3, f0, f1
    lfs f1, 0xc(r1)
    lfs f0, 0x10(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
L_800D0798:
    lfs f1, 0x38(r28)
    lfs f0, 0x8(r1)
    fadds f0, f1, f0
    stfs f0, 0x38(r28)
    lfs f1, 0x3c(r28)
    lfs f0, 0xc(r1)
    fadds f0, f1, f0
    stfs f0, 0x3c(r28)
    lfs f1, 0x40(r28)
    lfs f0, 0x10(r1)
    fadds f0, f1, f0
    stfs f0, 0x40(r28)
    psq_l f31, 0x58(r1), 0, 0
    lfd f31, 0x50(r1)
    psq_l f30, 0x48(r1), 0, 0
    lfd f30, 0x40(r1)
    lwz r31, 0x3c(r1)
    lwz r30, 0x38(r1)
    lwz r29, 0x34(r1)
    lwz r0, 0x64(r1)
    lwz r28, 0x30(r1)
    mtlr r0
    addi r1, r1, 0x60
    blr
}
