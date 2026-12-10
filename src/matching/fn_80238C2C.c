typedef unsigned int u32;
typedef float f32;
typedef f32 Mtx[3][4];
typedef struct { f32 x, y, z; } Vec;
typedef struct { f32 x, y, z, w; } Quaternion;

extern const float lbl_8034C7C4;

/* Whole-function asm: Dolphin SDK MTX paired-single
   routine (PSMTXTranspose); C cannot emit the psq_l/psq_st/ps_* sequence. */
asm void fn_80238C2C(const Mtx src, Mtx xpose) {
    nofralloc
    lfs f0, lbl_8034C7C4
    psq_l f1, 0x0(r3), 0, 0
    stfs f0, 0x2c(r4)
    psq_l f2, 0x10(r3), 0, 0
    ps_merge00 f4, f1, f2
    psq_l f3, 0x8(r3), 1, 0
    ps_merge11 f5, f1, f2
    psq_l f2, 0x18(r3), 1, 0
    psq_st f4, 0x0(r4), 0, 0
    psq_l f1, 0x20(r3), 0, 0
    ps_merge00 f2, f3, f2
    psq_st f5, 0x10(r4), 0, 0
    ps_merge00 f4, f1, f0
    psq_st f2, 0x20(r4), 0, 0
    ps_merge10 f5, f1, f0
    psq_st f4, 0x8(r4), 0, 0
    lfs f3, 0x28(r3)
    psq_st f5, 0x18(r4), 0, 0
    stfs f3, 0x28(r4)
    blr
}
