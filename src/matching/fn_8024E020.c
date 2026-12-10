typedef unsigned char u8;
typedef unsigned int u32;

extern volatile u8 lbl_80347BC8;
extern int lbl_80347BCC;

extern u32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(u32 enabled);
extern void fn_8024DE18(void);
extern void fn_80238268(void* queue);

void fn_8024E020(void) {
    u32 enabled = OSDisableInterrupts();
    volatile u8* fifo8 = (volatile u8*)0xCC008000;
    volatile u32* fifo32 = (volatile u32*)0xCC008000;

    *fifo8 = 0x61;
    *fifo32 = 0x45000002;
    fn_8024DE18();
    lbl_80347BC8 = 0;
    OSRestoreInterrupts(enabled);

    enabled = OSDisableInterrupts();
    while (lbl_80347BC8 == 0) {
        fn_80238268(&lbl_80347BCC);
    }
    OSRestoreInterrupts(enabled);
}
