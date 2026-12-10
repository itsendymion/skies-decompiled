typedef unsigned int u32;

/* Whole-function asm: Dolphin SDK ppcarch register
   accessor; C cannot emit the special-register move. */
asm u32 PPCMfhid0(void) {
    nofralloc
    mfspr r3, 1008 /* HID0 */
    blr
}
