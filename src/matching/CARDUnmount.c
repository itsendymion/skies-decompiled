#include "src/matching/CARDTypes.h"

s32 fn_80245844(s32 channel, CARDControl **card_out);
typedef void (*EXICallback)(s32 channel, void *context);

u32 OSDisableInterrupts(void);
void OSRestoreInterrupts(u32 enabled);
EXICallback fn_80263C90(s32 channel, EXICallback callback);
s32 fn_802640C0(s32 channel);
void fn_802327A8(OSAlarm *alarm);

static inline void DoUnmount(s32 channel, s32 result)
{
    CARDControl *card;
    u32 enabled;

    card = &lbl_80318360[channel];
    enabled = OSDisableInterrupts();
    if (card->attached) {
        fn_80263C90(channel, 0);
        fn_802640C0(channel);
        fn_802327A8(&card->alarm);
        card->attached = 0;
        card->result = result;
        card->mount_step = 0;
    }
    OSRestoreInterrupts(enabled);
}

s32 fn_80249008(s32 channel)
{
    CARDControl *card;
    s32 result;

    result = fn_80245844(channel, &card);
    if (result < 0) {
        return result;
    }
    DoUnmount(channel, -3);
    return 0;
}
