typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef signed long long OSTime;
typedef int BOOL;

typedef struct OSContext OSContext;
typedef void (*SICallback)(s32 chan, u32 error, OSContext *context);
typedef void (*OSInterruptHandler)(s32 interrupt, OSContext *context);
typedef void (*SITypeCallback)(s32 chan, u32 type);

typedef struct OSAlarm OSAlarm;
typedef void (*OSAlarmHandler)(OSAlarm *alarm, OSContext *context);

struct OSAlarm {
    OSAlarm *previous;
    OSAlarm *next;
    OSTime fire;
    OSAlarmHandler handler;
    OSTime period;
    OSTime start;
};

typedef struct SIPacket {
    s32 chan;
    void *output;
    u32 outputBytes;
    void *input;
    u32 inputBytes;
    SICallback callback;
    OSTime fire;
} SIPacket;

typedef struct SIControl {
    s32 chan;
    u32 poll;
    u32 inputBytes;
    u8 *input;
    SICallback callback;
} SIControl;

/* The SDK keeps this version string immediately before the SI control state. */
static u8 lbl_802FC6F0[0x44] =
    "<< Dolphin SDK - SI\trelease build: Sep  5 2002 05:33:08 (0x2301) >>";
static SIControl Si = {-1, 0, 0, 0, 0};
static SIPacket Packet[4];
static OSAlarm Alarm[4];
static u32 Type[4] = {8, 8, 8, 8};
static OSTime TypeTime[4];
static OSTime XferTime[4];
static SITypeCallback TypeCallback[4][4];
static OSInterruptHandler RDSTHandler[4];
static BOOL InputBufferValid[4];
static u32 InputBuffer[4][2];
static volatile u32 InputBufferVcount[4];
static u8 SIBssTail[0x10];
static u32 lbl_80347C48;

extern u32 __OSBusClock : 0x800000F8;
extern volatile u32 __SIRegs[64] : 0xCC006400;
extern OSTime __OSGetSystemTime(void);
extern BOOL fn_80265A28(s32 chan, void *output, u32 outputBytes,
                        void *input, u32 inputBytes, SICallback callback);
extern void fn_802327A8(OSAlarm *alarm);
extern u32 fn_8023F81C(void);
extern BOOL fn_80265E48(s32 chan);
extern BOOL SITransfer(s32 chan, void *output, u32 outputBytes,
                       void *input, u32 inputBytes, SICallback callback,
                       OSTime delay);
extern void GetTypeCallback_802661D8(s32 chan, u32 error, OSContext *context);

/* SDK CompleteTransfer: shares the SI control state and timestamps with the interrupt handler. */
static inline void SIClearTCInterrupt(void) {
    u32 reg;

    reg = __SIRegs[13];
    reg |= 0x80000000;
    reg &= ~1U;
    __SIRegs[13] = reg;
}

u32 fn_802650DC(void) {
    u32 sr;
    u32 i;
    u32 rLen;
    u8 *input;

    sr = __SIRegs[14];
    SIClearTCInterrupt();
    if (Si.chan != -1) {
        XferTime[Si.chan] = __OSGetSystemTime();

        input = Si.input;
        rLen = Si.inputBytes / 4;
        for (i = 0; i < rLen; i++) {
            *(u32 *)input = __SIRegs[32 + i];
            input += 4;
        }

        rLen = Si.inputBytes & 3;
        if (rLen) {
            u32 temp = __SIRegs[32 + i];

            for (i = 0; i < rLen; i++) {
                *input++ = (u8)((temp >> ((3 - i) * 8)) & 0xFF);
            }
        }

        if (__SIRegs[13] & 0x20000000) {
            sr >>= 8 * (3 - Si.chan);
            sr &= 0xF;

            if ((sr & 8) && !(Type[Si.chan] & 0x80)) {
                Type[Si.chan] = 8;
            }
            if (sr == 0) {
                sr = 4;
            }
        } else {
            TypeTime[Si.chan] = __OSGetSystemTime();
            sr = 0;
        }

        Si.chan = -1;
    }

    return sr;
}

static inline BOOL SIIsChanBusy(s32 chan)
{
    return Packet[chan].chan != -1 || Si.chan == chan;
}

static inline void SITransferNext(s32 chan)
{
    int i;
    SIPacket *packet;

    for (i = 0; i < 4; i++) {
        chan++;
        chan %= 4;
        packet = &Packet[chan];

        if (packet->chan != -1) {
            if (packet->fire <= __OSGetSystemTime()) {
                if (fn_80265A28(packet->chan, packet->output,
                                packet->outputBytes, packet->input,
                                packet->inputBytes, packet->callback) != 0) {
                    fn_802327A8(&Alarm[chan]);
                    packet->chan = -1;
                }
                return;
            }
        }
    }
}

void SIInterruptHandler(s32 interrupt, OSContext *context)
{
    u32 reg;
    s32 chan;
    u32 sr;
    SICallback callback;
    int i;
    u32 vcount;
    u32 x;

    reg = __SIRegs[13];
    if ((reg & (1 << 31 | 1 << 30)) == (1 << 31 | 1 << 30)) {
        chan = Si.chan;
        sr = fn_802650DC();
        callback = Si.callback;
        Si.callback = 0;
        SITransferNext(chan);
        if (callback) {
            callback(chan, sr, context);
        }
        sr = __SIRegs[14];
        sr &= 0x0F000000 >> (chan << 3);
        __SIRegs[14] = sr;
        if (Type[chan] == 0x80 && !SIIsChanBusy(chan)) {
            SITransfer(chan, &lbl_80347C48, 1, &Type[chan], 3,
                       GetTypeCallback_802661D8,
                       (((__OSBusClock >> 2) / 125000) * 65) / 8);
        }
    }

    if ((reg & (1 << 28 | 1 << 27)) == (1 << 28 | 1 << 27)) {
        vcount = 1 + fn_8023F81C();
        x = (Si.poll & (0x3FF << 16)) >> 16;
        for (i = 0; i < 4; i++) {
            if (fn_80265E48(i)) {
                InputBufferVcount[i] = vcount;
            }
        }
        for (i = 0; i < 4; i++) {
            if ((Si.poll & (0x80000000 >> (24 + i))) != 0) {
                if (InputBufferVcount[i] == 0 ||
                    ((x >> 1) + InputBufferVcount[i]) < vcount) {
                    return;
                }
            }
        }
        for (i = 0; i < 4; i++) {
            InputBufferVcount[i] = 0;
        }
        for (i = 0; i < 4; i++) {
            if (RDSTHandler[i] != 0) {
                (*RDSTHandler[i])(interrupt, context);
            }
        }
    }
}
