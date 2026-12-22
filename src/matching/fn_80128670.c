typedef unsigned char u8;
typedef unsigned short u16;
typedef float f32;

typedef struct ShipSelectorDescriptorInitMode2BTemp {
    u16 value_2EC;
    u16 value_2EE;
    u16 value_2E8;
    u16 value_2EA;
    u16 value_2E4;
} ShipSelectorDescriptorInitMode2BTemp;

extern u16 ship_selector_mode2_b_kinds;
extern u16 ship_selector_mode2_b_row0;
extern u16 ship_selector_mode2_b_row1;
extern const f32 lbl_8034A35C;
extern const f32 lbl_8034A360;
extern const f32 lbl_8034A364;
extern const f32 lbl_8034A368;

int ship_selector_descriptor_init_mode2_b(void *object)
{
    ShipSelectorDescriptorInitMode2BTemp value;
    u8 *bytes = (u8 *)object;

    value.value_2E4 = ship_selector_mode2_b_kinds;
    value.value_2E8 = ship_selector_mode2_b_row0;
    value.value_2EC = ship_selector_mode2_b_row1;

    bytes[0x00] = ((u8 *)&value.value_2E4)[0];
    bytes[0x0E] = ((u8 *)&value.value_2E4)[1];
    bytes[0x02] = ((u8 *)&value.value_2E8)[0];
    bytes[0x03] = ((u8 *)&value.value_2E8)[1];
    bytes[0x10] = ((u8 *)&value.value_2EC)[0];
    bytes[0x11] = ((u8 *)&value.value_2EC)[1];

    bytes[0xAC] = 20;
    *(f32 *)(bytes + 0xB0) = lbl_8034A35C;
    *(f32 *)(bytes + 0xB4) = lbl_8034A360;
    *(f32 *)(bytes + 0xBC) = lbl_8034A364;
    *(f32 *)(bytes + 0xC0) = lbl_8034A368;
    *(f32 *)(bytes + 0xC4) = lbl_8034A368;
    return 2;
}
