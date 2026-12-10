typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;

typedef struct GXData2002ScissorPrefix {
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
} GXData2002ScissorPrefix;

typedef union GXWGPipe {
    u8 u8;
    u32 u32;
} GXWGPipe;

extern GXData2002ScissorPrefix* const gx;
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

enum {
    GX_BP_SCISSORTL_TOP_ST = 21,
    GX_BP_SCISSORTL_TOP_END = 31,
    GX_BP_SCISSORTL_LEFT_ST = 9,
    GX_BP_SCISSORTL_LEFT_END = 19,
    GX_BP_SCISSORBR_BOT_ST = 21,
    GX_BP_SCISSORBR_BOT_END = 31,
    GX_BP_SCISSORBR_RIGHT_ST = 9,
    GX_BP_SCISSORBR_RIGHT_END = 19,
};

void fn_802523B4(u32 left, u32 top, u32 width, u32 height) {
    u32 y1, x1, y2, x2;
    u32 reg;

    y1 = top + 342;
    x1 = left + 342;

    GX_SET_REG(gx->suScis0, y1, GX_BP_SCISSORTL_TOP_ST,
               GX_BP_SCISSORTL_TOP_END);
    GX_SET_REG(gx->suScis0, x1, GX_BP_SCISSORTL_LEFT_ST,
               GX_BP_SCISSORTL_LEFT_END);

    y2 = y1 + height - 1;
    x2 = (x1 + width) - 1;

    GX_SET_REG(gx->suScis1, y2, GX_BP_SCISSORBR_BOT_ST,
               GX_BP_SCISSORBR_BOT_END);
    GX_SET_REG(gx->suScis1, x2, GX_BP_SCISSORBR_RIGHT_ST,
               GX_BP_SCISSORBR_RIGHT_END);

    GX_BP_LOAD_REG(gx->suScis0);
    GX_BP_LOAD_REG(gx->suScis1);
    gx->bpSentNot = 0;
}
