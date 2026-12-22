typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ShipSelectorDescriptorInitMode4BTemp {
    u32 value_260;
    u32 value_27C;
    u16 value_280;
    u32 value_274;
    u16 value_278;
    u32 value_26C;
    u16 value_270;
    u8 value_272;
    u32 value_264;
    u16 value_268;
} ShipSelectorDescriptorInitMode4BTemp;

extern u32 ship_selector_mode4_b_kinds;
extern u32 ship_selector_mode4_b_row0;
extern u16 ship_selector_mode4_b_row0_rest;
extern u32 ship_selector_mode4_b_row1;
extern u16 ship_selector_mode4_b_row1_rest;
extern u8 ship_selector_mode4_b_row1_rest2;
extern u32 ship_selector_mode4_b_row2;
extern u16 ship_selector_mode4_b_row2_rest;
extern u32 ship_selector_mode4_b_row3;
extern u16 ship_selector_mode4_b_row3_rest;
extern const f32 lbl_8034A35C;
extern const f32 lbl_8034A360;
extern const f32 lbl_8034A364;
extern const f32 lbl_8034A368;

int ship_selector_descriptor_init_mode4_b(void *object)
{
    ShipSelectorDescriptorInitMode4BTemp value;
    u8 *bytes = (u8 *)object;

    value.value_260 = ship_selector_mode4_b_kinds;
    value.value_264 = ship_selector_mode4_b_row0;
    value.value_268 = ship_selector_mode4_b_row0_rest;
    value.value_26C = ship_selector_mode4_b_row1;
    value.value_270 = ship_selector_mode4_b_row1_rest;
    value.value_272 = ship_selector_mode4_b_row1_rest2;
    value.value_274 = ship_selector_mode4_b_row2;
    value.value_278 = ship_selector_mode4_b_row2_rest;
    value.value_27C = ship_selector_mode4_b_row3;
    value.value_280 = ship_selector_mode4_b_row3_rest;

    bytes[0x00] = ((u8 *)&value.value_260)[0];
    bytes[0x0E] = ((u8 *)&value.value_260)[1];
    bytes[0x1C] = ((u8 *)&value.value_260)[2];
    bytes[0x2A] = ((u8 *)&value.value_260)[3];
    bytes[0x02] = ((u8 *)&value.value_264)[0];
    bytes[0x03] = ((u8 *)&value.value_264)[1];
    bytes[0x04] = ((u8 *)&value.value_264)[2];
    bytes[0x05] = ((u8 *)&value.value_264)[3];
    bytes[0x06] = ((u8 *)&value.value_268)[0];
    bytes[0x07] = ((u8 *)&value.value_268)[1];
    bytes[0x10] = ((u8 *)&value.value_26C)[0];
    bytes[0x11] = ((u8 *)&value.value_26C)[1];
    bytes[0x12] = ((u8 *)&value.value_26C)[2];
    bytes[0x13] = ((u8 *)&value.value_26C)[3];
    bytes[0x14] = ((u8 *)&value.value_270)[0];
    bytes[0x15] = ((u8 *)&value.value_270)[1];
    bytes[0x16] = value.value_272;
    bytes[0x1E] = ((u8 *)&value.value_274)[0];
    bytes[0x1F] = ((u8 *)&value.value_274)[1];
    bytes[0x20] = ((u8 *)&value.value_274)[2];
    bytes[0x21] = ((u8 *)&value.value_274)[3];
    bytes[0x22] = ((u8 *)&value.value_278)[0];
    bytes[0x23] = ((u8 *)&value.value_278)[1];
    bytes[0x2C] = ((u8 *)&value.value_27C)[0];
    bytes[0x2D] = ((u8 *)&value.value_27C)[1];
    bytes[0x2E] = ((u8 *)&value.value_27C)[2];
    bytes[0x2F] = ((u8 *)&value.value_27C)[3];
    bytes[0x30] = ((u8 *)&value.value_280)[0];
    bytes[0x31] = ((u8 *)&value.value_280)[1];
    bytes[0xAC] = 20;
    *(f32 *)(bytes + 0xB0) = lbl_8034A35C;
    *(f32 *)(bytes + 0xB4) = lbl_8034A360;
    *(f32 *)(bytes + 0xBC) = lbl_8034A364;
    *(f32 *)(bytes + 0xC0) = lbl_8034A368;
    *(f32 *)(bytes + 0xC4) = lbl_8034A368;
    return 4;
}
