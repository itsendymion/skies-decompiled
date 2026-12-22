extern unsigned char battle_charashadow_counts[];
extern const float lbl_80348744;
extern const float lbl_80348740;
extern void battle_effect_attachment_matrix_create();
extern void arena_allocate_tracked();
extern void matrix_translate_then_rotate();
extern void battle_vector_copy();
extern const float lbl_803487D4;
extern const float lbl_80348784;
extern void battle_render_get_secondary_mode();
extern void battle_render_set_secondary_mode();
extern void deferred_sort_as_nearest();
extern void draw_context_init_default();
extern void battle_effect_render_context_init();
extern void draw_context_push();
extern void render_texture_select_list();
extern const float lbl_80348748;
extern void battle_model_reference_draw_attached();
extern void draw_context_pop();
extern void battle_point_transform_optional();
extern void direction_angles_from_a_to_b();
extern void battle_distance_3d();
extern const float lbl_803487B8;
extern void deferred_sort_by_distance();
extern int battle_debug_root;
extern unsigned char pad_inputs[];
extern void battle_name_classify_six_pairs();
extern void battle_effect_attachment_matrix_free();
extern void arena_free_list0_clone();

/* Whole-function asm: the per-slot spawn counter
   converts through the GQR2 u8 fast cast (psq_l, qr2), which C cannot emit.
   */
asm void battle_command_charashadow_task(void *task) {
    nofralloc
    stwu r1, -0x90(r1)
    mflr r0
    stw r0, 0x94(r1)
    stfd f31, 0x80(r1)
    psq_st f31, 0x88(r1), 0, 0
    stmw r22, 0x58(r1)
    lwz r31, 0x24(r3)
    mr r26, r3
    lwz r29, 0x4c(r31)
    lwz r3, 0x4(r29)
    lwz r3, 0x24(r3)
    lwz r28, 0x4c(r3)
    lwz r0, 0xec(r28)
    rlwinm. r0, r0, 0, 9, 9
    beq L_80054514
    lwz r0, 0x50(r28)
    rlwinm. r0, r0, 0, 12, 12
    bne L_80054514
    li r0, 0xfa
    stb r0, 0x19(r26)
L_80054514:
    lbz r0, 0x19(r26)
    lwz r4, 0x4(r29)
    cmpwi r0, 0x4
    lwz r30, 0x24(r4)
    beq L_80054B58
    bge L_80054550
    cmpwi r0, 0x1
    beq L_80054578
    bge L_80054544
    cmpwi r0, 0x0
    bge L_80054568
    b L_80054B58
L_80054544:
    cmpwi r0, 0x3
    bge L_80054698
    b L_80054B58
L_80054550:
    cmpwi r0, 0xfa
    beq L_80054A98
    bge L_80054B58
    cmpwi r0, 0x6
    bge L_80054B58
    b L_80054698
L_80054568:
    li r0, 0x1
    stb r0, 0x19(r26)
    lbz r0, 0x0(r28)
    stb r0, 0x14(r29)
L_80054578:
    lis r3, battle_charashadow_counts@ha
    lbz r5, 0x14(r29)
    addi r4, r3, battle_charashadow_counts@l
    psq_lx f2, r4, r5, 1, 2
    lbzx r3, r4, r5
    lfs f1, lbl_80348744
    addi r0, r3, 0x1
    lfs f0, lbl_80348740
    stbx r0, r4, r5
    fmadds f0, f1, f2, f0
    lwz r3, 0x18(r29)
    stfs f0, 0x20(r3)
    lwz r3, 0x18(r29)
    lha r0, 0x40(r3)
    cmpwi r0, 0x1
    beq L_80054624
    bge L_800545C8
    cmpwi r0, 0x0
    bge L_800545F0
    b L_80054670
L_800545C8:
    cmpwi r0, 0x3
    bge L_80054670
    lha r5, 0x14(r3)
    extsh. r0, r5
    beq L_800545F0
    lwz r3, 0x10(r3)
    addi r6, r29, 0x8
    lwz r4, 0x4(r29)
    bl battle_effect_attachment_matrix_create
    b L_80054670
L_800545F0:
    li r3, 0x40
    bl arena_allocate_tracked
    stw r3, 0x8(r29)
    addi r4, r30, 0x1c
    addi r5, r30, 0x28
    li r6, 0x0
    lwz r3, 0x8(r29)
    bl matrix_translate_then_rotate
    lwz r3, 0x18(r29)
    addi r4, r31, 0x1c
    addi r3, r3, 0x1c
    bl battle_vector_copy
    b L_80054670
L_80054624:
    mr r28, r29
    li r22, 0x0
    li r27, 0x0
    b L_80054664
L_80054634:
    lwz r3, 0x18(r29)
    addi r0, r27, 0x14
    lhax r5, r3, r0
    extsh. r0, r5
    beq L_80054658
    lwz r3, 0x10(r3)
    addi r6, r28, 0x8
    lwz r4, 0x4(r29)
    bl battle_effect_attachment_matrix_create
L_80054658:
    addi r27, r27, 0x2
    addi r28, r28, 0x4
    addi r22, r22, 0x1
L_80054664:
    extsh r0, r22
    cmpwi r0, 0x3
    blt L_80054634
L_80054670:
    lwz r3, 0x18(r29)
    addi r4, r31, 0x34
    addi r3, r3, 0x48
    bl battle_vector_copy
    lwz r3, 0x18(r29)
    li r0, 0x3
    lfs f0, 0x44(r3)
    stfs f0, 0x0(r29)
    stb r0, 0x19(r26)
    b L_80054B58
L_80054698:
    lfs f1, 0x0(r29)
    lfs f0, 0x164(r28)
    fcmpo cr0, f1, f0
    ble L_800546B0
    fmr f31, f0
    b L_800546B4
L_800546B0:
    fmr f31, f1
L_800546B4:
    lfs f0, 0x208(r28)
    fcmpo cr0, f0, f31
    bge L_800546C4
    fmr f31, f0
L_800546C4:
    cmplwi r0, 0x5
    bne L_800546E8
    lfs f0, lbl_803487D4
    fcmpo cr0, f31, f0
    cror eq, lt, eq
    bne L_800546E8
    li r0, 0xfa
    stb r0, 0x19(r26)
    b L_80054B58
L_800546E8:
    lfs f0, lbl_80348784
    fcmpo cr0, f31, f0
    cror eq, lt, eq
    beq L_80054B58
    bl battle_render_get_secondary_mode
    lis r4, 0x800
    mr r27, r3
    addi r3, r4, 0x4000
    bl battle_render_set_secondary_mode
    bl deferred_sort_as_nearest
    lwz r3, 0x18(r29)
    lha r0, 0x40(r3)
    cmpwi r0, 0x1
    beq L_800547E0
    bge L_80054730
    cmpwi r0, 0x0
    bge L_8005473C
    b L_80054A28
L_80054730:
    cmpwi r0, 0x3
    bge L_80054A28
    b L_8005491C
L_8005473C:
    addi r3, r3, 0x1c
    addi r4, r31, 0x1c
    bl battle_vector_copy
    lwz r3, 0x18(r29)
    addi r4, r31, 0x34
    addi r3, r3, 0x48
    bl battle_vector_copy
    lwz r3, 0x8(r29)
    cmplwi r3, 0x0
    beq L_80054774
    addi r4, r30, 0x1c
    addi r5, r30, 0x28
    li r6, 0x0
    bl matrix_translate_then_rotate
L_80054774:
    addi r3, r1, 0x2c
    bl draw_context_init_default
    lwz r4, 0x18(r29)
    fmr f1, f31
    lbz r22, 0x44(r31)
    addi r3, r1, 0x2c
    lwz r4, 0x10(r4)
    addi r5, r31, 0x44
    bl battle_effect_render_context_init
    addi r3, r1, 0x2c
    bl draw_context_push
    cmpwi r3, 0x0
    beq L_800547D8
    lwz r3, 0x8(r31)
    bl render_texture_select_list
    lwz r5, 0x8(r29)
    mr r3, r31
    lfs f1, lbl_80348748
    li r4, 0x0
    li r6, 0x0
    li r7, 0x0
    li r8, 0x0
    bl battle_model_reference_draw_attached
    li r3, 0x0
    bl draw_context_pop
L_800547D8:
    stb r22, 0x44(r31)
    b L_80054A28
L_800547E0:
    li r22, 0x0
    mr r25, r29
    mr r23, r22
    addi r24, r1, 0x8
    b L_80054848
L_800547F4:
    lwz r5, 0x8(r25)
    cmplwi r5, 0x0
    beq L_80054818
    lwz r0, 0x18(r29)
    addi r3, r23, 0x1c
    mr r4, r24
    add r3, r0, r3
    bl battle_point_transform_optional
    b L_8005482C
L_80054818:
    lwz r0, 0x18(r29)
    addi r3, r23, 0x1c
    mr r4, r24
    add r3, r0, r3
    bl battle_vector_copy
L_8005482C:
    lwz r3, 0x18(r29)
    addi r25, r25, 0x4
    addi r23, r23, 0xc
    addi r22, r22, 0x1
    lfs f0, 0x20(r3)
    stfs f0, 0x4(r24)
    addi r24, r24, 0xc
L_80054848:
    extsh r0, r22
    cmpwi r0, 0x3
    blt L_800547F4
    addi r3, r1, 0x8
    addi r4, r31, 0x1c
    bl battle_vector_copy
    addi r23, r1, 0x14
    addi r3, r31, 0x28
    mr r4, r23
    addi r5, r1, 0x8
    bl direction_angles_from_a_to_b
    mr r4, r23
    addi r3, r1, 0x8
    bl battle_distance_3d
    lwz r4, 0x18(r29)
    li r0, 0x0
    lfs f0, lbl_803487B8
    addi r3, r1, 0x2c
    lfs f2, 0x50(r4)
    fmuls f1, f2, f1
    fdivs f0, f1, f0
    stfs f0, 0x3c(r31)
    lwz r4, 0x18(r29)
    lfs f0, 0x48(r4)
    stfs f0, 0x34(r31)
    stw r0, 0x28(r31)
    stw r0, 0x30(r31)
    lbz r22, 0x44(r31)
    bl draw_context_init_default
    lwz r4, 0x18(r29)
    fmr f1, f31
    addi r3, r1, 0x2c
    addi r5, r31, 0x44
    lwz r4, 0x10(r4)
    bl battle_effect_render_context_init
    addi r3, r1, 0x2c
    bl draw_context_push
    cmpwi r3, 0x0
    beq L_80054914
    lwz r3, 0x8(r31)
    bl render_texture_select_list
    lfs f1, lbl_80348748
    mr r3, r31
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    li r8, 0x0
    bl battle_model_reference_draw_attached
    li r3, 0x0
    bl draw_context_pop
L_80054914:
    stb r22, 0x44(r31)
    b L_80054A28
L_8005491C:
    lwz r5, 0x8(r29)
    cmplwi r5, 0x0
    beq L_80054938
    addi r3, r3, 0x1c
    addi r4, r1, 0x8
    bl battle_point_transform_optional
    b L_80054944
L_80054938:
    addi r3, r3, 0x1c
    addi r4, r1, 0x8
    bl battle_vector_copy
L_80054944:
    lwz r5, 0x18(r29)
    addi r3, r1, 0x8
    addi r4, r31, 0x1c
    lfs f0, 0x20(r5)
    stfs f0, 0xc(r1)
    bl battle_vector_copy
    addi r23, r1, 0x14
    addi r3, r30, 0x1c
    mr r4, r23
    bl battle_vector_copy
    lfs f0, 0xc(r1)
    mr r4, r23
    addi r3, r31, 0x28
    addi r5, r1, 0x8
    stfs f0, 0x18(r1)
    bl direction_angles_from_a_to_b
    mr r4, r23
    addi r3, r1, 0x8
    bl battle_distance_3d
    lwz r4, 0x18(r29)
    li r0, 0x0
    lfs f0, lbl_803487B8
    addi r3, r1, 0x2c
    lfs f2, 0x50(r4)
    fmuls f1, f2, f1
    fdivs f0, f1, f0
    stfs f0, 0x3c(r31)
    lwz r4, 0x18(r29)
    lfs f0, 0x48(r4)
    stfs f0, 0x34(r31)
    stw r0, 0x28(r31)
    stw r0, 0x30(r31)
    lbz r22, 0x44(r31)
    bl draw_context_init_default
    lwz r4, 0x18(r29)
    fmr f1, f31
    addi r3, r1, 0x2c
    addi r5, r31, 0x44
    lwz r4, 0x10(r4)
    bl battle_effect_render_context_init
    addi r3, r1, 0x2c
    bl draw_context_push
    cmpwi r3, 0x0
    beq L_80054A24
    lwz r3, 0x8(r31)
    bl render_texture_select_list
    lfs f1, lbl_80348748
    mr r3, r31
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    li r8, 0x0
    bl battle_model_reference_draw_attached
    li r3, 0x0
    bl draw_context_pop
L_80054A24:
    stb r22, 0x44(r31)
L_80054A28:
    cmpwi r27, -0x1
    beq L_80054A3C
    mr r3, r27
    bl battle_render_set_secondary_mode
    bl deferred_sort_by_distance
L_80054A3C:
    lwz r0, battle_debug_root
    cmplwi r0, 0x0
    beq L_80054A6C
    lis r3, pad_inputs@ha
    addi r3, r3, pad_inputs@l
    lwz r3, 0x48(r3)
    rlwinm. r0, r3, 0, 19, 19
    beq L_80054A6C
    rlwinm. r0, r3, 0, 26, 26
    beq L_80054A6C
    li r0, 0xfa
    stb r0, 0x19(r26)
L_80054A6C:
    lwz r0, 0xec(r28)
    rlwinm. r0, r0, 0, 23, 23
    beq L_80054B58
    lwz r3, 0x10(r30)
    addi r3, r3, 0xc
    bl battle_name_classify_six_pairs
    extsb. r0, r3
    bge L_80054B58
    li r0, 0x5
    stb r0, 0x19(r26)
    b L_80054B58
L_80054A98:
    lwz r5, 0x18(r29)
    lha r0, 0x40(r5)
    cmpwi r0, 0x1
    beq L_80054AF4
    bge L_80054AB8
    cmpwi r0, 0x0
    bge L_80054AE0
    b L_80054B44
L_80054AB8:
    cmpwi r0, 0x3
    bge L_80054B44
    lwz r0, 0x8(r29)
    cmplwi r0, 0x0
    beq L_80054B44
    lwz r3, 0x10(r5)
    addi r6, r29, 0x8
    lha r5, 0x14(r5)
    bl battle_effect_attachment_matrix_free
    b L_80054B44
L_80054AE0:
    lwz r3, 0x8(r29)
    cmplwi r3, 0x0
    beq L_80054B44
    bl arena_free_list0_clone
    b L_80054B44
L_80054AF4:
    li r25, 0x0
    mr r23, r29
    mr r24, r25
    b L_80054B38
L_80054B04:
    lwz r0, 0x8(r23)
    cmplwi r0, 0x0
    beq L_80054B2C
    lwz r5, 0x18(r29)
    addi r0, r24, 0x14
    lwz r4, 0x4(r29)
    addi r6, r23, 0x8
    lwz r3, 0x10(r5)
    lhax r5, r5, r0
    bl battle_effect_attachment_matrix_free
L_80054B2C:
    addi r23, r23, 0x4
    addi r24, r24, 0x2
    addi r25, r25, 0x1
L_80054B38:
    extsh r0, r25
    cmpwi r0, 0x3
    blt L_80054B04
L_80054B44:
    mr r3, r29
    bl arena_free_list0_clone
    lbz r0, 0x18(r26)
    ori r0, r0, 0x40
    stb r0, 0x18(r26)
L_80054B58:
    psq_l f31, 0x88(r1), 0, 0
    lfd f31, 0x80(r1)
    lmw r22, 0x58(r1)
    lwz r0, 0x94(r1)
    mtlr r0
    addi r1, r1, 0x90
    blr
}
