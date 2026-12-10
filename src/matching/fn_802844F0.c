typedef unsigned char u8;
typedef unsigned long u32;
typedef int BOOL;

typedef struct ARQRequest {
    struct ARQRequest *next;
    u32 owner;
    u32 type;
    u32 priority;
    u32 source;
    u32 dest;
    u32 length;
    void (*callback)(u32);
} ARQRequest;

typedef struct ARAMTransferJob {
    ARQRequest arq;
    void (*callback)(u32);
    u32 user;
} ARAMTransferJob;

typedef struct ARAMTransferQueue {
    ARAMTransferJob queue[16];
    volatile u8 write;
    volatile u8 valid;
} ARAMTransferQueue;

extern ARAMTransferQueue lbl_80342278;
extern ARAMTransferQueue lbl_803424FC;

extern BOOL OSDisableInterrupts(void);
extern BOOL OSRestoreInterrupts(BOOL enabled);
extern void fn_80243C74(ARQRequest *request, u32 owner, u32 type, u32 priority,
                        u32 source, u32 dest, u32 length,
                        void (*callback)(u32));
extern void fn_80284450(u32 pointer);

void fn_802844F0(void *mram, u32 aram, u32 len, u32 highPrio,
                 void (*callback)(u32), u32 user)
{
    ARAMTransferQueue *aramQueue;
    int old;

    aramQueue = highPrio != 0 ? &lbl_803424FC : &lbl_80342278;

    for (;;) {
        old = OSDisableInterrupts();
        if (aramQueue->valid < 16) {
            aramQueue->queue[aramQueue->write].arq.owner = 42;
            aramQueue->queue[aramQueue->write].arq.type = 0;
            aramQueue->queue[aramQueue->write].arq.priority =
                highPrio != 0 ? 1 : 0;
            aramQueue->queue[aramQueue->write].arq.source = (u32)mram;
            aramQueue->queue[aramQueue->write].arq.dest = aram;
            aramQueue->queue[aramQueue->write].arq.length = len;
            aramQueue->queue[aramQueue->write].arq.callback = fn_80284450;
            aramQueue->queue[aramQueue->write].callback = callback;
            aramQueue->queue[aramQueue->write].user = user;
            fn_80243C74(&aramQueue->queue[aramQueue->write].arq,
                        aramQueue->queue[aramQueue->write].arq.owner,
                        aramQueue->queue[aramQueue->write].arq.type,
                        aramQueue->queue[aramQueue->write].arq.priority,
                        aramQueue->queue[aramQueue->write].arq.source,
                        aramQueue->queue[aramQueue->write].arq.dest,
                        aramQueue->queue[aramQueue->write].arq.length,
                        aramQueue->queue[aramQueue->write].arq.callback);
            ++aramQueue->valid;
            aramQueue->write = (aramQueue->write + 1) % 16;
            OSRestoreInterrupts(old);
            return;
        }
        OSRestoreInterrupts(old);
    }
}
