#include "src/matching/CARDTypes.h"

typedef void (*OSAlarmHandler)(OSAlarm *alarm, void *context);

u32 OSDisableInterrupts(void);
void OSRestoreInterrupts(u32 enabled);
void fn_802327A8(OSAlarm *alarm);
void OSSetAlarm(OSAlarm *alarm, s64 ticks, OSAlarmHandler handler);
s32 EXILock(s32 channel, s32 device, void (*callback)(s32, void *));
s32 EXISelect(s32 channel, s32 device, s32 frequency);
s32 EXIUnlock(s32 channel);
void fn_80244BB4(s32 channel, void *context);
void fn_80244E94(OSAlarm *alarm, void *context);
void fn_80245164(s32 channel, s32 result);

static inline void SetupTimeoutAlarm(CARDControl *card)
{
    fn_802327A8(&card->alarm);
    switch (card->command[0]) {
    case 0xF2:
        OSSetAlarm(&card->alarm,
                   100 * ((*(u32 *)0x800000F8 / 4) / 1000),
                   fn_80244E94);
        break;
    case 0xF3:
        break;
    case 0xF4:
    case 0xF1:
        OSSetAlarm(&card->alarm,
                   ((s64)2 * (*(u32 *)0x800000F8 / 4))
                       * (card->sector_size / 0x2000),
                   fn_80244E94);
        break;
    }
}

s32 fn_80245274(s32 channel, CARDCallback transfer_callback,
                CARDCallback exi_callback)
{
    u32 enabled;
    CARDControl *card;
    s32 result;

    enabled = OSDisableInterrupts();

    card = &lbl_80318360[channel];
    if (!card->attached) {
        result = -3;
    } else {
        if (transfer_callback) {
            card->transfer_callback = transfer_callback;
        }
        if (exi_callback) {
            card->exi_callback = exi_callback;
        }
        card->unlock_callback = fn_80245164;
        if (!EXILock(channel, 0, fn_80244BB4)) {
            result = -1;
        } else {
            card->unlock_callback = 0;

            if (!EXISelect(channel, 0, 4)) {
                EXIUnlock(channel);
                result = -3;
            } else {
                SetupTimeoutAlarm(card);
                result = 0;
            }
        }
    }

    OSRestoreInterrupts(enabled);
    return result;
}
