#include "src/matching/CARDTypes.h"

typedef signed short s16;

typedef struct CARDDir {
    u8 data[0x40];
} CARDDir;

typedef struct CARDDirCheck {
    u8 padding0[56];
    u16 padding1;
    s16 check_code;
    u16 checksum;
    u16 inverse_checksum;
} CARDDirCheck;

void *memcpy(void *destination, const void *source, u32 length);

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

s32 fn_80247B5C(CARDControl *card, s32 *current_out)
{
    CARDDir *directories[2];
    CARDDirCheck *checks[2];
    u16 checksum;
    u16 inverse_checksum;
    s32 index;
    s32 errors;
    s32 current;

    current = errors = 0;
    for (index = 0; index < 2; index++) {
        directories[index] =
            (CARDDir *)((u8 *)card->work_area + (1 + index) * 0x2000);
        checks[index] = (CARDDirCheck *)&directories[index][127];
        CheckSum(directories[index], 0x1FFC, &checksum,
                 &inverse_checksum);
        if (checks[index]->checksum != checksum
            || checks[index]->inverse_checksum != inverse_checksum) {
            ++errors;
            current = index;
            card->current_directory = 0;
        }
    }

    if (errors == 0) {
        if (card->current_directory == 0) {
            if (checks[0]->check_code - checks[1]->check_code < 0) {
                current = 0;
            } else {
                current = 1;
            }
            card->current_directory = directories[current];
            memcpy(directories[current], directories[current ^ 1],
                   0x2000);
        } else {
            current =
                card->current_directory == directories[0] ? 0 : 1;
        }
    }
    if (current_out) {
        *current_out = current;
    }
    return errors;
}
