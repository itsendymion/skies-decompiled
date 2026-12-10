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

extern u8 lbl_80318580[];

s32 fn_8025C6C4(const void *left, const void *right, u32 length);
CARDDir *fn_802474C4(CARDControl *card);

static inline s32 Access(CARDControl *card, CARDDir *entry)
{
    if (entry->game_name[0] == 0xFF) {
        return -4;
    }

    if (card->disk_id == lbl_80318580
        || (fn_8025C6C4(entry->game_name, card->disk_id, 4) == 0
            && fn_8025C6C4(entry->company,
                           (u8 *)card->disk_id + 4, 2) == 0)) {
        return 0;
    }
    return -10;
}

static inline s32 CompareFileName(CARDDir *entry,
                                  const char *file_name)
{
    char *entry_name;
    char entry_character;
    char name_character;
    s32 remaining;

    entry_name = (char *)entry->file_name;
    remaining = 32;
    while (--remaining >= 0) {
        if ((entry_character = *entry_name++)
            != (name_character = *file_name++)) {
            return 0;
        } else if (name_character == '\0') {
            return 1;
        }
    }
    if (*file_name == '\0') {
        return 1;
    }
    return 0;
}

s32 fn_802499C8(CARDControl *card, const char *file_name,
                s32 *file_number_out)
{
    CARDDir *directory;
    CARDDir *entry;
    s32 file_number;
    s32 result;

    if (!card->attached) {
        return -3;
    }

    directory = fn_802474C4(card);
    for (file_number = 0; file_number < 127; file_number++) {
        entry = &directory[file_number];
        result = Access(card, entry);
        if (result < 0) {
            continue;
        }
        if (CompareFileName(entry, file_name)) {
            *file_number_out = file_number;
            return 0;
        }
    }
    return -4;
}
