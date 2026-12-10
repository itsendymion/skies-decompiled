#include "src/matching/CARDTypes.h"

typedef unsigned long long u64;

typedef struct CARDFileInfo {
    s32 channel;
    s32 file_number;
    s32 offset;
    s32 length;
    u16 block;
    u16 reserved;
} CARDFileInfo;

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

typedef struct CARDStatus {
    u8 file_name[32];
    u32 length;
    u32 time;
    u8 game_name[4];
    u8 company[2];
    u8 banner_format;
    u8 reserved;
    u32 icon_address;
    u16 icon_format;
    u16 icon_speed;
    u32 comment_address;
    u32 banner_offset;
    u32 banner_palette_offset;
    u32 icon_offset[8];
    u32 icon_palette_offset;
    u32 data_offset;
} CARDStatus;

CARDDirectoryEntry *fn_802474C4(CARDControl *card);
u16 *fn_802470C0(CARDControl *card);
s32 fn_80245678(s32 channel, u32 address, CARDCallback callback);
s32 fn_80247044(s32 channel, u32 address, s32 length,
                void *source, CARDCallback callback);
s32 fn_802458FC(CARDControl *card, s32 result);
s32 fn_80247664(s32 channel, CARDCallback callback);
s32 fn_8024A03C(CARDFileInfo *file_info, s32 length, s32 offset,
                 CARDControl **card_out);
s32 fn_80249900(CARDControl *card, CARDDirectoryEntry *entry);
void fn_80232E94(void *address, u32 length);
void fn_802448E4(s32 channel, s32 result);
s32 fn_8024737C(s32 channel, u16 block, CARDCallback callback);
s32 fn_80245844(s32 channel, CARDControl **card_out);
s32 fn_802499C8(CARDControl *card, const char *file_name,
                 s32 *file_number_out);
s32 fn_80249CE4(CARDControl *card, s32 file_number);
s32 fn_80249998(CARDDirectoryEntry *entry);
void *memset(void *destination, s32 value, u32 length);
void *memcpy(void *destination, const void *source, u32 length);
s64 OSGetTime(void);
u64 fn_8025A41C(u64 dividend, u64 divisor);

void fn_8024A624(s32 channel, s32 result);
void fn_8024A7E8(s32 channel, s32 result);
void fn_8024A99C(CARDDirectoryEntry *entry, CARDStatus *status);

void fn_8024A4B4(s32 channel, s32 result)
{
    CARDControl *card;
    CARDCallback callback;
    u16 *fat;
    CARDDirectoryEntry *directory;
    u32 timer_clock;
    CARDDirectoryEntry *entry;
    CARDFileInfo *file_info;

    card = &lbl_80318360[channel];
    if (result < 0) {
        goto error;
    }

    file_info = card->file_info;
    if (file_info->length < 0) {
        result = -14;
        goto error;
    }

    file_info->length -= card->sector_size;
    if (file_info->length <= 0) {
        directory = fn_802474C4(card);
        entry = &directory[file_info->file_number];
        timer_clock = *(u32 *)0x800000F8 >> 2;
        entry->time = (u32)fn_8025A41C(
            OSGetTime(), timer_clock);
        callback = card->api_callback;
        card->api_callback = 0;
        result = fn_80247664(channel, callback);
    } else {
        fat = fn_802470C0(card);
        file_info->offset += card->sector_size;
        file_info->block = fat[file_info->block];
        if (!(5 <= file_info->block
              && file_info->block < card->block_count)) {
            result = -6;
            goto error;
        }
        result = fn_80245678(
            channel, card->sector_size * (u32)file_info->block,
            fn_8024A624);
    }

    if (result < 0) {
        goto error;
    }
    return;

error:
    callback = card->api_callback;
    card->api_callback = 0;
    fn_802458FC(card, result);
    callback(channel, result);
}

void fn_8024A624(s32 channel, s32 result)
{
    CARDControl *card;
    CARDCallback callback;
    CARDFileInfo *file_info;

    card = &lbl_80318360[channel];
    if (result < 0) {
        goto error;
    }

    file_info = card->file_info;
    result = fn_80247044(
        channel, card->sector_size * (u32)file_info->block,
        card->sector_size, card->buffer, fn_8024A4B4);
    if (result < 0) {
        goto error;
    }
    return;

error:
    callback = card->api_callback;
    card->api_callback = 0;
    fn_802458FC(card, result);
    callback(channel, result);
}

s32 fn_8024A6D4(CARDFileInfo *file_info, const void *buffer,
                s32 length, s32 offset, CARDCallback callback)
{
    CARDControl *card;
    s32 result;
    CARDDirectoryEntry *directory;
    CARDDirectoryEntry *entry;

    result = fn_8024A03C(file_info, length, offset, &card);
    if (result < 0) {
        return result;
    }

    if ((offset & (card->sector_size - 1)) != 0
        || (length & (card->sector_size - 1)) != 0) {
        return fn_802458FC(card, -128);
    }

    directory = fn_802474C4(card);
    entry = &directory[file_info->file_number];
    result = fn_80249900(card, entry);
    if (result < 0) {
        return fn_802458FC(card, result);
    }

    fn_80232E94((void *)buffer, (u32)length);
    card->api_callback = callback ? callback : fn_802448E4;
    card->buffer = (void *)buffer;
    result = fn_80245678(
        file_info->channel,
        card->sector_size * (u32)file_info->block,
        fn_8024A624);
    if (result < 0) {
        fn_802458FC(card, result);
    }
    return result;
}

void fn_8024A7E8(s32 channel, s32 result)
{
    CARDControl *card;
    CARDCallback callback;

    card = &lbl_80318360[channel];
    callback = card->api_callback;
    card->api_callback = 0;

    if (result < 0) {
        goto error;
    }

    result = fn_8024737C(channel, card->start_block, callback);
    if (result < 0) {
        goto error;
    }
    return;

error:
    fn_802458FC(card, result);
    if (callback) {
        callback(channel, result);
    }
}

s32 fn_8024A88C(s32 channel, const char *file_name,
                CARDCallback callback)
{
    CARDControl *card;
    s32 file_number;
    s32 result;
    CARDDirectoryEntry *directory;
    CARDDirectoryEntry *entry;

    result = fn_80245844(channel, &card);
    if (result < 0) {
        return result;
    }

    result = fn_802499C8(card, file_name, &file_number);
    if (result < 0) {
        return fn_802458FC(card, result);
    }
    if (fn_80249CE4(card, file_number)) {
        return fn_802458FC(card, -1);
    }

    directory = fn_802474C4(card);
    entry = &directory[file_number];
    card->start_block = entry->start_block;
    memset(entry, 0xFF, sizeof(CARDDirectoryEntry));

    card->api_callback = callback ? callback : fn_802448E4;
    result = fn_80247664(channel, fn_8024A7E8);
    if (result < 0) {
        fn_802458FC(card, result);
    }
    return result;
}

void fn_8024A99C(CARDDirectoryEntry *entry, CARDStatus *status)
{
    unsigned long offset;
    s32 has_icon_palette;
    s32 index;

    offset = entry->icon_address;
    if (offset == 0xFFFFFFFF) {
        status->banner_format = 0;
        status->icon_format = 0;
        status->icon_speed = 0;
        offset = 0;
    }

    has_icon_palette = 0;
    switch (entry->banner_format & 3) {
    case 1:
        status->banner_offset = offset;
        offset += 96 * 32;
        status->banner_palette_offset = offset;
        offset += 2 * 256;
        break;
    case 2:
        status->banner_offset = offset;
        offset += 2 * 96 * 32;
        status->banner_palette_offset = 0xFFFFFFFF;
        break;
    default:
        status->banner_offset = 0xFFFFFFFF;
        status->banner_palette_offset = 0xFFFFFFFF;
        break;
    }

    for (index = 0; index < 8; index++) {
        switch ((entry->icon_format >> (2 * index)) & 3) {
        case 1:
            status->icon_offset[index] = offset;
            offset += 32 * 32;
            has_icon_palette = 1;
            break;
        case 2:
            status->icon_offset[index] = offset;
            offset += 2 * 32 * 32;
            break;
        default:
            status->icon_offset[index] = 0xFFFFFFFF;
            break;
        }
    }
    if (has_icon_palette) {
        status->icon_palette_offset = offset;
        offset += 2 * 256;
    } else {
        status->icon_palette_offset = 0xFFFFFFFF;
    }
    status->data_offset = offset;
}

s32 fn_8024AB94(s32 channel, s32 file_number, CARDStatus *status)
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
        memcpy(status->game_name, entry->game_name, 4);
        memcpy(status->company, entry->company, 2);
        status->length = (u32)entry->length * card->sector_size;
        memcpy(status->file_name, entry->file_name, 32);
        status->time = entry->time;

        status->banner_format = entry->banner_format;
        status->icon_address = entry->icon_address;
        status->icon_format = entry->icon_format;
        status->icon_speed = entry->icon_speed;
        status->comment_address = entry->comment_address;

        fn_8024A99C(entry, status);
    }
    return fn_802458FC(card, result);
}

s32 fn_8024ACC0(s32 channel, s32 file_number, CARDStatus *status,
                CARDCallback callback)
{
    CARDControl *card;
    CARDDirectoryEntry *directory;
    CARDDirectoryEntry *entry;
    s32 result;
    u32 timer_clock;

    if (file_number < 0 || 127 <= file_number
        || (status->icon_address != 0xFFFFFFFF
            && 512 <= status->icon_address)
        || (status->comment_address != 0xFFFFFFFF
            && 0x1FC0
                   < status->comment_address % 0x2000)) {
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

    entry->banner_format = status->banner_format;
    entry->icon_address = status->icon_address;
    entry->icon_format = status->icon_format;
    entry->icon_speed = status->icon_speed;
    entry->comment_address = status->comment_address;
    fn_8024A99C(entry, status);

    if (entry->icon_address == 0xFFFFFFFF) {
        entry->icon_speed =
            (u16)((entry->icon_speed & ~3) | 1);
    }

    timer_clock = *(u32 *)0x800000F8 >> 2;
    entry->time = (u32)fn_8025A41C(OSGetTime(), timer_clock);
    result = fn_80247664(channel, callback);
    if (result < 0) {
        fn_802458FC(card, result);
    }
    return result;
}
