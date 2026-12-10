typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef unsigned short u16;

typedef struct GXFifoObj {
    u32 base;
    u32 end;
    u32 size;
    u32 pad0C;
    u32 pad10;
    u32 readPtr;
    u32 writePtr;
    s32 distance;
} GXFifoObj;

extern volatile u16 *__cpReg;
extern GXFifoObj *lbl_80347BA0;
extern GXFifoObj *lbl_80347BA4;
extern u8 lbl_80347BAC;

extern u32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(u32 enabled);
extern void fn_80231A18(void);
extern void fn_8024CA2C(void);
extern void fn_8024CA50(void);
extern void fn_8024CA70(u8 enable);
extern void fn_8024CAAC(u8 arg0, u8 arg1);
extern void fn_8024CAE8(u8 arg0, u8 arg1);

void GXSetGPFifo(GXFifoObj *fifo) {
    u32 enabled;

    enabled = OSDisableInterrupts();
    fn_8024CA50();
    fn_8024CAAC(0, 0);

    lbl_80347BA4 = fifo;

    __cpReg[0x10] = fifo->base;
    __cpReg[0x12] = fifo->end;
    __cpReg[0x18] = fifo->distance;
    __cpReg[0x1A] = fifo->writePtr;
    __cpReg[0x1C] = fifo->readPtr;
    __cpReg[0x14] = fifo->pad0C;
    __cpReg[0x16] = fifo->pad10;

    __cpReg[0x11] = (fifo->base & 0x3FFFFFFFU) >> 16;
    __cpReg[0x13] = (fifo->end & 0x3FFFFFFFU) >> 16;
    __cpReg[0x19] = fifo->distance >> 16;
    __cpReg[0x1B] = (fifo->writePtr & 0x3FFFFFFFU) >> 16;
    __cpReg[0x1D] = (fifo->readPtr & 0x3FFFFFFFU) >> 16;
    __cpReg[0x15] = fifo->pad0C >> 16;
    __cpReg[0x17] = fifo->pad10 >> 16;

    fn_80231A18();

    if (lbl_80347BA0 == lbl_80347BA4) {
        lbl_80347BAC = 1;
        fn_8024CAAC(1, 0);
        fn_8024CA70(1);
    } else {
        lbl_80347BAC = 0;
        fn_8024CAAC(0, 0);
        fn_8024CA70(0);
    }

    fn_8024CAE8(1, 1);
    fn_8024CA2C();
    OSRestoreInterrupts(enabled);
}
