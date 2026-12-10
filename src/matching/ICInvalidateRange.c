typedef unsigned int u32;

/* Whole-function asm: Dolphin SDK OSCache routine;
   C cannot emit the cache-block / special-register instructions. */
asm void ICInvalidateRange(void *addr, u32 nBytes) {
    nofralloc
    cmplwi r4, 0x0
    blelr
    clrlwi r5, r3, 27
    add r4, r4, r5
    addi r4, r4, 0x1f
    srwi r4, r4, 5
    mtctr r4
L_80232F38:
    icbi r0, r3
    addi r3, r3, 0x20
    bdnz L_80232F38
    sync
    isync
    blr
}
