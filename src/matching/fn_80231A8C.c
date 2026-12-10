typedef unsigned int u32;

/* Whole-function asm: Dolphin SDK ppcarch register
   accessor; C cannot emit the special-register move. */
asm u32 fn_80231A8C(void) {
    nofralloc
    sync
    mfspr r3, 921 /* WPAR */
    blr
}
