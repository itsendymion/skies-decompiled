#include "src/matching/CARDTypes.h"

typedef void (*EXICallback)(s32 channel, void *context);

u32 OSDisableInterrupts(void);
void OSRestoreInterrupts(u32 enabled);
u32 fn_80264A54(s32 channel);
s32 fn_80263FB4(s32 channel, EXICallback callback);
EXICallback fn_80263C90(s32 channel, EXICallback callback);
void fn_802327A8(OSAlarm *alarm);
s32 EXILock(s32 channel, u32 device, EXICallback callback);
void fn_8024491C(s32 channel, void *context);
void fn_80244BB4(s32 channel, void *context);
void fn_802448E4(s32 channel, s32 result);
s32 fn_80248884(s32 channel);
void fn_80248C94(s32 channel, s32 result);

s32 fn_80248DCC(s32 channel, void *work_area,
                CARDCallback detach_callback,
                CARDCallback attach_callback)
{
    CARDControl *card;
    u32 enabled;

    if (channel < 0 || channel >= 2) {
        return -128;
    }
    if (*(volatile u8 *)0x800030E3 & 0x80) {
        return -3;
    }
    card = &lbl_80318360[channel];

    enabled = OSDisableInterrupts();
    if (card->result == -1) {
        OSRestoreInterrupts(enabled);
        return -1;
    }

    if (!card->attached && (fn_80264A54(channel) & 8)) {
        OSRestoreInterrupts(enabled);
        return -2;
    }

    card->result = -1;
    card->work_area = work_area;
    card->extension_callback = detach_callback;
    card->api_callback =
        attach_callback ? attach_callback : fn_802448E4;
    card->exi_callback = 0;

    if (!card->attached && !fn_80263FB4(channel, fn_8024491C)) {
        card->result = -3;
        OSRestoreInterrupts(enabled);
        return -3;
    }

    card->mount_step = 0;
    card->attached = 1;
    fn_80263C90(channel, 0);
    fn_802327A8(&card->alarm);

    card->current_directory = 0;
    card->current_fat = 0;

    OSRestoreInterrupts(enabled);

    card->unlock_callback = fn_80248C94;
    if (!EXILock(channel, 0, fn_80244BB4)) {
        return 0;
    }
    card->unlock_callback = 0;

    return fn_80248884(channel);
}
