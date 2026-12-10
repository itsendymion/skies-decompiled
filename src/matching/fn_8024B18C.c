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

s32 fn_8024AE7C(s32 channel, s32 file_number, CARDDirectoryEntry *entry_out);
s32 fn_8024AF38(s32 channel, s32 file_number,
                CARDDirectoryEntry *source, CARDCallback callback);
void fn_802448E8(s32 channel, s32 result);
s32 fn_80245AE0(s32 channel);

static inline s32 update_permission_if_loaded(
    s32 result, s32 channel, s32 file_number, CARDDirectoryEntry *entry,
    u8 permission)
{
    if (result < 0) {
        return result;
    }

    entry->permission = permission;
    return fn_8024AF38(channel, file_number, entry, fn_802448E8);
}

s32 fn_8024B18C(s32 channel, s32 file_number, u8 permission)
{
    CARDDirectoryEntry entry;
    s32 result;

    result = fn_8024AE7C(channel, file_number, &entry);
    result = update_permission_if_loaded(
        result, channel, file_number, &entry, permission);
    if (result < 0) {
        return result;
    }

    return fn_80245AE0(channel);
}
