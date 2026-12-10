typedef unsigned int u32;

/* Whole-function asm: Dolphin SDK ppcarch register
   accessor; C cannot emit the special-register move. */
asm u32 PPCMfmsr(void) {
    nofralloc
    mfmsr r3
    blr
}
