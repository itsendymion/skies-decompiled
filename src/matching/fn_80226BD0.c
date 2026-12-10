typedef float f32;

extern unsigned char capture_texture[];
extern void draw_context_init_default();
extern void draw_context_push();
extern void render_set_texture_filter();
extern const float lbl_8034C5C8;
extern void screen_depth_map_range();
extern const float lbl_8034C5CC;
extern const float lbl_8034C5D0;
extern const float lbl_8034C5D4;
extern const float lbl_8034C5D8;
extern const float lbl_8034C5DC;
extern void render_texture_bind_by_key();
extern void primitive_textured_strip_2d();
extern void draw_context_pop();

/* Whole-function asm: the overlay alpha converts
   through the GQR2 u8 fast cast (psq_st, qr2), which C cannot emit.
   */
asm void capture_draw_overlay(f32 depth, f32 opacity) {
    nofralloc
    stwu r1, -0xc0(r1)
    mflr r0
    stw r0, 0xc4(r1)
    stfd f31, 0xb0(r1)
    psq_st f31, 0xb8(r1), 0, 0
    stfd f30, 0xa0(r1)
    psq_st f30, 0xa8(r1), 0, 0
    stw r31, 0x9c(r1)
    lis r3, capture_texture@ha
    fmr f30, f1
    addi r3, r3, capture_texture@l
    fmr f31, f2
    lwz r0, 0x8(r3)
    cmplwi r0, 0x0
    beq L_80226CF0
    addi r3, r1, 0xc
    bl draw_context_init_default
    li r3, 0xa
    li r0, 0xb
    stw r3, 0x28(r1)
    addi r3, r1, 0xc
    stw r0, 0x2c(r1)
    bl draw_context_push
    li r3, 0x0
    bl render_set_texture_filter
    lfs f0, lbl_8034C5C8
    fmuls f31, f31, f0
    psq_st f31, 0x8(r1), 1, 2
    lbz r0, 0x8(r1)
    fmr f1, f30
    slwi r0, r0, 24
    oris r31, r0, 0xff
    ori r31, r31, 0xffff
    bl screen_depth_map_range
    lfs f5, lbl_8034C5CC
    lis r3, 0x2
    lfs f4, lbl_8034C5D0
    subi r3, r3, 0x7962
    lfs f3, lbl_8034C5D4
    lfs f2, lbl_8034C5D8
    lfs f0, lbl_8034C5DC
    stfs f5, 0x34(r1)
    stfs f5, 0x38(r1)
    stfs f1, 0x3c(r1)
    stfs f5, 0x40(r1)
    stfs f5, 0x44(r1)
    stw r31, 0x48(r1)
    stfs f5, 0x4c(r1)
    stfs f4, 0x50(r1)
    stfs f1, 0x54(r1)
    stfs f5, 0x58(r1)
    stfs f3, 0x5c(r1)
    stw r31, 0x60(r1)
    stfs f2, 0x64(r1)
    stfs f5, 0x68(r1)
    stfs f1, 0x6c(r1)
    stfs f0, 0x70(r1)
    stfs f5, 0x74(r1)
    stw r31, 0x78(r1)
    stfs f2, 0x7c(r1)
    stfs f4, 0x80(r1)
    stfs f1, 0x84(r1)
    stfs f0, 0x88(r1)
    stfs f3, 0x8c(r1)
    stw r31, 0x90(r1)
    bl render_texture_bind_by_key
    addi r3, r1, 0x34
    li r4, 0x4
    li r5, 0x1
    bl primitive_textured_strip_2d
    li r3, 0x0
    bl draw_context_pop
L_80226CF0:
    psq_l f31, 0xb8(r1), 0, 0
    lfd f31, 0xb0(r1)
    psq_l f30, 0xa8(r1), 0, 0
    lfd f30, 0xa0(r1)
    lwz r0, 0xc4(r1)
    lwz r31, 0x9c(r1)
    mtlr r0
    addi r1, r1, 0xc0
    blr
}
