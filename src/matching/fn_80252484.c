typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef enum GXClipMode {
    GX_CLIP_ENABLE,
    GX_CLIP_DISABLE,
} GXClipMode;

typedef struct GXData {
    u16 vertex_count;
    u16 bp_sent;
} GXData;

typedef union PPCWGPipe {
    u8 u8;
    u16 u16;
    u32 u32;
} PPCWGPipe;

extern GXData *gx;
volatile PPCWGPipe GXWGFifo : 0xCC008000;

#define GX_WRITE_U8(value) (GXWGFifo.u8 = (u8)(value))
#define GX_WRITE_U32(value) (GXWGFifo.u32 = (u32)(value))
#define GX_WRITE_XF_REG(address, value) \
    do {                                \
        GX_WRITE_U8(0x10);              \
        GX_WRITE_U32(0x1000 + address); \
        GX_WRITE_U32(value);            \
    } while (0)

void fn_80252484(GXClipMode mode) {
    GX_WRITE_XF_REG(5, mode);
    gx->bp_sent = 1;
}
