typedef struct Vec { float x, y, z; } Vec;

/* Hand-written retail paired-single vector arithmetic.
 * */
asm float fn_80239468(const Vec *first, const Vec *second)
{
    nofralloc
    psq_l f2, 0x4(r3), 0, 0
    psq_l f3, 0x4(r4), 0, 0
    ps_mul f2, f2, f3
    psq_l f5, 0x0(r3), 0, 0
    psq_l f4, 0x0(r4), 0, 0
    ps_madd f3, f5, f4, f2
    ps_sum0 f1, f3, f2, f2
    blr
}
