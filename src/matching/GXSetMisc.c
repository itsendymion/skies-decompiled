typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct GXData {
    u16 unk;
    u16 bpSent;
    u16 vNum;
    u8 _padding6[0x4EB];
    u8 dlSaveContext;
    u8 _padding4F2[2];
    u32 dirtyState;
} GXData;

extern GXData* gx;

void GXSetMisc(u32 token, u32 value)
{
    switch (token) {
    case 0:
        break;
    case 1: {
        GXData* local = gx;
        local->vNum = value;
        local->unk = !local->vNum;
        local->bpSent = 1;
        if (local->vNum != 0) {
            local->dirtyState |= 8;
        }
        break;
    }
    case 2:
        gx->dlSaveContext = (value > 0);
        break;
    }
}
