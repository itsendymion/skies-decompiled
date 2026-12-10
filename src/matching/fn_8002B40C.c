typedef signed short s16;
typedef signed int s32;

extern void draw_context_init_default();
extern void draw_context_push();
extern int battle_target_box_pulse_direction;
extern short target_box_pulse;
extern void colour_is_translucent();
extern const float lbl_803484D8;
extern void screen_depth_map_range();
extern void primitive_coloured_strip_2d();
extern void draw_context_pop();


/* Whole-function asm: the rectangle corners convert
   through the GQR5 s16 fast cast (psq_l, qr5), which C cannot emit.
   */
asm void battle_target_box_pulsing(s16 left, s16 top, s16 right, s16 bottom, s32 highlight) {
    nofralloc
    stwu r1, -0x80(r1)
    mflr r0
    stw r0, 0x84(r1)
    stw r31, 0x7c(r1)
    stw r30, 0x78(r1)
    mr r30, r7
    sth r3, 0x8(r1)
    addi r3, r1, 0x50
    sth r4, 0xa(r1)
    sth r5, 0xc(r1)
    sth r6, 0xe(r1)
    bl draw_context_init_default
    li r3, 0x8
    li r0, 0xa
    stw r3, 0x6c(r1)
    addi r3, r1, 0x50
    stw r0, 0x70(r1)
    bl draw_context_push
    cmpwi r3, 0x0
    beq L_8002B56C
    lwz r0, battle_target_box_pulse_direction
    cmpwi r0, 0x0
    beq L_8002B494
    lha r3, target_box_pulse
    subi r3, r3, 0x3
    extsh r0, r3
    sth r3, target_box_pulse
    cmpwi r0, 0xa
    bgt L_8002B4BC
    li r3, 0xa
    li r0, 0x0
    sth r3, target_box_pulse
    stw r0, battle_target_box_pulse_direction
    b L_8002B4BC
L_8002B494:
    lha r3, target_box_pulse
    addi r3, r3, 0x3
    extsh r0, r3
    sth r3, target_box_pulse
    cmpwi r0, 0x64
    blt L_8002B4BC
    li r3, 0x64
    li r0, 0x1
    sth r3, target_box_pulse
    stw r0, battle_target_box_pulse_direction
L_8002B4BC:
    cmpwi r30, 0x0
    lis r3, 0x100
    subi r3, r3, 0x69ce
    bne L_8002B4D4
    lis r3, 0x33
    subi r3, r3, 0xce
L_8002B4D4:
    lha r0, target_box_pulse
    slwi r0, r0, 24
    or r31, r3, r0
    mr r3, r31
    bl colour_is_translucent
    lfs f1, lbl_803484D8
    mr r30, r3
    bl screen_depth_map_range
    psq_l f0, 0x8(r1), 1, 5
    stfs f0, 0x10(r1)
    psq_l f2, 0xa(r1), 1, 5
    frsp f0, f0
    stfs f1, 0x18(r1)
    stfs f2, 0x14(r1)
    stw r31, 0x1c(r1)
    stfs f0, 0x20(r1)
    psq_l f0, 0xe(r1), 1, 5
    stfs f1, 0x28(r1)
    stfs f0, 0x24(r1)
    stw r31, 0x2c(r1)
    psq_l f4, 0xc(r1), 1, 5
    frsp f3, f2
    frsp f0, f0
    stfs f1, 0x38(r1)
    frsp f2, f4
    mr r5, r30
    stfs f4, 0x30(r1)
    addi r3, r1, 0x10
    stfs f3, 0x34(r1)
    li r4, 0x4
    stw r31, 0x3c(r1)
    stfs f2, 0x40(r1)
    stfs f0, 0x44(r1)
    stfs f1, 0x48(r1)
    stw r31, 0x4c(r1)
    bl primitive_coloured_strip_2d
    li r3, 0x0
    bl draw_context_pop
L_8002B56C:
    lwz r0, 0x84(r1)
    lwz r31, 0x7c(r1)
    lwz r30, 0x78(r1)
    mtlr r0
    addi r1, r1, 0x80
    blr
}
