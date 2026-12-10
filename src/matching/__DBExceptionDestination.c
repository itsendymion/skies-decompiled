typedef unsigned int u32;

extern void fn_80238A3C();

/* Whole-function asm: Dolphin SDK OS routine; C
   cannot emit the machine-state / time-base / special-register instructions. */
asm void __DBExceptionDestination(void) {
    nofralloc
    mfmsr r3
    ori r3, r3, 0x30
    mtmsr r3
    b fn_80238A3C
}
