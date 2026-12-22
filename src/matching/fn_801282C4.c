typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ShipSelectorDescriptorInitType20BTemp {
    u32 value_344;
    u32 value_340;
    u32 value_33C;
    u16 value_338;
    u8 value_33A;
} ShipSelectorDescriptorInitType20BTemp;

extern u16 ship_selector_type20_b_kinds;
extern u8 ship_selector_type20_b_kinds_rest;
extern u32 ship_selector_type20_b_row0;
extern u32 ship_selector_type20_b_row1;
extern u32 ship_selector_type20_b_row2;
extern const f32 lbl_8034A35C;
extern const f32 lbl_8034A360;
extern const f32 lbl_8034A364;
extern const f32 lbl_8034A368;

int ship_selector_descriptor_init_type20_b(void *object)
{
    ShipSelectorDescriptorInitType20BTemp value;
    u8 *bytes = (u8 *)object;

    value.value_338 = ship_selector_type20_b_kinds;
    value.value_33A = ship_selector_type20_b_kinds_rest;
    value.value_33C = ship_selector_type20_b_row0;
    value.value_340 = ship_selector_type20_b_row1;
    value.value_344 = ship_selector_type20_b_row2;

    bytes[0x00] = ((u8 *)&value.value_338)[0];
    bytes[0x0E] = ((u8 *)&value.value_338)[1];
    bytes[0x1C] = value.value_33A;
    bytes[0x02] = ((u8 *)&value.value_33C)[0];
    bytes[0x03] = ((u8 *)&value.value_33C)[1];
    bytes[0x04] = ((u8 *)&value.value_33C)[2];
    bytes[0x05] = ((u8 *)&value.value_33C)[3];
    bytes[0x10] = ((u8 *)&value.value_340)[0];
    bytes[0x11] = ((u8 *)&value.value_340)[1];
    bytes[0x12] = ((u8 *)&value.value_340)[2];
    bytes[0x13] = ((u8 *)&value.value_340)[3];
    bytes[0x1E] = ((u8 *)&value.value_344)[0];
    bytes[0x1F] = ((u8 *)&value.value_344)[1];
    bytes[0x20] = ((u8 *)&value.value_344)[2];
    bytes[0x21] = ((u8 *)&value.value_344)[3];

    bytes[0xAC] = 20;
    bytes[0xAD] = 21;
    *(f32 *)(bytes + 0xB0) = lbl_8034A35C;
    *(f32 *)(bytes + 0xB4) = lbl_8034A360;
    *(f32 *)(bytes + 0xBC) = lbl_8034A364;
    *(f32 *)(bytes + 0xC0) = lbl_8034A368;
    *(f32 *)(bytes + 0xC4) = lbl_8034A368;
    return 3;
}
