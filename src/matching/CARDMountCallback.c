#include "src/matching/CARDTypes.h"

typedef void (*EXICallback)(s32 channel, void *context);

s32 fn_80248884(s32 channel);
s32 fn_80248020(CARDControl *card);
s32 EXILock(s32 channel, u32 device, EXICallback callback);
void fn_80244BB4(s32 channel, void *context);
void fn_80248F6C(s32 channel, s32 result);
s32 fn_802458FC(CARDControl *card, s32 result);

void fn_80248C94(s32 channel, s32 result)
{
    CARDControl *card;
    CARDCallback callback;

    card = &lbl_80318360[channel];

    switch (result) {
    case 0:
        if (++card->mount_step < 7) {
            result = fn_80248884(channel);
            if (result >= 0) {
                return;
            }
        } else {
            result = fn_80248020(card);
        }
        break;
    case 1:
        card->unlock_callback = fn_80248C94;
        if (!EXILock(channel, 0, fn_80244BB4)) {
            return;
        }
        card->unlock_callback = 0;

        result = fn_80248884(channel);
        if (result >= 0) {
            return;
        }
        break;
    case -5:
    case -3:
        fn_80248F6C(channel, result);
        break;
    }

    callback = card->api_callback;
    card->api_callback = 0;
    fn_802458FC(card, result);
    callback(channel, result);
}
