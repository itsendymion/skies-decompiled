typedef unsigned int u32;

/* Whole-function asm: Dolphin SDK OS routine; C
   cannot emit the machine-state / time-base / special-register instructions. */
asm u32 OSGetTick(void) {
    nofralloc
    mftb r3, 268
    blr
}
