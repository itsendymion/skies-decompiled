#include "src/matching/CARDTypes.h"

typedef struct CARDDir {
    u8 game_name[4];
    u8 company[2];
    u8 banner_format;
    u8 reserved0;
    u8 file_name[32];
    u32 modified_time;
    u32 image_offset;
    u16 icon_format;
    u16 icon_speed;
    u8 permission;
    u8 copy_count;
    u16 start_block;
    u16 length;
    u16 reserved1;
    u32 comment_offset;
} CARDDir;

s32 fn_80245844(s32 channel, CARDControl **card_out);
s32 fn_802458FC(CARDControl *card, s32 result);
s32 fn_802478D8(CARDControl *card);
s32 fn_80247B5C(CARDControl *card, s32 *current_out);
s32 fn_80247D9C(CARDControl *card, s32 *current_out);
s32 fn_80247664(s32 channel, CARDCallback callback);
s32 fn_80247418(s32 channel, u16 *fat, CARDCallback callback);
void *memcpy(void *destination, const void *source, u32 length);
void *memset(void *destination, s32 value, u32 length);
u32 OSDisableInterrupts(void);
void OSRestoreInterrupts(u32 enabled);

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

s32 fn_802480AC(s32 channel, s32 *transferred_bytes,
                CARDCallback callback)
{
    CARDControl *card;
    CARDDir *directories[2];
    u16 *fats[2];
    u16 *map;
    s32 result;
    s32 errors;
    s32 current_fat;
    s32 current_directory;
    s32 file_number;
    u16 block;
    u16 block_count;
    u16 free_blocks;
    s32 update_fat = 0;
    s32 update_directory = 0;
    s32 update_orphan = 0;

    if (transferred_bytes) {
        *transferred_bytes = 0;
    }

    result = fn_80245844(channel, &card);
    if (result < 0) {
        return result;
    }

    result = fn_802478D8(card);
    if (result < 0) {
        return fn_802458FC(card, result);
    }

    errors = fn_80247B5C(card, &current_directory);
    errors += fn_80247D9C(card, &current_fat);
    if (errors > 1) {
        return fn_802458FC(card, -6);
    }

    directories[0] =
        (CARDDir *)((u8 *)card->work_area + 1 * 0x2000);
    directories[1] =
        (CARDDir *)((u8 *)card->work_area + 2 * 0x2000);
    fats[0] = (u16 *)((u8 *)card->work_area + 3 * 0x2000);
    fats[1] = (u16 *)((u8 *)card->work_area + 4 * 0x2000);

    switch (errors) {
    case 0:
        break;
    case 1:
        if (!card->current_directory) {
            card->current_directory = directories[current_directory];
            memcpy(directories[current_directory],
                   directories[current_directory ^ 1], 0x2000);
            update_directory = 1;
        } else {
            card->current_fat = fats[current_fat];
            memcpy(fats[current_fat], fats[current_fat ^ 1], 0x2000);
            update_fat = 1;
        }
        break;
    }

    map = fats[current_fat ^ 1];
    memset(map, 0, 0x2000);

    for (file_number = 0; file_number < 127; file_number++) {
        CARDDir *entry;

        entry = &((CARDDir *)card->current_directory)[file_number];
        if (entry->game_name[0] == 0xFF) {
            continue;
        }

        for (block = entry->start_block, block_count = 0;
             block != 0xFFFF && block_count < entry->length;
             block = card->current_fat[block], ++block_count) {
            if (block < 5 || block >= card->block_count
                || ++map[block] > 1) {
                return fn_802458FC(card, -6);
            }
        }
        if (block_count != entry->length || block != 0xFFFF) {
            return fn_802458FC(card, -6);
        }
    }

    free_blocks = 0;
    for (block = 5; block < card->block_count; block++) {
        u16 next_block;

        next_block = card->current_fat[block];
        if (map[block] == 0) {
            if (next_block != 0) {
                card->current_fat[block] = 0;
                update_orphan = 1;
            }
            free_blocks++;
        } else if ((next_block < 5 || next_block >= card->block_count)
                   && next_block != 0xFFFF) {
            return fn_802458FC(card, -6);
        }
    }
    if (free_blocks != card->current_fat[3]) {
        card->current_fat[3] = free_blocks;
        update_orphan = 1;
    }
    if (update_orphan) {
        CheckSum(&card->current_fat[2], 0x1FFC,
                 &card->current_fat[0], &card->current_fat[1]);
    }

    memcpy(fats[current_fat ^ 1], fats[current_fat], 0x2000);

    if (update_directory) {
        if (transferred_bytes) {
            *transferred_bytes = 0x2000;
        }
        return fn_80247664(channel, callback);
    }

    if (update_fat | update_orphan) {
        if (transferred_bytes) {
            *transferred_bytes = 0x2000;
        }
        return fn_80247418(channel, card->current_fat, callback);
    }

    fn_802458FC(card, 0);
    if (callback) {
        u32 enabled = OSDisableInterrupts();
        callback(channel, 0);
        OSRestoreInterrupts(enabled);
    }
    return 0;
}
