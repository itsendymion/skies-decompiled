typedef unsigned int u32;
typedef void (*OSInterruptHandler)(void);

extern void __OSSetInterruptHandler(u32 interrupt, OSInterruptHandler handler);
extern void __OSUnmaskInterrupts(u32 mask);
extern u32 fn_8023776C(void);
extern void fn_8024C3E0(void);

extern u32 lbl_80347BA0;
extern u32 lbl_80347BA4;
extern u32 lbl_80347BA8;
extern u32 lbl_80347BB0;

void __GXFifoInit(void) {
    __OSSetInterruptHandler(0x11, fn_8024C3E0);
    __OSUnmaskInterrupts(0x4000);
    lbl_80347BA8 = fn_8023776C();
    lbl_80347BB0 = 0;
    lbl_80347BA0 = 0;
    lbl_80347BA4 = 0;
}
