typedef signed int s32;
typedef unsigned int u32;
typedef int BOOL;
typedef void (*OSInterruptHandler)(s32 interrupt, void *context);

typedef struct SIPollState80265880 {
    OSInterruptHandler handlers[4];
    u32 response_valid[4];
    u32 response_data[4][2];
    u32 poll_threshold[4];
    u32 command_fix_device[4];
} SIPollState80265880;

extern SIPollState80265880 lbl_8031D8A8;
extern BOOL OSDisableInterrupts(void);
extern void OSRestoreInterrupts(BOOL enabled);
extern BOOL fn_8026571C(BOOL enable);

BOOL fn_80265880(OSInterruptHandler handler)
{
    s32 i;
    s32 count;
    BOOL enabled = OSDisableInterrupts();

    for (i = 0; i < 4; i++) {
        if (lbl_8031D8A8.handlers[i] == handler) {
            lbl_8031D8A8.handlers[i] = 0;
            for (count = 0; count < 4; count++) {
                if (lbl_8031D8A8.handlers[count] != 0) {
                    break;
                }
            }
            if (count == 4) {
                fn_8026571C(0);
            }
            OSRestoreInterrupts(enabled);
            return 1;
        }
    }
    OSRestoreInterrupts(enabled);
    return 0;
}
