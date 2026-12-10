typedef unsigned int u32;

/* Hand-written 32-byte block copy (see note.md): dcbz destination, dcbt
 * source+32, four 8-byte FPR transfers per block. */
asm void block_copy_32_byte_blocks(void *destination, const void *source, u32 blocks) {
    nofralloc
    cmpwi r5, 0x0
    blelr
    cmplw r3, r4
    bne L_802AC6A8
    blr
L_802AC6A8:
    li r6, 0x8
    li r7, 0x28
    mtctr r5
    subi r4, r4, 0x8
    subi r5, r3, 0x8
L_802AC6BC:
    dcbz r6, r5
    dcbt r7, r4
    lfdu f0, 0x8(r4)
    lfdu f1, 0x8(r4)
    lfdu f2, 0x8(r4)
    lfdu f3, 0x8(r4)
    stfdu f0, 0x8(r5)
    stfdu f1, 0x8(r5)
    stfdu f2, 0x8(r5)
    stfdu f3, 0x8(r5)
    bdnz L_802AC6BC
    blr
}
