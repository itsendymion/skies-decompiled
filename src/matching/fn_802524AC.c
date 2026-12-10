typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef enum GXAttr {
    GX_VA_PNMTXIDX = 0,
    GX_VA_TEX0MTXIDX = 1,
    GX_VA_TEX1MTXIDX = 2,
    GX_VA_TEX2MTXIDX = 3,
    GX_VA_TEX3MTXIDX = 4,
    GX_VA_TEX4MTXIDX = 5,
} GXAttr;

typedef struct GXData {
    u16 vertex_count;
    u16 bp_sent;
    u16 vertex_count_pending;
    u16 vertex_limit;
    u32 cp_enable;
    u32 cp_status;
    u32 cp_clear;
    u32 vertex_descriptor_low;
    u32 vertex_descriptor_high;
    u32 vertex_format_a[8];
    u32 vertex_format_b[8];
    u32 vertex_format_c[8];
    u32 line_point_size;
    u32 matrix_index_a;
    u32 matrix_index_b;
} GXData;

typedef union PPCWGPipe {
    u8 u8;
    u16 u16;
    u32 u32;
} PPCWGPipe;

extern GXData *gx;
volatile PPCWGPipe GXWGFifo : 0xCC008000;

void fn_802524AC(GXAttr matrix_index_attribute) {
    if (matrix_index_attribute < GX_VA_TEX4MTXIDX) {
        GXWGFifo.u8 = 0x08;
        GXWGFifo.u8 = 0x30;
        GXWGFifo.u32 = gx->matrix_index_a;
        GXWGFifo.u8 = 0x10;
        GXWGFifo.u32 = 0x1018;
        GXWGFifo.u32 = gx->matrix_index_a;
    } else {
        GXWGFifo.u8 = 0x08;
        GXWGFifo.u8 = 0x40;
        GXWGFifo.u32 = gx->matrix_index_b;
        GXWGFifo.u8 = 0x10;
        GXWGFifo.u32 = 0x1019;
        GXWGFifo.u32 = gx->matrix_index_b;
    }
    gx->bp_sent = 1;
}
