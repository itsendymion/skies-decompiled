typedef unsigned int u32;

/* Whole-function asm: Dolphin SDK PPCHalt, a sync
   followed by an endless nop loop; C cannot emit sync. */
asm void PPCHalt(void) {
    nofralloc
    sync
L_80231A24:
    nop
    li r3, 0x0
    nop
    b L_80231A24
}
