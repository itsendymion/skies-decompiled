typedef signed int s32;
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
} GXFifoObj;

extern u32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(u32 enabled);

void fn_8024C580(GXFifoObj *fifo, void *readPtr, void *writePtr) {
    u32 enabled;

    enabled = OSDisableInterrupts();

    fifo->readPtr = (u32)readPtr;
    fifo->writePtr = (u32)writePtr;
    fifo->distance = (s32)((u32)writePtr - (u32)readPtr);

    if (fifo->distance < 0) {
        fifo->distance += fifo->size;
    }

    OSRestoreInterrupts(enabled);
}
