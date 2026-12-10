#include "src/matching/CARDTypes.h"

s32 EXILock(s32 channel, s32 device, void (*callback)(s32, void *));
void fn_80244BB4(s32 channel, void *context);
s32 fn_80244F38(s32 channel);

void fn_80245164(s32 channel, s32 result)
{
    CARDCallback callback;
    CARDControl *card;

    card = &lbl_80318360[channel];
    if (result >= 0) {
        card->unlock_callback = fn_80245164;
        if (!EXILock(channel, 0, fn_80244BB4)) {
            result = 0;
        } else {
            card->unlock_callback = 0;
            result = fn_80244F38(channel);
        }
    }

    if (result < 0) {
        switch (card->command[0]) {
        case 0x52:
            callback = card->transfer_callback;
            if (callback) {
                card->transfer_callback = 0;
                callback(channel, result);
            }
            break;
        case 0xF2:
        case 0xF4:
        case 0xF1:
            callback = card->exi_callback;
            if (callback) {
                card->exi_callback = 0;
                callback(channel, result);
            }
            break;
        }
    }
}
