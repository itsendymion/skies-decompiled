typedef unsigned int u32;
typedef float f32;
typedef f32 Mtx[3][4];
typedef struct { f32 x, y, z; } Vec;
typedef struct { f32 x, y, z, w; } Quaternion;

extern const float lbl_8034C7C4;

/* Whole-function asm: Dolphin SDK MTX paired-single
   routine (PSMTXScale); C cannot emit the psq_l/psq_st/ps_* sequence. */
asm void fn_80238FE8(Mtx m, f32 xS, f32 yS, f32 zS) {
    nofralloc
    lfs f0, lbl_8034C7C4
    stfs f1, 0x0(r3)
    psq_st f0, 0x4(r3), 0, 0
    psq_st f0, 0xc(r3), 0, 0
    stfs f2, 0x14(r3)
    psq_st f0, 0x18(r3), 0, 0
    psq_st f0, 0x20(r3), 0, 0
    stfs f3, 0x28(r3)
    stfs f0, 0x2c(r3)
    blr
}
