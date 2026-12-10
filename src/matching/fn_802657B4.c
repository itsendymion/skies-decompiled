typedef signed int s32;
typedef unsigned int u32;
typedef int BOOL;
typedef void (*OSInterruptHandler)(s32 interrupt, void *context);

typedef struct SIPollState802657B4 {
    OSInterruptHandler handlers[4];
    u32 response_valid[4];
    u32 response_data[4][2];
    u32 poll_threshold[4];
    u32 command_fix_device[4];
} SIPollState802657B4;

extern SIPollState802657B4 lbl_8031D8A8;
extern BOOL OSDisableInterrupts(void);
extern void OSRestoreInterrupts(BOOL enabled);
extern BOOL fn_8026571C(BOOL enable);

BOOL fn_802657B4(OSInterruptHandler handler)
{
    s32 i;
    BOOL enabled = OSDisableInterrupts();

    for (i = 0; i < 4; i++) {
        if (lbl_8031D8A8.handlers[i] == handler) {
            OSRestoreInterrupts(enabled);
            return 1;
        }
    }
    for (i = 0; i < 4; i++) {
        if (lbl_8031D8A8.handlers[i] == 0) {
            lbl_8031D8A8.handlers[i] = handler;
            fn_8026571C(1);
            OSRestoreInterrupts(enabled);
            return 1;
        }
    }
    OSRestoreInterrupts(enabled);
    return 0;
}
