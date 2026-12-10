typedef unsigned char u8;

typedef struct GXColor {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} GXColor;

extern void fn_8024F9A8(int channel, GXColor *color); /* GXSetChanMatColor */
extern void fn_8024F8B4(int channel, GXColor *color); /* GXSetChanAmbColor */
extern unsigned char scene_lights[];
extern const float lbl_8034C774;

/* Whole-function asm: the ambient channels convert
   through the GQR2 u8 fast casts (psq_l/psq_st, qr2), which C cannot emit.
   */
asm void chunk_draw_lighting_colours(GXColor *material, u8 *ambient) {
    nofralloc
    stwu r1, -0x60(r1)
    mflr r0
    stw r0, 0x64(r1)
    stfd f31, 0x50(r1)
    psq_st f31, 0x58(r1), 0, 0
    stfd f30, 0x40(r1)
    psq_st f30, 0x48(r1), 0, 0
    stfd f29, 0x30(r1)
    psq_st f29, 0x38(r1), 0, 0
    stw r31, 0x2c(r1)
    stw r30, 0x28(r1)
    mr r30, r3
    mr r31, r4
    lwz r0, 0x0(r3)
    addi r4, r1, 0x20
    li r3, 0x4
    stw r0, 0x20(r1)
    bl fn_8024F9A8
    lwz r0, 0x0(r30)
    addi r4, r1, 0x1c
    li r3, 0x5
    stw r0, 0x1c(r1)
    bl fn_8024F9A8
    lis r3, scene_lights@ha
    addi r3, r3, scene_lights@l
    lwz r0, 0x54(r3)
    cmpwi r0, 0x1
    bne L_80231618
    psq_l f31, 0x0(r31), 1, 2
    psq_l f30, 0x1(r31), 1, 2
    psq_l f29, 0x2(r31), 1, 2
    lfs f0, 0x6c(r3)
    lfs f2, 0x70(r3)
    fmuls f31, f31, f0
    lfs f1, 0x74(r3)
    lfs f0, lbl_8034C774
    fmuls f30, f30, f2
    fmuls f29, f29, f1
    fcmpo cr0, f31, f0
    ble L_802315D0
    fmr f31, f0
L_802315D0:
    lfs f0, lbl_8034C774
    fcmpo cr0, f30, f0
    ble L_802315E0
    fmr f30, f0
L_802315E0:
    lfs f0, lbl_8034C774
    fcmpo cr0, f29, f0
    ble L_802315F0
    fmr f29, f0
L_802315F0:
    psq_st f31, 0x10(r1), 1, 2
    lbz r0, 0x10(r1)
    stb r0, 0x24(r1)
    psq_st f30, 0xc(r1), 1, 2
    lbz r0, 0xc(r1)
    stb r0, 0x25(r1)
    psq_st f29, 0x8(r1), 1, 2
    lbz r0, 0x8(r1)
    stb r0, 0x26(r1)
    b L_80231628
L_80231618:
    li r0, 0x0
    stb r0, 0x26(r1)
    stb r0, 0x25(r1)
    stb r0, 0x24(r1)
L_80231628:
    li r0, 0x0
    addi r4, r1, 0x18
    stb r0, 0x27(r1)
    li r3, 0x4
    lwz r0, 0x24(r1)
    stw r0, 0x18(r1)
    bl fn_8024F8B4
    lwz r0, 0x24(r1)
    addi r4, r1, 0x14
    li r3, 0x5
    stw r0, 0x14(r1)
    bl fn_8024F8B4
    psq_l f31, 0x58(r1), 0, 0
    lfd f31, 0x50(r1)
    psq_l f30, 0x48(r1), 0, 0
    lfd f30, 0x40(r1)
    psq_l f29, 0x38(r1), 0, 0
    lfd f29, 0x30(r1)
    lwz r31, 0x2c(r1)
    lwz r0, 0x64(r1)
    lwz r30, 0x28(r1)
    mtlr r0
    addi r1, r1, 0x60
    blr
}
