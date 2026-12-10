typedef unsigned int u32;
typedef float f32;

extern void route_transition_is_active();
extern void sprite_frame_table_build_small();
extern void draw_context_init_default();
extern void draw_context_push();
extern const float lbl_8034BDD4;
extern const float lbl_8034BDD8;
extern const float lbl_8034BDC0;
extern const double lbl_8034BDC8;
extern const float lbl_8034BDE0;
extern const float lbl_8034BDD0;
extern int sprite_ring_index;
extern int sprite_ring;
extern void chunk_cpu_set_four_values();
extern long long sprite_group_draw_unblended;
extern void screen_depth_map_range();
extern void sprite_draw_record();
extern void draw_context_pop();
extern void draw_context_reapply_full();
extern unsigned char static_frame_table[];
extern void arena_free_list2();

/* Whole-function asm: each sprite colour is read
   through the GQR2 u8 fast cast (psq_l, qr2), which C cannot emit.
   */
asm void sprite_group_emit_to_ring_logo(void *group, u32 state_flags, u32 state_mode, f32 scale_x, f32 scale_y, f32 depth, f32 angle, f32 rgb, f32 alpha, void *draw_arg) {
    nofralloc
    stwu r1, -0x110(r1)
    mflr r0
    stw r0, 0x114(r1)
    stfd f31, 0x100(r1)
    psq_st f31, 0x108(r1), 0, 0
    stfd f30, 0xf0(r1)
    psq_st f30, 0xf8(r1), 0, 0
    stfd f29, 0xe0(r1)
    psq_st f29, 0xe8(r1), 0, 0
    stfd f28, 0xd0(r1)
    psq_st f28, 0xd8(r1), 0, 0
    stfd f27, 0xc0(r1)
    psq_st f27, 0xc8(r1), 0, 0
    stfd f26, 0xb0(r1)
    psq_st f26, 0xb8(r1), 0, 0
    stfd f25, 0xa0(r1)
    psq_st f25, 0xa8(r1), 0, 0
    stfd f24, 0x90(r1)
    psq_st f24, 0x98(r1), 0, 0
    stmw r22, 0x68(r1)
    fmr f25, f1
    mr r23, r3
    fmr f26, f2
    mr r26, r4
    fmr f27, f3
    mr r22, r5
    fmr f24, f4
    mr r24, r6
    fmr f28, f5
    fmr f29, f6
    bl route_transition_is_active
    cmpwi r3, 0x0
    bne L_801D6118
    cmplwi r23, 0x0
    bne L_801D5E6C
    li r0, 0x0
    b L_801D5EAC
L_801D5E6C:
    lwz r0, 0x0(r23)
    cmplwi r0, 0x0
    bne L_801D5E80
    li r0, 0x0
    b L_801D5EAC
L_801D5E80:
    lwz r0, 0x4(r23)
    cmplwi r0, 0x0
    bne L_801D5E94
    li r0, 0x0
    b L_801D5EAC
L_801D5E94:
    lwz r0, 0x8(r23)
    cmplwi r0, 0x1
    bge L_801D5EA8
    li r0, 0x0
    b L_801D5EAC
L_801D5EA8:
    li r0, 0x1
L_801D5EAC:
    cmpwi r0, 0x0
    beq L_801D6118
    mr r3, r23
    bl sprite_frame_table_build_small
    mr r0, r3
    addi r3, r1, 0x1c
    mr r25, r0
    bl draw_context_init_default
    lwz r0, 0x24(r1)
    cmplwi r22, 0x1
    or r0, r0, r26
    stw r0, 0x24(r1)
    bne L_801D5EF0
    li r3, 0x8
    li r0, 0xa
    stw r3, 0x38(r1)
    stw r0, 0x3c(r1)
L_801D5EF0:
    addi r3, r1, 0x1c
    bl draw_context_push
    lfs f0, lbl_8034BDD4
    fcmpo cr0, f27, f0
    ble L_801D5F08
    fmr f27, f0
L_801D5F08:
    lfs f0, lbl_8034BDD8
    fcmpo cr0, f28, f0
    bge L_801D5F18
    fmr f28, f0
L_801D5F18:
    lfs f0, lbl_8034BDD8
    fcmpo cr0, f29, f0
    bge L_801D5F28
    fmr f29, f0
L_801D5F28:
    lfs f0, lbl_8034BDC0
    fcmpo cr0, f0, f29
    bge L_801D5F38
    fmr f29, f0
L_801D5F38:
    fctiwz f0, f24
    lfd f30, lbl_8034BDC8
    lfs f31, lbl_8034BDE0
    mr r29, r25
    lfs f24, lbl_8034BDD0
    li r26, 0x0
    stfd f0, 0x48(r1)
    li r28, 0x0
    lis r31, 0x4330
    lwz r27, 0x4c(r1)
    b L_801D60E8
L_801D5F64:
    lwz r3, sprite_ring_index
    addi r0, r3, 0x1
    cmplwi r0, 0x7cf
    stw r0, sprite_ring_index
    ble L_801D5F80
    li r0, 0x0
    stw r0, sprite_ring_index
L_801D5F80:
    lwz r0, sprite_ring_index
    addi r5, r28, 0x4
    lwz r3, sprite_ring
    addi r4, r28, 0x8
    slwi r0, r0, 5
    stw r31, 0x48(r1)
    add r30, r3, r0
    stw r24, 0x18(r30)
    addi r0, r28, 0x14
    stw r27, 0x14(r30)
    stfs f25, 0xc(r30)
    stfs f26, 0x10(r30)
    stw r25, 0x1c(r30)
    lha r3, 0x4(r29)
    lwz r6, 0x4(r23)
    xoris r3, r3, 0x8000
    lfs f2, 0x14(r23)
    stw r3, 0x4c(r1)
    lfsx f1, r6, r5
    lfd f0, 0x48(r1)
    fadds f1, f2, f1
    stw r31, 0x50(r1)
    fsubs f0, f0, f30
    fadds f0, f1, f0
    stfs f0, 0x0(r30)
    lha r3, 0x6(r29)
    lwz r5, 0x4(r23)
    xoris r3, r3, 0x8000
    lfs f2, 0x18(r23)
    stw r3, 0x54(r1)
    lfsx f1, r5, r4
    lfd f0, 0x50(r1)
    fadds f1, f2, f1
    fsubs f0, f0, f30
    fadds f0, f1, f0
    stfs f0, 0x4(r30)
    lwz r3, 0x4(r23)
    lwzx r5, r3, r0
    srwi r4, r5, 24
    extrwi r3, r5, 8, 8
    extrwi r0, r5, 8, 16
    stb r4, 0x8(r1)
    stb r3, 0x9(r1)
    stb r0, 0xa(r1)
    stb r5, 0xb(r1)
    psq_l f0, 0x8(r1), 1, 2
    stfs f0, 0xc(r1)
    psq_l f1, 0x9(r1), 1, 2
    stfs f1, 0x10(r1)
    psq_l f4, 0xa(r1), 1, 2
    stfs f4, 0x14(r1)
    psq_l f5, 0xb(r1), 1, 2
    frsp f3, f0
    frsp f2, f1
    addi r3, r1, 0xc
    frsp f1, f4
    stfs f5, 0x18(r1)
    frsp f0, f5
    fdivs f3, f3, f31
    fdivs f2, f2, f31
    fdivs f1, f1, f31
    fdivs f0, f0, f31
    fmuls f3, f29, f3
    fmuls f2, f28, f2
    fmuls f1, f28, f1
    fmuls f0, f28, f0
    stfs f3, 0xc(r1)
    stfs f2, 0x10(r1)
    stfs f1, 0x14(r1)
    stfs f0, 0x18(r1)
    bl chunk_cpu_set_four_values
    lwz r0, sprite_group_draw_unblended
    li r22, 0x23
    cmpwi r0, 0x1
    bne L_801D60B0
    li r22, 0x3
L_801D60B0:
    xoris r0, r26, 0x8000
    stw r31, 0x58(r1)
    stw r0, 0x5c(r1)
    lfd f0, 0x58(r1)
    fsubs f0, f0, f30
    fmadds f1, f24, f0, f27
    bl screen_depth_map_range
    mr r3, r30
    mr r4, r26
    mr r5, r22
    bl sprite_draw_record
    addi r29, r29, 0x14
    addi r28, r28, 0x34
    addi r26, r26, 0x1
L_801D60E8:
    lwz r0, 0x8(r23)
    cmplw r26, r0
    blt L_801D5F64
    li r3, 0x0
    bl draw_context_pop
    bl draw_context_reapply_full
    lis r3, static_frame_table@ha
    addi r0, r3, static_frame_table@l
    cmplw r25, r0
    beq L_801D6118
    mr r3, r25
    bl arena_free_list2
L_801D6118:
    psq_l f31, 0x108(r1), 0, 0
    lfd f31, 0x100(r1)
    psq_l f30, 0xf8(r1), 0, 0
    lfd f30, 0xf0(r1)
    psq_l f29, 0xe8(r1), 0, 0
    lfd f29, 0xe0(r1)
    psq_l f28, 0xd8(r1), 0, 0
    lfd f28, 0xd0(r1)
    psq_l f27, 0xc8(r1), 0, 0
    lfd f27, 0xc0(r1)
    psq_l f26, 0xb8(r1), 0, 0
    lfd f26, 0xb0(r1)
    psq_l f25, 0xa8(r1), 0, 0
    lfd f25, 0xa0(r1)
    psq_l f24, 0x98(r1), 0, 0
    lfd f24, 0x90(r1)
    lmw r22, 0x68(r1)
    lwz r0, 0x114(r1)
    mtlr r0
    addi r1, r1, 0x110
    blr
}
