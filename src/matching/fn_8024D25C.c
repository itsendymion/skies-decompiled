typedef unsigned char u8;
typedef unsigned int u32;

typedef struct GXData {
    u8 pad_000[0x14];
    u32 reg14;
    u32 reg18;
    u8 pad_01C[0x400];
    u8 field_41C;
    u8 field_41D;
    u8 pad_41E[0xD6];
    u32 dirty_flags;
} GXData;

extern GXData *gx;

GXData *fn_8024D25C(void) {
    GXData *data = gx;
    u32 zero = 0;

    data->reg14 = zero;
    data->reg14 = (data->reg14 & ~0x600U) | 0x200U;
    data->reg18 = zero;
    data->field_41C = zero;
    data->field_41D = zero;
    data->dirty_flags |= 8;

    return data;
}
