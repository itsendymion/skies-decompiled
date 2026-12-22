typedef unsigned int u32;
typedef float f32;

extern void render_set_blend_side();
extern const float lbl_80348098;
extern const float lbl_803480B4;
extern const float lbl_803480B8;
extern void screen_depth_map_range();
extern int game_over_choice;
extern const float lbl_803480BC;
extern const float lbl_803480C8;
extern const double lbl_803480D0;
extern const float lbl_803480C4;
extern const float lbl_803480C0;
extern void primitive_coloured_strip_2d();

/* Whole-function asm: the bar colour is produced
   through the GQR2 u8 fast cast (psq_st, qr2), which C cannot emit.
   */
asm void battle_draw_selection_bar(f32 opacity, f32 depth) {
    nofralloc
    stwu r1, -0xa0(r1)
    mflr r0
    stw r0, 0xa4(r1)
    stfd f31, 0x90(r1)
    psq_st f31, 0x98(r1), 0, 0
    stfd f30, 0x80(r1)
    psq_st f30, 0x88(r1), 0, 0
    stfd f29, 0x70(r1)
    psq_st f29, 0x78(r1), 0, 0
    stfd f28, 0x60(r1)
    psq_st f28, 0x68(r1), 0, 0
    stw r31, 0x5c(r1)
    fmr f28, f1
    li r3, 0x0
    fmr f29, f2
    li r4, 0x8
    bl render_set_blend_side
    li r3, 0x1
    li r4, 0x8
    bl render_set_blend_side
    lfs f0, lbl_80348098
    fcmpu cr0, f0, f28
    bne L_80009EC0
    li r31, 0x0
    b L_80009EF4
L_80009EC0:
    lfs f0, lbl_803480B4
    fmuls f31, f0, f28
    psq_st f31, 0xc(r1), 1, 2
    lbz r3, 0xc(r1)
    lfs f0, lbl_803480B8
    fmuls f30, f0, f28
    psq_st f30, 0x8(r1), 1, 2
    lbz r4, 0x8(r1)
    clrlslwi r0, r4, 24, 16
    rlwimi r0, r3, 24, 0, 7
    rlwimi r0, r4, 8, 16, 23
    mr r31, r0
    rlwimi r31, r4, 0, 24, 31
L_80009EF4:
    fmr f1, f29
    bl screen_depth_map_range
    lwz r4, game_over_choice
    lis r0, 0x4330
    lfs f6, lbl_803480BC
    addi r3, r1, 0x10
    xoris r4, r4, 0x8000
    lfs f0, lbl_803480C8
    stw r4, 0x54(r1)
    li r4, 0x4
    fadds f0, f0, f6
    lfd f4, lbl_803480D0
    stw r0, 0x50(r1)
    li r5, 0x1
    lfs f5, lbl_803480C4
    lfd f3, 0x50(r1)
    lfs f2, lbl_803480C0
    fsubs f3, f3, f4
    stfs f1, 0x18(r1)
    stw r31, 0x1c(r1)
    fmadds f3, f5, f3, f2
    stfs f1, 0x28(r1)
    fadds f2, f5, f3
    stw r31, 0x2c(r1)
    stfs f1, 0x38(r1)
    stw r31, 0x3c(r1)
    stfs f1, 0x48(r1)
    stw r31, 0x4c(r1)
    stfs f6, 0x10(r1)
    stfs f3, 0x14(r1)
    stfs f6, 0x20(r1)
    stfs f2, 0x24(r1)
    stfs f0, 0x30(r1)
    stfs f3, 0x34(r1)
    stfs f0, 0x40(r1)
    stfs f2, 0x44(r1)
    bl primitive_coloured_strip_2d
    psq_l f31, 0x98(r1), 0, 0
    lfd f31, 0x90(r1)
    psq_l f30, 0x88(r1), 0, 0
    lfd f30, 0x80(r1)
    psq_l f29, 0x78(r1), 0, 0
    lfd f29, 0x70(r1)
    psq_l f28, 0x68(r1), 0, 0
    lfd f28, 0x60(r1)
    lwz r0, 0xa4(r1)
    lwz r31, 0x5c(r1)
    mtlr r0
    addi r1, r1, 0xa0
    blr
}
