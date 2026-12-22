extern unsigned char effect_transition_camera[];
extern long long effect_transition_buffers;
extern void camera_reset_view_from_eye();
extern void render_matrix_push();
extern void light_bank1_to_view_space();
extern void light_bank2_to_view_space();
extern void render_matrix_set_identity();
extern float projection_state[];
extern void render_matrix_translate();
extern short effect_model_rotate_yxz;
extern void render_matrix_rotate_yxz();
extern void render_matrix_rotate_zyx();
extern long long default_texture_list;
extern void render_texture_select_list();
extern const float lbl_80348C18;
extern void chunk_cpu_set_four_values();
extern const float lbl_80348C28;
extern const float lbl_80348C2C;
extern short effect_piece_rotation_yxz;
extern void render_matrix_scale();
extern const float effect_piece_flat_scale[2];
extern void chunk_cpu_draw_tree_effect();
extern void render_matrix_pop();

/* Whole-function asm: the rotation angles convert
   through the GQR5 s16 fast cast (psq_st, qr5), which C cannot emit.
   */
asm void effect_model_draw_pieces(void *self) {
    nofralloc
    stwu r1, -0xb0(r1)
    mflr r0
    stw r0, 0xb4(r1)
    stfd f31, 0xa0(r1)
    psq_st f31, 0xa8(r1), 0, 0
    stfd f30, 0x90(r1)
    psq_st f30, 0x98(r1), 0, 0
    stfd f29, 0x80(r1)
    psq_st f29, 0x88(r1), 0, 0
    stfd f28, 0x70(r1)
    psq_st f28, 0x78(r1), 0, 0
    stfd f27, 0x60(r1)
    psq_st f27, 0x68(r1), 0, 0
    stfd f26, 0x50(r1)
    psq_st f26, 0x58(r1), 0, 0
    stw r31, 0x4c(r1)
    stw r30, 0x48(r1)
    stw r29, 0x44(r1)
    lis r4, effect_transition_camera@ha
    lwz r29, effect_transition_buffers
    addi r0, r4, effect_transition_camera@l
    mr r30, r3
    mr r3, r0
    bl camera_reset_view_from_eye
    bl render_matrix_push
    bl light_bank1_to_view_space
    bl light_bank2_to_view_space
    li r3, 0x0
    bl render_matrix_set_identity
    lis r3, projection_state@ha
    lfs f3, 0x94(r30)
    addi r3, r3, projection_state@l
    lfs f1, 0x8c(r30)
    lfs f0, 0x18(r3)
    li r3, 0x0
    lfs f2, 0x90(r30)
    fsubs f3, f3, f0
    bl render_matrix_translate
    lfs f31, 0x98(r30)
    psq_st f31, 0x1c(r1), 1, 5
    lha r4, 0x1c(r1)
    lfs f30, 0x9c(r30)
    sth r4, 0x20(r1)
    psq_st f30, 0x18(r1), 1, 5
    lha r5, 0x18(r1)
    lfs f29, 0xa0(r30)
    sth r5, 0x22(r1)
    psq_st f29, 0x14(r1), 1, 5
    lha r6, 0x14(r1)
    lha r0, effect_model_rotate_yxz
    sth r6, 0x24(r1)
    cmpwi r0, 0x0
    beq L_80098E84
    li r3, 0x0
    bl render_matrix_rotate_yxz
    b L_80098E8C
L_80098E84:
    li r3, 0x0
    bl render_matrix_rotate_zyx
L_80098E8C:
    la r3, default_texture_list
    bl render_texture_select_list
    lwz r3, 0x54(r29)
    cmplwi r3, 0x0
    beq L_80098ECC
    lhz r0, 0x10(r3)
    rlwinm. r0, r0, 0, 20, 20
    beq L_80098ECC
    lfs f1, 0xa8(r30)
    addi r3, r1, 0x28
    lfs f0, lbl_80348C18
    stfs f1, 0x28(r1)
    stfs f0, 0x2c(r1)
    stfs f0, 0x30(r1)
    stfs f0, 0x34(r1)
    bl chunk_cpu_set_four_values
L_80098ECC:
    addis r31, r29, 0x1
    lwz r0, -0x44f8(r31)
    cmpwi r0, 0x0
    beq L_80099028
    lwz r29, -0x44f4(r31)
    li r30, 0x0
    b L_8009901C
L_80098EE8:
    lha r0, 0x0(r29)
    cmpwi r0, 0x0
    beq L_80099014
    lfs f2, 0x8c(r29)
    lfs f1, lbl_80348C28
    fcmpo cr0, f2, f1
    blt L_80098F38
    lfs f0, lbl_80348C2C
    fcmpo cr0, f2, f0
    bgt L_80098F38
    lfs f2, 0x90(r29)
    fcmpo cr0, f2, f1
    blt L_80098F38
    fcmpo cr0, f2, f0
    bgt L_80098F38
    lfs f2, 0x94(r29)
    fcmpo cr0, f2, f1
    blt L_80098F38
    fcmpo cr0, f2, f0
    ble L_80098F44
L_80098F38:
    li r0, 0x0
    sth r0, 0x0(r29)
    b L_80099014
L_80098F44:
    bl render_matrix_push
    bl light_bank1_to_view_space
    bl light_bank2_to_view_space
    lha r0, 0x2(r29)
    cmpwi r0, 0x0
    bgt L_80098FE0
    lfs f1, 0x8c(r29)
    li r3, 0x0
    lfs f2, 0x90(r29)
    lfs f3, 0x94(r29)
    bl render_matrix_translate
    lfs f28, 0x98(r29)
    psq_st f28, 0x10(r1), 1, 5
    lha r4, 0x10(r1)
    lfs f27, 0x9c(r29)
    sth r4, 0x20(r1)
    psq_st f27, 0xc(r1), 1, 5
    lha r5, 0xc(r1)
    lfs f26, 0xa0(r29)
    sth r5, 0x22(r1)
    psq_st f26, 0x8(r1), 1, 5
    lha r6, 0x8(r1)
    lha r0, effect_piece_rotation_yxz
    sth r6, 0x24(r1)
    cmpwi r0, 0x0
    beq L_80098FB8
    li r3, 0x0
    bl render_matrix_rotate_yxz
    b L_80098FC0
L_80098FB8:
    li r3, 0x0
    bl render_matrix_rotate_zyx
L_80098FC0:
    lfs f1, lbl_80348C18
    li r3, 0x0
    lfs f0, 0xa4(r29)
    fadds f1, f1, f0
    fmr f2, f1
    fmr f3, f1
    bl render_matrix_scale
    b L_80099008
L_80098FE0:
    lfs f1, 0x8c(r29)
    li r3, 0x0
    lfs f2, 0x90(r29)
    lfs f3, 0x94(r29)
    bl render_matrix_translate
    lfs f2, lbl_80348C18
    li r3, 0x0
    lfs f1, effect_piece_flat_scale
    fmr f3, f2
    bl render_matrix_scale
L_80099008:
    lwz r3, 0x4(r29)
    bl chunk_cpu_draw_tree_effect
    bl render_matrix_pop
L_80099014:
    addi r30, r30, 0x1
    addi r29, r29, 0xb4
L_8009901C:
    lwz r0, -0x44f8(r31)
    cmpw r30, r0
    blt L_80098EE8
L_80099028:
    bl render_matrix_pop
    psq_l f31, 0xa8(r1), 0, 0
    lfd f31, 0xa0(r1)
    psq_l f30, 0x98(r1), 0, 0
    lfd f30, 0x90(r1)
    psq_l f29, 0x88(r1), 0, 0
    lfd f29, 0x80(r1)
    psq_l f28, 0x78(r1), 0, 0
    lfd f28, 0x70(r1)
    psq_l f27, 0x68(r1), 0, 0
    lfd f27, 0x60(r1)
    psq_l f26, 0x58(r1), 0, 0
    lfd f26, 0x50(r1)
    lwz r31, 0x4c(r1)
    lwz r30, 0x48(r1)
    lwz r0, 0xb4(r1)
    lwz r29, 0x44(r1)
    mtlr r0
    addi r1, r1, 0xb0
    blr
}
