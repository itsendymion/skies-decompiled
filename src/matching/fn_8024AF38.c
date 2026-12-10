#include "src/matching/CARDTypes.h"

typedef struct CARDDirectoryEntry {
    u8 game_name[4];
    u8 company[2];
    u8 reserved0;
    u8 banner_format;
    u8 file_name[32];
    u32 time;
    u32 icon_address;
    u16 icon_format;
    u16 icon_speed;
    u8 permission;
    u8 copy_count;
    u16 start_block;
    u16 length;
    u8 reserved1[2];
    u32 comment_address;
} CARDDirectoryEntry;

s32 fn_80245844(s32 channel, CARDControl **card_out);
CARDDirectoryEntry *fn_802474C4(CARDControl *card);
s32 fn_80249900(CARDControl *card, CARDDirectoryEntry *entry);
s32 fn_802458FC(CARDControl *card, s32 result);
s32 fn_80247664(s32 channel, CARDCallback callback);
s32 fn_8025C6C4(const void *left, const void *right, u32 length);
void *memcpy(void *destination, const void *source, u32 length);

s32 fn_8024AF38(s32 channel, s32 file_number,
                CARDDirectoryEntry *source, CARDCallback callback)
{
    CARDControl *card;
    CARDDirectoryEntry *directory;
    CARDDirectoryEntry *entry;
    s32 result;
    u8 *character;
    s32 index;

    if (file_number < 0 || 127 <= file_number ||
        source->file_name[0] == 0xFF || source->file_name[0] == 0) {
        return -128;
    }

    result = fn_80245844(channel, &card);
    if (result < 0) {
        return result;
    }

    directory = fn_802474C4(card);
    entry = &directory[file_number];
    result = fn_80249900(card, entry);
    if (result < 0) {
        return fn_802458FC(card, result);
    }

    for (character = source->file_name;
         character < (u8 *)&source->time; character++) {
        if (*character != 0) {
            continue;
        }
        while (++character < (u8 *)&source->time) {
            *character = 0;
        }
        break;
    }

    if (fn_8025C6C4(entry->file_name, source->file_name, 32) != 0 ||
        fn_8025C6C4(entry->game_name, source->game_name, 4) != 0 ||
        fn_8025C6C4(entry->company, source->company, 2) != 0) {
        for (index = 0; index < 127; index++) {
            if (index != file_number) {
                CARDDirectoryEntry *candidate = &directory[index];
                if (candidate->game_name[0] != 0xFF &&
                    fn_8025C6C4(candidate->game_name,
                                source->game_name, 4) == 0 &&
                    fn_8025C6C4(candidate->company,
                                source->company, 2) == 0 &&
                    fn_8025C6C4(candidate->file_name,
                                source->file_name, 32) == 0) {
                    return fn_802458FC(card, -7);
                }
            }
        }

        memcpy(entry->file_name, source->file_name, 32);
        memcpy(entry->game_name, source->game_name, 4);
        memcpy(entry->company, source->company, 2);
    }

    entry->time = source->time;
    entry->banner_format = source->banner_format;
    entry->icon_address = source->icon_address;
    entry->icon_format = source->icon_format;
    entry->icon_speed = source->icon_speed;
    entry->comment_address = source->comment_address;
    entry->permission = source->permission;
    entry->copy_count = source->copy_count;

    result = fn_80247664(channel, callback);
    if (result < 0) {
        fn_802458FC(card, result);
    }
    return result;
}
