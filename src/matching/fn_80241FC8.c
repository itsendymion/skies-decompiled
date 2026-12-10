typedef unsigned short u16;
typedef unsigned long u32;

extern u32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(u32 level);

u32 fn_80241FC8(void) {
    u32 level = OSDisableInterrupts();
    u32 status = *(volatile u16*)0xCC00500A & 0x00000200;
    OSRestoreInterrupts(level);
    return status;
}
