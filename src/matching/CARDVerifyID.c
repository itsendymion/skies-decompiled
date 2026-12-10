#include "src/matching/CARDTypes.h"

typedef struct CARDID {
    u8 serial[32];
    u16 device_id;
    u16 size;
    u16 encoding;
    u8 padding[470];
    u16 checksum;
    u16 inverse_checksum;
} CARDID;

typedef struct OSSramEx {
    u8 flash_id[2][12];
    u32 wireless_keyboard_id;
    u16 wireless_pad_id[4];
    u8 dvd_error_code;
    u8 padding0;
    u8 flash_id_checksum[2];
    u16 gbs;
    u8 padding1[2];
} OSSramEx;

OSSramEx *__OSLockSramEx(void);
void __OSUnlockSramEx(s32 commit);
u16 fn_80245804(void);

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

s32 fn_802478D8(CARDControl *card)
{
    CARDID *id;
    u16 checksum;
    u16 inverse_checksum;
    OSSramEx *sram;
    s64 random;
    s32 index;

    id = card->work_area;

    if (id->device_id != 0 || id->size != card->size) {
        return -6;
    }

    CheckSum(id, sizeof(CARDID) - sizeof(u32), &checksum,
             &inverse_checksum);
    if (id->checksum != checksum
        || id->inverse_checksum != inverse_checksum) {
        return -6;
    }

    random = *(s64 *)&id->serial[12];
    sram = __OSLockSramEx();
    for (index = 0; index < 12; index++) {
        random = (random * 1103515245 + 12345) >> 16;
        if (id->serial[index]
            != (u8)(sram->flash_id[card - lbl_80318360][index]
                    + random)) {
            __OSUnlockSramEx(0);
            return -6;
        }
        random = ((random * 1103515245 + 12345) >> 16) & 0x7FFF;
    }

    __OSUnlockSramEx(0);
    if (id->encoding != fn_80245804()) {
        return -13;
    }
    return 0;
}
