#include "src/matching/CARDTypes.h"

s32 fn_80245274(s32 channel, CARDCallback tx_callback,
                CARDCallback exi_callback);
s32 fn_80263884(s32 channel, void *buffer, s32 length, s32 mode);
s32 EXIDma(s32 channel, void *buffer, s32 length, s32 mode,
           void (*callback)(s32, void *));
s32 EXIDeselect(s32 channel);
s32 EXIUnlock(s32 channel);
void fn_80244B0C(s32 channel, void *context);

s32 fn_8024555C(s32 channel, CARDCallback callback)
{
    CARDControl *card;
    s32 result;

    card = &lbl_80318360[channel];
    card->command[0] = 0xF2;
    card->command[1] = (card->address >> 17) & 0x7F;
    card->command[2] = (card->address >> 9) & 0xFF;
    card->command[3] = (card->address >> 7) & 3;
    card->command[4] = card->address & 0x7F;
    card->command_length = 5;
    card->mode = 1;
    card->retry = 3;

    result = fn_80245274(channel, 0, callback);
    if (result == -1) {
        result = 0;
    } else if (result >= 0) {
        if (!fn_80263884(channel, card->command, card->command_length, 1)
            || !EXIDma(channel, card->buffer, 0x80, card->mode,
                       fn_80244B0C)) {
            card->exi_callback = 0;
            EXIDeselect(channel);
            EXIUnlock(channel);
            result = -3;
        } else {
            result = 0;
        }
    }
    return result;
}
