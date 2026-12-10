#include "src/matching/CARDTypes.h"

typedef struct CARDFileInfo {
    s32 channel;
    s32 file_number;
    s32 offset;
    s32 length;
    u16 current_block;
} CARDFileInfo;

s32 fn_80245844(s32 channel, CARDControl **card_out);
s32 fn_802458FC(CARDControl *card, s32 result);

s32 fn_80249C90(CARDFileInfo *file_info)
{
    CARDControl *card;
    s32 result;

    result = fn_80245844(file_info->channel, &card);
    if (result < 0) {
        return result;
    }

    file_info->channel = -1;
    return fn_802458FC(card, 0);
}
