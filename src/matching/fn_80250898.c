typedef unsigned char u8;
typedef unsigned int u32;

extern u8 *gx;

u32 fn_80250898(u32 value) {
    u8 *data = gx + 0x410;
    u32 old = *(u32 *)data;
    *(u32 *)data = value;
    return old;
}
