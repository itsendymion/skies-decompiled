typedef unsigned int u32;

extern u32 CurrTvMode_80347AA4;
extern u32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(u32 enabled);

u32 VIGetTvFormat(void) {
    u32 enabled = OSDisableInterrupts();
    u32 format;

    switch (CurrTvMode_80347AA4) {
    case 0:
    case 3:
    case 6:
        format = 0;
        break;
    case 1:
    case 4:
        format = 1;
        break;
    case 2:
    case 5:
        format = CurrTvMode_80347AA4;
        break;
    }

    OSRestoreInterrupts(enabled);
    return format;
}
