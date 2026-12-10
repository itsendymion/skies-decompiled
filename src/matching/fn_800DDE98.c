typedef short s16;
typedef float f32;

extern void draw_context_init_default();
extern void render_texture_select_list();
extern void render_texture_bind_current_list();
extern void screen_depth_map_range();
extern const float lbl_80349668;
extern const float lbl_8034966C;
extern const float lbl_80349670;
extern void draw_context_push();
extern void primitive_textured_strip_2d();
extern void draw_context_pop();

/* Whole-function asm: the corner coordinates and
   the alpha byte convert through the GQR5 s16 / GQR2 u8 fast casts
   (psq_l qr5, psq_st qr2), which C cannot emit.
   */
asm void screen_rectangle_draw_textured(int x0, int y0, int x1, int y1, void *texture, int frame, f32 opacity, f32 depth) {
    nofralloc
    stwu r1, -0xd0(r1)
    mflr r0
    stw r0, 0xd4(r1)
    stfd f31, 0xc0(r1)
    psq_st f31, 0xc8(r1), 0, 0
    stfd f30, 0xb0(r1)
    psq_st f30, 0xb8(r1), 0, 0
    stw r31, 0xac(r1)
    stw r30, 0xa8(r1)
    mr. r30, r7
    fmr f30, f1
    fmr f31, f2
    sth r3, 0x8(r1)
    mr r31, r8
    sth r4, 0xa(r1)
    sth r5, 0xc(r1)
    sth r6, 0xe(r1)
    beq L_800DDFE4
    addi r3, r1, 0x14
    bl draw_context_init_default
    mr r3, r30
    bl render_texture_select_list
    lwz r3, 0x4(r30)
    extsh r0, r31
    cmplw r0, r3
    blt L_800DDF08
    subi r0, r3, 0x1
    extsh r31, r0
L_800DDF08:
    extsh r3, r31
    bl render_texture_bind_current_list
    fmr f1, f31
    bl screen_depth_map_range
    lfs f0, lbl_80349668
    fmuls f30, f30, f0
    psq_st f30, 0x10(r1), 1, 2
    lbz r0, 0x10(r1)
    slwi r0, r0, 24
    oris r0, r0, 0xff
    ori r0, r0, 0xffff
    psq_l f0, 0x8(r1), 1, 5
    stfs f0, 0x3c(r1)
    psq_l f2, 0xa(r1), 1, 5
    frsp f0, f0
    lfs f5, lbl_8034966C
    stfs f2, 0x40(r1)
    stfs f5, 0x48(r1)
    stfs f5, 0x4c(r1)
    stfs f0, 0x54(r1)
    psq_l f0, 0xe(r1), 1, 5
    lfs f4, lbl_80349670
    stfs f0, 0x58(r1)
    stfs f5, 0x60(r1)
    stfs f4, 0x64(r1)
    psq_l f6, 0xc(r1), 1, 5
    frsp f3, f2
    frsp f0, f0
    stfs f4, 0x78(r1)
    frsp f2, f6
    addi r3, r1, 0x14
    stfs f6, 0x6c(r1)
    stfs f3, 0x70(r1)
    stfs f5, 0x7c(r1)
    stfs f2, 0x84(r1)
    stfs f0, 0x88(r1)
    stfs f4, 0x90(r1)
    stfs f4, 0x94(r1)
    stfs f1, 0x44(r1)
    stw r0, 0x50(r1)
    stfs f1, 0x5c(r1)
    stw r0, 0x68(r1)
    stfs f1, 0x74(r1)
    stw r0, 0x80(r1)
    stfs f1, 0x8c(r1)
    stw r0, 0x98(r1)
    bl draw_context_push
    cmpwi r3, 0x0
    beq L_800DDFE4
    addi r3, r1, 0x3c
    li r4, 0x4
    li r5, 0x1
    bl primitive_textured_strip_2d
    li r3, 0x0
    bl draw_context_pop
L_800DDFE4:
    psq_l f31, 0xc8(r1), 0, 0
    lfd f31, 0xc0(r1)
    psq_l f30, 0xb8(r1), 0, 0
    lfd f30, 0xb0(r1)
    lwz r31, 0xac(r1)
    lwz r0, 0xd4(r1)
    lwz r30, 0xa8(r1)
    mtlr r0
    addi r1, r1, 0xd0
    blr
}
