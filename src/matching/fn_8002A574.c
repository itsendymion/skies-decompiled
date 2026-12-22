extern void battle_status_window_build_entries();
extern unsigned char battle_status_windows[];
extern const double lbl_803484A8;
extern const float lbl_803484F4;
extern const float lbl_803484F0;
extern const float lbl_803484B0;
extern void battle_character_exists_s8();
extern const float lbl_803484D0;
extern void battle_character_find_by_id_or_first();
extern int battle_debug_root;
extern unsigned char battle_members[];
extern int current_battle_phase;
extern const float lbl_803484F8;
extern void battle_name_label_place();
extern int battle_status_step_zero_text;
extern void fn_8025CB24();
extern unsigned char battle_status_step_format[3];
extern void fn_802623AC();
extern long long status_window_textures;
extern void status_window_draw_layout();
extern const float lbl_80348504;
extern void battle_draw_slot_panels();
extern void battle_target_box_pulsing();
extern const float lbl_80348508;
extern void render_matrix_project_to_screen();
extern void battle_draw_connector();

/* Whole-function asm: the window coordinates and the
   gauge step convert through the GQR5 s16 fast cast (psq_st, qr5), which C
   cannot emit. */
asm void battle_status_window_task(void *task) {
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
    stmw r27, 0x4c(r1)
    mr r27, r3
    li r30, 0x0
    lbz r0, 0x19(r3)
    lwz r31, 0x24(r3)
    cmpwi r0, 0x2
    beq L_8002A5D4
    bge L_8002A5E4
    cmpwi r0, 0x1
    bge L_8002A5C4
    b L_8002A5E4
L_8002A5C4:
    lwz r0, 0x0(r31)
    rlwinm r0, r0, 0, 2, 0
    stw r0, 0x0(r31)
    b L_8002B0F8
L_8002A5D4:
    lbz r0, 0x18(r27)
    ori r0, r0, 0x40
    stb r0, 0x18(r27)
    b L_8002B0F8
L_8002A5E4:
    lfs f0, 0xc(r31)
    stfs f0, 0x20(r27)
    lha r0, 0x1fe(r31)
    cmpwi r0, 0x0
    bne L_8002A618
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 2, 9
    beq L_8002A668
    li r3, 0x1
    li r0, 0x12c
    sth r3, 0x1fe(r31)
    sth r0, 0x200(r31)
    b L_8002A668
L_8002A618:
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 2, 9
    beq L_8002A630
    lwz r0, 0x8(r31)
    cmpwi r0, 0x0
    bne L_8002A63C
L_8002A630:
    li r0, 0x0
    sth r0, 0x1fe(r31)
    b L_8002A668
L_8002A63C:
    lha r3, 0x200(r31)
    subi r0, r3, 0x1
    sth r0, 0x200(r31)
    lha r0, 0x200(r31)
    cmpwi r0, 0x0
    bge L_8002A668
    lwz r3, 0x0(r31)
    li r0, 0x0
    rlwinm r3, r3, 0, 11, 1
    stw r3, 0x0(r31)
    sth r0, 0x1fe(r31)
L_8002A668:
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 10, 10
    beq L_8002A6A0
    li r0, 0x0
    sth r0, 0x1fe(r31)
    lha r3, 0x1fc(r31)
    subi r0, r3, 0x1
    sth r0, 0x1fc(r31)
    lha r0, 0x1fc(r31)
    cmpwi r0, 0x0
    bge L_8002A6A0
    lwz r0, 0x0(r31)
    rlwinm r0, r0, 0, 11, 1
    stw r0, 0x0(r31)
L_8002A6A0:
    lha r5, 0x12(r31)
    li r0, 0x2
    subi r4, r5, 0x2
    subfic r3, r5, 0x2
    nor r3, r4, r3
    cmpwi r5, 0x9
    srawi r3, r3, 31
    and r29, r0, r3
    beq L_8002A7A8
    mr r3, r31
    li r4, 0x1
    bl battle_status_window_build_entries
    lha r0, 0x12(r31)
    mr r28, r3
    cmpwi r0, 0x5
    beq L_8002A6F8
    cmpwi r0, 0x3
    beq L_8002A6F8
    cmpwi r0, 0x7
    beq L_8002A6F8
    cmpwi r0, 0xa
    bne L_8002A700
L_8002A6F8:
    li r28, 0x0
    b L_8002A7B8
L_8002A700:
    cmpwi r0, 0x2
    beq L_8002A75C
    clrlwi. r0, r28, 24
    beq L_8002A75C
    lha r4, 0x10(r31)
    lis r0, 0x4330
    lis r3, battle_status_windows@ha
    stw r0, 0x30(r1)
    xoris r0, r4, 0x8000
    lfd f1, lbl_803484A8
    stw r0, 0x34(r1)
    slwi r0, r4, 2
    addi r3, r3, battle_status_windows@l
    lfs f2, lbl_803484F4
    lfd f0, 0x30(r1)
    lwzx r3, r3, r0
    fsubs f1, f0, f1
    lfs f0, lbl_803484F0
    cmplwi r3, 0x0
    fnmsubs f0, f2, f1, f0
    beq L_8002A7B8
    stfs f0, 0xc(r3)
    b L_8002A7B8
L_8002A75C:
    lha r4, 0x10(r31)
    lis r0, 0x4330
    lis r3, battle_status_windows@ha
    stw r0, 0x30(r1)
    xoris r0, r4, 0x8000
    lfd f1, lbl_803484A8
    stw r0, 0x34(r1)
    slwi r0, r4, 2
    addi r3, r3, battle_status_windows@l
    lfs f2, lbl_803484F4
    lfd f0, 0x30(r1)
    lwzx r3, r3, r0
    fsubs f1, f0, f1
    lfs f0, lbl_803484B0
    cmplwi r3, 0x0
    fnmsubs f0, f2, f1, f0
    beq L_8002A7B8
    stfs f0, 0xc(r3)
    b L_8002A7B8
L_8002A7A8:
    mr r3, r31
    li r4, 0x0
    bl battle_status_window_build_entries
    li r28, 0x0
L_8002A7B8:
    lha r3, 0x10(r31)
    cmpwi r3, 0x4
    blt L_8002A7E8
    bl battle_character_exists_s8
    cmpwi r3, 0x0
    bne L_8002A7E8
    lfs f1, lbl_803484D0
    lfs f0, 0x20(r31)
    fcmpu cr0, f1, f0
    bne L_8002A7E8
    li r0, 0x0
    stw r0, 0x8(r31)
L_8002A7E8:
    lha r3, 0x10(r31)
    cmpwi r3, 0x4
    blt L_8002A800
    lwz r0, 0x8(r31)
    cmpwi r0, 0x0
    beq L_8002AA10
L_8002A800:
    extsb r3, r3
    bl battle_character_find_by_id_or_first
    cmplwi r3, 0x0
    beq L_8002B0F8
    lwz r4, 0x24(r3)
    lfs f0, 0x1c(r4)
    stfs f0, 0x4c(r31)
    lwz r4, 0x24(r3)
    lfs f0, 0x20(r4)
    stfs f0, 0x50(r31)
    lwz r3, 0x24(r3)
    lfs f0, 0x24(r3)
    stfs f0, 0x54(r31)
    lwz r0, battle_debug_root
    cmplwi r0, 0x0
    bne L_8002A86C
    lha r0, 0x10(r31)
    lis r3, battle_members@ha
    addi r3, r3, battle_members@l
    lwz r4, 0x2c(r31)
    slwi r0, r0, 2
    lwzx r3, r3, r0
    lwz r30, 0x14(r3)
    cmpw r30, r4
    ble L_8002A870
    mr r30, r4
    b L_8002A870
L_8002A86C:
    li r30, 0xff
L_8002A870:
    lwz r0, current_battle_phase
    cmpwi r0, 0x6
    bne L_8002A8FC
    lwz r3, 0x14(r31)
    cmpwi r3, 0x0
    beq L_8002A8FC
    lwz r0, 0x28(r31)
    cmpw r30, r0
    bne L_8002A8FC
    lwz r0, 0x18(r31)
    cmpwi r0, 0x0
    bne L_8002A8FC
    lwz r0, 0x1c(r31)
    cmpwi r0, 0x0
    bne L_8002A8FC
    lha r0, 0x1ee(r31)
    cmpwi r0, 0x1
    bne L_8002A8D4
    subf. r30, r3, r30
    bge L_8002A8C4
    li r30, 0x0
L_8002A8C4:
    stw r30, 0x38(r31)
    li r0, 0x1
    stw r0, 0x1c(r31)
    b L_8002A8FC
L_8002A8D4:
    cmpwi r0, 0x2
    bne L_8002A8FC
    lwz r0, 0x2c(r31)
    add r30, r30, r3
    cmpw r30, r0
    ble L_8002A8F0
    mr r30, r0
L_8002A8F0:
    stw r30, 0x38(r31)
    li r0, 0x1
    stw r0, 0x1c(r31)
L_8002A8FC:
    lha r0, 0x10(r31)
    cmpwi r0, 0x4
    bge L_8002A924
    cmpwi r30, 0x0
    ble L_8002A91C
    li r0, 0x1
    stw r0, 0x8(r31)
    b L_8002A924
L_8002A91C:
    li r0, 0x0
    stw r0, 0x8(r31)
L_8002A924:
    lha r0, 0x12(r31)
    cmpwi r0, 0x7
    beq L_8002A9F8
    bge L_8002A940
    cmpwi r0, 0x3
    bge L_8002A948
    b L_8002A9F8
L_8002A940:
    cmpwi r0, 0x9
    bge L_8002A9F8
L_8002A948:
    lwz r0, 0x4(r31)
    cmpwi r0, 0x1
    bne L_8002A9E8
    lwz r0, 0x1c(r31)
    cmpwi r0, 0x1
    bne L_8002A964
    lwz r30, 0x38(r31)
L_8002A964:
    lwz r0, 0x28(r31)
    cmpw r0, r30
    beq L_8002AA10
    ble L_8002A980
    li r0, 0x1
    stw r0, 0x18(r31)
    b L_8002A98C
L_8002A980:
    bge L_8002A98C
    li r0, 0x2
    stw r0, 0x18(r31)
L_8002A98C:
    lwz r3, 0x28(r31)
    lis r0, 0x4330
    stw r0, 0x30(r1)
    subf r3, r30, r3
    lfd f2, lbl_803484A8
    xoris r3, r3, 0x8000
    stw r3, 0x34(r1)
    lfd f0, 0x30(r1)
    fsubs f0, f0, f2
    fabs f0, f0
    frsp f30, f0
    psq_st f30, 0x18(r1), 1, 5
    lha r3, 0x18(r1)
    stw r0, 0x38(r1)
    xoris r0, r3, 0x8000
    lfs f0, lbl_803484F8
    stw r0, 0x3c(r1)
    lfd f1, 0x38(r1)
    fsubs f1, f1, f2
    fdivs f0, f1, f0
    stfs f0, 0x24(r31)
    stw r30, 0x28(r31)
    b L_8002AA10
L_8002A9E8:
    li r0, 0x0
    stw r0, 0x1c(r31)
    stw r0, 0x18(r31)
    b L_8002AA10
L_8002A9F8:
    lwz r0, 0x4(r31)
    cmpwi r0, 0x0
    bne L_8002AA10
    li r0, 0x0
    stw r0, 0x1c(r31)
    stw r0, 0x18(r31)
L_8002AA10:
    mr r3, r31
    mr r4, r29
    mr r5, r28
    bl battle_name_label_place
    lwz r0, 0x8(r31)
    cmpwi r0, 0x0
    bne L_8002AA30
    li r30, 0x0
L_8002AA30:
    lha r0, 0x12(r31)
    cmpwi r0, 0x8
    beq L_8002AA60
    bge L_8002AA54
    cmpwi r0, 0x7
    bge L_8002ABE4
    cmpwi r0, 0x3
    bge L_8002AA60
    b L_8002ABE4
L_8002AA54:
    cmpwi r0, 0xa
    beq L_8002AB78
    b L_8002ABE4
L_8002AA60:
    cmpwi r0, 0x6
    beq L_8002AA70
    cmpwi r0, 0x8
    bne L_8002AA90
L_8002AA70:
    lwz r0, 0x14(r31)
    cmpwi r0, 0x0
    bne L_8002AA90
    addi r3, r31, 0x78
    la r4, battle_status_step_zero_text
    crclr 6
    bl fn_8025CB24
    b L_8002AAA4
L_8002AA90:
    lwz r5, 0x14(r31)
    addi r3, r31, 0x78
    la r4, battle_status_step_format
    crclr 6
    bl fn_8025CB24
L_8002AAA4:
    lwz r0, 0x4(r31)
    cmpwi r0, 0x1
    bne L_8002AC40
    lwz r0, 0x18(r31)
    cmpwi r0, 0x1
    bne L_8002AB18
    lfs f1, 0x20(r31)
    xoris r0, r30, 0x8000
    lfs f0, 0x24(r31)
    lis r3, 0x4330
    stw r0, 0x3c(r1)
    fsubs f2, f1, f0
    lfd f1, lbl_803484A8
    stw r3, 0x38(r1)
    lfd f0, 0x38(r1)
    stfs f2, 0x20(r31)
    fsubs f0, f0, f1
    lfs f2, 0x20(r31)
    fcmpo cr0, f2, f0
    cror eq, lt, eq
    bne L_8002AC40
    stw r0, 0x3c(r1)
    li r0, 0xa
    stw r3, 0x38(r1)
    lfd f0, 0x38(r1)
    fsubs f0, f0, f1
    stfs f0, 0x20(r31)
    stw r0, 0x18(r31)
    b L_8002AC40
L_8002AB18:
    cmpwi r0, 0x2
    bne L_8002AC40
    lfs f1, 0x20(r31)
    xoris r0, r30, 0x8000
    lfs f0, 0x24(r31)
    lis r3, 0x4330
    stw r0, 0x3c(r1)
    fadds f2, f1, f0
    lfd f1, lbl_803484A8
    stw r3, 0x38(r1)
    lfd f0, 0x38(r1)
    stfs f2, 0x20(r31)
    fsubs f0, f0, f1
    lfs f2, 0x20(r31)
    fcmpo cr0, f2, f0
    ble L_8002AC40
    stw r0, 0x3c(r1)
    li r0, 0xa
    stw r3, 0x38(r1)
    lfd f0, 0x38(r1)
    fsubs f0, f0, f1
    stfs f0, 0x20(r31)
    stw r0, 0x18(r31)
    b L_8002AC40
L_8002AB78:
    lwz r5, 0x14(r31)
    addi r3, r31, 0x78
    la r4, battle_status_step_format
    crclr 6
    bl fn_8025CB24
    li r0, 0x3
    sth r0, 0x1ee(r31)
    lwz r0, 0x4(r31)
    cmpwi r0, 0x1
    bne L_8002AC40
    lwz r3, 0x28(r31)
    lis r0, 0x4330
    stw r0, 0x38(r1)
    xoris r3, r3, 0x8000
    lfd f1, lbl_803484A8
    stw r3, 0x3c(r1)
    lfs f2, 0x20(r31)
    lfd f0, 0x38(r1)
    fsubs f0, f0, f1
    fcmpu cr0, f2, f0
    beq L_8002AC40
    stw r3, 0x3c(r1)
    stw r0, 0x38(r1)
    lfd f0, 0x38(r1)
    fsubs f0, f0, f1
    stfs f0, 0x20(r31)
    b L_8002AC40
L_8002ABE4:
    addi r3, r31, 0x78
    la r4, battle_status_step_zero_text
    crclr 6
    bl fn_8025CB24
    lwz r0, 0x4(r31)
    cmpwi r0, 0x1
    bne L_8002AC40
    lwz r3, 0x28(r31)
    lis r0, 0x4330
    stw r0, 0x38(r1)
    xoris r3, r3, 0x8000
    lfd f1, lbl_803484A8
    stw r3, 0x3c(r1)
    lfs f2, 0x20(r31)
    lfd f0, 0x38(r1)
    fsubs f0, f0, f1
    fcmpu cr0, f2, f0
    beq L_8002AC40
    stw r3, 0x3c(r1)
    stw r0, 0x38(r1)
    lfd f0, 0x38(r1)
    fsubs f0, f0, f1
    stfs f0, 0x20(r31)
L_8002AC40:
    lwz r3, 0x2c(r31)
    lis r0, 0x4330
    stw r0, 0x38(r1)
    xoris r0, r3, 0x8000
    lfd f1, lbl_803484A8
    stw r0, 0x3c(r1)
    lfs f2, 0x20(r31)
    lfd f0, 0x38(r1)
    fsubs f0, f0, f1
    fdivs f0, f2, f0
    stfs f0, 0x1e4(r31)
    lwz r0, 0x4(r31)
    cmpwi r0, 0x1
    bne L_8002AD0C
    lwz r3, 0x0(r31)
    clrrwi. r0, r3, 31
    beq L_8002AD0C
    rlwinm. r0, r3, 0, 2, 2
    bne L_8002ACA4
    rlwinm. r0, r3, 0, 4, 4
    bne L_8002ACA4
    rlwinm. r0, r3, 0, 6, 6
    bne L_8002ACA4
    rlwinm. r0, r3, 0, 8, 8
    beq L_8002AD0C
L_8002ACA4:
    lwz r0, 0x0(r31)
    rlwinm r0, r0, 0, 3, 1
    stw r0, 0x0(r31)
    lwz r0, 0x0(r31)
    rlwinm r0, r0, 0, 5, 3
    stw r0, 0x0(r31)
    lwz r0, 0x0(r31)
    rlwinm r0, r0, 0, 7, 5
    stw r0, 0x0(r31)
    lwz r0, 0x0(r31)
    rlwinm r0, r0, 0, 9, 7
    stw r0, 0x0(r31)
    lhz r0, 0x40(r31)
    cmplwi r0, 0x0
    beq L_8002AD0C
    li r6, 0x0
    mr r3, r31
    sth r6, 0x6c(r31)
    li r4, 0x1
    lhz r5, 0x3c(r31)
    lhz r0, 0x40(r31)
    andc r0, r5, r0
    sth r0, 0x3c(r31)
    sth r6, 0x40(r31)
    bl battle_status_window_build_entries
    mr r28, r3
L_8002AD0C:
    lwz r0, 0x4(r31)
    cmpwi r0, 0x1
    bne L_8002B0BC
    lwz r0, 0x0(r31)
    clrrwi. r0, r0, 31
    bne L_8002B0BC
    lha r4, 0x44(r31)
    extsh. r0, r4
    bne L_8002AD3C
    li r0, 0xff
    stb r0, 0x1f0(r31)
    b L_8002AEDC
L_8002AD3C:
    lha r3, 0x48(r31)
    cmpwi r3, 0x0
    ble L_8002AD74
    subi r0, r3, 0x1
    sth r0, 0x48(r31)
    lha r0, 0x44(r31)
    cmpwi r0, 0x1
    bne L_8002AD68
    li r0, 0x0
    stb r0, 0x1f0(r31)
    b L_8002AEDC
L_8002AD68:
    li r0, 0xff
    stb r0, 0x1f0(r31)
    b L_8002AEDC
L_8002AD74:
    cmpwi r4, 0x1
    bne L_8002AE00
    lha r3, 0x46(r31)
    li r4, 0x100
    lis r0, 0x4330
    lfd f1, lbl_803484A8
    divw r3, r4, r3
    stw r0, 0x38(r1)
    xoris r0, r3, 0x8000
    stw r0, 0x3c(r1)
    lfd f0, 0x38(r1)
    fsubs f1, f0, f1
    bl fn_802623AC
    lha r3, 0x6e(r31)
    lis r0, 0x4330
    stw r0, 0x30(r1)
    frsp f2, f1
    xoris r0, r3, 0x8000
    lfd f1, lbl_803484A8
    stw r0, 0x34(r1)
    lfd f0, 0x30(r1)
    fsubs f0, f0, f1
    fadds f0, f0, f2
    fctiwz f0, f0
    stfd f0, 0x40(r1)
    lwz r0, 0x44(r1)
    sth r0, 0x6e(r31)
    lha r0, 0x6e(r31)
    cmpwi r0, 0xff
    blt L_8002AE94
    li r3, 0xff
    li r0, 0x0
    sth r3, 0x6e(r31)
    sth r0, 0x44(r31)
    b L_8002AE94
L_8002AE00:
    lha r3, 0x46(r31)
    li r4, 0x100
    lis r0, 0x4330
    lfd f1, lbl_803484A8
    divw r3, r4, r3
    stw r0, 0x40(r1)
    xoris r0, r3, 0x8000
    stw r0, 0x44(r1)
    lfd f0, 0x40(r1)
    fsubs f1, f0, f1
    bl fn_802623AC
    lha r3, 0x6e(r31)
    lis r0, 0x4330
    stw r0, 0x38(r1)
    frsp f2, f1
    xoris r0, r3, 0x8000
    lfd f1, lbl_803484A8
    stw r0, 0x3c(r1)
    lfd f0, 0x38(r1)
    fsubs f0, f0, f1
    fsubs f0, f0, f2
    fctiwz f0, f0
    stfd f0, 0x30(r1)
    lwz r0, 0x34(r1)
    sth r0, 0x6e(r31)
    lha r0, 0x6e(r31)
    cmpwi r0, 0x0
    bgt L_8002AE94
    li r0, 0x0
    sth r0, 0x6e(r31)
    sth r0, 0x44(r31)
    stw r0, 0x4(r31)
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 1, 1
    beq L_8002AE94
    li r0, 0x1
    stb r0, 0x19(r27)
L_8002AE94:
    lha r0, 0x6e(r31)
    stb r0, 0x1f0(r31)
    lha r0, 0x6e(r31)
    stb r0, 0xbe(r31)
    lha r0, 0x6e(r31)
    stb r0, 0xe2(r31)
    lha r0, 0x6e(r31)
    stb r0, 0x106(r31)
    lha r0, 0x6e(r31)
    stb r0, 0x12a(r31)
    lha r0, 0x6e(r31)
    stb r0, 0x14e(r31)
    lha r0, 0x6e(r31)
    stb r0, 0x172(r31)
    lha r0, 0x6e(r31)
    stb r0, 0x196(r31)
    lha r0, 0x6e(r31)
    stb r0, 0x1ba(r31)
L_8002AEDC:
    lfs f0, 0xc(r31)
    mr r3, r31
    stfs f0, 0x1e8(r31)
    lwz r0, 0x74(r31)
    stw r0, 0x98(r31)
    lha r0, 0x72(r31)
    sth r0, 0x1ec(r31)
    lwz r4, status_window_textures
    lha r5, 0x12(r31)
    bl status_window_draw_layout
    lha r0, 0x12(r31)
    cmpwi r0, 0x2
    bne L_8002B0BC
    lfs f29, 0x88(r31)
    psq_st f29, 0x14(r1), 1, 5
    lha r27, 0x14(r1)
    lfs f1, 0x8c(r31)
    lfs f0, lbl_80348504
    fsubs f29, f1, f0
    psq_st f29, 0x10(r1), 1, 5
    lha r29, 0x10(r1)
    addi r3, r27, 0x80
    clrlwi. r0, r28, 24
    extsh r30, r3
    bne L_8002AF6C
    lha r0, 0x1f8(r31)
    cmpwi r0, 0x1
    beq L_8002AF54
    cmpwi r0, 0x3
    bne L_8002AF60
L_8002AF54:
    addi r0, r29, 0x30
    extsh r28, r0
    b L_8002AF90
L_8002AF60:
    addi r0, r29, 0x28
    extsh r28, r0
    b L_8002AF90
L_8002AF6C:
    cmplwi r0, 0x8
    li r0, 0x2
    bge L_8002AF80
    extrwi r3, r28, 6, 24
    addi r0, r3, 0x1
L_8002AF80:
    mulli r0, r0, 0x18
    add r3, r29, r0
    addi r0, r3, 0x18
    extsh r28, r0
L_8002AF90:
    lha r0, 0x10(r31)
    cmpwi r0, 0x4
    bge L_8002AFA8
    li r3, 0x0
    bl battle_draw_slot_panels
    b L_8002AFB0
L_8002AFA8:
    li r3, 0x1
    bl battle_draw_slot_panels
L_8002AFB0:
    lha r0, 0x10(r31)
    cmpwi r0, 0x4
    bge L_8002AFD8
    mr r3, r27
    mr r4, r29
    mr r5, r30
    mr r6, r28
    li r7, 0x0
    bl battle_target_box_pulsing
    b L_8002AFF0
L_8002AFD8:
    mr r3, r27
    mr r4, r29
    mr r5, r30
    mr r6, r28
    li r7, 0x1
    bl battle_target_box_pulsing
L_8002AFF0:
    lfs f0, 0x4c(r31)
    addi r4, r1, 0x24
    lfs f1, lbl_80348508
    addi r5, r1, 0x1c
    stfs f0, 0x24(r1)
    li r3, 0x0
    lfs f2, 0x68(r31)
    lfs f0, 0x50(r31)
    fmadds f0, f2, f1, f0
    stfs f0, 0x28(r1)
    lfs f0, 0x54(r31)
    stfs f0, 0x2c(r1)
    bl render_matrix_project_to_screen
    lha r0, 0x10(r31)
    cmpwi r0, 0x4
    bge L_8002B078
    lfs f31, 0x88(r31)
    psq_st f31, 0xc(r1), 1, 5
    lha r3, 0xc(r1)
    li r7, 0x0
    lfs f2, 0x8c(r31)
    lfs f1, 0x1c(r1)
    lfs f0, 0x20(r1)
    fctiwz f2, f2
    fctiwz f1, f1
    fctiwz f0, f0
    stfd f2, 0x40(r1)
    stfd f1, 0x38(r1)
    lwz r4, 0x44(r1)
    stfd f0, 0x30(r1)
    lwz r5, 0x3c(r1)
    lwz r6, 0x34(r1)
    bl battle_draw_connector
    b L_8002B0BC
L_8002B078:
    lfs f31, 0x88(r31)
    psq_st f31, 0x8(r1), 1, 5
    lha r3, 0x8(r1)
    li r7, 0x1
    lfs f2, 0x8c(r31)
    lfs f1, 0x1c(r1)
    lfs f0, 0x20(r1)
    fctiwz f2, f2
    fctiwz f1, f1
    fctiwz f0, f0
    stfd f2, 0x40(r1)
    stfd f1, 0x38(r1)
    lwz r4, 0x44(r1)
    stfd f0, 0x30(r1)
    lwz r5, 0x3c(r1)
    lwz r6, 0x34(r1)
    bl battle_draw_connector
L_8002B0BC:
    lwz r3, 0x0(r31)
    rlwinm. r0, r3, 0, 4, 4
    bne L_8002B0F8
    rlwinm. r0, r3, 0, 5, 5
    bne L_8002B0F8
    lhz r0, 0x40(r31)
    cmplwi r0, 0x0
    beq L_8002B0F8
    li r4, 0x0
    sth r4, 0x6c(r31)
    lhz r3, 0x3c(r31)
    lhz r0, 0x40(r31)
    andc r0, r3, r0
    sth r0, 0x3c(r31)
    sth r4, 0x40(r31)
L_8002B0F8:
    psq_l f31, 0x88(r1), 0, 0
    lfd f31, 0x80(r1)
    psq_l f30, 0x78(r1), 0, 0
    lfd f30, 0x70(r1)
    psq_l f29, 0x68(r1), 0, 0
    lfd f29, 0x60(r1)
    lmw r27, 0x4c(r1)
    lwz r0, 0x94(r1)
    mtlr r0
    addi r1, r1, 0x90
    blr
}
