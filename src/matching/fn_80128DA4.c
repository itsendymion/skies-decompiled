typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ShipSelectorDescriptorInitMode3BTemp {
    u32 value_25C;
    u32 value_258;
    u32 value_254;
    u16 value_250;
    u8 value_252;
} ShipSelectorDescriptorInitMode3BTemp;

extern u16 lbl_8034A250;
extern u8 lbl_8034A252;
extern u32 lbl_8034A254;
extern u32 lbl_8034A258;
extern u32 lbl_8034A25C;
extern const f32 lbl_8034A35C;
extern const f32 lbl_8034A360;
extern const f32 lbl_8034A364;
extern const f32 lbl_8034A368;

int ship_selector_descriptor_init_mode3_b(void *object)
{
    ShipSelectorDescriptorInitMode3BTemp value;
    u8 *bytes = (u8 *)object;

    value.value_250 = lbl_8034A250;
    value.value_252 = lbl_8034A252;
    value.value_254 = lbl_8034A254;
    value.value_258 = lbl_8034A258;
    value.value_25C = lbl_8034A25C;

    bytes[0x00] = ((u8 *)&value.value_250)[0];
    bytes[0x0E] = ((u8 *)&value.value_250)[1];
    bytes[0x1C] = value.value_252;
    bytes[0x02] = ((u8 *)&value.value_254)[0];
    bytes[0x03] = ((u8 *)&value.value_254)[1];
    bytes[0x04] = ((u8 *)&value.value_254)[2];
    bytes[0x05] = ((u8 *)&value.value_254)[3];
    bytes[0x10] = ((u8 *)&value.value_258)[0];
    bytes[0x11] = ((u8 *)&value.value_258)[1];
    bytes[0x12] = ((u8 *)&value.value_258)[2];
    bytes[0x13] = ((u8 *)&value.value_258)[3];
    bytes[0x1E] = ((u8 *)&value.value_25C)[0];
    bytes[0x1F] = ((u8 *)&value.value_25C)[1];
    bytes[0x20] = ((u8 *)&value.value_25C)[2];
    bytes[0x21] = ((u8 *)&value.value_25C)[3];

    bytes[0xAC] = 20;
    *(f32 *)(bytes + 0xB0) = lbl_8034A35C;
    *(f32 *)(bytes + 0xB4) = lbl_8034A360;
    *(f32 *)(bytes + 0xBC) = lbl_8034A364;
    *(f32 *)(bytes + 0xC0) = lbl_8034A368;
    *(f32 *)(bytes + 0xC4) = lbl_8034A368;
    return 3;
}
