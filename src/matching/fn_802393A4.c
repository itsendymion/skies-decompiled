typedef struct Vec { float x, y, z; } Vec;

/* Hand-written retail paired-single vector subtraction.
 * X/Y are stored before Z is loaded; exact input/output alias is supported. */
asm void fn_802393A4(const Vec *first, const Vec *second, Vec *output)
{
    nofralloc
    psq_l f2, 0x0(r3), 0, 0
    psq_l f4, 0x0(r4), 0, 0
    ps_sub f6, f2, f4
    psq_st f6, 0x0(r5), 0, 0
    psq_l f3, 0x8(r3), 1, 0
    psq_l f5, 0x8(r4), 1, 0
    ps_sub f7, f3, f5
    psq_st f7, 0x8(r5), 1, 0
    blr
}
