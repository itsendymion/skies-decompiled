typedef unsigned int u32;
typedef float f32;
typedef f32 Mtx[3][4];
typedef struct { f32 x, y, z; } Vec;
typedef struct { f32 x, y, z, w; } Quaternion;

extern const float lbl_8034C7C4;
extern const float lbl_8034C7C0;

/* Whole-function asm: Dolphin SDK MTX paired-single
   routine (PSMTXTrans); C cannot emit the psq_l/psq_st/ps_* sequence. */
asm void fn_80238FB4(Mtx m, f32 xT, f32 yT, f32 zT) {
    nofralloc
    lfs f0, lbl_8034C7C4
    lfs f4, lbl_8034C7C0
    stfs f1, 0xc(r3)
    stfs f2, 0x1c(r3)
    psq_st f0, 0x4(r3), 0, 0
    psq_st f0, 0x20(r3), 0, 0
    stfs f0, 0x10(r3)
    stfs f4, 0x14(r3)
    stfs f0, 0x18(r3)
    stfs f4, 0x28(r3)
    stfs f3, 0x2c(r3)
    stfs f4, 0x0(r3)
    blr
}
