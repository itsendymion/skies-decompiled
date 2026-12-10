#include "src/matching/CARDTypes.h"

s32 fn_80245678(s32 channel, u32 address, CARDCallback callback);
s32 fn_80247044(s32 channel, u32 address, s32 length,
                void *source, CARDCallback callback);
void *memcpy(void *destination, const void *source, u32 length);
s32 fn_802458FC(CARDControl *card, s32 result);

void fn_802490B4(s32 channel, s32 result)
{
    CARDControl *card;
    CARDCallback callback;

    card = &lbl_80318360[channel];
    if (result < 0) {
        goto error;
    }

    ++card->format_step;
    if (card->format_step < 5) {
        result = fn_80245678(channel,
                            card->sector_size * card->format_step,
                            fn_802490B4);
        if (result >= 0) {
            return;
        }
    } else if (card->format_step < 10) {
        s32 step = card->format_step - 5;
        result = fn_80247044(
            channel, card->sector_size * step, 0x2000,
            (u8 *)card->work_area + 0x2000 * step, fn_802490B4);
        if (result >= 0) {
            return;
        }
    } else {
        card->current_directory =
            (u8 *)card->work_area + 1 * 0x2000;
        memcpy(card->current_directory,
               (u8 *)card->work_area + 2 * 0x2000, 0x2000);
        card->current_fat =
            (u16 *)((u8 *)card->work_area + 3 * 0x2000);
        memcpy(card->current_fat,
               (u8 *)card->work_area + 4 * 0x2000, 0x2000);
    }

error:
    callback = card->api_callback;
    card->api_callback = 0;
    fn_802458FC(card, result);
    callback(channel, result);
}
