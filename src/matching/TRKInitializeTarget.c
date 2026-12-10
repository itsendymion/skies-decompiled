typedef unsigned char u8;
typedef unsigned int u32;

extern u8 gTRKState[];
extern u32 lbl_8031AFD0[];
extern u32 fn_80257BEC(void);

int TRKInitializeTarget(void) {
    *(u32 *)(gTRKState + 0x98) = 1;
    *(u32 *)(gTRKState + 0x8C) = fn_80257BEC();
    lbl_8031AFD0[0] = 0xE0000000;
    return 0;
}
