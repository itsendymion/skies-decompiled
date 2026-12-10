typedef unsigned int u32;

typedef void (*DBCallback)(signed int status);

extern volatile u32 __EXIRegs[] : 0xCC006800;
extern DBCallback lbl_80347C20;
extern unsigned char *lbl_80347C30;
extern unsigned char lbl_80347C34;

extern u32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(u32 enabled);
extern void __OSMaskInterrupts(u32 mask);

void DBInitComm(void *inputPendingPtr, DBCallback callback) {
    u32 enabled;

    enabled = OSDisableInterrupts();
    lbl_80347C30 = &lbl_80347C34;
    *(unsigned char **)inputPendingPtr = lbl_80347C30;
    lbl_80347C20 = callback;
    __OSMaskInterrupts(0x18000);
    __EXIRegs[10] = 0;
    OSRestoreInterrupts(enabled);
}
