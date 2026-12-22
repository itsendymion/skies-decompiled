typedef unsigned char u8;
typedef unsigned short u16;
typedef float f32;

extern u16 ship_selector_mode2_a_kinds;
extern u16 ship_selector_mode2_a_row1;
extern u8 ship_selector_mode2_a_row0;
extern const f32 lbl_8034A35C;
extern const f32 lbl_8034A360;
extern const f32 lbl_8034A364;
extern const f32 lbl_8034A368;

int ship_selector_descriptor_init_mode2_a(void *object)
{
    f32 value_35C = lbl_8034A35C;
    u8 value[16];
    u8 *bytes = (u8 *)object;

    *(u16 *)(value + 8) = ship_selector_mode2_a_kinds;
    value[0] = ship_selector_mode2_a_row0;
    *(u16 *)(value + 4) = ship_selector_mode2_a_row1;

    bytes[0x00] = value[8];
    bytes[0x0E] = value[9];
    bytes[0x02] = value[0];
    bytes[0x10] = value[4];
    bytes[0x11] = value[5];

    *(f32 *)(bytes + 0xB0) = value_35C;
    *(f32 *)(bytes + 0xB4) = lbl_8034A360;
    *(f32 *)(bytes + 0xBC) = lbl_8034A364;
    *(f32 *)(bytes + 0xC0) = lbl_8034A368;
    *(f32 *)(bytes + 0xC4) = lbl_8034A368;
    return 2;
}
