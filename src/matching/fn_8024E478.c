typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct GXData {
    u32 field_000;
    char pad_004[0x4F0];
    u32 dirty_flags;
} GXData;

extern GXData* gx;

extern void fn_80250978(void);
extern void fn_80250FBC(void);
extern void fn_8024E764(void);
extern void fn_8024D0E4(void);
extern void fn_8024D964(void);
extern void fn_8024D138(void);
extern void fn_8024E568(void);

void fn_8024E478(u8 arg0, u8 arg1, u16 count) {
    volatile u8* fifo8;
    volatile u16* fifo16;

    if (gx->dirty_flags != 0) {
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

    if (gx->field_000 == 0) {
        fn_8024E568();
    }

    fifo8 = (volatile u8*)0xCC008000;
    fifo16 = (volatile u16*)0xCC008000;
    *fifo8 = arg1 | arg0;
    *fifo16 = count;
}
