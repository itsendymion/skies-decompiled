typedef unsigned int u32;

/* Whole-function asm: Dolphin SDK ppcarch register
   accessor; C cannot emit the special-register move. */
asm void PPCMtl2cr(u32 value) {
    nofralloc
    mtspr 1017, r3 /* L2CR */
    blr
}
