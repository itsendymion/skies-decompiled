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

typedef union PPCWGPipe {
    u8 u8;
    u32 u32;
} PPCWGPipe;

extern GXData *const gx;
volatile PPCWGPipe GXWGFifo : 0xCC008000;

void GXSetTevAlphaOp(int stage, int op, int bias, int scale, u8 clamp, int outReg) {
    u32 tevReg;

    tevReg = gx->teva[stage];
    tevReg = __rlwimi(tevReg, op & 1, 18, 13, 13);
    if (op <= 1) {
        tevReg = __rlwimi(tevReg, scale, 20, 10, 11);
        tevReg = __rlwimi(tevReg, bias, 16, 14, 15);
    } else {
        tevReg = __rlwimi(tevReg, (op >> 1) & 3, 20, 10, 11);
        tevReg = __rlwimi(tevReg, 3, 16, 14, 15);
    }
    GXWGFifo.u8 = 0x61;
    tevReg = __rlwimi(tevReg, clamp & 0xFF, 19, 12, 12);
    tevReg = __rlwimi(tevReg, outReg, 22, 8, 9);
    GXWGFifo.u32 = tevReg;
    gx->teva[stage] = tevReg;
    gx->bpSentNot = 0;
}
