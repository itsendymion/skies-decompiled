typedef unsigned int u32;

/* Whole-function asm: Dolphin SDK OS routine; C
   cannot emit the machine-state / time-base / special-register instructions. */
asm int OSRestoreInterrupts(int level) {
    nofralloc
    cmpwi r3, 0x0
    mfmsr r4
    beq L_802355B0
    ori r5, r4, 0x8000
    b L_802355B4
L_802355B0:
    rlwinm r5, r4, 0, 17, 15
L_802355B4:
    mtmsr r5
    extrwi r3, r4, 1, 16
    blr
}
