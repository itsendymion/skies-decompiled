#include "src/matching/CARDTypes.h"

typedef void (*OSAlarmHandler)(OSAlarm *alarm, void *context);

extern u32 __OSBusClock : 0x800000F8;

int EXISelect(s32 channel, u32 device, u32 frequency);
int EXIDeselect(s32 channel);
void EXIUnlock(s32 channel);
int EXIDma(s32 channel, void *buffer, s32 length, u32 mode,
           void (*callback)(s32 channel, void *context));
void fn_802327A8(OSAlarm *alarm);
void OSSetAlarm(OSAlarm *alarm, s64 ticks, OSAlarmHandler handler);
int fn_80263884(s32 channel, void *buffer, s32 length, u32 mode);
void fn_80244E94(OSAlarm *alarm, void *context);
void fn_80244B0C(s32 channel, void *context);

#define OS_TIMER_CLOCK (__OSBusClock / 4)
#define OS_MILLISECONDS_TO_TICKS(milliseconds) \
    ((milliseconds) * (OS_TIMER_CLOCK / 1000))
#define OS_SECONDS_TO_TICKS(seconds) ((s64)(seconds) * OS_TIMER_CLOCK)

static inline void SetupTimeoutAlarm(CARDControl *card)
{
    fn_802327A8(&card->alarm);
    switch (card->command[0]) {
    case 0xF2:
        OSSetAlarm(&card->alarm, OS_MILLISECONDS_TO_TICKS(100),
                   fn_80244E94);
        break;
    case 0xF3:
        break;
    case 0xF4:
    case 0xF1:
        OSSetAlarm(&card->alarm,
                   OS_SECONDS_TO_TICKS(2) * (card->sector_size / 0x2000),
                   fn_80244E94);
        break;
    }
}

s32 fn_80244F38(s32 channel)
{
    CARDControl *card;

    card = &lbl_80318360[channel];
    if (!EXISelect(channel, 0, 4)) {
        EXIUnlock(channel);
        return -3;
    }

    SetupTimeoutAlarm(card);

    if (!fn_80263884(channel, card->command, card->command_length, 1)) {
        EXIDeselect(channel);
        EXIUnlock(channel);
        return -3;
    }

    if (card->command[0] == 0x52 &&
        !fn_80263884(channel, (u8 *)card->work_area + 0x200,
                     card->latency, 1)) {
        EXIDeselect(channel);
        EXIUnlock(channel);
        return -3;
    }

    if (card->mode == 0xFFFFFFFF) {
        EXIDeselect(channel);
        EXIUnlock(channel);
        return 0;
    }

    if (!EXIDma(channel, card->buffer,
                card->command[0] == 0x52 ? 512 : 128,
                card->mode, fn_80244B0C)) {
        EXIDeselect(channel);
        EXIUnlock(channel);
        return -3;
    }

    return 0;
}
