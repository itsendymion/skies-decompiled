typedef unsigned int u32;
typedef float f32;
typedef f32 Mtx[3][4];
typedef struct { f32 x, y, z; } Vec;
typedef struct { f32 x, y, z, w; } Quaternion;

extern const float lbl_8034C7C4;
extern const float lbl_8034C7C0;

/* Whole-function asm: Dolphin SDK MTX paired-single
   routine (PSMTXIdentity); C cannot emit the psq_l/psq_st/ps_* sequence. */
asm void fn_80238B00(Mtx m) {
    nofralloc
    lfs f0, lbl_8034C7C4
    lfs f1, lbl_8034C7C0
    psq_st f0, 0x8(r3), 0, 0
    ps_merge01 f2, f0, f1
    psq_st f0, 0x18(r3), 0, 0
    ps_merge10 f1, f1, f0
    psq_st f0, 0x20(r3), 0, 0
    psq_st f2, 0x10(r3), 0, 0
    psq_st f1, 0x0(r3), 0, 0
    psq_st f1, 0x28(r3), 0, 0
    blr
}
