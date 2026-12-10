typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned short u16;

typedef struct GXFifoObj {
    u32 base;
    u32 end;
    u32 size;
    u32 pad0C;
    u32 pad10;
    u32 readPtr;
    u32 writePtr;
    u32 distance;
} GXFifoObj;

extern volatile u32 *__piReg;
extern volatile u16 *__cpReg;
extern u8 lbl_80347BAC;

extern u32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(u32 enabled);
extern void fn_8024DE18(void);

void fn_8024C8A4(GXFifoObj *fifo) {
    u32 enabled;
    u32 value;
    volatile u16 *cpReg;

    enabled = OSDisableInterrupts();
    fn_8024DE18();

    fifo->base = __piReg[3] + 0x80000000;
    fifo->end = __piReg[4] + 0x80000000;
    fifo->writePtr = (__piReg[5] & 0xFBFFFFFF) + 0x80000000;

    if (lbl_80347BAC != 0) {
        cpReg = __cpReg;
        value = cpReg[0x1D] << 16;
        value |= cpReg[0x1C];
        fifo->readPtr = value + 0x80000000;
        cpReg = __cpReg;
        value = cpReg[0x19] << 16;
        fifo->distance = cpReg[0x18] | value;
    } else {
        fifo->distance = fifo->writePtr - fifo->readPtr;
        if ((int)fifo->distance < 0) {
            fifo->distance += fifo->size;
        }
    }

    OSRestoreInterrupts(enabled);
}
