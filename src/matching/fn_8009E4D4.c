typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

extern const float lbl_80348D74;
extern const float lbl_80348D84;

/* Whole-function asm: the conversion goes through the
   GQR2 u8 fast cast (psq_st qr2), which C cannot emit.
   */
asm u8 negative_float_to_alpha(f32 value) {
    nofralloc
    lfs f0, lbl_80348D74
    lfs f2, lbl_80348D84
    fadds f0, f0, f1
    stwu r1, -0x10(r1)
    fmuls f1, f2, f0
    psq_st f1, 0x8(r1), 1, 2
    lbz r3, 0x8(r1)
    addi r1, r1, 0x10
    blr
}
