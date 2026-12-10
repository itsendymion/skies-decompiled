typedef unsigned int u32;

/* Whole-function asm: Dolphin SDK ppcarch register
   accessor; C cannot emit the special-register move. */
asm void PPCMthid2(u32 value) {
    nofralloc
    mtspr 920, r3 /* HID2 */
    blr
}
