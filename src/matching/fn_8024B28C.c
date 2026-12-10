typedef unsigned int u32;
typedef unsigned char u8;

extern void *gx;

void *fn_8024B28C(u32 index) {
    return index >= 20 ? 0 : (u8 *)gx + index * 0x10 + 0x2D0;
}
