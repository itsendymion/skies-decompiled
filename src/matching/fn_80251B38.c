typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct GXData {
    u8 pad0[2];
    u16 dirty;
    u8 pad4[0x1d8];
    u32 reg1dc;
} GXData;

extern GXData *gx;

void fn_80251B38(u32 arg0) {
    GXData *data = gx;

    data->reg1dc = (data->reg1dc & ~0x40U) | ((arg0 & 0xffU) << 6);
    *(volatile u8 *)0xCC008000 = 0x61;
    *(volatile u32 *)0xCC008000 = data->reg1dc;
    data->dirty = 0;
}
