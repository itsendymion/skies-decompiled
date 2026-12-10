typedef struct Vec { float x, y, z; } Vec;
extern const float lbl_8034C7E0, lbl_8034C7E4;

/* Hand-written retail paired-single vector arithmetic.
 * */
asm void fn_802393C8(const Vec *input, Vec *output)
{
    nofralloc
    lfs f0, lbl_8034C7E0
    lfs f1, lbl_8034C7E4
    psq_l f2, 0x0(r3), 0, 0
    ps_mul f5, f2, f2
    psq_l f3, 0x8(r3), 1, 0
    ps_madd f4, f3, f3, f5
    ps_sum0 f4, f4, f3, f5
    frsqrte f5, f4
    fmuls f6, f5, f5
    fmuls f0, f5, f0
    fnmsubs f6, f6, f4, f1
    fmuls f5, f6, f0
    ps_muls0 f2, f2, f5
    psq_st f2, 0x0(r4), 0, 0
    ps_muls0 f3, f3, f5
    psq_st f3, 0x8(r4), 1, 0
    blr
}
