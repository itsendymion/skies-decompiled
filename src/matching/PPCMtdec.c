typedef unsigned int u32;

/* Whole-function asm: Dolphin SDK ppcarch register
   accessor; C cannot emit the special-register move. */
asm void PPCMtdec(u32 value) {
    nofralloc
    mtdec r3
    blr
}
