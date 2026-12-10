typedef struct Vec { float x, y, z; } Vec;
extern const float lbl_8034C7E0, lbl_8034C7E4;

/* Hand-written retail paired-single vector arithmetic.
 * */
asm float fn_80239424(const Vec *input)
{
    nofralloc
    lfs f4, lbl_8034C7E0
    psq_l f0, 0x0(r3), 0, 0
    ps_mul f0, f0, f0
    lfs f1, 0x8(r3)
    fsubs f2, f4, f4
    ps_madd f1, f1, f1, f0
    ps_sum0 f1, f1, f0, f0
    fcmpu cr0, f1, f2
    beq L_80239464
    frsqrte f0, f1
    lfs f3, lbl_8034C7E4
    fmuls f2, f0, f0
    fmuls f0, f0, f4
    fnmsubs f2, f2, f1, f3
    fmuls f0, f2, f0
    fmuls f1, f1, f0
    L_80239464:
    blr
}
