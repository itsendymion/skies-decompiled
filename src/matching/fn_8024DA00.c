typedef unsigned char u8;
typedef unsigned int u32;
typedef int GXAttr;

typedef struct GXData {
    u8 pad[0x88];
    u32 indexBase[4];
    u32 indexStride[4];
} GXData;

typedef union PPCWGPipe {
    u8 u8;
    u32 u32;
} PPCWGPipe;

volatile PPCWGPipe GXWGFifo : 0xCC008000;
extern GXData *gx;

#define GX_WRITE_U8(value) GXWGFifo.u8 = (u8)(value)
#define GX_WRITE_U32(value) GXWGFifo.u32 = (u32)(value)

#define GX_WRITE_SOME_REG2(a, b, c, addr) \
    do { \
        long regAddr; \
        GX_WRITE_U8(a); \
        GX_WRITE_U8(b); \
        GX_WRITE_U32(c); \
        regAddr = addr; \
        if (regAddr >= 0 && regAddr < 4) { \
            gx->indexBase[regAddr] = c; \
        } \
    } while (0)

#define GX_WRITE_SOME_REG3(a, b, c, addr) \
    do { \
        long regAddr; \
        GX_WRITE_U8(a); \
        GX_WRITE_U8(b); \
        GX_WRITE_U32(c); \
        regAddr = addr; \
        if (regAddr >= 0 && regAddr < 4) { \
            gx->indexStride[regAddr] = c; \
        } \
    } while (0)

void fn_8024DA00(GXAttr attr, const void *base_ptr, u8 stride) {
    GXAttr cpAttr;
    unsigned long phyAddr;

    if (attr == 25) {
        attr = 10;
    }
    cpAttr = attr - 9;
    phyAddr = (u32)base_ptr & 0x3FFFFFFF;
    GX_WRITE_SOME_REG2(8, cpAttr | 0xA0, phyAddr, cpAttr - 12);
    GX_WRITE_SOME_REG3(8, cpAttr | 0xB0, stride, cpAttr - 12);
}
