typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef signed long long s64;
typedef int BOOL;

typedef void (*SICallback)(s32 chan, u32 error, void *context);
typedef struct OSAlarm {
    unsigned char storage[0x28];
} OSAlarm;
typedef void (*OSAlarmHandler)(OSAlarm *alarm, void *context);

typedef struct SIPacket {
    s32 chan;
    void *output;
    u32 outputBytes;
    void *input;
    u32 inputBytes;
    SICallback callback;
    s64 fire;
} SIPacket;

typedef struct SIStorage {
    SIPacket packet[4];
    OSAlarm alarm[4];
    s64 typeTime[4];
    s64 xferTime[4];
} SIStorage;

typedef struct SIControl {
    s32 chan;
    u32 poll;
    u32 inputBytes;
    void *input;
    SICallback callback;
} SIControl;

extern SIStorage Packet_8031D708;
extern SIControl Si_802FC734;
extern BOOL OSDisableInterrupts(void);
extern void OSRestoreInterrupts(BOOL enabled);
extern s64 __OSGetSystemTime(void);
extern void OSSetAlarm(OSAlarm *alarm, s64 delay, OSAlarmHandler handler);
extern BOOL fn_80265A28(s32 chan, void *output, u32 outputBytes,
                       void *input, u32 inputBytes, SICallback callback);
extern void fn_80265FE0(OSAlarm *alarm, void *context);

BOOL SITransfer(s32 chan, void *output, u32 outputBytes, void *input,
                u32 inputBytes, SICallback callback, s64 delay)
{
    BOOL enabled;
    SIStorage *storage = &Packet_8031D708;
    SIPacket *packet = &storage->packet[chan];
    s64 now;
    s64 fire;

    enabled = OSDisableInterrupts();
    if (packet->chan != -1 || Si_802FC734.chan == chan) {
        OSRestoreInterrupts(enabled);
        return 0;
    }

    now = __OSGetSystemTime();
    if (delay == 0) {
        fire = now;
    } else {
        fire = delay + storage->xferTime[chan];
    }

    if (now < fire) {
        OSAlarm *alarm;

        delay = fire - now;
        alarm = (OSAlarm *)((u8 *)storage + chan * sizeof(OSAlarm));
        OSSetAlarm((OSAlarm *)((u8 *)alarm + 0x80), delay, fn_80265FE0);
    } else if (fn_80265A28(chan, output, outputBytes, input, inputBytes,
                          callback)) {
        OSRestoreInterrupts(enabled);
        return 1;
    }

    packet->chan = chan;
    packet->output = output;
    packet->outputBytes = outputBytes;
    packet->input = input;
    packet->inputBytes = inputBytes;
    packet->callback = callback;
    packet->fire = fire;

    OSRestoreInterrupts(enabled);
    return 1;
}
