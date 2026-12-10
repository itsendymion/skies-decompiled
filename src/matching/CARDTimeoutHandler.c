#include "src/matching/CARDTypes.h"

void *fn_80263C90(s32 channel, void *callback);

void fn_80244E94(OSAlarm *alarm, void *context)
{
    s32 channel;
    CARDControl *card;
    CARDCallback callback;

    for (channel = 0; channel < 2; channel++) {
        card = &lbl_80318360[channel];
        if (alarm == &card->alarm) {
            break;
        }
    }

    if (!card->attached) {
        return;
    }

    fn_80263C90(channel, 0);
    callback = card->exi_callback;
    if (callback) {
        card->exi_callback = 0;
        callback(channel, -5);
    }
}
