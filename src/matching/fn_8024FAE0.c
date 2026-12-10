typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern u8 *gx;

void fn_8024FAE0(int arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, int arg6) {
    u32 coord = arg0 & 3;
    u32 value;
    u32 flag0;
    u32 flag1;
    volatile u8 *fifo8;
    volatile u32 *fifo32;

    arg1 = ((((u8)arg1) << 1) | arg3) & ~0x40U;
    value = arg1 | (arg2 << 6);
    if (arg6 == 0) {
        arg5 = 0;
    }

    flag0 = arg6 != 2;
    flag1 = arg6 != 0;

    value = (value & ~0x180U) | (arg5 << 7);
    value = (value & ~0x200U) | (flag0 << 9);
    value = (value & ~0x400U) | (flag1 << 10);
    value = (value & ~0x3CU) | ((arg4 << 2) & 0x3CU);
    value = (value & ~0x7800U) | ((arg4 << 7) & 0x7800U);

    fifo8 = (volatile u8 *)0xCC008000;
    fifo32 = (volatile u32 *)0xCC008000;

    *fifo8 = 0x10;
    *fifo32 = coord + 0x100e;
    *fifo32 = value;

    if (arg0 == 4) {
        *fifo8 = 0x10;
        *fifo32 = 0x1010;
        *fifo32 = value;
    } else if (arg0 == 5) {
        *fifo8 = 0x10;
        *fifo32 = 0x1011;
        *fifo32 = value;
    }

    *(u16 *)(gx + 2) = 1;
}
