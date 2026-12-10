typedef signed int s32;
typedef unsigned int u32;
typedef signed long long s64;
typedef int BOOL;

typedef void (*SICallback)(s32 channel, u32 error, void *context);

typedef struct OSAlarm OSAlarm;
typedef void (*OSAlarmHandler)(OSAlarm *alarm, void *context);

struct OSAlarm {
    OSAlarm *previous;
    OSAlarm *next;
    s64 fire;
    OSAlarmHandler handler;
    s64 period;
    s64 start;
};

typedef struct SIPacket {
    s32 channel;
    void *output;
    u32 outputBytes;
    void *input;
    u32 inputBytes;
    SICallback callback;
    s64 fire;
} SIPacket;

typedef struct SIStorage {
    SIPacket packets[4];
    OSAlarm alarms[4];
    s64 typeTime[4];
    s64 transferTime[4];
    void (*typeCallbacks[4][4])(s32 channel, u32 type);
    void (*pollingHandlers[4])(s32 interrupt, void *context);
    BOOL inputBufferValid[4];
    u32 inputBuffer[4][2];
} SIStorage;

extern SIStorage Packet_8031D708;
extern OSAlarm lbl_8031D788[4];
extern volatile u32 __SIRegs[64] : 0xCC006400;
extern u32 Type_802FC748[4];

extern u32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(u32 enabled);
extern u32 fn_80265C34(s32 channel);
extern BOOL fn_80265A28(s32 channel, void *output, u32 outputBytes,
                       void *input, u32 inputBytes, SICallback callback);

static inline u32 SIGetStatusInline(s32 channel) {
    u32 enabled;
    u32 status;

    enabled = OSDisableInterrupts();
    status = __SIRegs[14];
    status >>= (3 - channel) * 8;
    if (status & 8) {
        if (!(Type_802FC748[channel] & 0x80)) {
            Type_802FC748[channel] = 8;
        }
    }
    OSRestoreInterrupts(enabled);
    return status;
}

BOOL fn_80265E48(s32 channel) {
    SIStorage *storage = &Packet_8031D708;
    u32 status;

    status = SIGetStatusInline(channel);
    if (status & 0x20) {
        storage->inputBuffer[channel][0] = __SIRegs[3 * channel + 1];
        storage->inputBuffer[channel][1] = __SIRegs[3 * channel + 2];
        storage->inputBufferValid[channel] = 1;
        return 1;
    }
    return 0;
}

BOOL fn_80265F1C(s32 channel, void *data) {
    SIStorage *storage = &Packet_8031D708;
    BOOL valid;
    u32 enabled;

    enabled = OSDisableInterrupts();
    if (fn_80265C34(channel) & 0x20) {
        storage->inputBuffer[channel][0] = __SIRegs[3 * channel + 1];
        storage->inputBuffer[channel][1] = __SIRegs[3 * channel + 2];
        storage->inputBufferValid[channel] = 1;
    }
    valid = storage->inputBufferValid[channel];
    storage->inputBufferValid[channel] = 0;
    if (valid) {
        ((u32 *)data)[0] = storage->inputBuffer[channel][0];
        ((u32 *)data)[1] = storage->inputBuffer[channel][1];
    }
    OSRestoreInterrupts(enabled);
    return valid;
}

void fn_80265FE0(OSAlarm *alarm, void *context) {
    SIStorage *storage = &Packet_8031D708;
    s32 channel = alarm - lbl_8031D788;
    SIPacket *packet = &storage->packets[channel];

    if (packet->channel != -1 &&
        fn_80265A28(packet->channel, packet->output, packet->outputBytes,
                    packet->input, packet->inputBytes, packet->callback)) {
        packet->channel = -1;
    }
}
