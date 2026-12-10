typedef signed int s32;
typedef float f32;

extern const float lbl_80348000;
extern void angle_sine_16bit();
extern void angle_cosine_16bit();
extern const float lbl_80348004;
extern const float lbl_80348008;
extern float scene_diffuse_offset[];
extern float sprite_vertices[];
extern void render_texture_select_list();
extern void render_texture_bind_current_list();
extern void primitive_textured_strip_2d();

/* Whole-function asm: the frame's s16 sizes and
   texture coordinates load through the GQR5 s16 fast cast (psq_l, qr5) and the
   colour bytes leave through GQR2 (psq_st, qr2), which C cannot emit.
   */
asm void sprite_draw_record(void *sprite, s32 frame, s32 mode, f32 depth) {
    nofralloc
    stwu r1, -0xc0(r1)
    mflr r0
    stw r0, 0xc4(r1)
    stfd f31, 0xb0(r1)
    psq_st f31, 0xb8(r1), 0, 0
    stfd f30, 0xa0(r1)
    psq_st f30, 0xa8(r1), 0, 0
    stfd f29, 0x90(r1)
    psq_st f29, 0x98(r1), 0, 0
    stfd f28, 0x80(r1)
    psq_st f28, 0x88(r1), 0, 0
    stfd f27, 0x70(r1)
    psq_st f27, 0x78(r1), 0, 0
    stfd f26, 0x60(r1)
    psq_st f26, 0x68(r1), 0, 0
    stw r31, 0x5c(r1)
    stw r30, 0x58(r1)
    stw r29, 0x54(r1)
    mr r30, r3
    fmr f27, f1
    mulli r0, r4, 0x14
    lwz r3, 0x1c(r3)
    mr r31, r5
    add r29, r3, r0
    psq_l f4, 0x4(r29), 1, 5
    stfs f4, 0x18(r1)
    psq_l f6, 0x6(r29), 1, 5
    stfs f6, 0x1c(r1)
    psq_l f0, 0x0(r29), 1, 5
    stfs f0, 0x20(r1)
    psq_l f7, 0x2(r29), 1, 5
    frsp f1, f0
    lfs f0, 0xc(r30)
    frsp f6, f6
    frsp f3, f7
    lfs f2, 0x10(r30)
    fmuls f5, f1, f0
    frsp f0, f4
    lfs f1, lbl_80348000
    fmuls f4, f3, f2
    fmuls f2, f1, f6
    stfs f7, 0x24(r1)
    fmuls f3, f1, f0
    fsubs f1, f5, f0
    clrlwi. r0, r31, 31
    fsubs f0, f4, f6
    stfs f5, 0x20(r1)
    stfs f4, 0x24(r1)
    stfs f3, 0x28(r1)
    stfs f2, 0x2c(r1)
    stfs f1, 0x30(r1)
    stfs f2, 0x34(r1)
    stfs f1, 0x38(r1)
    stfs f0, 0x3c(r1)
    stfs f3, 0x40(r1)
    stfs f0, 0x44(r1)
    beq L_80005F10
    lwz r3, 0x14(r30)
    bl angle_sine_16bit
    fmr f26, f1
    lwz r3, 0x14(r30)
    bl angle_cosine_16bit
    lfs f5, 0x2c(r1)
    lfs f6, 0x28(r1)
    fmuls f3, f1, f5
    fmuls f2, f26, f5
    lfs f5, 0x34(r1)
    fmadds f4, f26, f6, f3
    fmsubs f0, f1, f6, f2
    lfs f6, 0x30(r1)
    fmuls f3, f1, f5
    fmuls f2, f26, f5
    stfs f4, 0x2c(r1)
    lfs f5, 0x3c(r1)
    fmadds f4, f26, f6, f3
    stfs f0, 0x28(r1)
    fmsubs f0, f1, f6, f2
    fmuls f3, f1, f5
    lfs f6, 0x38(r1)
    fmuls f2, f26, f5
    stfs f0, 0x30(r1)
    lfs f5, 0x44(r1)
    fmsubs f0, f1, f6, f2
    stfs f4, 0x34(r1)
    fmadds f4, f26, f6, f3
    lfs f6, 0x40(r1)
    fmuls f3, f1, f5
    fmuls f2, f26, f5
    stfs f0, 0x38(r1)
    stfs f4, 0x3c(r1)
    fmadds f4, f26, f6, f3
    fmsubs f0, f1, f6, f2
    stfs f4, 0x44(r1)
    stfs f0, 0x40(r1)
L_80005F10:
    psq_l f0, 0x8(r29), 1, 5
    lfs f3, lbl_80348004
    fdivs f0, f0, f3
    psq_l f1, 0xa(r29), 1, 5
    fdivs f1, f1, f3
    psq_l f2, 0xc(r29), 1, 5
    fdivs f2, f2, f3
    psq_l f5, 0xe(r29), 1, 5
    lfs f4, lbl_80348008
    fdivs f3, f5, f3
    fcmpo cr0, f0, f4
    cror eq, gt, eq
    bne L_80005F48
    fmr f0, f4
L_80005F48:
    lfs f4, lbl_80348008
    fcmpo cr0, f1, f4
    cror eq, gt, eq
    bne L_80005F5C
    fmr f1, f4
L_80005F5C:
    lfs f4, lbl_80348008
    fcmpo cr0, f2, f4
    cror eq, gt, eq
    bne L_80005F70
    fmr f2, f4
L_80005F70:
    lfs f4, lbl_80348008
    fcmpo cr0, f3, f4
    cror eq, gt, eq
    bne L_80005F84
    fmr f3, f4
L_80005F84:
    rlwinm. r0, r31, 0, 30, 30
    beq L_80005FE8
    lis r3, scene_diffuse_offset@ha
    lfsu f4, scene_diffuse_offset@l(r3)
    lfs f7, lbl_80348004
    lfs f6, 0x4(r3)
    fmuls f31, f4, f7
    lfs f5, 0x8(r3)
    lfs f4, 0xc(r3)
    fmuls f30, f6, f7
    fmuls f29, f5, f7
    fmuls f28, f4, f7
    psq_st f31, 0x14(r1), 1, 2
    lbz r3, 0x14(r1)
    psq_st f30, 0x10(r1), 1, 2
    lbz r0, 0x10(r1)
    psq_st f29, 0xc(r1), 1, 2
    lbz r4, 0xc(r1)
    psq_st f28, 0x8(r1), 1, 2
    lbz r5, 0x8(r1)
    slwi r0, r0, 16
    rlwimi r0, r3, 24, 0, 7
    rlwimi r0, r4, 8, 16, 23
    or r0, r5, r0
    b L_80005FEC
L_80005FE8:
    li r0, -0x1
L_80005FEC:
    lfs f4, 0x28(r1)
    lis r3, sprite_vertices@ha
    lfs f11, 0x0(r30)
    extrwi r31, r31, 1, 26
    lfs f6, 0x40(r1)
    fadds f8, f4, f11
    lfs f5, 0x30(r1)
    fadds f9, f6, f11
    lfs f4, 0x38(r1)
    fadds f7, f5, f11
    lfs f10, 0x2c(r1)
    stfsu f8, sprite_vertices@l(r3)
    fadds f5, f4, f11
    lfs f8, 0x44(r1)
    lfs f11, 0x4(r30)
    lfs f6, 0x34(r1)
    lfs f4, 0x3c(r1)
    fadds f10, f10, f11
    fadds f8, f8, f11
    stfs f27, 0x8(r3)
    fadds f6, f6, f11
    fadds f4, f4, f11
    stfs f10, 0x4(r3)
    stfs f0, 0xc(r3)
    stfs f1, 0x10(r3)
    stw r0, 0x14(r3)
    stfs f9, 0x18(r3)
    stfs f8, 0x1c(r3)
    stfs f27, 0x20(r3)
    stfs f0, 0x24(r3)
    stfs f3, 0x28(r3)
    stw r0, 0x2c(r3)
    stfs f7, 0x30(r3)
    stfs f6, 0x34(r3)
    stfs f27, 0x38(r3)
    stfs f2, 0x3c(r3)
    stfs f1, 0x40(r3)
    stw r0, 0x44(r3)
    stfs f5, 0x48(r3)
    stfs f4, 0x4c(r3)
    stfs f27, 0x50(r3)
    stfs f2, 0x54(r3)
    stfs f3, 0x58(r3)
    stw r0, 0x5c(r3)
    lwz r3, 0x18(r30)
    bl render_texture_select_list
    lha r3, 0x10(r29)
    bl render_texture_bind_current_list
    lis r3, sprite_vertices@ha
    mr r5, r31
    addi r3, r3, sprite_vertices@l
    li r4, 0x4
    bl primitive_textured_strip_2d
    psq_l f31, 0xb8(r1), 0, 0
    lfd f31, 0xb0(r1)
    psq_l f30, 0xa8(r1), 0, 0
    lfd f30, 0xa0(r1)
    psq_l f29, 0x98(r1), 0, 0
    lfd f29, 0x90(r1)
    psq_l f28, 0x88(r1), 0, 0
    lfd f28, 0x80(r1)
    psq_l f27, 0x78(r1), 0, 0
    lfd f27, 0x70(r1)
    psq_l f26, 0x68(r1), 0, 0
    lfd f26, 0x60(r1)
    lwz r31, 0x5c(r1)
    lwz r30, 0x58(r1)
    lwz r0, 0xc4(r1)
    lwz r29, 0x54(r1)
    mtlr r0
    addi r1, r1, 0xc0
    blr
}
