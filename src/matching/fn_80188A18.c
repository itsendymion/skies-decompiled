extern int field_menu_root;
extern unsigned char menu_page_records[];
extern void command_list_entry_fill();
extern const float command_list_depth_offset[2];
extern void text_style_get_depth();
extern void text_style_set_depth();
extern const double lbl_8034B310;
extern void text_colour_stack_push();
extern void text_style_set_colour();
extern const float lbl_8034B320;
extern const float lbl_8034B32C;
extern int field_menu_sprites2;
extern void sprite_file_find_group();
extern void field_menu_tint_icon_by_member();
extern void weapon_wielder_element_colour();
extern void field_menu_classify_ship_item();
extern void sprite_group_draw_quads_state2_default();
extern void text_queue_at_position();
extern int command_list_draw_items_number_format;
extern void text_add_debug_line();
extern void text_colour_stack_pop();

/* Whole-function asm: the list origin converts
   through the GQR5 s16 fast cast (psq_st, qr5), which C cannot emit.
   */
asm void command_list_draw_items(void *menu) {
    nofralloc
    stwu r1, -0x120(r1)
    mflr r0
    stw r0, 0x124(r1)
    stfd f31, 0x110(r1)
    psq_st f31, 0x118(r1), 0, 0
    stfd f30, 0x100(r1)
    psq_st f30, 0x108(r1), 0, 0
    stfd f29, 0xf0(r1)
    psq_st f29, 0xf8(r1), 0, 0
    stfd f28, 0xe0(r1)
    psq_st f28, 0xe8(r1), 0, 0
    stmw r21, 0xb4(r1)
    lwz r30, 0xbc(r3)
    mr r29, r3
    lbz r4, 0x0(r30)
    extsb. r0, r4
    beq L_80188A80
    blt L_80188A90
    cmpwi r0, 0x5
    bge L_80188A90
    lwz r3, field_menu_root
    lwz r3, 0x24(r3)
    lwz r3, 0x0(r3)
    lwz r0, 0x44(r3)
    extsh r7, r0
    b L_80188A90
L_80188A80:
    lis r3, menu_page_records@ha
    addi r3, r3, menu_page_records@l
    lwz r0, 0x38c(r3)
    extsh r7, r0
L_80188A90:
    lbz r3, 0x1(r30)
    lbz r0, 0x2(r30)
    extsb r6, r3
    cmpwi r6, -0x1
    stb r4, 0x0(r30)
    extsb r5, r0
    bne L_80188AB8
    li r0, 0x0
    stb r0, 0x3(r30)
    b L_80188ACC
L_80188AB8:
    extsb r8, r7
    lbz r7, 0x0(r30)
    mr r3, r30
    addi r4, r1, 0x14
    bl command_list_entry_fill
L_80188ACC:
    lfs f31, 0x2c(r29)
    psq_st f31, 0xc(r1), 1, 5
    lha r22, 0xc(r1)
    lfs f30, 0x30(r29)
    psq_st f30, 0x8(r1), 1, 5
    lha r23, 0x8(r1)
    lfs f30, 0x74(r29)
    lfs f0, command_list_depth_offset
    fadds f28, f30, f0
    bl text_style_get_depth
    fmr f0, f1
    fmr f1, f30
    fmr f30, f0
    bl text_style_set_depth
    lwz r0, 0xc(r30)
    li r3, 0x0
    cmplwi r0, 0x0
    beq L_80188B18
    li r3, 0x1
L_80188B18:
    lwz r0, 0x1c(r30)
    cmplwi r0, 0x0
    beq L_80188B28
    addi r3, r3, 0x1
L_80188B28:
    lwz r0, 0x2c(r30)
    cmplwi r0, 0x0
    beq L_80188B38
    addi r3, r3, 0x1
L_80188B38:
    lwz r0, 0x3c(r30)
    cmplwi r0, 0x0
    beq L_80188B48
    addi r3, r3, 0x1
L_80188B48:
    lwz r0, 0x4c(r30)
    cmplwi r0, 0x0
    beq L_80188B58
    addi r3, r3, 0x1
L_80188B58:
    lwz r0, 0x5c(r30)
    cmplwi r0, 0x0
    beq L_80188B68
    addi r3, r3, 0x1
L_80188B68:
    extsh. r25, r3
    ble L_801891D8
    addi r0, r22, 0x10
    lfd f31, lbl_8034B310
    mr r31, r30
    addi r28, r23, 0xc
    addi r24, r22, 0x34
    addi r26, r22, 0x104
    xoris r23, r0, 0x8000
    li r27, 0x0
    lis r22, 0x4330
    b L_801891CC
L_80188B98:
    bl text_colour_stack_push
    lbz r0, 0x6(r31)
    cmpwi r0, 0x1
    bne L_80188BBC
    lis r3, 0xff20
    addi r3, r3, 0x1008
    bl text_style_set_colour
    lfs f29, lbl_8034B320
    b L_80188BCC
L_80188BBC:
    lis r3, 0x4020
    addi r3, r3, 0x1008
    bl text_style_set_colour
    lfs f29, lbl_8034B32C
L_80188BCC:
    lbz r0, 0x0(r30)
    extsb r0, r0
    cmpwi r0, 0x2
    beq L_80188F88
    bge L_80188BF0
    cmpwi r0, 0x0
    beq L_80188CC8
    bge L_80188C00
    b L_80189094
L_80188BF0:
    cmpwi r0, 0x4
    beq L_80188FE4
    bge L_80189094
    b L_80188CC8
L_80188C00:
    lbz r0, 0x1(r30)
    extsb r0, r0
    cmpwi r0, 0x3
    beq L_80188C78
    bge L_80188C2C
    cmpwi r0, 0x1
    beq L_80188C50
    bge L_80188C64
    cmpwi r0, 0x0
    bge L_80188C3C
    b L_80188CB4
L_80188C2C:
    cmpwi r0, 0x5
    beq L_80188CA0
    bge L_80188CB4
    b L_80188C8C
L_80188C3C:
    lwz r3, field_menu_sprites2
    li r4, 0x34
    bl sprite_file_find_group
    mr r21, r3
    b L_80189094
L_80188C50:
    lwz r3, field_menu_sprites2
    li r4, 0x35
    bl sprite_file_find_group
    mr r21, r3
    b L_80189094
L_80188C64:
    lwz r3, field_menu_sprites2
    li r4, 0x37
    bl sprite_file_find_group
    mr r21, r3
    b L_80189094
L_80188C78:
    lwz r3, field_menu_sprites2
    li r4, 0x36
    bl sprite_file_find_group
    mr r21, r3
    b L_80189094
L_80188C8C:
    lwz r3, field_menu_sprites2
    li r4, 0x38
    bl sprite_file_find_group
    mr r21, r3
    b L_80189094
L_80188CA0:
    lwz r3, field_menu_sprites2
    li r4, 0x39
    bl sprite_file_find_group
    mr r21, r3
    b L_80189094
L_80188CB4:
    lwz r3, field_menu_sprites2
    li r4, 0x34
    bl sprite_file_find_group
    mr r21, r3
    b L_80189094
L_80188CC8:
    lbz r0, 0x1(r30)
    extsb r0, r0
    cmpwi r0, 0x3
    beq L_80188E64
    bge L_80188CF4
    cmpwi r0, 0x1
    beq L_80188D18
    bge L_80188E50
    cmpwi r0, 0x0
    bge L_80188D04
    b L_80188F74
L_80188CF4:
    cmpwi r0, 0x5
    beq L_80188F60
    bge L_80188F74
    b L_80188E78
L_80188D04:
    lwz r3, field_menu_sprites2
    li r4, 0x32
    bl sprite_file_find_group
    mr r21, r3
    b L_80189094
L_80188D18:
    lbz r0, 0x7(r31)
    extsb r0, r0
    cmpwi r0, 0x3
    beq L_80188D90
    bge L_80188D44
    cmpwi r0, 0x1
    beq L_80188D68
    bge L_80188D7C
    cmpwi r0, 0x0
    bge L_80188D54
    b L_80188DCC
L_80188D44:
    cmpwi r0, 0x5
    beq L_80188DB8
    bge L_80188DCC
    b L_80188DA4
L_80188D54:
    lwz r3, field_menu_sprites2
    li r4, 0x2b
    bl sprite_file_find_group
    mr r21, r3
    b L_80188DDC
L_80188D68:
    lwz r3, field_menu_sprites2
    li r4, 0x2c
    bl sprite_file_find_group
    mr r21, r3
    b L_80188DDC
L_80188D7C:
    lwz r3, field_menu_sprites2
    li r4, 0x2d
    bl sprite_file_find_group
    mr r21, r3
    b L_80188DDC
L_80188D90:
    lwz r3, field_menu_sprites2
    li r4, 0x2e
    bl sprite_file_find_group
    mr r21, r3
    b L_80188DDC
L_80188DA4:
    lwz r3, field_menu_sprites2
    li r4, 0x2f
    bl sprite_file_find_group
    mr r21, r3
    b L_80188DDC
L_80188DB8:
    lwz r3, field_menu_sprites2
    li r4, 0x30
    bl sprite_file_find_group
    mr r21, r3
    b L_80188DDC
L_80188DCC:
    lwz r3, field_menu_sprites2
    li r4, 0x2b
    bl sprite_file_find_group
    mr r21, r3
L_80188DDC:
    lbz r0, 0x5(r31)
    extsb r0, r0
    cmpwi r0, -0x1
    beq L_80188DFC
    bge L_80188E1C
    cmpwi r0, -0x2
    bge L_80188E0C
    b L_80188E1C
L_80188DFC:
    lbz r3, 0x7(r31)
    mr r4, r21
    bl field_menu_tint_icon_by_member
    b L_80189094
L_80188E0C:
    lwz r3, 0x4(r21)
    li r0, -0x1
    stw r0, 0x14(r3)
    b L_80189094
L_80188E1C:
    lwz r3, 0x8(r31)
    addi r4, r1, 0x10
    bl weapon_wielder_element_colour
    cmpwi r3, 0x0
    bne L_80188E40
    lwz r3, 0x4(r21)
    li r0, -0x1
    stw r0, 0x14(r3)
    b L_80189094
L_80188E40:
    lwz r0, 0x10(r1)
    lwz r3, 0x4(r21)
    stw r0, 0x14(r3)
    b L_80189094
L_80188E50:
    lwz r3, field_menu_sprites2
    li r4, 0x31
    bl sprite_file_find_group
    mr r21, r3
    b L_80189094
L_80188E64:
    lwz r3, field_menu_sprites2
    li r4, 0x33
    bl sprite_file_find_group
    mr r21, r3
    b L_80189094
L_80188E78:
    lwz r3, 0x8(r31)
    bl field_menu_classify_ship_item
    cmpwi r3, 0x1
    beq L_80188EC8
    bge L_80188EA4
    cmpwi r3, -0x1
    beq L_80188F24
    bge L_80188EB4
    cmpwi r3, -0x2
    bge L_80188F38
    b L_80188F4C
L_80188EA4:
    cmpwi r3, 0x3
    beq L_80188EF0
    bge L_80188F4C
    b L_80188EDC
L_80188EB4:
    lwz r3, field_menu_sprites2
    li r4, 0x3d
    bl sprite_file_find_group
    mr r21, r3
    b L_80189094
L_80188EC8:
    lwz r3, field_menu_sprites2
    li r4, 0x3e
    bl sprite_file_find_group
    mr r21, r3
    b L_80189094
L_80188EDC:
    lwz r3, field_menu_sprites2
    li r4, 0x3f
    bl sprite_file_find_group
    mr r21, r3
    b L_80189094
L_80188EF0:
    lwz r0, 0x8(r31)
    cmpwi r0, 0x1af
    bne L_80188F10
    lwz r3, field_menu_sprites2
    li r4, 0x64
    bl sprite_file_find_group
    mr r21, r3
    b L_80189094
L_80188F10:
    lwz r3, field_menu_sprites2
    li r4, 0x40
    bl sprite_file_find_group
    mr r21, r3
    b L_80189094
L_80188F24:
    lwz r3, field_menu_sprites2
    li r4, 0x42
    bl sprite_file_find_group
    mr r21, r3
    b L_80189094
L_80188F38:
    lwz r3, field_menu_sprites2
    li r4, 0x41
    bl sprite_file_find_group
    mr r21, r3
    b L_80189094
L_80188F4C:
    lwz r3, field_menu_sprites2
    li r4, 0x41
    bl sprite_file_find_group
    mr r21, r3
    b L_80189094
L_80188F60:
    lwz r3, field_menu_sprites2
    li r4, 0x3c
    bl sprite_file_find_group
    mr r21, r3
    b L_80189094
L_80188F74:
    lwz r3, field_menu_sprites2
    li r4, 0x32
    bl sprite_file_find_group
    mr r21, r3
    b L_80189094
L_80188F88:
    lbz r0, 0x1(r30)
    extsb r0, r0
    cmpwi r0, 0x1
    beq L_80188FBC
    bge L_80188FD0
    cmpwi r0, 0x0
    bge L_80188FA8
    b L_80188FD0
L_80188FA8:
    lwz r3, field_menu_sprites2
    li r4, 0x3a
    bl sprite_file_find_group
    mr r21, r3
    b L_80189094
L_80188FBC:
    lwz r3, field_menu_sprites2
    li r4, 0x3b
    bl sprite_file_find_group
    mr r21, r3
    b L_80189094
L_80188FD0:
    lwz r3, field_menu_sprites2
    li r4, 0x3a
    bl sprite_file_find_group
    mr r21, r3
    b L_80189094
L_80188FE4:
    lwz r3, 0x8(r31)
    bl field_menu_classify_ship_item
    cmpwi r3, 0x2
    beq L_8018903C
    bge L_80189008
    cmpwi r3, 0x0
    beq L_80189014
    bge L_80189028
    b L_80189084
L_80189008:
    cmpwi r3, 0x4
    bge L_80189084
    b L_80189050
L_80189014:
    lwz r3, field_menu_sprites2
    li r4, 0x3d
    bl sprite_file_find_group
    mr r21, r3
    b L_80189094
L_80189028:
    lwz r3, field_menu_sprites2
    li r4, 0x3e
    bl sprite_file_find_group
    mr r21, r3
    b L_80189094
L_8018903C:
    lwz r3, field_menu_sprites2
    li r4, 0x3f
    bl sprite_file_find_group
    mr r21, r3
    b L_80189094
L_80189050:
    lwz r0, 0x8(r31)
    cmpwi r0, 0x1af
    bne L_80189070
    lwz r3, field_menu_sprites2
    li r4, 0x64
    bl sprite_file_find_group
    mr r21, r3
    b L_80189094
L_80189070:
    lwz r3, field_menu_sprites2
    li r4, 0x40
    bl sprite_file_find_group
    mr r21, r3
    b L_80189094
L_80189084:
    lwz r3, field_menu_sprites2
    li r4, 0x42
    bl sprite_file_find_group
    mr r21, r3
L_80189094:
    stw r23, 0xa4(r1)
    xoris r0, r28, 0x8000
    fmr f1, f28
    lfs f3, lbl_8034B320
    stw r22, 0xa0(r1)
    fmr f4, f29
    mr r3, r21
    li r6, 0x1
    lfd f0, 0xa0(r1)
    stw r0, 0xac(r1)
    fsubs f2, f0, f31
    stw r22, 0xa8(r1)
    lfd f0, 0xa8(r1)
    stfs f2, 0x14(r21)
    fsubs f0, f0, f31
    stfs f0, 0x18(r21)
    lfs f2, 0x78(r29)
    lwz r4, 0x80(r29)
    lwz r5, 0x7c(r29)
    bl sprite_group_draw_quads_state2_default
    lwz r5, 0x4(r21)
    li r0, -0x1
    extsh r3, r24
    extsh r4, r28
    stw r0, 0x14(r5)
    lwz r5, 0xc(r31)
    bl text_queue_at_position
    lbz r0, 0x0(r30)
    extsb r0, r0
    cmpwi r0, 0x5
    bge L_801891B8
    cmpwi r0, 0x0
    bge L_8018911C
    b L_801891B8
L_8018911C:
    lbz r6, 0x5(r31)
    extsb r6, r6
    cmpwi r6, -0x1
    beq L_8018913C
    bge L_801891A4
    cmpwi r6, -0x2
    bge L_801891B8
    b L_801891A4
L_8018913C:
    lwz r3, field_menu_sprites2
    li r4, 0x4f
    bl sprite_file_find_group
    lis r4, 0x4330
    xoris r0, r26, 0x8000
    stw r0, 0xac(r1)
    xoris r0, r28, 0x8000
    lfd f2, lbl_8034B310
    fmr f4, f29
    stw r4, 0xa8(r1)
    li r6, 0x1
    lfs f3, lbl_8034B320
    lfd f0, 0xa8(r1)
    stw r0, 0xa4(r1)
    fsubs f1, f0, f2
    stw r4, 0xa0(r1)
    lfd f0, 0xa0(r1)
    stfs f1, 0x14(r3)
    fsubs f0, f0, f2
    stfs f0, 0x18(r3)
    lfs f1, 0x74(r29)
    lfs f2, 0x78(r29)
    lwz r4, 0x80(r29)
    lwz r5, 0x7c(r29)
    bl sprite_group_draw_quads_state2_default
    b L_801891B8
L_801891A4:
    extsh r3, r26
    extsh r4, r28
    la r5, command_list_draw_items_number_format
    crclr 6
    bl text_add_debug_line
L_801891B8:
    li r3, 0x1
    bl text_colour_stack_pop
    addi r31, r31, 0x10
    addi r28, r28, 0x18
    addi r27, r27, 0x1
L_801891CC:
    extsh r0, r27
    cmpw r0, r25
    blt L_80188B98
L_801891D8:
    fmr f1, f30
    bl text_style_set_depth
    psq_l f31, 0x118(r1), 0, 0
    lfd f31, 0x110(r1)
    psq_l f30, 0x108(r1), 0, 0
    lfd f30, 0x100(r1)
    psq_l f29, 0xf8(r1), 0, 0
    lfd f29, 0xf0(r1)
    psq_l f28, 0xe8(r1), 0, 0
    lfd f28, 0xe0(r1)
    lmw r21, 0xb4(r1)
    lwz r0, 0x124(r1)
    mtlr r0
    addi r1, r1, 0x120
    blr
}
