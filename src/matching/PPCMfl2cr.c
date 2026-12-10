typedef unsigned int u32;

/* Whole-function asm: Dolphin SDK ppcarch register
   accessor; C cannot emit the special-register move. */
asm u32 PPCMfl2cr(void) {
    nofralloc
    mfspr r3, 1017 /* L2CR */
    blr
}
