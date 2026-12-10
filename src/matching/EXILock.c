typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef int BOOL;

typedef void (*EXICallback)(s32 chan, void *context);
typedef struct EXIControl {
    EXICallback exiCallback;
    EXICallback tcCallback;
    EXICallback extCallback;
    volatile u32 state;
    s32 immLen;
    u8 *immBuf;
    u32 dev;
    u32 id;
    s32 idTime;
    s32 items;
    struct {
        u32 dev;
        EXICallback callback;
    } queue[3];
} EXIControl;

extern EXIControl Ecb_8031D648[3];
extern BOOL OSDisableInterrupts(void);
extern void OSRestoreInterrupts(BOOL enabled);
extern void fn_80263534(s32 chan, EXIControl *exi);

#pragma scheduling off
BOOL EXILock(s32 chan, u32 dev, EXICallback unlocked_callback)
{
    EXIControl *exi = &Ecb_8031D648[chan];
    BOOL enabled;
    s32 i;

    enabled = OSDisableInterrupts();
    if (exi->state & 0x10) {
        if (unlocked_callback) {
            for (i = 0; i < exi->items; i++) {
                if (exi->queue[i].dev == dev) {
                    OSRestoreInterrupts(enabled);
                    return 0;
                }
            }
            exi->queue[exi->items].callback = unlocked_callback;
            exi->queue[exi->items].dev = dev;
            exi->items++;
        }
        OSRestoreInterrupts(enabled);
        return 0;
    }

    exi->state |= 0x10;
    exi->dev = dev;
    fn_80263534(chan, exi);
    OSRestoreInterrupts(enabled);
    return 1;
}
#pragma scheduling reset
