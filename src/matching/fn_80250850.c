typedef unsigned char u8;
typedef unsigned int u32;

extern void __GXFlushTextureState(void);

void fn_80250850(void) {
    volatile u8 *fifo8 = (volatile u8 *)0xCC008000;
    volatile u32 *fifo32 = (volatile u32 *)0xCC008000;

    __GXFlushTextureState();
    *fifo8 = 0x61;
    *fifo32 = 0x66001000;
    *fifo8 = 0x61;
    *fifo32 = 0x66001100;
    __GXFlushTextureState();
}
