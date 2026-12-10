typedef unsigned int u32;

/* Whole-function asm: Dolphin SDK ppcarch register
   accessor; C cannot emit the special-register move. */
asm void PPCMtmsr(u32 value) {
    nofralloc
    mtmsr r3
    blr
}
