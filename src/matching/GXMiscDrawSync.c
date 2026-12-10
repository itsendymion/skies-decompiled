typedef signed long long s64;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef int BOOL;
typedef u8 GXBool;
typedef u32 GXAttrType;
typedef u32 GXPerf0;
typedef u32 GXPerf1;

typedef struct GXTexRegion {
    u32 value[4];
} GXTexRegion;

typedef struct GXTlutRegion {
    u32 value[4];
} GXTlutRegion;

typedef struct GXData {
    u16 vertexCount;
    u16 bpSent;
    u16 vNum;
    u16 vLim;
    u32 cpEnable;
    u32 cpStatus;
    u32 cpClear;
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
    u32 tevColor[16];
    u32 tevAlpha[16];
    u32 tevKsel[8];
    u32 colorMode0;
    u32 colorMode1;
    u32 zMode;
    u32 peControl;
    u32 copyDisplaySource;
    u32 copyDisplaySize;
    u32 copyDisplayStride;
    u32 copyDisplayControl;
    u32 copyTextureSource;
    u32 copyTextureSize;
    u32 copyTextureStride;
    u32 copyTextureControl;
    GXBool copyTextureZ;
    u32 genMode;
    GXTexRegion textureRegions[8];
    GXTexRegion colorIndexedTextureRegions[4];
    u32 nextTextureRegion;
    u32 nextColorIndexedTextureRegion;
    GXTlutRegion tlutRegions[20];
    GXTexRegion *(*textureRegionCallback)(void *, u32);
    GXTlutRegion *(*tlutRegionCallback)(u32);
    GXAttrType normalType;
    GXBool hasNormals;
    GXBool hasBinormals;
    u32 projectionType;
    f32 projectionMatrix[6];
    f32 viewportLeft;
    f32 viewportTop;
    f32 viewportWidth;
    f32 viewportHeight;
    f32 viewportNear;
    f32 viewportFar;
    u8 fieldRange;
    f32 fieldSideX;
    u32 textureImage0[8];
    u32 textureMode0[8];
    u32 textureMapIds[16];
    u32 texCoordScaleManualEnable;
    u32 tevTexCoordEnable;
    GXPerf0 perf0;
    GXPerf1 perf1;
    u32 perfSelect;
    GXBool inDisplayList;
    GXBool saveDisplayListContext;
    u8 dirtyVAT;
    u32 dirtyState;
} GXData;

typedef union PPCWGPipe {
    u8 u8;
    u16 u16;
    u32 u32;
    f32 f32;
} PPCWGPipe;

typedef struct GXProcessorInterface {
    u32 words[7];
} GXProcessorInterface;

volatile PPCWGPipe GXWGFifo : 0xCC008000;
volatile GXProcessorInterface gxProcessorInterface : 0xCC003000;

extern GXData *gx;
extern void fn_8024E3D8(void);
extern void fn_80231A18(void);
extern u32 fn_80231A8C(void);
extern void PPCMtwpar(u32 value);
extern s64 OSGetTime(void);
extern void fn_8024CB24(void);
extern BOOL OSDisableInterrupts(void);
extern void OSRestoreInterrupts(BOOL enabled);

void fn_8024DE18(void)
{
    if (gx->dirtyState != 0) {
        fn_8024E3D8();
    }

    GXWGFifo.u32 = 0;
    GXWGFifo.u32 = 0;
    GXWGFifo.u32 = 0;
    GXWGFifo.u32 = 0;
    GXWGFifo.u32 = 0;
    GXWGFifo.u32 = 0;
    GXWGFifo.u32 = 0;
    GXWGFifo.u32 = 0;
    fn_80231A18();
}

void fn_8024DE74(void)
{
    while (fn_80231A8C() & 1) {
    }
    PPCMtwpar(0x0C008000);
}

static inline void GXAbortWait(u32 clocks)
{
    s64 start = OSGetTime();

    while (OSGetTime() - start <= clocks / 4) {
    }
}

void fn_8024DEA8(void)
{
    gxProcessorInterface.words[6] = 1;
    GXAbortWait(0xC8);
    gxProcessorInterface.words[6] = 0;
    GXAbortWait(0x14);
    fn_8024CB24();
}

void fn_8024DF5C(u16 token)
{
    BOOL enabled;
    u32 reg;

    enabled = OSDisableInterrupts();
    reg = token | 0x48000000;
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = reg;
    reg = (reg & ~0xFFFF) | token;
    reg = (reg & 0x00FFFFFF) | 0x47000000;
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = reg;
    fn_8024DE18();
    OSRestoreInterrupts(enabled);
    gx->bpSent = 0;
}
