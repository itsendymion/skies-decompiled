typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ShipSelectorDescriptorInitType2Temp {
    u16 value_284;
    u32 value_290;
    u16 value_294;
    u8 value_296;
    u32 value_288;
    u16 value_28C;
    u8 value_28E;
} ShipSelectorDescriptorInitType2Temp;

extern u16 ship_selector_type2_kinds;
extern u32 ship_selector_type2_row0;
extern u16 ship_selector_type2_row0_rest;
extern u8 ship_selector_type2_row0_rest2;
extern u32 ship_selector_type2_row1;
extern u16 ship_selector_type2_row1_rest;
extern u8 ship_selector_type2_row1_rest2;
extern const f32 lbl_8034A35C;
extern const f32 lbl_8034A360;
extern const f32 lbl_8034A364;
extern const f32 lbl_8034A36C;
extern const f32 lbl_8034A370;

int ship_selector_descriptor_init_type2(void *object)
{
    ShipSelectorDescriptorInitType2Temp value;
    f32 value_35C = lbl_8034A35C;
    u8 *bytes = (u8 *)object;

    value.value_284 = ship_selector_type2_kinds;
    value.value_288 = ship_selector_type2_row0;
    value.value_28C = ship_selector_type2_row0_rest;
    value.value_28E = ship_selector_type2_row0_rest2;
    value.value_290 = ship_selector_type2_row1;
    value.value_294 = ship_selector_type2_row1_rest;
    value.value_296 = ship_selector_type2_row1_rest2;

    bytes[0x00] = ((u8 *)&value.value_284)[0];
    bytes[0x0E] = ((u8 *)&value.value_284)[1];
    bytes[0x02] = ((u8 *)&value.value_288)[0];
    bytes[0x03] = ((u8 *)&value.value_288)[1];
    bytes[0x04] = ((u8 *)&value.value_288)[2];
    bytes[0x05] = ((u8 *)&value.value_288)[3];
    bytes[0x06] = ((u8 *)&value.value_28C)[0];
    bytes[0x07] = ((u8 *)&value.value_28C)[1];
    bytes[0x08] = value.value_28E;
    bytes[0x10] = ((u8 *)&value.value_290)[0];
    bytes[0x11] = ((u8 *)&value.value_290)[1];
    bytes[0x12] = ((u8 *)&value.value_290)[2];
    bytes[0x13] = ((u8 *)&value.value_290)[3];
    bytes[0x14] = ((u8 *)&value.value_294)[0];
    bytes[0x15] = ((u8 *)&value.value_294)[1];
    bytes[0x16] = value.value_296;

    *(f32 *)(bytes + 0xB0) = value_35C;
    *(f32 *)(bytes + 0xB4) = lbl_8034A360;
    *(f32 *)(bytes + 0xBC) = lbl_8034A364;
    *(f32 *)(bytes + 0xC0) = lbl_8034A36C;
    *(f32 *)(bytes + 0xC4) = lbl_8034A370;
    return 2;
}
