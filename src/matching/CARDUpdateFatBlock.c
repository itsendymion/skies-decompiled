#include "src/matching/CARDTypes.h"

void fn_80247728(void *data, s32 length, u16 *checksum,
                 u16 *inverse_checksum);
void fn_80232E94(void *address, u32 length);
s32 fn_80245678(s32 channel, u32 address, CARDCallback callback);
void fn_8024719C(s32 channel, s32 result);

s32 fn_80247418(s32 channel, u16 *fat, CARDCallback callback)
{
    CARDControl *card;

    card = &lbl_80318360[channel];
    ++fat[2];
    fn_80247728(fat + 2, 0x1FFC, fat, fat + 1);
    fn_80232E94(fat, 0x2000);
    card->erase_callback = callback;

    return fn_80245678(
        channel,
        (((u32)fat - (u32)card->work_area) / 0x2000U)
            * card->sector_size,
        fn_8024719C);
}
