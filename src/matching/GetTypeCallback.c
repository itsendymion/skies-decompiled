typedef signed int s32;
typedef unsigned int u32;
typedef unsigned short u16;
typedef signed long long OSTime;
typedef int BOOL;

typedef void (*SICallback)(s32 chan, u32 error, void *context);
typedef void (*SITypeAndStatusCallback)(s32 chan, u32 type);
typedef void (*OSAlarmHandler)(void *alarm, void *context);
typedef SITypeAndStatusCallback CallbackRow[4];

typedef struct SIPacket {
    s32 chan;
    void *output;
    u32 outputBytes;
    void *input;
    u32 inputBytes;
    SICallback callback;
    OSTime fire;
} SIPacket;

typedef struct OSAlarm {
    OSAlarmHandler handler;
    u32 tag;
    OSTime fire;
    struct OSAlarm *prev;
    struct OSAlarm *next;
    OSTime period;
    OSTime start;
} OSAlarm;

typedef struct SIState {
    SIPacket packet[4];
    OSAlarm alarm[4];
    OSTime typeTime[4];
    OSTime xferTime[4];
    CallbackRow typeCallback[4];
    void (*rdstHandler[4])(s32 interrupt, void *context);
    BOOL inputBufferValid[4];
    u32 inputBuffer[4][2];
    volatile u32 inputBufferVcount[4];
    u32 cmdFixDevice[4];
} SIState;

extern u32 Type_802FC748[4];
extern SIState Packet_8031D708;
extern u32 lbl_80347C50;

extern OSTime __OSGetSystemTime(void);
extern void fn_802374D0(s32 chan, u16 id);
extern u16 fn_8023744C(s32 chan);
extern BOOL SITransfer(s32 chan, void *output, u32 outputBytes, void *input,
                       u32 inputBytes, SICallback callback, OSTime delay);

static inline void CallTypeAndStatusCallback(
    SITypeAndStatusCallback callbacks[4], s32 chan, u32 type)
{
    SITypeAndStatusCallback callback;
    int i;

    for (i = 0; i < 4; ++i) {
        callback = callbacks[i];
        if (callback) {
            callbacks[i] = 0;
            callback(chan, type);
        }
    }
}

void GetTypeCallback_802661D8(s32 chan, u32 error, void *context)
{
    SIState *state = &Packet_8031D708;
    u32 type;
    u32 chanBit;
    BOOL fix;
    u32 id;

    Type_802FC748[chan] &= ~0x80;
    Type_802FC748[chan] |= error;
    state->typeTime[chan] = __OSGetSystemTime();

    type = Type_802FC748[chan];

    chanBit = 0x80000000 >> chan;
    fix = (BOOL)(lbl_80347C50 & chanBit);
    lbl_80347C50 &= ~chanBit;

    if ((error & 0xF)
        || (type & 0x18000000) != 0x08000000
        || !(type & 0x80000000)
        || (type & 0x04000000)) {
        fn_802374D0(chan, 0);
        CallTypeAndStatusCallback(
            ((CallbackRow *)((unsigned char *)state + 0x160))[chan], chan,
            Type_802FC748[chan]);
    } else {
        id = (u32)(fn_8023744C(chan) << 8);

        if (fix && (id & 0x00100000)) {
            u32 *command = (u32 *)((unsigned char *)state + (chan << 2));

            command += 124;

            *command = 0x4E000000 | (id & 0x00CFFF00) | 0x00100000;
            Type_802FC748[chan] = 0x80;
            SITransfer(chan, command, 3, &Type_802FC748[chan], 3,
                       GetTypeCallback_802661D8, 0);
            return;
        }

        if (type & 0x00100000) {
            if ((id & 0x00CFFF00) != (type & 0x00CFFF00)) {
                u32 *command;

                if (!(id & 0x00100000)) {
                    id = type & 0x00CFFF00;
                    id |= 0x00100000;
                    fn_802374D0(chan, (u16)(id >> 8));
                }

                command = (u32 *)((unsigned char *)state + (chan << 2));
                command += 124;
                *command = 0x4E000000 | id;
                Type_802FC748[chan] = 0x80;
                SITransfer(chan, command, 3, &Type_802FC748[chan], 3,
                           GetTypeCallback_802661D8, 0);
                return;
            }
        } else {
            if (type & 0x40000000) {
                u32 *command;

                id = type & 0x00CFFF00;
                id |= 0x00100000;
                fn_802374D0(chan, (u16)(id >> 8));

                command = (u32 *)((unsigned char *)state + (chan << 2));
                command += 124;
                *command = 0x4E000000 | id;
                Type_802FC748[chan] = 0x80;
                SITransfer(chan, command, 3, &Type_802FC748[chan], 3,
                           GetTypeCallback_802661D8, 0);
                return;
            }

            fn_802374D0(chan, 0);
        }

        CallTypeAndStatusCallback(
            ((CallbackRow *)((unsigned char *)state + 0x160))[chan], chan,
            Type_802FC748[chan]);
    }
}
