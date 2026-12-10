typedef unsigned int u32;

/* Whole-function asm: Dolphin SDK OSCache routine;
   C cannot emit the cache-block / special-register instructions. */
asm void LCDisable(void) {
    nofralloc
    lis r3, 0xe000
    li r4, 0x200
    mtctr r4
L_80232F80:
    dcbi r0, r3
    addi r3, r3, 0x20
    bdnz L_80232F80
    mfspr r4, 920 /* HID2 */
    rlwinm r4, r4, 0, 4, 2
    mtspr 920, r4 /* HID2 */
    blr
}
