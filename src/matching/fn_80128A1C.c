typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ShipSelectorDescriptorInitMode4ATemp {
    u16 value_2AC;
    u8 value_2AE;
    u16 value_2A0;
    u8 value_2A2;
    u16 value_29C;
    u8 value_29E;
    u32 value_298;
    u32 value_2A4;
    u16 value_2A8;
} ShipSelectorDescriptorInitMode4ATemp;

extern u32 ship_selector_mode4_a_kinds;
extern u16 ship_selector_mode4_a_row0;
extern u8 ship_selector_mode4_a_row0_rest;
extern u16 ship_selector_mode4_a_row1;
extern u8 ship_selector_mode4_a_row1_rest;
extern u32 ship_selector_mode4_a_row2;
extern u16 ship_selector_mode4_a_row2_rest;
extern u16 ship_selector_mode4_a_row3;
extern u8 ship_selector_mode4_a_row3_rest;

extern const f32 lbl_8034A35C;
extern const f32 lbl_8034A360;
extern const f32 lbl_8034A364;
extern const f32 lbl_8034A368;

int ship_selector_descriptor_init_mode4_a(void *object)
{
    ShipSelectorDescriptorInitMode4ATemp value;
    f32 value_364 = lbl_8034A364;
    f32 value_360 = lbl_8034A360;
    f32 value_35C = lbl_8034A35C;
    u8 *bytes = (u8 *)object;

    value.value_298 = ship_selector_mode4_a_kinds;
    value.value_29C = ship_selector_mode4_a_row0;
    value.value_29E = ship_selector_mode4_a_row0_rest;
    value.value_2A0 = ship_selector_mode4_a_row1;
    value.value_2A2 = ship_selector_mode4_a_row1_rest;
    value.value_2A4 = ship_selector_mode4_a_row2;
    value.value_2A8 = ship_selector_mode4_a_row2_rest;
    value.value_2AC = ship_selector_mode4_a_row3;
    value.value_2AE = ship_selector_mode4_a_row3_rest;

    bytes[0x00] = ((u8 *)&value.value_298)[0];
    bytes[0x0E] = ((u8 *)&value.value_298)[1];
    bytes[0x1C] = ((u8 *)&value.value_298)[2];
    bytes[0x2A] = ((u8 *)&value.value_298)[3];
    bytes[0x02] = ((u8 *)&value.value_29C)[0];
    bytes[0x03] = ((u8 *)&value.value_29C)[1];
    bytes[0x04] = value.value_29E;
    bytes[0x10] = ((u8 *)&value.value_2A0)[0];
    bytes[0x11] = ((u8 *)&value.value_2A0)[1];
    bytes[0x12] = value.value_2A2;
    bytes[0x1E] = ((u8 *)&value.value_2A4)[0];
    bytes[0x1F] = ((u8 *)&value.value_2A4)[1];
    bytes[0x20] = ((u8 *)&value.value_2A4)[2];
    bytes[0x21] = ((u8 *)&value.value_2A4)[3];
    bytes[0x22] = ((u8 *)&value.value_2A8)[0];
    bytes[0x23] = ((u8 *)&value.value_2A8)[1];
    bytes[0x2C] = ((u8 *)&value.value_2AC)[0];
    bytes[0x2D] = ((u8 *)&value.value_2AC)[1];
    bytes[0x2E] = value.value_2AE;

    *(f32 *)(bytes + 0xB0) = value_35C;
    *(f32 *)(bytes + 0xB4) = value_360;
    *(f32 *)(bytes + 0xBC) = value_364;
    *(f32 *)(bytes + 0xC0) = lbl_8034A368;
    *(f32 *)(bytes + 0xC4) = lbl_8034A368;
    return 4;
}
