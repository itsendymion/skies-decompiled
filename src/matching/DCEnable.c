typedef unsigned int u32;

/* Whole-function asm: Dolphin SDK OSCache routine;
   C cannot emit the cache-block / special-register instructions. */
asm void DCEnable(void) {
    nofralloc
    sync
    mfspr r3, 1008 /* HID0 */
    ori r3, r3, 0x4000
    mtspr 1008, r3 /* HID0 */
    blr
}
