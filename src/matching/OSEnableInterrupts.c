typedef unsigned int u32;

/* Whole-function asm: Dolphin SDK OS routine; C
   cannot emit the machine-state / time-base / special-register instructions. */
asm int OSEnableInterrupts(void) {
    nofralloc
    mfmsr r3
    ori r4, r3, 0x8000
    mtmsr r4
    extrwi r3, r3, 1, 16
    blr
}
