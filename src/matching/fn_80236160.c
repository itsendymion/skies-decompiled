typedef unsigned int u32;

/* Whole-function asm: Dolphin SDK OS routine; C
   cannot emit the machine-state / time-base / special-register instructions. */
asm void fn_80236160(u32 addr) {
    nofralloc
    sync
    isync
    mtlr r3
    blr
}
