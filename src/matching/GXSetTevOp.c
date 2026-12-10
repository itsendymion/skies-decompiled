typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct GXData {
    u8 pad0[2];
    u16 bpSentNot;
    u8 pad4[0x12c];
    u32 tevc[16];
    u32 teva[16];
} GXData;

typedef struct TevColorOpConfig {
    u32 rid : 8;
    u32 dest : 2;
    u32 shift : 2;
    u32 clamp : 1;
    u32 sub : 1;
    u32 bias : 2;
    u32 sela : 4;
    u32 selb : 4;
    u32 selc : 4;
    u32 seld : 4;
} TevColorOpConfig;

typedef struct TevAlphaOpConfig {
    u32 rid : 8;
    u32 dest : 2;
    u32 shift : 2;
    u32 clamp : 1;
    u32 sub : 1;
    u32 bias : 2;
    u32 sela : 3;
    u32 selb : 3;
    u32 selc : 3;
    u32 seld : 3;
    u32 swap : 2;
    u32 mode : 2;
} TevAlphaOpConfig;

typedef struct TevOpTables {
    TevColorOpConfig colorStage0[5];
    TevColorOpConfig colorLaterStages[5];
    TevAlphaOpConfig alphaStage0[5];
    TevAlphaOpConfig alphaLaterStages[5];
} TevOpTables;

typedef union PPCWGPipe {
    u8 u8;
    u32 u32;
} PPCWGPipe;

static TevOpTables tevOpTables = {
    {
        {192, 0, 0, 1, 0, 0, 15, 8, 10, 15},
        {192, 0, 0, 1, 0, 0, 10, 8, 9, 15},
        {192, 0, 0, 1, 0, 0, 10, 12, 8, 15},
        {192, 0, 0, 1, 0, 0, 15, 15, 15, 8},
        {192, 0, 0, 1, 0, 0, 15, 15, 15, 10},
    },
    {
        {192, 0, 0, 1, 0, 0, 15, 8, 0, 15},
        {192, 0, 0, 1, 0, 0, 0, 8, 9, 15},
        {192, 0, 0, 1, 0, 0, 0, 12, 8, 15},
        {192, 0, 0, 1, 0, 0, 15, 15, 15, 8},
        {192, 0, 0, 1, 0, 0, 15, 15, 15, 0},
    },
    {
        {193, 0, 0, 1, 0, 0, 7, 4, 5, 7, 0, 0},
        {193, 0, 0, 1, 0, 0, 7, 7, 7, 5, 0, 0},
        {193, 0, 0, 1, 0, 0, 7, 4, 5, 7, 0, 0},
        {193, 0, 0, 1, 0, 0, 7, 7, 7, 4, 0, 0},
        {193, 0, 0, 1, 0, 0, 7, 7, 7, 5, 0, 0},
    },
    {
        {193, 0, 0, 1, 0, 0, 7, 4, 0, 7, 0, 0},
        {193, 0, 0, 1, 0, 0, 7, 7, 7, 0, 0, 0},
        {193, 0, 0, 1, 0, 0, 7, 4, 0, 7, 0, 0},
        {193, 0, 0, 1, 0, 0, 7, 7, 7, 4, 0, 0},
        {193, 0, 0, 1, 0, 0, 7, 7, 7, 0, 0, 0},
    },
};

extern GXData *const gx;
volatile PPCWGPipe GXWGFifo : 0xCC008000;

void GXSetTevOp(int stage, int mode) {
    u32 *colorConfig;
    u32 *alphaConfig;
    u32 tevReg;

    if (stage == 0) {
        colorConfig = (u32 *)tevOpTables.colorStage0 + mode;
        alphaConfig = (u32 *)tevOpTables.alphaStage0 + mode;
    } else {
        colorConfig = (u32 *)tevOpTables.colorLaterStages + mode;
        alphaConfig = (u32 *)tevOpTables.alphaLaterStages + mode;
    }

    tevReg = gx->tevc[stage];
    tevReg = (*colorConfig & ~0xFF000000U) | (tevReg & 0xFF000000U);
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = tevReg;
    gx->tevc[stage] = tevReg;

    tevReg = gx->teva[stage];
    tevReg = (*alphaConfig & ~0xFF00000FU) | (tevReg & 0xFF00000FU);
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = tevReg;
    gx->teva[stage] = tevReg;

    gx->bpSentNot = 0;
}
