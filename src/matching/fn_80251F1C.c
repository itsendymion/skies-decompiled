typedef unsigned char u8;
typedef unsigned int u32;

typedef struct GXData {
    u32 field_000;
    char pad_004[0x4F0];
    u32 dirty_flags;
} GXData;

extern GXData *gx;

extern void fn_8024E3D8(void);
extern void fn_8024E568(void);

void fn_80251F1C(u32 arg0, u32 arg1) {
    if (gx->dirty_flags != 0) {
        fn_8024E3D8();
    }

    if (gx->field_000 == 0) {
        fn_8024E568();
    }

    *(volatile u8 *)0xCC008000 = 0x40;
    *(volatile u32 *)0xCC008000 = arg0;
    *(volatile u32 *)0xCC008000 = arg1;
}
