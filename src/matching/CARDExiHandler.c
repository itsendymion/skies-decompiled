#include "src/matching/CARDTypes.h"

void fn_802327A8(OSAlarm *alarm);
int EXILock(s32 channel, u32 device, CARDCallback callback);
void EXIUnlock(s32 channel);
s32 fn_80244CF8(s32 channel, u8 *status);
s32 fn_80244DE8(s32 channel);
s32 fn_80244F38(s32 channel);

void fn_802449F4(s32 channel, void *context)
{
    CARDControl *card;
    CARDCallback callback;
    u8 status;
    s32 result;

    card = &lbl_80318360[channel];

    fn_802327A8(&card->alarm);

    if (!card->attached) {
        return;
    }

    if (!EXILock(channel, 0, 0)) {
        result = -128;
        goto fatal;
    }

    if ((result = fn_80244CF8(channel, &status)) < 0 ||
        (result = fn_80244DE8(channel)) < 0) {
        goto error;
    }

    if ((result = (status & 0x18) ? -5 : 0) == -5 &&
        --card->retry > 0) {
        result = fn_80244F38(channel);
        if (result >= 0) {
            return;
        }
        goto fatal;
    }

error:
    EXIUnlock(channel);

fatal:
    callback = card->exi_callback;
    if (callback) {
        card->exi_callback = 0;
        callback(channel, result);
    }
}
