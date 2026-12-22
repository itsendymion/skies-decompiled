typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

extern u8 ship_selector_first_kinds;
extern u8 ship_selector_first_row0;
extern u32 lbl_8034A348;
extern u16 lbl_8034A34C;
extern const f32 lbl_8034A35C;
extern const f32 lbl_8034A360;
extern const f32 lbl_8034A364;
extern const f32 lbl_8034A368;

int ship_selector_init_first(void *object)
{
    u8 value[16];
    u8 *bytes = (u8 *)object;

    value[4] = ship_selector_first_kinds;
    value[0] = ship_selector_first_row0;
    *(u32 *)(value + 8) = lbl_8034A348;
    *(u16 *)(value + 12) = lbl_8034A34C;

    bytes[0x00] = value[4];
    bytes[0x02] = value[0];
    bytes[0x48] = value[8];
    bytes[0x49] = value[9];
    bytes[0x4A] = value[10];
    bytes[0x4B] = value[11];
    bytes[0x4C] = value[12];
    bytes[0x4D] = value[13];

    *(u16 *)(bytes + 0x4E) = 100;
    *(u32 *)(bytes + 0x54) = 0x2904;
    *(u16 *)(bytes + 0x5A) = 90;
    *(u16 *)(bytes + 0x50) = 60;
    *(f32 *)(bytes + 0xB0) = lbl_8034A35C;
    *(f32 *)(bytes + 0xB4) = lbl_8034A360;
    *(f32 *)(bytes + 0xBC) = lbl_8034A364;
    *(f32 *)(bytes + 0xC0) = lbl_8034A368;
    *(f32 *)(bytes + 0xC4) = lbl_8034A368;
    return 1;
}
