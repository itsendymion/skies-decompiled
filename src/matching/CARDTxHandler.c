#include "src/matching/CARDTypes.h"

int EXIDeselect(s32 channel);
void EXIUnlock(s32 channel);
int fn_80263E80(s32 channel);

void fn_80244B0C(s32 channel, void *context)
{
    CARDControl *card;
    CARDCallback callback;
    s32 error;

    card = &lbl_80318360[channel];
    error = !EXIDeselect(channel);
    EXIUnlock(channel);
    callback = card->transfer_callback;
    if (callback) {
        card->transfer_callback = 0;
        callback(channel, (!error && fn_80263E80(channel)) ? 0 : -3);
    }
}
