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

extern u32 lbl_8034A260;
extern u32 lbl_8034A264;
extern u16 lbl_8034A268;
extern u32 lbl_8034A26C;
extern u16 lbl_8034A270;
extern u8 lbl_8034A272;
extern u32 lbl_8034A274;
extern u16 lbl_8034A278;
extern u32 lbl_8034A27C;
extern u16 lbl_8034A280;
extern const f32 lbl_8034A35C;
extern const f32 lbl_8034A360;
extern const f32 lbl_8034A364;
extern const f32 lbl_8034A368;

int ship_selector_descriptor_init_mode4_b(void *object)
{
    ShipSelectorDescriptorInitMode4BTemp value;
    u8 *bytes = (u8 *)object;

    value.value_260 = lbl_8034A260;
    value.value_264 = lbl_8034A264;
    value.value_268 = lbl_8034A268;
    value.value_26C = lbl_8034A26C;
    value.value_270 = lbl_8034A270;
    value.value_272 = lbl_8034A272;
    value.value_274 = lbl_8034A274;
    value.value_278 = lbl_8034A278;
    value.value_27C = lbl_8034A27C;
    value.value_280 = lbl_8034A280;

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
