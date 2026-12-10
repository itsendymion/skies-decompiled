typedef unsigned char u8;
typedef unsigned int u32;

extern u8 *gx;

u32 fn_802508AC(u32 value) {
    u8 *data = gx + 0x414;
    u32 old = *(u32 *)data;
    *(u32 *)data = value;
    return old;
}
