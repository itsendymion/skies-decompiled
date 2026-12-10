typedef float f32;

extern int fade_quad_count;
extern void draw_context_copy_current();
extern void draw_context_push();
extern float fade_quads[];
extern const float lbl_8034BCE0;
extern void screen_depth_map_range();
extern const float lbl_8034BCEC;
extern float fade_quad_vertices[];
extern const float lbl_8034BCF8;
extern void primitive_coloured_strip_2d();
extern void draw_context_pop();

/* Whole-function asm: each queued opacity converts
   to its alpha byte through the GQR2 u8 fast cast (psq_st, qr2), which C
   cannot emit. */
asm void fade_flush_quads(void) {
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
    lwz r0, fade_quad_count
    cmpwi r0, 0x0
    mr r31, r0
    ble L_801CBA2C
    addi r3, r1, 0xc
    bl draw_context_copy_current
    lwz r3, 0xc(r1)
    li r0, -0x1401
    li r6, 0x8
    li r5, 0x6
    and r4, r3, r0
    li r0, 0x0
    stw r6, 0x28(r1)
    addi r3, r1, 0xc
    stw r5, 0x2c(r1)
    stw r4, 0xc(r1)
    stw r0, 0x30(r1)
    bl draw_context_push
    lis r3, fade_quads@ha
    lfs f31, lbl_8034BCE0
    addi r0, r3, fade_quads@l
    mr r30, r0
L_801CB960:
    lfs f0, 0x0(r30)
    fcmpu cr0, f31, f0
    beq L_801CBA18
    lwz r0, 0x4(r30)
    lfs f1, 0x8(r30)
    clrlwi r29, r0, 8
    bl screen_depth_map_range
    lfs f0, lbl_8034BCEC
    lis r3, fade_quad_vertices@ha
    lfs f2, 0x0(r30)
    addi r3, r3, fade_quad_vertices@l
    stfs f1, 0x8(r3)
    fcmpu cr0, f0, f2
    stw r29, 0xc(r3)
    stfs f1, 0x18(r3)
    stw r29, 0x1c(r3)
    stfs f1, 0x28(r3)
    stw r29, 0x2c(r3)
    stfs f1, 0x38(r3)
    stw r29, 0x3c(r3)
    bne L_801CB9C0
    lis r9, 0xff00
    li r5, 0x0
    b L_801CB9D8
L_801CB9C0:
    lfs f0, lbl_8034BCF8
    fmuls f30, f0, f2
    psq_st f30, 0x8(r1), 1, 2
    lbz r0, 0x8(r1)
    li r5, 0x1
    slwi r9, r0, 24
L_801CB9D8:
    lis r3, fade_quad_vertices@ha
    li r4, 0x4
    addi r3, r3, fade_quad_vertices@l
    lwz r0, 0xc(r3)
    lwz r7, 0x1c(r3)
    or r8, r0, r9
    lwz r6, 0x2c(r3)
    lwz r0, 0x3c(r3)
    or r7, r7, r9
    or r6, r6, r9
    stw r8, 0xc(r3)
    or r0, r0, r9
    stw r7, 0x1c(r3)
    stw r6, 0x2c(r3)
    stw r0, 0x3c(r3)
    bl primitive_coloured_strip_2d
L_801CBA18:
    subic. r31, r31, 0x1
    addi r30, r30, 0xc
    bgt L_801CB960
    li r3, 0x0
    bl draw_context_pop
L_801CBA2C:
    li r0, 0x0
    stw r0, fade_quad_count
    psq_l f31, 0x68(r1), 0, 0
    lfd f31, 0x60(r1)
    psq_l f30, 0x58(r1), 0, 0
    lfd f30, 0x50(r1)
    lwz r31, 0x4c(r1)
    lwz r30, 0x48(r1)
    lwz r0, 0x74(r1)
    lwz r29, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x70
    blr
}
