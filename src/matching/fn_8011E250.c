typedef signed int s32;
typedef float f32;

extern const float lbl_80349FD0;
extern const double lbl_8034A018;
extern const float lbl_80349FC8;
extern const float lbl_80349FCC;
extern void streak_light_falloff();
extern void render_setup_empty_stub();

/* Whole-function asm: the segment count converts
   through the GQR5 s16 fast cast (psq_l, qr5) and every colour byte through
   GQR2 (psq_st, qr2), which C cannot emit.
   */
asm s32 streak_strip_rebuild(f32 depth, f32 x, f32 y, void *streak) {
    nofralloc
    stwu r1, -0x110(r1)
    mflr r0
    stw r0, 0x114(r1)
    stfd f31, 0x100(r1)
    psq_st f31, 0x108(r1), 0, 0
    stfd f30, 0xf0(r1)
    psq_st f30, 0xf8(r1), 0, 0
    stfd f29, 0xe0(r1)
    psq_st f29, 0xe8(r1), 0, 0
    stfd f28, 0xd0(r1)
    psq_st f28, 0xd8(r1), 0, 0
    stfd f27, 0xc0(r1)
    psq_st f27, 0xc8(r1), 0, 0
    stfd f26, 0xb0(r1)
    psq_st f26, 0xb8(r1), 0, 0
    stfd f25, 0xa0(r1)
    psq_st f25, 0xa8(r1), 0, 0
    stmw r27, 0x8c(r1)
    mr r27, r3
    lwz r3, 0x2c(r3)
    subi r0, r3, 0x1
    sth r0, 0x8(r1)
    psq_l f4, 0x8(r1), 1, 5
    li r4, 0x0
    lfs f0, lbl_80349FD0
    lwz r5, 0x88(r27)
    fdivs f8, f0, f4
    lfd f6, lbl_8034A018
    lis r3, 0x4330
    lfs f4, lbl_80349FC8
    lfs f0, lbl_80349FCC
    b L_8011E32C
L_8011E2D0:
    xoris r0, r4, 0x8000
    lfs f5, 0x40(r27)
    stw r0, 0x34(r1)
    addi r4, r4, 0x1
    fsubs f7, f5, f1
    stw r3, 0x30(r1)
    lfd f5, 0x30(r1)
    fsubs f5, f5, f6
    fmuls f5, f5, f8
    fmadds f5, f7, f5, f1
    stfs f5, 0x50(r5)
    stfs f5, 0x38(r5)
    stfs f5, 0x20(r5)
    stfs f5, 0x8(r5)
    stfs f4, 0x40(r5)
    stfs f4, 0x24(r5)
    stfs f4, 0x10(r5)
    stfs f4, 0xc(r5)
    stfs f0, 0x58(r5)
    stfs f0, 0x54(r5)
    stfs f0, 0x3c(r5)
    stfs f0, 0x28(r5)
    addi r5, r5, 0x60
L_8011E32C:
    lwz r0, 0x2c(r27)
    cmpw r4, r0
    blt L_8011E2D0
    lwz r0, 0x0(r27)
    lwz r30, 0x88(r27)
    rlwinm. r0, r0, 0, 26, 26
    beq L_8011E370
    fmr f1, f2
    mr r3, r27
    fmr f2, f3
    bl streak_light_falloff
    fmr f26, f1
    lfs f0, lbl_80349FC8
    fcmpu cr0, f0, f26
    bne L_8011E374
    li r3, 0x0
    b L_8011E6E0
L_8011E370:
    lfs f26, lbl_80349FCC
L_8011E374:
    lfd f31, lbl_8034A018
    li r29, 0x0
    lis r31, 0x4330
    b L_8011E518
L_8011E384:
    cmpwi r3, 0x1
    bne L_8011E394
    lfs f25, 0x50(r27)
    b L_8011E3CC
L_8011E394:
    subi r0, r3, 0x1
    lis r3, 0x4330
    xoris r4, r29, 0x8000
    stw r3, 0x30(r1)
    xoris r0, r0, 0x8000
    lfd f2, lbl_8034A018
    stw r4, 0x34(r1)
    lfd f0, 0x30(r1)
    stw r0, 0x3c(r1)
    fsubs f1, f0, f2
    stw r3, 0x38(r1)
    lfd f0, 0x38(r1)
    fsubs f0, f0, f2
    fdivs f25, f1, f0
L_8011E3CC:
    mr r28, r30
    addi r30, r30, 0x60
    addi r3, r28, 0x14
    bl render_setup_empty_stub
    lbz r3, 0x18(r27)
    lbz r0, 0x1c(r27)
    xoris r8, r3, 0x8000
    lbz r4, 0x19(r27)
    subf r3, r3, r0
    lbz r0, 0x1d(r27)
    xoris r3, r3, 0x8000
    stw r31, 0x40(r1)
    subf r0, r4, r0
    xoris r6, r4, 0x8000
    stw r3, 0x44(r1)
    xoris r7, r0, 0x8000
    lbz r5, 0x1a(r27)
    lfd f0, 0x40(r1)
    stw r8, 0x4c(r1)
    xoris r4, r5, 0x8000
    fsubs f1, f0, f31
    lbz r0, 0x1e(r27)
    stw r31, 0x48(r1)
    subf r0, r5, r0
    lbz r9, 0x1b(r27)
    lfd f0, 0x48(r1)
    stw r7, 0x54(r1)
    xoris r5, r0, 0x8000
    fsubs f0, f0, f31
    lbz r3, 0x1f(r27)
    stw r31, 0x50(r1)
    xoris r0, r9, 0x8000
    subf r3, r9, r3
    fmadds f1, f25, f1, f0
    lfd f0, 0x50(r1)
    xoris r3, r3, 0x8000
    stw r6, 0x5c(r1)
    fsubs f2, f0, f31
    stw r31, 0x58(r1)
    fmuls f30, f26, f1
    lfd f0, 0x58(r1)
    stw r5, 0x64(r1)
    fsubs f1, f0, f31
    stw r31, 0x60(r1)
    lfd f0, 0x60(r1)
    fmadds f29, f25, f2, f1
    stw r4, 0x6c(r1)
    fsubs f2, f0, f31
    stw r31, 0x68(r1)
    lfd f0, 0x68(r1)
    stw r3, 0x74(r1)
    fsubs f1, f0, f31
    stw r31, 0x70(r1)
    lfd f0, 0x70(r1)
    fmadds f28, f25, f2, f1
    stw r0, 0x7c(r1)
    fsubs f1, f0, f31
    stw r31, 0x78(r1)
    lfd f0, 0x78(r1)
    fsubs f0, f0, f31
    fmadds f27, f25, f1, f0
    psq_st f30, 0x28(r1), 1, 2
    lbz r3, 0x28(r1)
    stb r3, 0x2f(r1)
    psq_st f29, 0x24(r1), 1, 2
    lbz r0, 0x24(r1)
    stb r0, 0x2e(r1)
    psq_st f28, 0x20(r1), 1, 2
    lbz r4, 0x20(r1)
    stb r4, 0x2d(r1)
    psq_st f27, 0x1c(r1), 1, 2
    lbz r5, 0x1c(r1)
    slwi r0, r0, 16
    rlwimi r0, r3, 24, 0, 7
    rlwimi r0, r4, 8, 16, 23
    stb r5, 0x2c(r1)
    rlwimi r0, r5, 0, 24, 31
    stw r0, 0x14(r28)
    lwz r0, 0x14(r28)
    addi r29, r29, 0x1
    stw r0, 0x2c(r28)
    stw r0, 0x44(r28)
    stw r0, 0x5c(r28)
L_8011E518:
    lwz r3, 0x24(r27)
    cmpw r29, r3
    blt L_8011E384
    lfd f31, lbl_8034A018
    li r29, 0x0
    lis r31, 0x4330
    b L_8011E6D0
L_8011E534:
    cmpwi r3, 0x1
    bne L_8011E54C
    lfs f1, lbl_80349FCC
    lfs f0, 0x50(r27)
    fsubs f25, f1, f0
    b L_8011E584
L_8011E54C:
    subi r0, r3, 0x1
    lis r3, 0x4330
    xoris r4, r29, 0x8000
    stw r3, 0x78(r1)
    xoris r0, r0, 0x8000
    lfd f2, lbl_8034A018
    stw r4, 0x7c(r1)
    lfd f0, 0x78(r1)
    stw r0, 0x74(r1)
    fsubs f1, f0, f2
    stw r3, 0x70(r1)
    lfd f0, 0x70(r1)
    fsubs f0, f0, f2
    fdivs f25, f1, f0
L_8011E584:
    mr r28, r30
    addi r30, r30, 0x60
    addi r3, r28, 0x14
    bl render_setup_empty_stub
    lbz r3, 0x1c(r27)
    lbz r0, 0x20(r27)
    xoris r8, r3, 0x8000
    lbz r4, 0x1d(r27)
    subf r3, r3, r0
    lbz r0, 0x21(r27)
    xoris r3, r3, 0x8000
    stw r31, 0x68(r1)
    subf r0, r4, r0
    xoris r6, r4, 0x8000
    stw r3, 0x6c(r1)
    xoris r7, r0, 0x8000
    lbz r5, 0x1e(r27)
    lfd f0, 0x68(r1)
    stw r8, 0x64(r1)
    xoris r4, r5, 0x8000
    fsubs f1, f0, f31
    lbz r0, 0x22(r27)
    stw r31, 0x60(r1)
    subf r0, r5, r0
    lbz r9, 0x1f(r27)
    lfd f0, 0x60(r1)
    stw r7, 0x5c(r1)
    xoris r5, r0, 0x8000
    fsubs f0, f0, f31
    lbz r3, 0x23(r27)
    stw r31, 0x58(r1)
    xoris r0, r9, 0x8000
    subf r3, r9, r3
    fmadds f1, f25, f1, f0
    lfd f0, 0x58(r1)
    xoris r3, r3, 0x8000
    stw r6, 0x54(r1)
    fsubs f2, f0, f31
    stw r31, 0x50(r1)
    fmuls f30, f26, f1
    lfd f0, 0x50(r1)
    stw r5, 0x4c(r1)
    fsubs f1, f0, f31
    stw r31, 0x48(r1)
    lfd f0, 0x48(r1)
    fmadds f29, f25, f2, f1
    stw r4, 0x44(r1)
    fsubs f2, f0, f31
    stw r31, 0x40(r1)
    lfd f0, 0x40(r1)
    stw r3, 0x3c(r1)
    fsubs f1, f0, f31
    stw r31, 0x38(r1)
    lfd f0, 0x38(r1)
    fmadds f28, f25, f2, f1
    stw r0, 0x34(r1)
    fsubs f1, f0, f31
    stw r31, 0x30(r1)
    lfd f0, 0x30(r1)
    fsubs f0, f0, f31
    fmadds f27, f25, f1, f0
    psq_st f30, 0x18(r1), 1, 2
    lbz r3, 0x18(r1)
    stb r3, 0x2f(r1)
    psq_st f29, 0x14(r1), 1, 2
    lbz r0, 0x14(r1)
    stb r0, 0x2e(r1)
    psq_st f28, 0x10(r1), 1, 2
    lbz r4, 0x10(r1)
    stb r4, 0x2d(r1)
    psq_st f27, 0xc(r1), 1, 2
    lbz r5, 0xc(r1)
    slwi r0, r0, 16
    rlwimi r0, r3, 24, 0, 7
    rlwimi r0, r4, 8, 16, 23
    stb r5, 0x2c(r1)
    rlwimi r0, r5, 0, 24, 31
    stw r0, 0x14(r28)
    lwz r0, 0x14(r28)
    addi r29, r29, 0x1
    stw r0, 0x2c(r28)
    stw r0, 0x44(r28)
    stw r0, 0x5c(r28)
L_8011E6D0:
    lwz r3, 0x28(r27)
    cmpw r29, r3
    blt L_8011E534
    li r3, 0x1
L_8011E6E0:
    psq_l f31, 0x108(r1), 0, 0
    lfd f31, 0x100(r1)
    psq_l f30, 0xf8(r1), 0, 0
    lfd f30, 0xf0(r1)
    psq_l f29, 0xe8(r1), 0, 0
    lfd f29, 0xe0(r1)
    psq_l f28, 0xd8(r1), 0, 0
    lfd f28, 0xd0(r1)
    psq_l f27, 0xc8(r1), 0, 0
    lfd f27, 0xc0(r1)
    psq_l f26, 0xb8(r1), 0, 0
    lfd f26, 0xb0(r1)
    psq_l f25, 0xa8(r1), 0, 0
    lfd f25, 0xa0(r1)
    lmw r27, 0x8c(r1)
    lwz r0, 0x114(r1)
    mtlr r0
    addi r1, r1, 0x110
    blr
}
