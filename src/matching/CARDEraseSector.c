#include "src/matching/CARDTypes.h"

s32 fn_80245274(s32 channel, CARDCallback tx_callback,
                CARDCallback exi_callback);
s32 fn_80263884(s32 channel, void *buffer, s32 length, s32 mode);
s32 EXIDeselect(s32 channel);
s32 EXIUnlock(s32 channel);

s32 fn_80245678(s32 channel, u32 address, CARDCallback callback)
{
    CARDControl *card;
    s32 result;

    card = &lbl_80318360[channel];
    card->command[0] = 0xF1;
    card->command[1] = (address >> 17) & 0x7F;
    card->command[2] = (address >> 9) & 0xFF;
    card->command_length = 3;
    card->mode = -1;
    card->retry = 3;

    result = fn_80245274(channel, 0, callback);
    if (result == -1) {
        result = 0;
    } else if (result >= 0) {
        if (!fn_80263884(channel, card->command, card->command_length, 1)) {
            card->exi_callback = 0;
            result = -3;
        } else {
            result = 0;
        }

        EXIDeselect(channel);
        EXIUnlock(channel);
    }
    return result;
}
