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

s32 fn_80249898(CARDDir *entry, const char *file_name)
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
