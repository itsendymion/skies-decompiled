typedef unsigned int u32;

/* Whole-function asm: Dolphin SDK ppcarch register
   accessor; C cannot emit the special-register move. */
asm void PPCMtwpar(u32 value) {
    nofralloc
    mtspr 921, r3 /* WPAR */
    blr
}
