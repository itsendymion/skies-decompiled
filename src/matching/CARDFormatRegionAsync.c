#include "src/matching/CARDTypes.h"

typedef signed short s16;

typedef struct CARDID {
    u8 serial[32];
    u16 device_id;
    u16 size;
    u16 encoding;
    u8 padding[470];
    u16 checksum;
    u16 inverse_checksum;
} CARDID;

typedef struct CARDDirectoryEntry {
    u8 data[64];
} CARDDirectoryEntry;

typedef struct CARDDirectoryCheck {
    u8 padding0[56];
    u16 padding1;
    s16 check_code;
    u16 checksum;
    u16 inverse_checksum;
} CARDDirectoryCheck;

typedef struct OSSram {
    u16 checksum;
    u16 inverse_checksum;
    u32 ead0;
    u32 ead1;
    u32 counter_bias;
    u8 display_offset;
    u8 ntd;
    u8 language;
    u8 flags;
} OSSram;

typedef struct OSSramEx {
    u8 flash_id[2][12];
    u32 wireless_keyboard_id;
    u16 wireless_pad_id[4];
    u8 dvd_error_code;
    u8 reserved0;
    u8 flash_id_checksum[2];
    u16 gbs;
    u8 reserved1[2];
} OSSramEx;

extern volatile u16 __VIRegs[64] : 0xCC002000;

s32 fn_80245844(s32 channel, CARDControl **card_out);
void *memset(void *destination, s32 value, u32 length);
OSSram *__OSLockSram(void);
void __OSUnlockSram(s32 commit);
s64 OSGetTime(void);
OSSramEx *__OSLockSramEx(void);
void __OSUnlockSramEx(s32 commit);
void fn_80247728(void *data, s32 length, u16 *checksum,
                 u16 *inverse_checksum);
void fn_802448E4(s32 channel, s32 result);
void fn_80232E94(void *address, u32 length);
s32 fn_80245678(s32 channel, u32 address, CARDCallback callback);
void fn_802490B4(s32 channel, s32 result);
s32 fn_802458FC(CARDControl *card, s32 result);

s32 fn_802491F8(s32 channel, u16 encoding, CARDCallback callback)
{
    CARDControl *card;
    CARDID *id;
    CARDDirectoryEntry *directory;
    u16 *fat;
    s16 index;
    s32 result;
    OSSram *sram;
    OSSramEx *sram_ex;
    u16 vi_dtv_status;
    s64 time;
    s64 random;

    result = fn_80245844(channel, &card);
    if (result < 0) {
        return result;
    }

    id = (CARDID *)card->work_area;
    memset(id, 0xFF, 0x2000);
    vi_dtv_status = __VIRegs[55];

    id->encoding = encoding;

    sram = __OSLockSram();
    *(u32 *)&id->serial[20] = sram->counter_bias;
    *(u32 *)&id->serial[24] = sram->language;
    __OSUnlockSram(0);

    random = time = OSGetTime();

    sram_ex = __OSLockSramEx();
    for (index = 0; index < 12; index++) {
        random = (random * 1103515245 + 12345) >> 16;
        id->serial[index] =
            (u8)(sram_ex->flash_id[channel][index] + random);
        random = ((random * 1103515245 + 12345) >> 16) & 0x7FFF;
    }
    __OSUnlockSramEx(0);

    *(u32 *)&id->serial[28] = vi_dtv_status;
    *(s64 *)&id->serial[12] = time;

    id->device_id = 0;
    id->size = card->size;
    fn_80247728(id, sizeof(CARDID) - sizeof(u32),
                &id->checksum, &id->inverse_checksum);

    for (index = 0; index < 2; index++) {
        CARDDirectoryCheck *check;

        directory = (CARDDirectoryEntry *)(
            (u8 *)card->work_area + (1 + index) * 0x2000);
        memset(directory, 0xFF, 0x2000);
        check = (CARDDirectoryCheck *)&directory[127];
        check->check_code = index;
        fn_80247728(directory, 0x2000 - sizeof(u32),
                    &check->checksum, &check->inverse_checksum);
    }

    for (index = 0; index < 2; index++) {
        fat = (u16 *)((u8 *)card->work_area
                      + (3 + index) * 0x2000);
        memset(fat, 0, 0x2000);
        fat[2] = (u16)index;
        fat[3] = (u16)(card->block_count - 5);
        fat[4] = 4;
        fn_80247728(&fat[2], 0x2000 - sizeof(u32),
                    &fat[0], &fat[1]);
    }

    card->api_callback = callback ? callback : fn_802448E4;
    fn_80232E94(card->work_area, 0xA000);

    card->format_step = 0;
    result = fn_80245678(channel,
                        card->sector_size * card->format_step,
                        fn_802490B4);
    if (result < 0) {
        fn_802458FC(card, result);
    }
    return result;
}
