typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef enum GXCompCnt {
    GX_NRM_XYZ = 0,
    GX_NRM_NBT = 1
} GXCompCnt;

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
} GXData;

#define GET_REG_FIELD(reg, size, shift) \
    ((int)((reg) >> (shift)) & ((1 << (size)) - 1))

static u8 colorComponentBytes[] = { 0, 4, 1, 2 };
static u8 textureComponentBytes[] = { 0, 8, 1, 2 };
static u8 positionNormalBytes[] = { 0, 12, 1, 2 };

extern GXData *gx;

void fn_8024D138(void) {
    GXCompCnt nc = GX_NRM_XYZ;
    unsigned long vlm;
    unsigned long b;
    unsigned long vl;
    unsigned long vh;
    unsigned long va;

    if (gx->vNum != 0) {
        vl = gx->vcdLo;
        vh = gx->vcdHi;
        va = gx->vatA[0];
        nc = GET_REG_FIELD(va, 1, 9);

        vlm = GET_REG_FIELD(vl, 1, 0);
        vlm += (u8)GET_REG_FIELD(vl, 1, 1);
        vlm += (u8)GET_REG_FIELD(vl, 1, 2);
        vlm += (u8)GET_REG_FIELD(vl, 1, 3);
        vlm += (u8)GET_REG_FIELD(vl, 1, 4);
        vlm += (u8)GET_REG_FIELD(vl, 1, 5);
        vlm += (u8)GET_REG_FIELD(vl, 1, 6);
        vlm += (u8)GET_REG_FIELD(vl, 1, 7);
        vlm += (u8)GET_REG_FIELD(vl, 1, 8);
        vlm += positionNormalBytes[(u8)GET_REG_FIELD(vl, 2, 9)];

        if (nc == GX_NRM_NBT) {
            b = 3;
        } else {
            b = 1;
        }

        vlm += positionNormalBytes[(u8)GET_REG_FIELD(vl, 2, 11)] * b;
        vlm += colorComponentBytes[(u8)GET_REG_FIELD(vl, 2, 13)];
        vlm += colorComponentBytes[(u8)GET_REG_FIELD(vl, 2, 15)];
        vlm += textureComponentBytes[(u8)GET_REG_FIELD(vh, 2, 0)];
        vlm += textureComponentBytes[(u8)GET_REG_FIELD(vh, 2, 2)];
        vlm += textureComponentBytes[(u8)GET_REG_FIELD(vh, 2, 4)];
        vlm += textureComponentBytes[(u8)GET_REG_FIELD(vh, 2, 6)];
        vlm += textureComponentBytes[(u8)GET_REG_FIELD(vh, 2, 8)];
        vlm += textureComponentBytes[(u8)GET_REG_FIELD(vh, 2, 10)];
        vlm += textureComponentBytes[(u8)GET_REG_FIELD(vh, 2, 12)];
        vlm += textureComponentBytes[(u8)GET_REG_FIELD(vh, 2, 14)];
        gx->vLim = vlm;
    }
}
