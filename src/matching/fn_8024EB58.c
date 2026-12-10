typedef unsigned char u8;
typedef unsigned int u32;

typedef struct GXData {
    u8 pad_000[0x1EC];
    u32 field_1EC;
    u8 pad_1F0[0xC];
    u32 field_1FC;
} GXData;

extern GXData *gx;

void fn_8024EB58(u32 value) {
    GXData *data = gx;
    data->field_1EC = (data->field_1EC & ~0x3000U) | (value << 12);
    data = (GXData *)((u8 *)data + 0x1FC);
    *(u32 *)data &= ~0x3000U;
}
