#include "src/matching/CARDTypes.h"

typedef struct CARDFileInfo {
    s32 channel;
    s32 file_number;
    s32 offset;
    s32 length;
    u16 block;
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

u16 *fn_802470C0(CARDControl *card);
s32 fn_80246F04(s32 channel, u32 address, s32 length,
                 void *destination, CARDCallback callback);
s32 fn_802458FC(CARDControl *card, s32 result);
s32 fn_8024A03C(CARDFileInfo *file_info, s32 length, s32 offset,
                 CARDControl **card_out);
CARDDirectoryEntry *fn_802474C4(CARDControl *card);
s32 fn_80249900(CARDControl *card, CARDDirectoryEntry *entry);
s32 fn_80249998(CARDDirectoryEntry *entry);
void DCInvalidateRange(void *address, u32 length);
void fn_802448E4(s32 channel, s32 result);

void fn_8024A1F4(s32 channel, s32 result)
{
    CARDControl *card;
    CARDCallback callback;
    u16 *fat;
    CARDFileInfo *file_info;
    s32 length;

    card = &lbl_80318360[channel];
    if (result < 0) {
        goto error;
    }

    file_info = card->file_info;
    if (file_info->length < 0) {
        result = -14;
        goto error;
    }

    length = (s32)((u32)(file_info->offset + card->sector_size)
                   & ~(card->sector_size - 1))
             - file_info->offset;
    file_info->length -= length;
    if (file_info->length <= 0) {
        goto error;
    }

    fat = fn_802470C0(card);
    file_info->offset += length;
    file_info->block = fat[file_info->block];
    if (!(5 <= file_info->block
          && file_info->block < card->block_count)) {
        result = -6;
        goto error;
    }

    result = fn_80246F04(
        channel, card->sector_size * (u32)file_info->block,
        file_info->length < card->sector_size
            ? file_info->length
            : card->sector_size,
        card->buffer, fn_8024A1F4);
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

s32 fn_8024A324(CARDFileInfo *file_info, void *buffer, s32 length,
                s32 offset, CARDCallback callback)
{
    CARDControl *card;
    s32 result;
    CARDDirectoryEntry *directory;
    CARDDirectoryEntry *entry;

    if ((offset & 0x1FF) != 0 || (length & 0x1FF) != 0) {
        return -128;
    }

    result = fn_8024A03C(file_info, length, offset, &card);
    if (result < 0) {
        return result;
    }

    directory = fn_802474C4(card);
    entry = &directory[file_info->file_number];
    result = fn_80249900(card, entry);
    if (result == -10) {
        result = fn_80249998(entry);
    }
    if (result < 0) {
        return fn_802458FC(card, result);
    }

    DCInvalidateRange(buffer, (u32)length);
    card->api_callback = callback ? callback : fn_802448E4;

    offset = file_info->offset & (card->sector_size - 1);
    length = length < card->sector_size - offset
                 ? length
                 : card->sector_size - offset;
    result = fn_80246F04(
        file_info->channel,
        card->sector_size * (u32)file_info->block + offset,
        length, buffer, fn_8024A1F4);
    if (result < 0) {
        fn_802458FC(card, result);
    }
    return result;
}
