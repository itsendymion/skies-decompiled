typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned short u16;

typedef struct GXData {
    u8 pad00[0xC];
    u32 cpStatus;
} GXData;

extern GXData * const gx;
extern volatile u16 *__cpReg;

void fn_8024C980(u8 *arg0, u8 *arg1, u8 *arg2, u8 *arg3, u8 *arg4) {
    gx->cpStatus = __cpReg[0];
    *arg0 = gx->cpStatus & 1;
    *arg1 = (gx->cpStatus >> 1) & 1;
    *arg2 = (gx->cpStatus >> 2) & 1;
    *arg3 = (gx->cpStatus >> 3) & 1;
    *arg4 = (gx->cpStatus >> 4) & 1;
}
