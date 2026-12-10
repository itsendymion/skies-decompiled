typedef struct Fn801D61F4Source Fn801D61F4Source;

extern void *arena_allocate_list2(unsigned long size);
extern const float lbl_8034BDE4;
extern unsigned char static_frame_table[];

/* Whole-function asm: every float -> s16 result is
   stored through the GQR5 fast cast (psq_st, qr5), which C cannot emit.
   */
asm void *sprite_frame_table_build_small(Fn801D61F4Source *source) {
    nofralloc
    stwu r1, -0x90(r1)
    mflr r0
    stw r0, 0x94(r1)
    stfd f31, 0x80(r1)
    psq_st f31, 0x88(r1), 0, 0
    stfd f30, 0x70(r1)
    psq_st f30, 0x78(r1), 0, 0
    stfd f29, 0x60(r1)
    psq_st f29, 0x68(r1), 0, 0
    stfd f28, 0x50(r1)
    psq_st f28, 0x58(r1), 0, 0
    stfd f27, 0x40(r1)
    psq_st f27, 0x48(r1), 0, 0
    stfd f26, 0x30(r1)
    psq_st f26, 0x38(r1), 0, 0
    stw r31, 0x2c(r1)
    mr r31, r3
    lwz r0, 0x8(r3)
    cmplwi r0, 0xf
    bgt L_801D6250
    lis r3, static_frame_table@ha
    addi r3, r3, static_frame_table@l
    b L_801D6258
L_801D6250:
    mulli r3, r0, 0x14
    bl arena_allocate_list2
L_801D6258:
    lfs f3, lbl_8034BDE4
    mr r7, r3
    li r8, 0x0
    li r6, 0x0
    b L_801D6348
L_801D626C:
    lwz r0, 0x4(r31)
    lwz r4, 0x0(r31)
    add r5, r0, r6
    lwz r0, 0x0(r5)
    lfs f4, 0xc(r5)
    lfs f2, 0x4(r5)
    mulli r0, r0, 0x14
    lfs f1, 0x10(r5)
    lfs f0, 0x8(r5)
    fsubs f31, f4, f2
    add r9, r4, r0
    fsubs f30, f1, f0
    psq_st f31, 0x10(r1), 1, 5
    lha r0, 0x10(r1)
    sth r0, 0xa(r1)
    psq_st f30, 0xc(r1), 1, 5
    lha r5, 0xc(r1)
    sth r0, 0x0(r7)
    sth r5, 0x2(r7)
    lha r4, 0x0(r7)
    sth r5, 0x8(r1)
    srwi r0, r4, 31
    add r0, r0, r4
    srawi r0, r0, 1
    sth r0, 0x4(r7)
    lha r4, 0x2(r7)
    srwi r0, r4, 31
    add r0, r0, r4
    srawi r0, r0, 1
    sth r0, 0x6(r7)
    lfs f0, 0x4(r9)
    lfs f2, 0x8(r9)
    fmuls f29, f3, f0
    lfs f1, 0xc(r9)
    lfs f0, 0x10(r9)
    fmuls f28, f3, f2
    fmuls f27, f3, f1
    fmuls f26, f3, f0
    psq_st f29, 0x20(r1), 1, 5
    lha r0, 0x20(r1)
    sth r0, 0x8(r7)
    psq_st f28, 0x1c(r1), 1, 5
    lha r0, 0x1c(r1)
    sth r0, 0xa(r7)
    psq_st f27, 0x18(r1), 1, 5
    lha r0, 0x18(r1)
    sth r0, 0xc(r7)
    psq_st f26, 0x14(r1), 1, 5
    lha r0, 0x14(r1)
    addi r6, r6, 0x34
    addi r8, r8, 0x1
    sth r0, 0xe(r7)
    lwz r0, 0x0(r9)
    sth r0, 0x10(r7)
    addi r7, r7, 0x14
L_801D6348:
    lwz r0, 0x8(r31)
    cmplw r8, r0
    blt L_801D626C
    psq_l f31, 0x88(r1), 0, 0
    lfd f31, 0x80(r1)
    psq_l f30, 0x78(r1), 0, 0
    lfd f30, 0x70(r1)
    psq_l f29, 0x68(r1), 0, 0
    lfd f29, 0x60(r1)
    psq_l f28, 0x58(r1), 0, 0
    lfd f28, 0x50(r1)
    psq_l f27, 0x48(r1), 0, 0
    lfd f27, 0x40(r1)
    psq_l f26, 0x38(r1), 0, 0
    lfd f26, 0x30(r1)
    lwz r0, 0x94(r1)
    lwz r31, 0x2c(r1)
    mtlr r0
    addi r1, r1, 0x90
    blr
}
