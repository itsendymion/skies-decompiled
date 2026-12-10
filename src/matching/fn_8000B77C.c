typedef float f32;

extern unsigned char battle_stage_vertex_strides[];
extern const float lbl_80348108;
extern const float lbl_80348118;
extern void fn_802623AC();

/* Whole-function asm: the per-vertex alpha bytes
   convert through the GQR2 u8 fast casts (psq_l/psq_st, qr2), which C cannot
   emit. */
asm void battle_model_tree_fade_vertex_alpha(void *alphas, void *node, f32 fade) {
    nofralloc
    stwu r1, -0x60(r1)
    mflr r0
    stw r0, 0x64(r1)
    stfd f31, 0x50(r1)
    psq_st f31, 0x58(r1), 0, 0
    stfd f30, 0x40(r1)
    psq_st f30, 0x48(r1), 0, 0
    stfd f29, 0x30(r1)
    psq_st f29, 0x38(r1), 0, 0
    stmw r25, 0x14(r1)
    mr r28, r4
    fmr f29, f1
    lwz r4, 0x4(r4)
    mr r27, r3
    cmplwi r4, 0x0
    beq L_8000B888
    lwz r0, 0x0(r27)
    cmplwi r0, 0x0
    beq L_8000B888
    lwz r6, 0x0(r4)
    lis r3, battle_stage_vertex_strides@ha
    lfs f0, lbl_80348108
    addi r4, r3, battle_stage_vertex_strides@l
    lha r5, 0x0(r6)
    addi r31, r6, 0x8
    lha r3, 0x2(r6)
    fmuls f0, f0, f29
    subi r0, r5, 0x20
    lfs f1, lbl_80348118
    extsh r5, r0
    subi r0, r3, 0x1
    lbzx r3, r4, r5
    extsh r0, r0
    fsubs f31, f1, f0
    extsh r3, r3
    li r29, 0x0
    divw r25, r0, r3
    li r30, 0x0
    slwi r26, r3, 2
    b L_8000B87C
L_8000B81C:
    lwz r3, 0x0(r27)
    extsh r0, r29
    lbzx r0, r3, r0
    stb r0, 0x8(r1)
    psq_l f0, 0x8(r1), 1, 2
    fmr f30, f0
    fmuls f1, f0, f31
    bl fn_802623AC
    frsp f0, f1
    fmr f30, f0
    psq_st f30, 0xc(r1), 1, 2
    lbz r4, 0xc(r1)
    subi r5, r31, 0x4
    lwzx r3, r26, r5
    add r31, r31, r26
    slwi r0, r4, 24
    stb r4, 0x8(r1)
    clrlwi r3, r3, 8
    addi r29, r29, 0x1
    stwx r3, r26, r5
    addi r30, r30, 0x1
    lwzx r3, r26, r5
    or r0, r3, r0
    stwx r0, r26, r5
L_8000B87C:
    extsh r0, r30
    cmpw r0, r25
    blt L_8000B81C
L_8000B888:
    lwz r4, 0x2c(r28)
    cmplwi r4, 0x0
    beq L_8000B8A0
    fmr f1, f29
    lwz r3, 0x4(r27)
    bl battle_model_tree_fade_vertex_alpha
L_8000B8A0:
    lwz r4, 0x30(r28)
    cmplwi r4, 0x0
    beq L_8000B8B8
    fmr f1, f29
    lwz r3, 0x8(r27)
    bl battle_model_tree_fade_vertex_alpha
L_8000B8B8:
    psq_l f31, 0x58(r1), 0, 0
    lfd f31, 0x50(r1)
    psq_l f30, 0x48(r1), 0, 0
    lfd f30, 0x40(r1)
    psq_l f29, 0x38(r1), 0, 0
    lfd f29, 0x30(r1)
    lmw r25, 0x14(r1)
    lwz r0, 0x64(r1)
    mtlr r0
    addi r1, r1, 0x60
    blr
}
