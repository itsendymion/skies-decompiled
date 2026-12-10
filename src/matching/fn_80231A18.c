typedef unsigned int u32;

/* Whole-function asm: Dolphin SDK PPCSync, a bare
   system call (sc); C cannot emit it. */
asm void fn_80231A18(void) {
    nofralloc
    sc
    blr
}
