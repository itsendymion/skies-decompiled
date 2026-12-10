typedef unsigned int u32;
typedef float f32;

/* Current 3x4 transform matrix (row-major, f32[3][4]). */
extern f32 (*matrix_stack_top)[4];

/* Whole-function asm: paired-single position/normal transform with every FPR saved by
   hand and the matrix held in f6-f9/f30-f31, which C cannot emit. */
asm void vertex_transform_position_normal_records_copy(u32 count, f32 *dst, const f32 *src) {
    nofralloc
    stwu r1, -0x130(r1)
    stfd f31, 0x120(r1)
    psq_st f31, 0x128(r1), 0, 0
    stfd f30, 0x110(r1)
    psq_st f30, 0x118(r1), 0, 0
    stfd f29, 0x100(r1)
    psq_st f29, 0x108(r1), 0, 0
    stfd f28, 0xf0(r1)
    psq_st f28, 0xf8(r1), 0, 0
    stfd f27, 0xe0(r1)
    psq_st f27, 0xe8(r1), 0, 0
    stfd f26, 0xd0(r1)
    psq_st f26, 0xd8(r1), 0, 0
    stfd f25, 0xc0(r1)
    psq_st f25, 0xc8(r1), 0, 0
    stfd f24, 0xb0(r1)
    psq_st f24, 0xb8(r1), 0, 0
    stfd f23, 0xa0(r1)
    psq_st f23, 0xa8(r1), 0, 0
    stfd f22, 0x90(r1)
    psq_st f22, 0x98(r1), 0, 0
    stfd f21, 0x80(r1)
    psq_st f21, 0x88(r1), 0, 0
    stfd f20, 0x70(r1)
    psq_st f20, 0x78(r1), 0, 0
    stfd f19, 0x60(r1)
    psq_st f19, 0x68(r1), 0, 0
    stfd f18, 0x50(r1)
    psq_st f18, 0x58(r1), 0, 0
    stfd f17, 0x40(r1)
    psq_st f17, 0x48(r1), 0, 0
    stfd f16, 0x30(r1)
    psq_st f16, 0x38(r1), 0, 0
    stfd f15, 0x20(r1)
    psq_st f15, 0x28(r1), 0, 0
    stfd f14, 0x10(r1)
    psq_st f14, 0x18(r1), 0, 0
    lwz r6, matrix_stack_top
    li r0, 0x1c
    psq_l f6, 0x0(r6), 0, 0
    psq_l f7, 0x8(r6), 0, 0
    psq_l f8, 0x10(r6), 0, 0
    psq_l f9, 0x18(r6), 0, 0
    psq_l f31, 0x20(r6), 0, 0
    psq_l f30, 0x28(r6), 0, 0
    mtctr r3
L_802A5DD8:
    dcbt r5, r0
    psq_l f29, 0x0(r5), 0, 0
    ps_mul f0, f6, f29
    ps_mul f1, f8, f29
    psq_l f28, 0x8(r5), 1, 0
    ps_mul f2, f31, f29
    ps_madd f3, f7, f28, f0
    psq_l f29, 0xc(r5), 0, 0
    ps_madd f4, f9, f28, f1
    ps_madd f5, f30, f28, f2
    ps_sum0 f3, f3, f3, f3
    psq_st f3, 0x0(r4), 1, 0
    ps_sum0 f4, f4, f4, f4
    ps_sum0 f5, f5, f5, f5
    psq_st f4, 0x4(r4), 1, 0
    ps_mul f10, f6, f29
    psq_st f5, 0x8(r4), 1, 0
    ps_mul f11, f8, f29
    ps_mul f12, f31, f29
    psq_l f28, 0x14(r5), 1, 0
    ps_sum0 f10, f10, f10, f10
    ps_sum0 f11, f11, f11, f11
    ps_sum0 f12, f12, f12, f12
    ps_madd f13, f7, f28, f10
    psq_st f13, 0xc(r4), 1, 0
    ps_madd f14, f9, f28, f11
    ps_madd f15, f30, f28, f12
    psq_st f14, 0x10(r4), 1, 0
    lwz r3, 0x18(r5)
    stw r3, 0x18(r4)
    psq_st f15, 0x14(r4), 1, 0
    addi r4, r4, 0x1c
    addi r5, r5, 0x1c
    bdnz L_802A5DD8
    psq_l f31, 0x128(r1), 0, 0
    lfd f31, 0x120(r1)
    psq_l f30, 0x118(r1), 0, 0
    lfd f30, 0x110(r1)
    psq_l f29, 0x108(r1), 0, 0
    lfd f29, 0x100(r1)
    psq_l f28, 0xf8(r1), 0, 0
    lfd f28, 0xf0(r1)
    psq_l f27, 0xe8(r1), 0, 0
    lfd f27, 0xe0(r1)
    psq_l f26, 0xd8(r1), 0, 0
    lfd f26, 0xd0(r1)
    psq_l f25, 0xc8(r1), 0, 0
    lfd f25, 0xc0(r1)
    psq_l f24, 0xb8(r1), 0, 0
    lfd f24, 0xb0(r1)
    psq_l f23, 0xa8(r1), 0, 0
    lfd f23, 0xa0(r1)
    psq_l f22, 0x98(r1), 0, 0
    lfd f22, 0x90(r1)
    psq_l f21, 0x88(r1), 0, 0
    lfd f21, 0x80(r1)
    psq_l f20, 0x78(r1), 0, 0
    lfd f20, 0x70(r1)
    psq_l f19, 0x68(r1), 0, 0
    lfd f19, 0x60(r1)
    psq_l f18, 0x58(r1), 0, 0
    lfd f18, 0x50(r1)
    psq_l f17, 0x48(r1), 0, 0
    lfd f17, 0x40(r1)
    psq_l f16, 0x38(r1), 0, 0
    lfd f16, 0x30(r1)
    psq_l f15, 0x28(r1), 0, 0
    lfd f15, 0x20(r1)
    psq_l f14, 0x18(r1), 0, 0
    lfd f14, 0x10(r1)
    addi r1, r1, 0x130
    blr
}
