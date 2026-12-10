typedef signed int s32;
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
    s32 distance;
    u8 pad20[0x60];
} GXFifoObj;

extern u32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(u32 enabled);
extern void GXSetCPUFifo(GXFifoObj *fifo);
extern void GXSetGPFifo(GXFifoObj *fifo);
extern GXFifoObj *fn_8024CC24(void);
extern GXFifoObj *fn_8024CC2C(void);

/*
 * SDK __GXCleanGPFifo. GXGetFifoBase and GXInitFifoPtrs (fn_8024C580) are the
 * same-TU SDK helpers, inlined here as in retail; CodeWarrior keeps stack
 * slots for the inlined helper locals, which is retail's unused sp+0x08..0x13
 * below the dummy FIFO copy.
 */
static inline void *GXGetFifoBase(const GXFifoObj *fifo) {
    GXFifoObj *realFifo = (GXFifoObj *)fifo;
    return (void *)realFifo->base;
}

static inline void GXInitFifoPtrs(GXFifoObj *fifo, void *readPtr, void *writePtr) {
    u32 enabled;

    enabled = OSDisableInterrupts();
    fifo->readPtr = (u32)readPtr;
    fifo->writePtr = (u32)writePtr;
    fifo->distance = (u8 *)writePtr - (u8 *)readPtr;
    if (fifo->distance < 0) {
        fifo->distance += fifo->size;
    }
    OSRestoreInterrupts(enabled);
}

void fn_8024CB24(void) {
    GXFifoObj temp_fifo;
    GXFifoObj *gp_fifo;
    GXFifoObj *cpu_fifo;
    void *base;

    gp_fifo = fn_8024CC2C();
    if (gp_fifo == 0) {
        return;
    }

    cpu_fifo = fn_8024CC24();
    base = GXGetFifoBase(gp_fifo);

    temp_fifo = *gp_fifo;
    GXInitFifoPtrs(&temp_fifo, base, base);
    GXSetGPFifo(&temp_fifo);
    if (cpu_fifo == gp_fifo) {
        GXSetCPUFifo(&temp_fifo);
    }

    GXInitFifoPtrs(gp_fifo, base, base);
    GXSetGPFifo(gp_fifo);
    if (cpu_fifo == gp_fifo) {
        GXSetCPUFifo(cpu_fifo);
    }
}
