#include "src/matching/CARDTypes.h"

typedef signed short s16;

void *memcpy(void *destination, const void *source, u32 length);

static inline void CheckSum(void *data, s32 length, u16 *checksum,
                            u16 *inverse_checksum)
{
    u16 *current;
    s32 index;

    length /= sizeof(u16);
    *checksum = *inverse_checksum = 0;
    for (index = 0, current = data; index < length;
         index++, current++) {
        *checksum += *current;
        *inverse_checksum += ~*current;
    }
    if (*checksum == 0xFFFF) {
        *checksum = 0;
    }
    if (*inverse_checksum == 0xFFFF) {
        *inverse_checksum = 0;
    }
}

s32 fn_80247D9C(CARDControl *card, s32 *current_out)
{
    u16 *fats[2];
    u16 *fat;
    u16 block;
    u16 free_blocks;
    s32 index;
    u16 checksum;
    u16 inverse_checksum;
    s32 errors;
    s32 current;

    current = errors = 0;
    for (index = 0; index < 2; index++) {
        fat = fats[index] =
            (u16 *)((u8 *)card->work_area + (3 + index) * 0x2000);

        CheckSum(&fat[2], 0x1FFC, &checksum, &inverse_checksum);
        if (fat[0] != checksum || fat[1] != inverse_checksum) {
            ++errors;
            current = index;
            card->current_fat = 0;
            continue;
        }

        free_blocks = 0;
        for (block = 5; block < card->block_count; block++) {
            if (fat[block] == 0) {
                free_blocks++;
            }
        }
        if (free_blocks != fat[3]) {
            ++errors;
            current = index;
            card->current_fat = 0;
            continue;
        }
    }

    if (errors == 0) {
        if (card->current_fat == 0) {
            if ((s16)fats[0][2] - (s16)fats[1][2] < 0) {
                current = 0;
            } else {
                current = 1;
            }
            card->current_fat = fats[current];
            memcpy(fats[current], fats[current ^ 1], 0x2000);
        } else {
            current = card->current_fat == fats[0] ? 0 : 1;
        }
    }
    if (current_out) {
        *current_out = current;
    }
    return errors;
}
