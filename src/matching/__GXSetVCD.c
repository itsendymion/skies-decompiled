typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef signed long long s64;
typedef float f32;
typedef double f64;

typedef union PPCWGPipe {
    u8 u8;
    u16 u16;
    u32 u32;
    u64 u64;
    s8 s8;
    s16 s16;
    s32 s32;
    s64 s64;
    f32 f32;
    f64 f64;
} PPCWGPipe;

typedef struct GXData {
    u16 vertexCount;
    u16 bpSent;
    u32 vertexLimit;
    u32 cpEnable;
    u32 cpStatus;
    u32 cpClear;
    u32 vcdLo;
    u32 vcdHi;
} GXData;

volatile PPCWGPipe GXWGFifo : 0xCC008000;
extern GXData *gx;
extern void fn_8024CC3C(void);

void fn_8024D0E4(void) {
    GXWGFifo.u8 = 8;
    GXWGFifo.u8 = 0x50;
    GXWGFifo.u32 = gx->vcdLo;
    GXWGFifo.u8 = 8;
    GXWGFifo.u8 = 0x60;
    GXWGFifo.u32 = gx->vcdHi;
    fn_8024CC3C();
}
