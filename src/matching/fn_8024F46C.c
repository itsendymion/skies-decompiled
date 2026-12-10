typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct GXData {
    u16 vertex_count;
    u16 bp_sent;
} GXData;

typedef union PPCWGPipe {
    u8 u8;
    u32 u32;
} PPCWGPipe;

extern GXData *gx;
volatile PPCWGPipe GXWGFifo : 0xCC008000;

void fn_8024F46C(void) {
    u32 reg;

    reg = 0x550003FF;
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = reg;
    reg = 0x560003FF;
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = reg;
    gx->bp_sent = 0;
}
