typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef union PPCWGPipe {
    u8 u8;
    u16 u16;
    u32 u32;
} PPCWGPipe;

typedef struct GXData {
    u16 vertex_count;
    u16 bp_sent;
    u16 flush_vertex_count;
    u16 vertex_limit;
} GXData;

extern GXData *gx;
volatile PPCWGPipe GXWGFifo : 0xCC008000;

void fn_8024E568(void) {
    u32 i;
    u32 bytes = gx->flush_vertex_count * gx->vertex_limit;

    GXWGFifo.u8 = 0x98;
    GXWGFifo.u16 = gx->flush_vertex_count;
    for (i = 0; i < bytes; i += 4) {
        GXWGFifo.u32 = 0;
    }
    gx->bp_sent = 1;
}
