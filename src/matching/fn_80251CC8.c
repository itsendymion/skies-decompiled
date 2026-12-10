typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef enum GXBool {
    GX_FALSE,
    GX_TRUE
} GXBool;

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

void fn_80251CC8(GXBool odd_mask, GXBool even_mask) {
    u32 register_value = 0;

    register_value = (register_value & ~1U) | even_mask;
    register_value = (register_value & ~2U) | (odd_mask << 1);
    register_value = (register_value & 0x00FFFFFFU) | (0x44U << 24);

    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = register_value;
    gx->bp_sent = 0;
}
