typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct GXData {
    u16 _padding0;
    u16 bpSent;
    u8 _padding4[0x120];
    u32 bpMask;
} GXData;

typedef union PPCWGPipe {
    u8 u8;
    u32 u32;
} PPCWGPipe;

extern GXData* gx;
volatile PPCWGPipe GXWGFifo : 0xCC008000;

void __GXFlushTextureState(void)
{
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = gx->bpMask;
    gx->bpSent = 0;
}
