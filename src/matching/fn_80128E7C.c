typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ShipSelectorInitLastTemp {
    u16 value_240;
    u32 value_244;
    u32 value_248;
    u8 value_24C;
} ShipSelectorInitLastTemp;

extern u16 ship_selector_last_kinds;
extern u32 ship_selector_last_row0;
extern u32 ship_selector_last_row1;
extern u8 ship_selector_last_row1_rest;
extern const f32 lbl_8034A35C;
extern const f32 lbl_8034A360;
extern const f32 lbl_8034A364;
extern const f32 lbl_8034A368;

int ship_selector_init_last(void *object)
{
    ShipSelectorInitLastTemp value;
    f32 value_35C = lbl_8034A35C;
    u8 *bytes = (u8 *)object;

    value.value_240 = ship_selector_last_kinds;
    value.value_244 = ship_selector_last_row0;
    value.value_248 = ship_selector_last_row1;
    value.value_24C = ship_selector_last_row1_rest;

    bytes[0x00] = ((u8 *)&value.value_240)[0];
    bytes[0x0E] = ((u8 *)&value.value_240)[1];
    bytes[0x02] = ((u8 *)&value.value_244)[0];
    bytes[0x03] = ((u8 *)&value.value_244)[1];
    bytes[0x04] = ((u8 *)&value.value_244)[2];
    bytes[0x05] = ((u8 *)&value.value_244)[3];
    bytes[0x10] = ((u8 *)&value.value_248)[0];
    bytes[0x11] = ((u8 *)&value.value_248)[1];
    bytes[0x12] = ((u8 *)&value.value_248)[2];
    bytes[0x13] = ((u8 *)&value.value_248)[3];
    bytes[0x14] = value.value_24C;

    bytes[0xAC] = 20;
    *(f32 *)(bytes + 0xB0) = value_35C;
    *(f32 *)(bytes + 0xB4) = lbl_8034A360;
    *(f32 *)(bytes + 0xBC) = lbl_8034A364;
    *(f32 *)(bytes + 0xC0) = lbl_8034A368;
    *(f32 *)(bytes + 0xC4) = lbl_8034A368;
    return 2;
}
