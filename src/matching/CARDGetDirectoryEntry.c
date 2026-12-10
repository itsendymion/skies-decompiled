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
s32 fn_80249998(CARDDirectoryEntry *entry);
void *memcpy(void *destination, const void *source, u32 length);
s32 fn_802458FC(CARDControl *card, s32 result);

s32 fn_8024AE7C(s32 channel, s32 file_number,
                CARDDirectoryEntry *entry_out)
{
    CARDControl *card;
    CARDDirectoryEntry *directory;
    CARDDirectoryEntry *entry;
    s32 result;

    if (file_number < 0 || 127 <= file_number) {
        return -128;
    }

    result = fn_80245844(channel, &card);
    if (result < 0) {
        return result;
    }

    directory = fn_802474C4(card);
    entry = &directory[file_number];
    result = fn_80249900(card, entry);
    if (result == -10) {
        result = fn_80249998(entry);
    }

    if (result >= 0) {
        memcpy(entry_out, entry, sizeof(CARDDirectoryEntry));
    }
    return fn_802458FC(card, result);
}
