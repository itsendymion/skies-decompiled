#include "src/matching/CARDTypes.h"

s32 fn_80245428(s32 channel, CARDCallback callback);
s32 fn_8024555C(s32 channel, CARDCallback callback);
s32 fn_802458FC(CARDControl *card, s32 result);

static void fn_80246E28(s32 channel, s32 result)
{
    CARDControl *card;
    CARDCallback callback;

    card = &lbl_80318360[channel];
    if (result < 0) {
        goto error;
    }

    card->transferred += 0x200;
    card->address += 0x200;
    card->buffer = (u8 *)card->buffer + 0x200;
    if (--card->repeat <= 0) {
        goto error;
    }

    result = fn_80245428(channel, fn_80246E28);
    if (result < 0) {
        goto error;
    }
    return;

error:
    if (card->api_callback == 0) {
        fn_802458FC(card, result);
    }
    callback = card->data_callback;
    if (callback) {
        card->data_callback = 0;
        callback(channel, result);
    }
}

s32 fn_80246F04(s32 channel, u32 address, s32 length, void *destination,
                CARDCallback callback)
{
    CARDControl *card;

    card = &lbl_80318360[channel];
    if (!card->attached) {
        return -3;
    }

    card->data_callback = callback;
    card->repeat = length / 0x200U;
    card->address = address;
    card->buffer = destination;

    return fn_80245428(channel, fn_80246E28);
}

static void fn_80246F68(s32 channel, s32 result)
{
    CARDControl *card;
    CARDCallback callback;

    card = &lbl_80318360[channel];
    if (result < 0) {
        goto error;
    }

    card->transferred += 0x80;
    card->address += 0x80;
    card->buffer = (u8 *)card->buffer + 0x80;
    if (--card->repeat <= 0) {
        goto error;
    }

    result = fn_8024555C(channel, fn_80246F68);
    if (result < 0) {
        goto error;
    }
    return;

error:
    if (card->api_callback == 0) {
        fn_802458FC(card, result);
    }
    callback = card->data_callback;
    if (callback) {
        card->data_callback = 0;
        callback(channel, result);
    }
}

s32 fn_80247044(s32 channel, u32 address, s32 length, void *source,
                CARDCallback callback)
{
    CARDControl *card;

    card = &lbl_80318360[channel];
    if (!card->attached) {
        return -3;
    }

    card->data_callback = callback;
    card->repeat = length / 0x80U;
    card->address = address;
    card->buffer = source;

    return fn_8024555C(channel, fn_80246F68);
}
