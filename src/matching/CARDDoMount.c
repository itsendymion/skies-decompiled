#include "src/matching/CARDTypes.h"

typedef void (*EXICallback)(s32 channel, void *context);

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

extern u16 lbl_80346938;
extern u32 lbl_802FB560[8];
extern u32 lbl_802FB580[8];

s32 fn_80264A94(s32 channel, u32 device, u32 *id_out);
s32 fn_8024863C(u32 id);
s32 fn_80244DE8(s32 channel);
s32 fn_80244CF8(s32 channel, u8 *status_out);
s32 fn_80263E80(s32 channel);
s32 fn_80245F3C(s32 channel, u8 *id_out);
OSSramEx *__OSLockSramEx(void);
void __OSUnlockSramEx(s32 commit);
s32 fn_80244C38(s32 channel, s32 enabled);
EXICallback fn_80263C90(s32 channel, EXICallback callback);
void fn_802449F4(s32 channel, void *context);
s32 EXIUnlock(s32 channel);
void DCInvalidateRange(void *address, u32 length);
s32 fn_80246F04(s32 channel, u32 address, s32 length,
                 void *destination, CARDCallback callback);
void fn_80248C94(s32 channel, s32 result);
void fn_80248F6C(s32 channel, s32 result);
s32 fn_802458FC(CARDControl *card, s32 result);

s32 fn_80248884(s32 channel)
{
    CARDControl *card;
    u32 id;
    u8 status;
    s32 result;
    OSSramEx *sram;
    s32 index;
    u8 checksum;
    s32 step;

    card = &lbl_80318360[channel];

    if (card->mount_step == 0) {
        if (fn_80264A94(channel, 0, &id) == 0) {
            result = -3;
        } else if (fn_8024863C(id)) {
            result = 0;
        } else {
            result = -2;
        }
        if (result < 0) {
            goto error;
        }

        card->card_id = id;
        card->size = id & 0xFC;
        card->sector_size = lbl_802FB560[(id & 0x3800) >> 11];
        card->block_count =
            (card->size * 1024 * 1024 / 8) / card->sector_size;
        card->latency = lbl_802FB580[(id & 0x700) >> 8];

        result = fn_80244DE8(channel);
        if (result < 0) {
            goto error;
        }
        result = fn_80244CF8(channel, &status);
        if (result < 0) {
            goto error;
        }

        if (!fn_80263E80(channel)) {
            result = -3;
            goto error;
        }

        if (!(status & 0x40)) {
            result = fn_80245F3C(channel, card->id);
            if (result < 0) {
                goto error;
            }

            checksum = 0;
            sram = __OSLockSramEx();
            for (index = 0; index < 12; index++) {
                sram->flash_id[channel][index] = card->id[index];
                checksum += card->id[index];
            }
            sram->flash_id_checksum[channel] = ~checksum;
            __OSUnlockSramEx(1);

            return result;
        } else {
            card->mount_step = 1;

            checksum = 0;
            sram = __OSLockSramEx();
            for (index = 0; index < 12; index++) {
                checksum += sram->flash_id[channel][index];
            }
            __OSUnlockSramEx(0);
            if (sram->flash_id_checksum[channel] != (u8)~checksum) {
                result = -5;
                goto error;
            }
        }
    }

    if (card->mount_step == 1) {
        if (card->card_id == 0x80000004) {
            u16 vendor_id;

            sram = __OSLockSramEx();
            vendor_id = *(u16 *)sram->flash_id[channel];
            __OSUnlockSramEx(0);

            if (lbl_80346938 == 0xFFFF
                || vendor_id != lbl_80346938) {
                result = -2;
                goto error;
            }
        }

        card->mount_step = 2;

        result = fn_80244C38(channel, 1);
        if (result < 0) {
            goto error;
        }

        fn_80263C90(channel, fn_802449F4);
        EXIUnlock(channel);
        DCInvalidateRange(card->work_area, 0xA000);
    }

    step = card->mount_step - 2;
    result = fn_80246F04(
        channel, card->sector_size * step, 0x2000,
        (u8 *)card->work_area + 0x2000 * step, fn_80248C94);
    if (result < 0) {
        fn_802458FC(card, result);
    }
    return result;

error:
    EXIUnlock(channel);
    fn_80248F6C(channel, result);
    return result;
}
