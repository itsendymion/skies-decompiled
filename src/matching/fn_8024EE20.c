typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct GXData {
    u16 vertexCount;
    u16 bpSent;
    u16 vertexNum;
    u16 vertexLimit;
    u32 cpEnable;
    u32 cpStatus;
    u32 cpClear;
    u32 vertexDescriptorLow;
    u32 vertexDescriptorHigh;
    u32 vertexAttributeA[8];
    u32 vertexAttributeB[8];
    u32 vertexAttributeC[8];
    u32 linePointSize;
    u32 matrixIndexA;
    u32 matrixIndexB;
    u32 indexBase[4];
    u32 indexStride[4];
    u32 ambientColor[2];
    u32 materialColor[2];
    u32 textureSize0[8];
    u32 textureSize1[8];
    u32 scissorTopLeft;
    u32 scissorBottomRight;
    u32 textureReference[8];
    u32 indirectReference;
    u32 bpMask;
    u32 indirectTextureScale0;
    u32 indirectTextureScale1;
    u32 tevColor[16];
    u32 tevAlpha[16];
    u32 tevKonstSelect[8];
    u32 colorMode0;
    u32 colorMode1;
    u32 depthMode;
    u32 pixelEngineControl;
    u32 copyDisplaySource;
    u32 copyDisplaySize;
    u32 copyDisplayStride;
    u32 copyDisplayControl;
} GXData;

typedef union PPCWGPipe {
    u8 u8;
    u32 u32;
} PPCWGPipe;

extern GXData * const gx;
extern const f32 lbl_8034C840;
volatile PPCWGPipe GXWGFifo : 0xCC008000;

static inline u32 GetNumXfbLines(u32 height, u32 scale)
{
    u32 numLines;
    u32 actualHeight;
    u32 newScale;

    numLines = (height - 1) * 0x100;
    actualHeight = numLines / scale + 1;
    newScale = scale;

    if (newScale > 0x80 && newScale < 0x100) {
        while (newScale % 2 == 0) {
            newScale /= 2;
        }
        if (height % newScale == 0) {
            actualHeight++;
        }
    }
    if (actualHeight > 0x400) {
        actualHeight = 0x400;
    }
    return actualHeight;
}

u32 fn_8024EE20(f32 verticalScale)
{
    u32 scale;
    u8 scaled;
    u32 height;
    u32 registerValue;

    scale = (u32)(lbl_8034C840 / verticalScale) & 0x1FF;
    scaled = scale != 0x100;

    registerValue = scale | 0x4E000000;
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = registerValue;
    gx->bpSent = 0;

    gx->copyDisplayControl =
        (gx->copyDisplayControl & ~(1 << 10)) | (scaled << 10);
    height = ((gx->copyDisplaySize >> 10) & 0x3FF) + 1;

    return GetNumXfbLines(height, scale);
}
