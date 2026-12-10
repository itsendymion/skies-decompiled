typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

extern const float lbl_8034BDE0;

/* Whole-function asm: the conversion goes through the
   GQR2 u8 fast cast (psq_l qr2), which C cannot emit.
   */
asm void packed_colour_to_scaled_floats(u32 color, f32 *out, f32 rgb, f32 alpha) {
    nofralloc
    stwu r1, -0x10(r1)
    srwi r6, r3, 24
    extrwi r5, r3, 8, 8
    extrwi r0, r3, 8, 16
    stb r6, 0x8(r1)
    stb r5, 0x9(r1)
    stb r0, 0xa(r1)
    stb r3, 0xb(r1)
    psq_l f0, 0x8(r1), 1, 2
    stfs f0, 0x0(r4)
    psq_l f0, 0x9(r1), 1, 2
    stfs f0, 0x4(r4)
    psq_l f0, 0xa(r1), 1, 2
    stfs f0, 0x8(r4)
    psq_l f0, 0xb(r1), 1, 2
    lfs f3, lbl_8034BDE0
    stfs f0, 0xc(r4)
    lfs f0, 0x0(r4)
    fdivs f0, f0, f3
    fmuls f0, f2, f0
    stfs f0, 0x0(r4)
    lfs f0, 0x4(r4)
    fdivs f0, f0, f3
    fmuls f0, f1, f0
    stfs f0, 0x4(r4)
    lfs f0, 0x8(r4)
    fdivs f0, f0, f3
    fmuls f0, f1, f0
    stfs f0, 0x8(r4)
    lfs f0, 0xc(r4)
    fdivs f0, f0, f3
    fmuls f0, f1, f0
    stfs f0, 0xc(r4)
    addi r1, r1, 0x10
    blr
}
