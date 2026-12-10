typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

extern u16 lbl_8034A2FC;
extern u8 lbl_8034A2FE;
extern u32 lbl_8034A300;
extern u16 lbl_8034A304;
extern u32 lbl_8034A308;
extern u16 lbl_8034A30C;
extern u32 lbl_8034A310;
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

    *(u16 *)(value + 4) = lbl_8034A2FC;
    value[6] = lbl_8034A2FE;
    *(u32 *)(value + 16) = lbl_8034A300;
    *(u16 *)(value + 20) = lbl_8034A304;
    *(u32 *)(value + 8) = lbl_8034A308;
    *(u16 *)(value + 12) = lbl_8034A30C;
    *(u32 *)(value + 0) = lbl_8034A310;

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
