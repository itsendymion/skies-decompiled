typedef unsigned int u32;
typedef float f32;
typedef f32 Mtx[3][4];
typedef struct { f32 x, y, z; } Vec;
typedef struct { f32 x, y, z, w; } Quaternion;

extern const float lbl_8034C7C8;
extern const float lbl_8034C7CC;

/* Whole-function asm: Dolphin SDK MTX paired-single
   routine (__PSMTXRotAxisRadInternal); C cannot emit the psq_l/psq_st/ps_* sequence. */
asm void fn_80238E94(Mtx m, const Vec *axis, f32 sinA, f32 cosA) {
    nofralloc
    lfs f10, lbl_8034C7C8
    lfs f9, lbl_8034C7CC
    frsp f11, f2
    psq_l f2, 0x0(r4), 0, 0
    frsp f12, f1
    lfs f3, 0x8(r4)
    ps_mul f4, f2, f2
    fadds f8, f10, f10
    ps_madd f5, f3, f3, f4
    fsubs f1, f10, f10
    ps_sum0 f6, f5, f3, f4
    fsubs f0, f8, f11
    frsqrte f7, f6
    fmuls f4, f7, f7
    fmuls f5, f7, f10
    fnmsubs f4, f4, f6, f9
    fmuls f7, f4, f5
    ps_merge00 f11, f11, f11
    ps_muls0 f2, f2, f7
    ps_muls0 f3, f3, f7
    ps_muls0 f6, f2, f0
    ps_muls0 f10, f2, f12
    ps_muls0 f7, f3, f0
    ps_muls1 f5, f6, f2
    ps_muls0 f4, f6, f2
    ps_muls0 f6, f6, f3
    fnmsubs f0, f3, f12, f5
    fmadds f8, f3, f12, f5
    ps_neg f2, f10
    ps_sum0 f9, f6, f1, f10
    ps_sum0 f4, f4, f0, f11
    ps_sum1 f5, f11, f8, f5
    ps_sum0 f0, f2, f1, f6
    psq_st f9, 0x8(r3), 0, 0
    ps_sum0 f2, f6, f6, f2
    psq_st f4, 0x0(r3), 0, 0
    ps_muls0 f7, f7, f3
    psq_st f5, 0x10(r3), 0, 0
    ps_sum1 f6, f10, f2, f6
    psq_st f0, 0x18(r3), 0, 0
    ps_sum0 f7, f7, f1, f11
    psq_st f6, 0x20(r3), 0, 0
    psq_st f7, 0x28(r3), 0, 0
    blr
}
