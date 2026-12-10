typedef unsigned int u32;

/* Whole-function asm: Dolphin SDK OS routine; C
   cannot emit the machine-state / time-base / special-register instructions. */
asm long long OSGetTime(void) {
    nofralloc
L_entry:
    mftb r3, 269
    mftb r4, 268
    mftb r5, 269
    cmpw r3, r5
    bne L_entry
    blr
}
