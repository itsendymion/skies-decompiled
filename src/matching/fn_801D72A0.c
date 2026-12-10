typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

extern unsigned char pad_record_table[];
extern const float lbl_8034BDF4;
extern void math_signed_sqrt();

/* Whole-function asm: the conversion goes through the
   GQR5 s16 fast cast (psq_l qr5), which C cannot emit.
   */
asm f32 controller_stick_magnitude(int index, int dead_zone) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r5, pad_record_table@ha
    cmpwi r4, 0x0
    stw r0, 0x14(r1)
    slwi r0, r3, 2
    addi r3, r5, pad_record_table@l
    lwzx r5, r3, r0
    ble L_801D72FC
    lha r0, 0x14(r5)
    cmpwi r0, 0x0
    bge L_801D72D4
    neg r0, r0
L_801D72D4:
    cmpw r0, r4
    bge L_801D72FC
    lha r0, 0x16(r5)
    cmpwi r0, 0x0
    bge L_801D72EC
    neg r0, r0
L_801D72EC:
    cmpw r0, r4
    bge L_801D72FC
    lfs f1, lbl_8034BDF4
    b L_801D731C
L_801D72FC:
    lha r3, 0x14(r5)
    lha r0, 0x16(r5)
    mullw r3, r3, r3
    mullw r0, r0, r0
    add r0, r3, r0
    sth r0, 0x8(r1)
    psq_l f1, 0x8(r1), 1, 5
    bl math_signed_sqrt
L_801D731C:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}
