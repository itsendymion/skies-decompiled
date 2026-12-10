typedef unsigned int u32;
typedef float f32;

/* Current 3x4 transform matrix (row-major, f32[3][4]). */
extern f32 (*matrix_stack_top)[4];

/* Whole-function asm: paired-single matrix transform (ps_mul/ps_madd/ps_sum0 with the
   matrix held in f6-f11 across the loop), which C cannot emit.
   */
asm void vertex_transform_points_copy(u32 count, f32 *dst, const f32 *src) {
    nofralloc
    lwz r6, matrix_stack_top
    li r0, 0x10
    psq_l f6, 0x0(r6), 0, 0
    psq_l f7, 0x8(r6), 0, 0
    psq_l f8, 0x10(r6), 0, 0
    psq_l f9, 0x18(r6), 0, 0
    psq_l f10, 0x20(r6), 0, 0
    psq_l f11, 0x28(r6), 0, 0
    mtctr r3
L_802A5AF4:
    dcbt r5, r0
    psq_l f12, 0x0(r5), 0, 0
    ps_mul f0, f6, f12
    ps_mul f1, f8, f12
    psq_l f13, 0x8(r5), 1, 0
    ps_mul f2, f10, f12
    ps_madd f3, f7, f13, f0
    ps_madd f4, f9, f13, f1
    ps_madd f5, f11, f13, f2
    ps_sum0 f3, f3, f3, f3
    psq_st f3, 0x0(r4), 1, 0
    ps_sum0 f4, f4, f4, f4
    psq_st f4, 0x4(r4), 1, 0
    ps_sum0 f5, f5, f5, f5
    psq_st f5, 0x8(r4), 1, 0
    lwz r3, 0xc(r5)
    addi r5, r5, 0x10
    stw r3, 0xc(r4)
    addi r4, r4, 0x10
    bdnz L_802A5AF4
    blr
}
