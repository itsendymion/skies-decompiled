typedef unsigned int u32;

/* Whole-function asm: Dolphin SDK ppcarch register
   accessor; C cannot emit the special-register move. */
asm void fn_802319F8(u32 value) {
    nofralloc
    mtspr 1008, r3 /* HID0 */
    blr
}
