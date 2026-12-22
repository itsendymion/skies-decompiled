extern unsigned char pad_record_table[];
extern const float lbl_803481B8;
extern void battle_status_window_exists();
extern void battle_status_window_clear_activity();
extern void battle_selection_pair();
extern int battle_camera_reset_held;
extern void battle_status_window_reset_forward();
extern void battle_slot_is_able();
extern void battle_slot_status_bits();
extern void battle_camera_install_body();
extern int battle_party_left_to_act;
extern void battle_random_camera_angle();
extern const float battle_camera_saved_yaw;
extern void battle_characters_bounding_square();
extern const float lbl_80348210;
extern void battle_vector_copy();
extern void vector_z_rotate_by_mode();
extern void direction_angles_from_a_to_b();
extern void battle_character_placement_points();
extern void battle_vector_subtract();
extern const float lbl_80348214;
extern unsigned char battle_character_tasks[];
extern void battle_vector_add();
extern unsigned char pad_inputs[];
extern int active_pad_index;
extern void battle_status_window_set_step_gated();
extern void battle_status_window_show_or_hide_gated();
extern const float lbl_80348218;
extern const float lbl_8034821C;
extern const float lbl_80348220;
extern const double lbl_803481E8;
extern const float lbl_80348224;
extern const float lbl_80348228;
extern void battle_camera_fade_characters_near_eye();
extern const float lbl_803481CC;
extern const float lbl_803481C0;
extern const float lbl_8034822C;
extern void battle_member_apply_model_records();

/* Whole-function asm: the C-stick and triggers are
   read through the GQR5 s16 / GQR3 u16 fast casts (psq_l qr5/qr3), which C
   cannot emit. */
asm void battle_camera_target_mode(void *object) {
    nofralloc
    stwu r1, -0x70(r1)
    mflr r0
    stw r0, 0x74(r1)
    stfd f31, 0x60(r1)
    psq_st f31, 0x68(r1), 0, 0
    stfd f30, 0x50(r1)
    psq_st f30, 0x58(r1), 0, 0
    stw r31, 0x4c(r1)
    stw r30, 0x48(r1)
    stw r29, 0x44(r1)
    stw r28, 0x40(r1)
    lwz r31, 0x24(r3)
    lis r3, pad_record_table@ha
    lfs f31, lbl_803481B8
    lwz r30, 0x6c(r31)
    lwz r29, pad_record_table@l(r3)
    lha r3, 0x4(r30)
    bl battle_status_window_exists
    cmpwi r3, 0x1
    bne L_80012600
    lha r3, 0x4(r30)
    bl battle_status_window_clear_activity
L_80012600:
    addi r3, r1, 0xa
    addi r4, r1, 0x8
    bl battle_selection_pair
    lha r0, 0x30(r30)
    cmpwi r0, 0x4
    bge L_80012630
    cmpwi r0, 0x1
    beq L_800126E8
    bge L_80012904
    cmpwi r0, 0x0
    bge L_80012640
    b L_80012EE4
L_80012630:
    cmpwi r0, 0x6
    beq L_80012ECC
    bge L_80012EE4
    b L_80012A20
L_80012640:
    li r0, 0x0
    stw r0, battle_camera_reset_held
    bl battle_status_window_reset_forward
    lha r0, 0xa(r1)
    extsb r28, r0
    cmpwi r28, 0xc
    blt L_80012664
    li r0, 0x0
    b L_800126D4
L_80012664:
    mr r3, r28
    bl battle_slot_is_able
    cmpwi r3, 0x0
    bne L_8001267C
    li r0, 0x0
    b L_800126D4
L_8001267C:
    mr r3, r28
    li r4, 0x800
    bl battle_slot_status_bits
    cmpwi r3, 0x0
    beq L_80012698
    li r0, 0x0
    b L_800126D4
L_80012698:
    mr r3, r28
    li r4, 0x4000
    bl battle_slot_status_bits
    cmpwi r3, 0x0
    beq L_800126B4
    li r0, 0x0
    b L_800126D4
L_800126B4:
    mr r3, r28
    li r4, 0x400
    bl battle_slot_status_bits
    cmpwi r3, 0x0
    beq L_800126D0
    li r0, 0x0
    b L_800126D4
L_800126D0:
    li r0, 0x1
L_800126D4:
    cmpwi r0, 0x0
    beq L_80012EF4
    li r3, 0x2
    li r4, 0x0
    bl battle_camera_install_body
L_800126E8:
    lha r0, 0xa(r1)
    extsb r28, r0
    cmpwi r28, 0xc
    blt L_80012700
    li r0, 0x0
    b L_80012770
L_80012700:
    mr r3, r28
    bl battle_slot_is_able
    cmpwi r3, 0x0
    bne L_80012718
    li r0, 0x0
    b L_80012770
L_80012718:
    mr r3, r28
    li r4, 0x800
    bl battle_slot_status_bits
    cmpwi r3, 0x0
    beq L_80012734
    li r0, 0x0
    b L_80012770
L_80012734:
    mr r3, r28
    li r4, 0x4000
    bl battle_slot_status_bits
    cmpwi r3, 0x0
    beq L_80012750
    li r0, 0x0
    b L_80012770
L_80012750:
    mr r3, r28
    li r4, 0x400
    bl battle_slot_status_bits
    cmpwi r3, 0x0
    beq L_8001276C
    li r0, 0x0
    b L_80012770
L_8001276C:
    li r0, 0x1
L_80012770:
    cmpwi r0, 0x0
    bne L_80012784
    li r0, 0x6
    sth r0, 0x30(r30)
    b L_80012EE4
L_80012784:
    lwz r0, battle_party_left_to_act
    cmpwi r0, 0x0
    beq L_80012868
    addi r3, r30, 0x8
    bl battle_random_camera_angle
    lfs f0, lbl_803481B8
    addi r3, r1, 0x14
    addi r4, r1, 0xc
    addi r5, r1, 0x10
    stfs f0, 0x10(r30)
    li r6, 0x0
    lfs f0, 0x8(r30)
    stfs f0, battle_camera_saved_yaw
    bl battle_characters_bounding_square
    lfs f0, 0xc(r1)
    lfs f1, 0x10(r1)
    fcmpo cr0, f0, f1
    ble L_800127D4
    stfs f0, 0xc(r30)
    b L_800127D8
L_800127D4:
    stfs f1, 0xc(r30)
L_800127D8:
    lfs f2, lbl_80348210
    addi r3, r1, 0x14
    lfs f1, 0xc(r30)
    addi r4, r31, 0x50
    lfs f0, lbl_803481B8
    fmuls f1, f2, f1
    stfs f1, 0xc(r30)
    stfs f0, 0x18(r1)
    bl battle_vector_copy
    lfs f30, 0xc(r30)
    addi r3, r31, 0x44
    lfs f1, lbl_803481B8
    li r4, 0x0
    fmr f3, f30
    lfs f2, 0x8(r30)
    bl vector_z_rotate_by_mode
    lfs f1, 0x44(r31)
    addi r3, r1, 0x20
    lfs f0, 0x50(r31)
    addi r4, r31, 0x50
    addi r5, r31, 0x44
    fadds f0, f1, f0
    stfs f0, 0x44(r31)
    lfs f1, 0x4c(r31)
    lfs f0, 0x58(r31)
    fadds f0, f1, f0
    stfs f0, 0x4c(r31)
    stfs f30, 0x48(r31)
    bl direction_angles_from_a_to_b
    lfs f1, 0x48(r31)
    li r0, 0x3
    lfs f0, 0x10(r30)
    fadds f0, f1, f0
    stfs f0, 0x48(r31)
    sth r0, 0x30(r30)
    b L_80012890
L_80012868:
    lfs f0, lbl_803481B8
    addi r4, r31, 0x44
    addi r5, r31, 0x50
    stfs f0, 0x8(r30)
    lha r0, 0xa(r1)
    lfs f1, 0x8(r30)
    extsb r3, r0
    bl battle_character_placement_points
    li r0, 0x2
    sth r0, 0x30(r30)
L_80012890:
    addi r3, r31, 0x20
    addi r4, r31, 0x44
    addi r5, r30, 0x14
    bl battle_vector_subtract
    addi r3, r31, 0x38
    addi r4, r31, 0x50
    addi r5, r30, 0x20
    bl battle_vector_subtract
    lfs f0, 0x14(r30)
    li r0, 0xa
    lfs f1, lbl_80348214
    fdivs f0, f0, f1
    stfs f0, 0x14(r30)
    lfs f0, 0x18(r30)
    fdivs f0, f0, f1
    stfs f0, 0x18(r30)
    lfs f0, 0x1c(r30)
    fdivs f0, f0, f1
    stfs f0, 0x1c(r30)
    lfs f0, 0x20(r30)
    fdivs f0, f0, f1
    stfs f0, 0x20(r30)
    lfs f0, 0x24(r30)
    fdivs f0, f0, f1
    stfs f0, 0x24(r30)
    lfs f0, 0x28(r30)
    fdivs f0, f0, f1
    stfs f0, 0x28(r30)
    sth r0, 0x2c(r30)
L_80012904:
    lis r3, battle_character_tasks@ha
    lfs f0, lbl_803481B8
    addi r5, r3, battle_character_tasks@l
    li r4, 0x0
    b L_80012950
L_80012918:
    lwz r3, 0x0(r5)
    cmplwi r3, 0x0
    beq L_80012948
    lwz r3, 0x24(r3)
    lwz r3, 0x4c(r3)
    lwz r0, 0xf0(r3)
    clrrwi. r0, r0, 31
    bne L_80012948
    stfs f0, 0x164(r3)
    lwz r0, 0x1ec(r3)
    oris r0, r0, 0x2000
    stw r0, 0x1ec(r3)
L_80012948:
    addi r5, r5, 0x4
    addi r4, r4, 0x1
L_80012950:
    extsb r0, r4
    cmpwi r0, 0xe
    blt L_80012918
    lha r0, 0x2c(r30)
    cmpwi r0, 0x0
    beq L_800129F0
    addi r3, r30, 0x14
    addi r4, r31, 0x20
    bl battle_vector_add
    addi r3, r30, 0x20
    addi r4, r31, 0x38
    bl battle_vector_add
    addi r3, r31, 0x2c
    addi r4, r31, 0x38
    addi r5, r31, 0x20
    bl direction_angles_from_a_to_b
    lha r4, 0x2c(r30)
    lis r3, pad_inputs@ha
    addi r3, r3, pad_inputs@l
    subi r0, r4, 0x1
    sth r0, 0x2c(r30)
    lwz r0, active_pad_index
    mulli r0, r0, 0x24
    add r3, r3, r0
    lwz r0, 0x8(r3)
    rlwinm. r0, r0, 0, 23, 23
    beq L_80012EE4
    addi r3, r31, 0x50
    addi r4, r31, 0x38
    bl battle_vector_copy
    addi r3, r31, 0x44
    addi r4, r31, 0x20
    bl battle_vector_copy
    addi r3, r31, 0x2c
    addi r4, r31, 0x38
    addi r5, r31, 0x20
    bl direction_angles_from_a_to_b
    li r0, 0x0
    sth r0, 0x2c(r30)
    b L_80012EE4
L_800129F0:
    lha r0, 0x30(r30)
    cmpwi r0, 0x3
    beq L_80012A0C
    bge L_80012A20
    cmpwi r0, 0x2
    bge L_80012A18
    b L_80012A20
L_80012A0C:
    li r0, 0x5
    sth r0, 0x30(r30)
    b L_80012A20
L_80012A18:
    li r0, 0x4
    sth r0, 0x30(r30)
L_80012A20:
    lha r0, 0x30(r30)
    cmpwi r0, 0x5
    bne L_80012D00
    lfs f30, 0xc(r30)
    addi r3, r31, 0x20
    lfs f1, lbl_803481B8
    li r4, 0x0
    fmr f3, f30
    lfs f2, 0x8(r30)
    bl vector_z_rotate_by_mode
    lfs f1, 0x20(r31)
    addi r3, r31, 0x2c
    lfs f0, 0x38(r31)
    addi r4, r31, 0x38
    addi r5, r31, 0x20
    fadds f0, f1, f0
    stfs f0, 0x20(r31)
    lfs f1, 0x28(r31)
    lfs f0, 0x40(r31)
    fadds f0, f1, f0
    stfs f0, 0x28(r31)
    stfs f30, 0x24(r31)
    bl direction_angles_from_a_to_b
    lwz r0, battle_party_left_to_act
    cmpwi r0, 0x0
    bne L_80012A98
    lfs f0, lbl_803481B8
    li r0, 0x4
    stfs f0, 0x8(r30)
    sth r0, 0x30(r30)
L_80012A98:
    lha r0, 0x8(r1)
    li r4, 0x2
    extsb r3, r0
    bl battle_status_window_set_step_gated
    lha r0, 0x8(r1)
    li r4, 0x1
    extsb r3, r0
    bl battle_status_window_show_or_hide_gated
    lwz r0, battle_camera_reset_held
    cmpwi r0, 0x0
    beq L_80012AE8
    lhz r0, 0x12(r29)
    cmplwi r0, 0x0
    bne L_80012CDC
    lhz r0, 0x10(r29)
    cmplwi r0, 0x0
    bne L_80012CDC
    li r0, 0x0
    stw r0, battle_camera_reset_held
    b L_80012CDC
L_80012AE8:
    lwz r3, 0x0(r29)
    rlwinm. r0, r3, 0, 25, 25
    beq L_80012B18
    rlwinm. r0, r3, 0, 26, 26
    beq L_80012B18
    lfs f1, battle_camera_saved_yaw
    li r0, 0x1
    lfs f0, lbl_803481B8
    stfs f1, 0x8(r30)
    stfs f0, 0x10(r30)
    stw r0, battle_camera_reset_held
    b L_80012CDC
L_80012B18:
    lha r0, 0x18(r29)
    li r4, 0x0
    cmpwi r0, 0x0
    beq L_80012B48
    psq_l f2, 0x18(r29), 1, 5
    li r4, 0x1
    lfs f0, lbl_80348218
    lfs f1, lbl_8034821C
    fdivs f2, f2, f0
    lfs f0, 0x8(r30)
    fmadds f0, f1, f2, f0
    stfs f0, 0x8(r30)
L_80012B48:
    lha r3, 0x1a(r29)
    extsh. r0, r3
    beq L_80012BDC
    psq_l f1, 0x1a(r29), 1, 5
    xoris r3, r3, 0x8000
    lfs f0, lbl_80348218
    lis r0, 0x4330
    stw r3, 0x34(r1)
    fdivs f3, f1, f0
    lfs f4, lbl_80348220
    stw r0, 0x30(r1)
    lfd f2, lbl_803481E8
    lfd f1, 0x30(r1)
    lfs f0, lbl_803481B8
    fsubs f1, f1, f2
    fmuls f3, f4, f3
    fcmpo cr0, f1, f0
    bge L_80012BC0
    lfs f1, 0x10(r30)
    lfs f0, lbl_80348224
    fadds f1, f1, f3
    stfs f1, 0x10(r30)
    lfs f2, 0x10(r30)
    lfs f1, 0x24(r31)
    fadds f1, f2, f1
    fcmpo cr0, f1, f0
    bge L_80012BD8
    fsubs f0, f2, f3
    stfs f0, 0x10(r30)
    b L_80012BD8
L_80012BC0:
    lfs f1, 0x10(r30)
    lfs f0, lbl_80348224
    fcmpo cr0, f1, f0
    bge L_80012BD8
    fadds f0, f1, f3
    stfs f0, 0x10(r30)
L_80012BD8:
    li r4, 0x1
L_80012BDC:
    cmpwi r4, 0x0
    bne L_80012CDC
    lwz r0, 0x0(r29)
    rlwinm. r0, r0, 0, 21, 21
    beq L_80012C7C
    lhz r0, 0x12(r29)
    cmplwi r0, 0x0
    beq L_80012C2C
    psq_l f1, 0x12(r29), 1, 3
    lfs f0, lbl_80348228
    lfs f3, lbl_80348220
    fdivs f2, f1, f0
    lfs f1, 0x10(r30)
    lfs f0, lbl_80348224
    fcmpo cr0, f1, f0
    fmuls f0, f3, f2
    bge L_80012CDC
    fadds f0, f1, f0
    stfs f0, 0x10(r30)
    b L_80012CDC
L_80012C2C:
    lhz r0, 0x10(r29)
    cmplwi r0, 0x0
    beq L_80012CDC
    psq_l f1, 0x10(r29), 1, 3
    lfs f0, lbl_80348228
    lfs f3, lbl_8034821C
    fdivs f2, f1, f0
    lfs f1, 0x10(r30)
    lfs f0, lbl_80348224
    fmuls f3, f3, f2
    fadds f1, f1, f3
    stfs f1, 0x10(r30)
    lfs f2, 0x10(r30)
    lfs f1, 0x24(r31)
    fadds f1, f2, f1
    fcmpo cr0, f1, f0
    bge L_80012CDC
    fsubs f0, f2, f3
    stfs f0, 0x10(r30)
    b L_80012CDC
L_80012C7C:
    lhz r0, 0x12(r29)
    lfs f1, lbl_803481B8
    cmplwi r0, 0x0
    beq L_80012CA4
    psq_l f2, 0x12(r29), 1, 3
    lfs f0, lbl_80348228
    lfs f1, lbl_80348220
    fdivs f0, f2, f0
    fmuls f1, f1, f0
    b L_80012CC4
L_80012CA4:
    lhz r0, 0x10(r29)
    cmplwi r0, 0x0
    beq L_80012CC4
    psq_l f2, 0x10(r29), 1, 3
    lfs f0, lbl_80348228
    lfs f1, lbl_8034821C
    fdivs f0, f2, f0
    fmuls f1, f1, f0
L_80012CC4:
    lfs f0, lbl_803481B8
    fcmpu cr0, f1, f0
    beq L_80012CDC
    lfs f0, 0x8(r30)
    fadds f0, f0, f1
    stfs f0, 0x8(r30)
L_80012CDC:
    lfs f1, 0x24(r31)
    addi r3, r31, 0x2c
    lfs f0, 0x10(r30)
    addi r4, r31, 0x38
    addi r5, r31, 0x20
    fadds f0, f1, f0
    stfs f0, 0x24(r31)
    bl direction_angles_from_a_to_b
    b L_80012EE4
L_80012D00:
    lha r0, 0xa(r1)
    addi r4, r31, 0x20
    lfs f1, 0x8(r30)
    addi r5, r31, 0x38
    extsb r3, r0
    bl battle_character_placement_points
    addi r3, r31, 0x2c
    addi r4, r31, 0x38
    addi r5, r31, 0x20
    bl direction_angles_from_a_to_b
    lha r3, 0x2(r30)
    lha r0, 0xa(r1)
    cmpw r3, r0
    beq L_80012D94
    lfs f0, lbl_803481B8
    lis r3, battle_character_tasks@ha
    addi r5, r3, battle_character_tasks@l
    li r4, 0x0
    stfs f0, 0x8(r30)
    b L_80012D88
L_80012D50:
    lwz r3, 0x0(r5)
    cmplwi r3, 0x0
    beq L_80012D80
    lwz r3, 0x24(r3)
    lwz r3, 0x4c(r3)
    lwz r0, 0xf0(r3)
    clrrwi. r0, r0, 31
    bne L_80012D80
    stfs f0, 0x164(r3)
    lwz r0, 0x1ec(r3)
    oris r0, r0, 0x2000
    stw r0, 0x1ec(r3)
L_80012D80:
    addi r5, r5, 0x4
    addi r4, r4, 0x1
L_80012D88:
    extsb r0, r4
    cmpwi r0, 0xe
    blt L_80012D50
L_80012D94:
    lha r0, 0xa(r1)
    li r4, -0x1
    li r5, 0x0
    extsb r3, r0
    bl battle_camera_fade_characters_near_eye
    lwz r0, battle_party_left_to_act
    cmpwi r0, 0x0
    beq L_80012DBC
    li r0, 0x1
    sth r0, 0x30(r30)
L_80012DBC:
    lwz r0, battle_camera_reset_held
    cmpwi r0, 0x0
    beq L_80012DEC
    lhz r0, 0x12(r29)
    cmplwi r0, 0x0
    bne L_80012E84
    lhz r0, 0x10(r29)
    cmplwi r0, 0x0
    bne L_80012E84
    li r0, 0x0
    stw r0, battle_camera_reset_held
    b L_80012E84
L_80012DEC:
    lwz r3, 0x0(r29)
    rlwinm. r0, r3, 0, 25, 25
    beq L_80012E14
    rlwinm. r0, r3, 0, 26, 26
    beq L_80012E14
    lfs f0, lbl_803481B8
    li r0, 0x1
    stfs f0, 0x8(r30)
    stw r0, battle_camera_reset_held
    b L_80012E84
L_80012E14:
    lha r0, 0x18(r29)
    cmpwi r0, 0x0
    beq L_80012E38
    psq_l f2, 0x18(r29), 1, 5
    lfs f0, lbl_80348218
    lfs f1, lbl_803481CC
    fdivs f0, f2, f0
    fmuls f31, f1, f0
    b L_80012E74
L_80012E38:
    lhz r0, 0x12(r29)
    cmplwi r0, 0x0
    beq L_80012E54
    psq_l f1, 0x12(r29), 1, 3
    lfs f0, lbl_80348228
    fdivs f31, f1, f0
    b L_80012E74
L_80012E54:
    lhz r0, 0x10(r29)
    cmplwi r0, 0x0
    beq L_80012E74
    psq_l f2, 0x10(r29), 1, 3
    lfs f0, lbl_80348228
    lfs f1, lbl_803481CC
    fdivs f0, f2, f0
    fmuls f31, f1, f0
L_80012E74:
    lfs f1, lbl_803481C0
    lfs f0, 0x8(r30)
    fmadds f0, f1, f31, f0
    stfs f0, 0x8(r30)
L_80012E84:
    lfs f1, 0x8(r30)
    lfs f0, lbl_803481B8
    fcmpo cr0, f1, f0
    bge L_80012EA0
    lfs f0, lbl_8034822C
    fadds f0, f0, f1
    stfs f0, 0x8(r30)
L_80012EA0:
    lfs f1, 0x8(r30)
    lfs f0, lbl_8034822C
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_80012EBC
    fsubs f0, f1, f0
    stfs f0, 0x8(r30)
L_80012EBC:
    lha r0, 0xa(r1)
    extsb r3, r0
    bl battle_member_apply_model_records
    b L_80012EE4
L_80012ECC:
    lha r3, 0x2(r30)
    lha r0, 0xa(r1)
    cmpw r3, r0
    beq L_80012EE4
    li r0, 0x1
    sth r0, 0x30(r30)
L_80012EE4:
    lha r0, 0xa(r1)
    sth r0, 0x2(r30)
    lha r0, 0x8(r1)
    sth r0, 0x4(r30)
L_80012EF4:
    psq_l f31, 0x68(r1), 0, 0
    lfd f31, 0x60(r1)
    psq_l f30, 0x58(r1), 0, 0
    lfd f30, 0x50(r1)
    lwz r31, 0x4c(r1)
    lwz r30, 0x48(r1)
    lwz r29, 0x44(r1)
    lwz r0, 0x74(r1)
    lwz r28, 0x40(r1)
    mtlr r0
    addi r1, r1, 0x70
    blr
}
