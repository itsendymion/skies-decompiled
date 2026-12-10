typedef unsigned char u8;
typedef unsigned int u32;

extern u32 lbl_80347C28;
extern u32 lbl_80347C2C;
extern u8 lbl_80347C34;

extern u32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(u32 enabled);
extern void fn_80263114(u32 command, void *buffer, u32 length);

u32 DBRead(void *buffer, u32 length) {
    u32 enabled;
    u32 command;

    enabled = OSDisableInterrupts();

    if ((lbl_80347C28 & 0x10000) != 0) {
        command = 0x1000;
    } else {
        command = 0;
    }

    fn_80263114(command + 0x1E000, buffer, (length + 3) & ~3U);

    lbl_80347C2C = 0;
    lbl_80347C34 = 0;

    OSRestoreInterrupts(enabled);
    return 0;
}
