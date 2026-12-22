typedef float f32;

extern unsigned char polygon_corner_order_a[];
extern unsigned char polygon_corner_order_b[];
extern const float lbl_8034800C;
extern void math_signed_sqrt();
extern float sprite_vertices[];
extern const float lbl_80348004;
extern void primitive_textured_strip_2d();
extern float coloured_strip_vertices[];
extern void primitive_coloured_strip_2d();

/* Whole-function asm: the texture coordinates load
   through the GQR5 s16 fast cast (psq_l, qr5), which C cannot emit.
   */
asm void sprite_draw_polygon(void *polygon, int count, int textured, f32 depth) {
    nofralloc
    stwu r1, -0x70(r1)
    mflr r0
    stw r0, 0x74(r1)
    stfd f31, 0x60(r1)
    psq_st f31, 0x68(r1), 0, 0
    stfd f30, 0x50(r1)
    psq_st f30, 0x58(r1), 0, 0
    stmw r26, 0x38(r1)
    lis r7, polygon_corner_order_a@ha
    lis r6, polygon_corner_order_b@ha
    addi r8, r7, polygon_corner_order_a@l
    mr r31, r4
    addi r7, r6, polygon_corner_order_b@l
    lwz r11, 0x0(r8)
    lwz r10, 0x4(r8)
    fmr f31, f1
    lwz r9, 0x8(r8)
    cmpwi r31, 0x4
    lwz r8, 0xc(r8)
    mr r30, r3
    lwz r6, 0x0(r7)
    lwz r4, 0x4(r7)
    mr r26, r5
    lwz r3, 0x8(r7)
    lwz r0, 0xc(r7)
    stw r11, 0x28(r1)
    stw r10, 0x2c(r1)
    stw r9, 0x30(r1)
    stw r8, 0x34(r1)
    stw r6, 0x18(r1)
    stw r4, 0x1c(r1)
    stw r3, 0x20(r1)
    stw r0, 0x24(r1)
    bgt L_800065F4
    lwz r28, 0x0(r30)
    addi r27, r1, 0x8
    lfs f30, lbl_8034800C
    li r29, 0x0
L_800061A4:
    lfs f2, 0x8(r28)
    lfs f0, 0x0(r28)
    lfs f1, 0xc(r28)
    fsubs f2, f2, f0
    lfs f0, 0x4(r28)
    fsubs f0, f1, f0
    stfs f2, 0x0(r27)
    stfs f0, 0x4(r27)
    lfs f1, 0x0(r27)
    lfs f0, 0x4(r27)
    fmuls f1, f1, f1
    fmuls f0, f0, f0
    fadds f1, f1, f0
    bl math_signed_sqrt
    fcmpu cr0, f30, f1
    beq L_800061FC
    lfs f0, 0x0(r27)
    fdivs f0, f0, f1
    stfs f0, 0x0(r27)
    lfs f0, 0x4(r27)
    fdivs f0, f0, f1
    stfs f0, 0x4(r27)
L_800061FC:
    addi r29, r29, 0x1
    addi r27, r27, 0x8
    cmplwi r29, 0x2
    addi r28, r28, 0x8
    blt L_800061A4
    lfs f1, 0xc(r1)
    lfs f0, 0x10(r1)
    lfs f3, 0x8(r1)
    fmuls f1, f1, f0
    lfs f2, 0x14(r1)
    lfs f0, lbl_8034800C
    fmsubs f1, f3, f2, f1
    fcmpo cr0, f1, f0
    ble L_8000623C
    addi r5, r1, 0x28
    b L_80006240
L_8000623C:
    addi r5, r1, 0x18
L_80006240:
    cmpwi r26, 0x0
    beq L_800063A8
    lis r3, sprite_vertices@ha
    cmpwi r31, 0x0
    addi r0, r3, sprite_vertices@l
    lfs f1, lbl_80348004
    mr r10, r0
    mr r3, r31
    ble L_80006390
    srwi. r0, r31, 1
    mtctr r0
    beq L_8000632C
L_80006270:
    lwz r4, 0x0(r5)
    lwz r0, 0x8(r30)
    slwi r8, r4, 2
    slwi r6, r4, 3
    lwz r7, 0x0(r30)
    add r9, r0, r8
    lwz r4, 0x4(r30)
    add r6, r7, r6
    psq_l f2, 0x0(r9), 1, 5
    psq_l f3, 0x2(r9), 1, 5
    lfs f0, 0x0(r6)
    fdivs f2, f2, f1
    stfs f0, 0x0(r10)
    lfs f0, 0x4(r6)
    stfs f0, 0x4(r10)
    stfs f31, 0x8(r10)
    fdivs f0, f3, f1
    stfs f2, 0xc(r10)
    stfs f0, 0x10(r10)
    lwzx r0, r4, r8
    stw r0, 0x14(r10)
    lwz r4, 0x4(r5)
    lwz r0, 0x8(r30)
    slwi r8, r4, 2
    slwi r6, r4, 3
    lwz r7, 0x0(r30)
    add r9, r0, r8
    lwz r4, 0x4(r30)
    add r6, r7, r6
    psq_l f2, 0x0(r9), 1, 5
    psq_l f3, 0x2(r9), 1, 5
    addi r5, r5, 0x8
    lfs f0, 0x0(r6)
    fdivs f2, f2, f1
    stfs f0, 0x18(r10)
    lfs f0, 0x4(r6)
    stfs f0, 0x1c(r10)
    stfs f31, 0x20(r10)
    fdivs f0, f3, f1
    stfs f2, 0x24(r10)
    stfs f0, 0x28(r10)
    lwzx r0, r4, r8
    stw r0, 0x2c(r10)
    addi r10, r10, 0x30
    bdnz L_80006270
    andi. r3, r3, 0x1
    beq L_80006390
L_8000632C:
    mtctr r3
L_80006330:
    lwz r4, 0x0(r5)
    lwz r0, 0x8(r30)
    slwi r8, r4, 2
    slwi r6, r4, 3
    lwz r7, 0x0(r30)
    add r9, r0, r8
    lwz r4, 0x4(r30)
    add r6, r7, r6
    psq_l f2, 0x0(r9), 1, 5
    psq_l f3, 0x2(r9), 1, 5
    addi r5, r5, 0x4
    lfs f0, 0x0(r6)
    fdivs f2, f2, f1
    stfs f0, 0x0(r10)
    lfs f0, 0x4(r6)
    stfs f0, 0x4(r10)
    stfs f31, 0x8(r10)
    fdivs f0, f3, f1
    stfs f2, 0xc(r10)
    stfs f0, 0x10(r10)
    lwzx r0, r4, r8
    stw r0, 0x14(r10)
    addi r10, r10, 0x18
    bdnz L_80006330
L_80006390:
    lis r3, sprite_vertices@ha
    mr r4, r31
    addi r3, r3, sprite_vertices@l
    li r5, 0x1
    bl primitive_textured_strip_2d
    b L_800065F4
L_800063A8:
    lis r3, coloured_strip_vertices@ha
    cmpwi r31, 0x0
    addi r0, r3, coloured_strip_vertices@l
    li r3, 0x0
    mr r4, r0
    ble L_800065E0
    cmpwi r31, 0x8
    subi r6, r31, 0x8
    ble L_80006590
    addi r0, r6, 0x7
    srwi r0, r0, 3
    mtctr r0
    cmpwi r6, 0x0
    ble L_80006590
L_800063E0:
    lwz r8, 0x0(r5)
    lwz r7, 0x0(r30)
    slwi r0, r8, 3
    lwz r6, 0x4(r30)
    add r7, r7, r0
    slwi r0, r8, 2
    lfs f0, 0x0(r7)
    stfs f0, 0x0(r4)
    lfs f0, 0x4(r7)
    stfs f0, 0x4(r4)
    stfs f31, 0x8(r4)
    lwzx r0, r6, r0
    stw r0, 0xc(r4)
    lwz r8, 0x4(r5)
    lwz r7, 0x0(r30)
    slwi r0, r8, 3
    lwz r6, 0x4(r30)
    add r7, r7, r0
    slwi r0, r8, 2
    lfs f0, 0x0(r7)
    stfs f0, 0x10(r4)
    lfs f0, 0x4(r7)
    stfs f0, 0x14(r4)
    stfs f31, 0x18(r4)
    lwzx r0, r6, r0
    stw r0, 0x1c(r4)
    lwz r8, 0x8(r5)
    lwz r7, 0x0(r30)
    slwi r0, r8, 3
    lwz r6, 0x4(r30)
    add r7, r7, r0
    slwi r0, r8, 2
    lfs f0, 0x0(r7)
    stfs f0, 0x20(r4)
    lfs f0, 0x4(r7)
    stfs f0, 0x24(r4)
    stfs f31, 0x28(r4)
    lwzx r0, r6, r0
    stw r0, 0x2c(r4)
    lwz r8, 0xc(r5)
    lwz r7, 0x0(r30)
    slwi r0, r8, 3
    lwz r6, 0x4(r30)
    add r7, r7, r0
    slwi r0, r8, 2
    lfs f0, 0x0(r7)
    stfs f0, 0x30(r4)
    lfs f0, 0x4(r7)
    stfs f0, 0x34(r4)
    stfs f31, 0x38(r4)
    lwzx r0, r6, r0
    stw r0, 0x3c(r4)
    lwz r8, 0x10(r5)
    lwz r7, 0x0(r30)
    slwi r0, r8, 3
    lwz r6, 0x4(r30)
    add r7, r7, r0
    slwi r0, r8, 2
    lfs f0, 0x0(r7)
    stfs f0, 0x40(r4)
    lfs f0, 0x4(r7)
    stfs f0, 0x44(r4)
    stfs f31, 0x48(r4)
    lwzx r0, r6, r0
    stw r0, 0x4c(r4)
    lwz r8, 0x14(r5)
    lwz r7, 0x0(r30)
    slwi r0, r8, 3
    lwz r6, 0x4(r30)
    add r7, r7, r0
    slwi r0, r8, 2
    lfs f0, 0x0(r7)
    stfs f0, 0x50(r4)
    lfs f0, 0x4(r7)
    stfs f0, 0x54(r4)
    stfs f31, 0x58(r4)
    lwzx r0, r6, r0
    stw r0, 0x5c(r4)
    lwz r8, 0x18(r5)
    lwz r7, 0x0(r30)
    slwi r0, r8, 3
    lwz r6, 0x4(r30)
    add r7, r7, r0
    slwi r0, r8, 2
    lfs f0, 0x0(r7)
    stfs f0, 0x60(r4)
    lfs f0, 0x4(r7)
    stfs f0, 0x64(r4)
    stfs f31, 0x68(r4)
    lwzx r0, r6, r0
    stw r0, 0x6c(r4)
    lwz r7, 0x1c(r5)
    lwz r6, 0x0(r30)
    slwi r0, r7, 3
    add r8, r6, r0
    lwz r6, 0x4(r30)
    slwi r0, r7, 2
    lfs f0, 0x0(r8)
    addi r5, r5, 0x20
    addi r3, r3, 0x8
    stfs f0, 0x70(r4)
    lfs f0, 0x4(r8)
    stfs f0, 0x74(r4)
    stfs f31, 0x78(r4)
    lwzx r0, r6, r0
    stw r0, 0x7c(r4)
    addi r4, r4, 0x80
    bdnz L_800063E0
L_80006590:
    subf r0, r3, r31
    mtctr r0
    cmpw r3, r31
    bge L_800065E0
L_800065A0:
    lwz r7, 0x0(r5)
    addi r5, r5, 0x4
    lwz r6, 0x0(r30)
    slwi r0, r7, 3
    lwz r3, 0x4(r30)
    add r6, r6, r0
    lfs f0, 0x0(r6)
    slwi r0, r7, 2
    stfs f0, 0x0(r4)
    lfs f0, 0x4(r6)
    stfs f0, 0x4(r4)
    stfs f31, 0x8(r4)
    lwzx r0, r3, r0
    stw r0, 0xc(r4)
    addi r4, r4, 0x10
    bdnz L_800065A0
L_800065E0:
    lis r3, coloured_strip_vertices@ha
    mr r4, r31
    addi r3, r3, coloured_strip_vertices@l
    li r5, 0x1
    bl primitive_coloured_strip_2d
L_800065F4:
    psq_l f31, 0x68(r1), 0, 0
    lfd f31, 0x60(r1)
    psq_l f30, 0x58(r1), 0, 0
    lfd f30, 0x50(r1)
    lmw r26, 0x38(r1)
    lwz r0, 0x74(r1)
    mtlr r0
    addi r1, r1, 0x70
    blr
}
