typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

extern const float lbl_80348D88;

/* Whole-function asm: the conversion goes through the
   GQR2 u8 fast cast (psq_l qr2), which C cannot emit.
   */
asm f32 alpha_to_unit_float(u8 value) {
    nofralloc
    stwu r1, -0x10(r1)
    stb r3, 0x8(r1)
    psq_l f1, 0x8(r1), 1, 2
    lfs f0, lbl_80348D88
    fmuls f1, f1, f0
    addi r1, r1, 0x10
    blr
}
