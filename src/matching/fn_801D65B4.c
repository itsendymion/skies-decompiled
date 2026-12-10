typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

/* Whole-function asm: the body converts through the
   GQR2 u8 fast casts (psq_l/psq_st, qr2), which C cannot emit.
   C reference: out[0] = (u8)(top byte * alpha); out[1..3] = (u8)(byte * rgb). */
asm void packed_colour_scale_bytes(u32 color, u8 *out, f32 rgb, f32 alpha) {
    nofralloc
    stwu r1, -0x30(r1)
    srwi r6, r3, 24
    extrwi r5, r3, 8, 8
    extrwi r0, r3, 8, 16
    stb r6, 0x18(r1)
    stb r5, 0x19(r1)
    stb r0, 0x1a(r1)
    stb r3, 0x1b(r1)
    psq_l f0, 0x18(r1), 1, 2
    stfs f0, 0x1c(r1)
    psq_l f3, 0x19(r1), 1, 2
    stfs f3, 0x20(r1)
    psq_l f6, 0x1a(r1), 1, 2
    stfs f6, 0x24(r1)
    psq_l f7, 0x1b(r1), 1, 2
    frsp f5, f0
    frsp f4, f3
    frsp f0, f7
    stfs f7, 0x28(r1)
    fmuls f5, f5, f2
    frsp f3, f6
    fmuls f4, f4, f1
    fmuls f0, f0, f1
    stfs f5, 0x1c(r1)
    fmuls f2, f3, f1
    stfs f4, 0x20(r1)
    stfs f2, 0x24(r1)
    stfs f0, 0x28(r1)
    psq_st f5, 0x14(r1), 1, 2
    lbz r0, 0x14(r1)
    stb r0, 0x0(r4)
    psq_st f4, 0x10(r1), 1, 2
    lbz r0, 0x10(r1)
    stb r0, 0x1(r4)
    psq_st f2, 0xc(r1), 1, 2
    lbz r0, 0xc(r1)
    stb r0, 0x2(r4)
    psq_st f0, 0x8(r1), 1, 2
    lbz r0, 0x8(r1)
    stb r0, 0x3(r4)
    addi r1, r1, 0x30
    blr
}
