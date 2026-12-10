typedef unsigned char u8;
typedef unsigned int u32;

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
extern GXFifoObj *lbl_80347BA0;
extern GXFifoObj *lbl_80347BA4;
extern u8 lbl_80347BAC;

extern u32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(u32 enabled);
extern void fn_80231A18(void);
extern void fn_8024CA70(u8 enable);
extern void fn_8024CAAC(u8 arg0, u8 arg1);
extern void fn_8024CAE8(u8 arg0, u8 arg1);

void GXSetCPUFifo(GXFifoObj *fifo) {
    u32 enabled;
    GXFifoObj *gp;
    u32 value;

    enabled = OSDisableInterrupts();
    gp = lbl_80347BA4;
    lbl_80347BA0 = fifo;

    if (fifo == gp) {
        __piReg[3] = fifo->base & 0x3FFFFFFFU;
        __piReg[4] = fifo->end & 0x3FFFFFFFU;
        value = fifo->writePtr & 0x3FFFFFE0U;
        value &= 0xFBFFFFFFU;
        __piReg[5] = value;

        lbl_80347BAC = 1;
        fn_8024CAE8(1, 1);
        fn_8024CAAC(1, 0);
        fn_8024CA70(1);
    } else {
        if (lbl_80347BAC != 0) {
            fn_8024CA70(0);
            lbl_80347BAC = 0;
        }

        fn_8024CAAC(0, 0);

        __piReg[3] = fifo->base & 0x3FFFFFFFU;
        __piReg[4] = fifo->end & 0x3FFFFFFFU;
        value = fifo->writePtr & 0x3FFFFFE0U;
        value &= 0xFBFFFFFFU;
        __piReg[5] = value;
    }

    fn_80231A18();
    OSRestoreInterrupts(enabled);
}
