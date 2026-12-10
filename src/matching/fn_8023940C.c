typedef struct Vec { float x, y, z; } Vec;

/* Hand-written retail paired-single vector arithmetic.
 * */
asm float fn_8023940C(const Vec *input)
{
    nofralloc
    psq_l f0, 0x0(r3), 0, 0
    ps_mul f0, f0, f0
    lfs f1, 0x8(r3)
    ps_madd f1, f1, f1, f0
    ps_sum0 f1, f1, f0, f0
    blr
}
