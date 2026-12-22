typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

extern u16 ship_selector_type3_kinds;
extern u8 ship_selector_type3_kinds_rest;
extern u32 ship_selector_type3_row0;
extern u16 ship_selector_type3_row0_rest;
extern u32 ship_selector_type3_row1;
extern u16 ship_selector_type3_row1_rest;
extern u32 ship_selector_type3_row2;
extern const f32 lbl_8034A35C;
extern const f32 lbl_8034A360;
extern const f32 lbl_8034A364;
extern const f32 lbl_8034A368;

int ship_selector_descriptor_init_type3(void *object)
{
    u8 value[32];
    f32 value_360 = lbl_8034A360;
    f32 value_35C = lbl_8034A35C;
    u8 *bytes = (u8 *)object;

    *(u16 *)(value + 4) = ship_selector_type3_kinds;
    value[6] = ship_selector_type3_kinds_rest;
    *(u32 *)(value + 16) = ship_selector_type3_row0;
    *(u16 *)(value + 20) = ship_selector_type3_row0_rest;
    *(u32 *)(value + 8) = ship_selector_type3_row1;
    *(u16 *)(value + 12) = ship_selector_type3_row1_rest;
    *(u32 *)(value + 0) = ship_selector_type3_row2;

    bytes[0x00] = value[4];
    bytes[0x0E] = value[5];
    bytes[0x1C] = value[6];
    bytes[0x02] = value[16];
    bytes[0x03] = value[17];
    bytes[0x04] = value[18];
    bytes[0x05] = value[19];
    bytes[0x06] = value[20];
    bytes[0x07] = value[21];
    bytes[0x10] = value[8];
    bytes[0x11] = value[9];
    bytes[0x12] = value[10];
    bytes[0x13] = value[11];
    bytes[0x14] = value[12];
    bytes[0x15] = value[13];
    bytes[0x1E] = value[0];
    bytes[0x1F] = value[1];
    bytes[0x20] = value[2];
    bytes[0x21] = value[3];
    bytes[0xAC] = 20;
    bytes[0xAD] = 21;
    *(f32 *)(bytes + 0xB0) = value_35C;
    *(f32 *)(bytes + 0xB4) = value_360;
    *(f32 *)(bytes + 0xBC) = lbl_8034A364;
    *(f32 *)(bytes + 0xC0) = lbl_8034A368;
    *(f32 *)(bytes + 0xC4) = lbl_8034A368;
    return 3;
}
