typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;

typedef enum GXTevSwapSel {
    GX_TEV_SWAP0,
    GX_TEV_SWAP1,
    GX_TEV_SWAP2,
    GX_TEV_SWAP3,
} GXTevSwapSel;

typedef enum GXTevColorChan {
    GX_CH_RED,
    GX_CH_GREEN,
    GX_CH_BLUE,
    GX_CH_ALPHA,
} GXTevColorChan;

typedef struct GXData2002TevPrefix {
    u16 vNumNot;
    u16 bpSentNot;
    u16 vNum;
    u16 vLim;
    u32 cpEnable;
    u32 cpStatus;
    u32 cpClr;
    u32 vcdLo;
    u32 vcdHi;
    u32 vatA[8];
    u32 vatB[8];
    u32 vatC[8];
    u32 lpSize;
    u32 matIdxA;
    u32 matIdxB;
    u32 indexBase[4];
    u32 indexStride[4];
    u32 ambColor[2];
    u32 matColor[2];
    u32 suTs0[8];
    u32 suTs1[8];
    u32 suScis0;
    u32 suScis1;
    u32 tref[8];
    u32 iref;
    u32 bpMask;
    u32 indTexScale0;
    u32 indTexScale1;
    u32 tevc[16];
    u32 teva[16];
    u32 tevKsel[8];
} GXData2002TevPrefix;

typedef union GXWGPipe {
    u8 u8;
    u32 u32;
} GXWGPipe;

extern GXData2002TevPrefix* const gx;
volatile GXWGPipe GXWGFifo : 0xCC008000;

#define GX_BITFIELD_SET(field, position, size, value)                        \
    ((field) = ((field) &                                                     \
                ~(((1 << (size)) - 1) << (32 - (position) - (size)))) |      \
               ((u32)(value) << (32 - (position) - (size))))

#define GX_SET_REG(reg, value, start, end)                                  \
    GX_BITFIELD_SET((reg), (start), (end) - (start) + 1, (value))

#define GX_BP_LOAD_REG(value)       \
    do {                            \
        GXWGFifo.u8 = 0x61;         \
        GXWGFifo.u32 = (value);     \
    } while (0)

void fn_80251430(GXTevSwapSel table, GXTevColorChan red,
                 GXTevColorChan green, GXTevColorChan blue,
                 GXTevColorChan alpha) {
    u32* reg;

    reg = &gx->tevKsel[table << 1];
    GX_SET_REG(*reg, red, 30, 31);
    GX_SET_REG(*reg, green, 28, 29);

    GX_BP_LOAD_REG(*reg);

    reg = &gx->tevKsel[(table << 1) + 1];
    GX_SET_REG(*reg, blue, 30, 31);
    GX_SET_REG(*reg, alpha, 28, 29);

    GX_BP_LOAD_REG(*reg);

    gx->bpSentNot = 0;
}
