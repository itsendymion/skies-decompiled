typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct GXData {
    u8 pad0[2];
    u16 dirty;
    u8 pad4[0x12c];
    u32 tev_reg[16];
    u32 tex_reg[16];
} GXData;

extern GXData *gx;

void fn_8025117C(u32 index, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    GXData *data = gx;
    u32 value;

    value = data->tex_reg[index];

    value = __rlwimi(value, arg1, 13, 16, 18);
    *(volatile u8 *)0xCC008000 = 0x61;
    value = __rlwimi(value, arg2, 10, 19, 21);
    value = __rlwimi(value, arg3, 7, 22, 24);
    value = __rlwimi(value, arg4, 4, 25, 27);
    *(volatile u32 *)0xCC008000 = value;
    data->tex_reg[index] = value;
    data->dirty = 0;
}
