typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern u8 *gx;

void fn_8024E638(u8 arg0, u32 arg1) {
    u8 *data = gx;
    volatile u8 *fifo8 = (volatile u8 *)0xCC008000;
    volatile u32 *fifo32 = (volatile u32 *)0xCC008000;
    u32 value = *(u32 *)(data + 0x7C);

    value = (value & 0xFFFF00FF) | (arg0 << 8);
    *(u32 *)(data + 0x7C) = value;

    value = *(u32 *)(data + 0x7C);
    value = (value & 0xFFC7FFFF) | (arg1 << 19);
    *(u32 *)(data + 0x7C) = value;

    *fifo8 = 0x61;
    *fifo32 = *(u32 *)(data + 0x7C);
    *(u16 *)(data + 2) = 0;
}
