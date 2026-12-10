typedef unsigned int u32;
typedef float f32;
typedef f32 Mtx[3][4];
typedef struct { f32 x, y, z; } Vec;
typedef struct { f32 x, y, z, w; } Quaternion;

extern const float lbl_8034C7C4;
extern const float lbl_8034C7C0;

/* Whole-function asm: Dolphin SDK MTX paired-single
   routine (PSMTXRotTrig); C cannot emit the psq_l/psq_st/ps_* sequence. */
asm void fn_80238DE4(Mtx m, char axis, f32 sinA, f32 cosA) {
    nofralloc
    frsp f5, f1
    frsp f4, f2
    lfs f0, lbl_8034C7C4
    lfs f1, lbl_8034C7C0
    ori r0, r4, 0x20
    ps_neg f2, f5
    cmplwi r0, 0x78
    beq L_80238E18
    cmplwi r0, 0x79
    beq L_80238E40
    cmplwi r0, 0x7a
    beq L_80238E6C
    b L_80238E90
L_80238E18:
    psq_st f1, 0x0(r3), 1, 0
    psq_st f0, 0x4(r3), 0, 0
    ps_merge00 f3, f5, f4
    psq_st f0, 0xc(r3), 0, 0
    ps_merge00 f1, f4, f2
    psq_st f0, 0x1c(r3), 0, 0
    psq_st f0, 0x2c(r3), 1, 0
    psq_st f3, 0x24(r3), 0, 0
    psq_st f1, 0x14(r3), 0, 0
    b L_80238E90
L_80238E40:
    ps_merge00 f3, f4, f0
    ps_merge00 f1, f0, f1
    psq_st f0, 0x18(r3), 0, 0
    psq_st f3, 0x0(r3), 0, 0
    ps_merge00 f2, f2, f0
    ps_merge00 f0, f5, f0
    psq_st f3, 0x28(r3), 0, 0
    psq_st f1, 0x10(r3), 0, 0
    psq_st f0, 0x8(r3), 0, 0
    psq_st f2, 0x20(r3), 0, 0
    b L_80238E90
L_80238E6C:
    psq_st f0, 0x8(r3), 0, 0
    ps_merge00 f3, f5, f4
    ps_merge00 f2, f4, f2
    psq_st f0, 0x18(r3), 0, 0
    psq_st f0, 0x20(r3), 0, 0
    ps_merge00 f1, f1, f0
    psq_st f3, 0x10(r3), 0, 0
    psq_st f2, 0x0(r3), 0, 0
    psq_st f1, 0x28(r3), 0, 0
L_80238E90:
    blr
}
