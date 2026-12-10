typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef union PPCWGPipe {
    u8 u8;
    u32 u32;
} PPCWGPipe;

typedef struct GXData {
    u16 vertex_count;
    u16 bp_sent;
} GXData;

extern GXData *gx;
volatile PPCWGPipe GXWGFifo : 0xCC008000;

void fn_8024E0C4(void) {
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = 0x63000000;
    gx->bp_sent = 0;
}
