typedef unsigned char u8;
typedef float f32;

/* Whole-function asm: programs GQR1 for u8 with scale 8 and converts through
   quantised psq_l, which C cannot emit. */
asm void colour_unpack_rgba_to_argb(const u8 *bytes, f32 *color) {
    nofralloc
    li r0, 0x804
    oris r0, r0, 0x804
    mtspr 913, r0 /* GQR1 */
    psq_l f0, 0x3(r3), 1, 1
    stfs f0, 0x0(r4)
    psq_l f0, 0x0(r3), 0, 1
    psq_st f0, 0x4(r4), 0, 0
    psq_l f0, 0x2(r3), 1, 1
    stfs f0, 0xc(r4)
    blr
}
