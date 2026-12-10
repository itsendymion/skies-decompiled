typedef unsigned int u32;

typedef struct GXData {
    char pad_000[0x4F4];
    u32 dirty_flags;
} GXData;

extern GXData *gx;

extern void fn_80250978(void);
extern void fn_80250FBC(void);
extern void fn_8024E764(void);
extern void fn_8024D0E4(void);
extern void fn_8024D964(void);
extern void fn_8024D138(void);

void fn_8024E3D8(void) {
    if (gx->dirty_flags & 1) {
        fn_80250978();
    }
    if (gx->dirty_flags & 2) {
        fn_80250FBC();
    }
    if (gx->dirty_flags & 4) {
        fn_8024E764();
    }
    if (gx->dirty_flags & 8) {
        fn_8024D0E4();
    }
    if (gx->dirty_flags & 0x10) {
        fn_8024D964();
    }
    if (gx->dirty_flags & 0x18) {
        fn_8024D138();
    }
    gx->dirty_flags = 0;
}
