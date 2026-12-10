#include "src/matching/CARDTypes.h"

extern u32 lbl_802FB560[8];

u32 OSDisableInterrupts(void);
void OSRestoreInterrupts(u32 enabled);
s32 fn_80263F00(s32 channel);
u32 fn_80264A54(s32 channel);
s32 fn_80264A94(s32 channel, u32 device, u32 *id_out);
s32 fn_8024863C(u32 id);

s32 fn_80248708(s32 channel, s32 *memory_size, s32 *sector_size)
{
    u32 id;
    CARDControl *card;
    u32 enabled;
    s32 result;
    s32 probe;

    if (channel < 0 || channel >= 2) {
        return -128;
    }

    if (*(volatile u8 *)0x800030E3 & 0x80) {
        return -3;
    }

    card = &lbl_80318360[channel];
    enabled = OSDisableInterrupts();

    probe = fn_80263F00(channel);
    if (probe == -1) {
        result = -3;
    } else if (probe == 0) {
        result = -1;
    } else if (card->attached) {
        if (card->mount_step < 1) {
            result = -1;
        } else {
            if (memory_size) {
                *memory_size = card->size;
            }
            if (sector_size) {
                *sector_size = card->sector_size;
            }
            result = 0;
        }
    } else if (fn_80264A54(channel) & 8) {
        result = -2;
    } else if (!fn_80264A94(channel, 0, &id)) {
        result = -1;
    } else if (fn_8024863C(id)) {
        if (memory_size) {
            *memory_size = id & 0xFC;
        }
        if (sector_size) {
            *sector_size = lbl_802FB560[(id & 0x3800) >> 11];
        }
        result = 0;
    } else {
        result = -2;
    }

    OSRestoreInterrupts(enabled);
    return result;
}
