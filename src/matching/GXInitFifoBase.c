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

extern void fn_8024C580(GXFifoObj *fifo, void *readPtr, void *writePtr);
extern void fn_8024C5F0(GXFifoObj *fifo, u32 hiWaterMark, u32 loWaterMark);

void GXInitFifoBase(GXFifoObj *fifo, void *base, u32 size) {
    u32 end;
    u32 hiWaterMark;
    u32 loWaterMark;

    end = (u32)base + size - 4;
    hiWaterMark = size - 0x4000;
    loWaterMark = (size >> 1) & 0x7FFFFFE0;

    fifo->base = (u32)base;
    fifo->end = end;
    fifo->size = size;
    fifo->distance = 0;

    fn_8024C5F0(fifo, hiWaterMark, loWaterMark);
    fn_8024C580(fifo, base, base);
}
