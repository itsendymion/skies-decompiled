typedef unsigned char u8;
typedef unsigned short u16;
typedef float f32;

extern u16 ship_selector_mode3_a_kinds;
extern u8 ship_selector_mode3_a_kinds_rest;
extern u16 ship_selector_mode3_a_row1;
extern u8 ship_selector_mode3_a_row1_rest;
extern u16 ship_selector_mode3_a_row2;
extern u8 ship_selector_mode3_a_row2_rest;
extern u8 ship_selector_mode3_a_row0;
extern const f32 lbl_8034A35C;
extern const f32 lbl_8034A360;
extern const f32 lbl_8034A364;
extern const f32 lbl_8034A368;

typedef struct ShipSelectorDescriptorInitMode3ATemp {
    u8 value_D468;
    u8 pad_01[3];
    u16 value_31C;
    u8 value_31E;
    u8 pad_07;
    u16 value_318;
    u8 value_31A;
    u8 pad_0B;
    u16 value_314;
    u8 value_316;
} ShipSelectorDescriptorInitMode3ATemp;

int ship_selector_descriptor_init_mode3_a(void *object)
{
    ShipSelectorDescriptorInitMode3ATemp value;
    u8 *bytes = (u8 *)object;

    value.value_314 = ship_selector_mode3_a_kinds;
    value.value_316 = ship_selector_mode3_a_kinds_rest;
    value.value_D468 = ship_selector_mode3_a_row0;
    value.value_318 = ship_selector_mode3_a_row1;
    value.value_31A = ship_selector_mode3_a_row1_rest;
    value.value_31C = ship_selector_mode3_a_row2;
    value.value_31E = ship_selector_mode3_a_row2_rest;

    bytes[0x00] = ((u8 *)&value.value_314)[0];
    bytes[0x0E] = ((u8 *)&value.value_314)[1];
    bytes[0x1C] = value.value_316;
    bytes[0x02] = value.value_D468;
    bytes[0x10] = ((u8 *)&value.value_318)[0];
    bytes[0x11] = ((u8 *)&value.value_318)[1];
    bytes[0x12] = value.value_31A;
    bytes[0x1E] = ((u8 *)&value.value_31C)[0];
    bytes[0x1F] = ((u8 *)&value.value_31C)[1];
    bytes[0x20] = value.value_31E;

    *(f32 *)(bytes + 0xB0) = lbl_8034A35C;
    *(f32 *)(bytes + 0xB4) = lbl_8034A360;
    *(f32 *)(bytes + 0xBC) = lbl_8034A364;
    *(f32 *)(bytes + 0xC0) = lbl_8034A368;
    *(f32 *)(bytes + 0xC4) = lbl_8034A368;
    return 3;
}
