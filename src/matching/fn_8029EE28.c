typedef unsigned char u8;
typedef float f32;

/* Whole-function asm: programs GQR1 for u8 with scale 8 and converts through
   quantised psq_st, which C cannot emit. */
asm void colour_pack_argb_to_rgba(const f32 *color, u8 *bytes) {
    nofralloc
    li r0, 0x804
    oris r0, r0, 0x804
    mtspr 913, r0 /* GQR1 */
    lfs f0, 0x0(r3)
    psq_st f0, 0x3(r4), 1, 1
    psq_l f0, 0x4(r3), 0, 0
    psq_st f0, 0x0(r4), 0, 1
    lfs f0, 0xc(r3)
    psq_st f0, 0x2(r4), 1, 1
    blr
}
