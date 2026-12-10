#include "src/matching/CARDTypes.h"

s32 fn_80247418(s32 channel, u16 *fat, CARDCallback callback);

static inline u16 *GetFatBlock(CARDControl *card)
{
    return card->current_fat;
}

s32 fn_80247264(s32 channel, u32 block_count, CARDCallback callback)
{
    CARDControl *card;
    u16 *fat;
    u16 block;
    u16 first_block;
    u16 previous_block;
    u16 count;

    card = &lbl_80318360[channel];
    if (!card->attached) {
        return -3;
    }

    fat = GetFatBlock(card);
    if (fat[3] < block_count) {
        return -9;
    }

    fat[3] -= block_count;
    first_block = 0xFFFF;
    block = fat[4];
    count = 0;
    while (block_count > 0) {
        if (card->block_count - 5 < ++count) {
            return -6;
        }

        block++;
        if (block < 5 || block >= card->block_count) {
            block = 5;
        }

        if (fat[block] == 0) {
            if (first_block == 0xFFFF) {
                first_block = block;
            } else {
                fat[previous_block] = block;
            }
            previous_block = block;
            fat[block] = 0xFFFF;
            --block_count;
        }
    }
    fat[4] = block;
    card->start_block = first_block;

    return fn_80247418(channel, fat, callback);
}
