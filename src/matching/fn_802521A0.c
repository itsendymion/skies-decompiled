typedef unsigned char u8;
typedef unsigned int u32;

extern u8 *gx;

extern void fn_802524AC(u32 value);

void fn_802521A0(u32 value) {
    u32 *reg = (u32 *)(gx + 0x80);
    *reg = (*reg & ~0x3FU) | value;
    fn_802524AC(0);
}
