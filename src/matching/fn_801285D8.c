typedef unsigned char u8;
typedef unsigned short u16;
typedef float f32;

typedef struct ShipSelectorDescriptorInitModeBTemp {
    u16 value_2F8;
    u16 value_2FA;
    u16 value_2F0;
    u16 value_2FC;
    u16 value_2F4;
    u8 value_2F6;
} ShipSelectorDescriptorInitModeBTemp;

extern u16 ship_selector_mode1_b_kinds;
extern u16 ship_selector_mode1_b_row0;
extern u8 ship_selector_mode1_b_row0_rest;
extern u16 ship_selector_mode1_b_row1;
extern const f32 lbl_8034A35C;
extern const f32 lbl_8034A360;
extern const f32 lbl_8034A364;
extern const f32 lbl_8034A368;

int ship_selector_descriptor_init_mode_b(void *object)
{
    ShipSelectorDescriptorInitModeBTemp value;
    u8 *bytes = (u8 *)object;

    value.value_2F0 = ship_selector_mode1_b_kinds;
    value.value_2F4 = ship_selector_mode1_b_row0;
    value.value_2F6 = ship_selector_mode1_b_row0_rest;
    value.value_2F8 = ship_selector_mode1_b_row1;

    bytes[0x00] = ((u8 *)&value.value_2F0)[0];
    bytes[0x0E] = ((u8 *)&value.value_2F0)[1];
    bytes[0x02] = ((u8 *)&value.value_2F4)[0];
    bytes[0x03] = ((u8 *)&value.value_2F4)[1];
    bytes[0x04] = value.value_2F6;
    bytes[0x10] = ((u8 *)&value.value_2F8)[0];
    bytes[0x11] = ((u8 *)&value.value_2F8)[1];

    bytes[0xAC] = 20;
    bytes[0xAD] = 21;
    *(f32 *)(bytes + 0xB0) = lbl_8034A35C;
    *(f32 *)(bytes + 0xB4) = lbl_8034A360;
    *(f32 *)(bytes + 0xBC) = lbl_8034A364;
    *(f32 *)(bytes + 0xC0) = lbl_8034A368;
    *(f32 *)(bytes + 0xC4) = lbl_8034A368;
    return 2;
}
