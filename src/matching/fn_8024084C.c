typedef signed int s32;
typedef unsigned int u32;
typedef int BOOL;

typedef struct PADStatus {
    unsigned short button;
    signed char stick_x;
    signed char stick_y;
    signed char substick_x;
    signed char substick_y;
    unsigned char trigger_l;
    unsigned char trigger_r;
    unsigned char analog_a;
    unsigned char analog_b;
    signed char error;
} PADStatus;

typedef void (*PADStatusCallback)(s32 channel, PADStatus *status, u32 data[2]);
typedef void (*SITransferCallback)(s32 channel, u32 error, void *context);

__declspec(section ".sdata") extern s32 lbl_803468EC;
__declspec(section ".sdata") extern u32 lbl_803468F8;
__declspec(section ".sdata") extern PADStatusCallback lbl_803468FC;
__declspec(section ".sdata") extern u32 lbl_80346900;
__declspec(section ".sdata") extern u32 lbl_80347ABC;
__declspec(section ".sdata") extern u32 lbl_80347AC0;
__declspec(section ".sdata") extern u32 lbl_80347AC4;
__declspec(section ".sdata") extern u32 lbl_80347AC8;
__declspec(section ".sdata") extern u32 lbl_80347ACC;
__declspec(section ".sdata") extern u32 lbl_80347AD0;
extern PADStatus lbl_80318320[4];

extern BOOL OSDisableInterrupts(void);
extern void OSRestoreInterrupts(BOOL enabled);
extern void fn_80265DDC(u32 channel_bits);
extern s32 fn_802650A0(s32 channel);
extern u32 fn_80265C34(s32 channel);
extern BOOL fn_80265F1C(s32 channel, u32 response[2]);
extern u32 SIGetType(s32 channel);
extern void fn_802374D0(s32 channel, u32 wireless_id);
extern void fn_8023FE38(s32 channel, u32 error, void *context);
extern void fn_802402FC(s32 channel, u32 type);
extern void fn_80266634(s32 channel, void (*callback)(s32, u32));
extern void fn_8023FFD0(s32 channel, u32 type);
extern int __cntlzw(u32 value);
extern BOOL SITransfer(s32 channel, void *output, u32 output_bytes,
                       void *input, u32 input_bytes,
                       SITransferCallback callback, long long delay);
extern void *memset(void *destination, int value, u32 length);

static inline void PADDoReset(void)
{
    u32 channel_bit;

    lbl_803468EC = __cntlzw(lbl_80347AC0);
    if (lbl_803468EC != 32) {
        channel_bit = 0x80000000U >> lbl_803468EC;
        lbl_80347AC0 &= ~channel_bit;
        memset(&lbl_80318320[lbl_803468EC], 0, sizeof(PADStatus));
        fn_80266634(lbl_803468EC, fn_8023FFD0);
    }
}

static inline void PADReset(u32 reset_mask)
{
    BOOL enabled;
    u32 enabled_bits;

    enabled = OSDisableInterrupts();
    reset_mask |= lbl_80347AD0;
    lbl_80347AD0 = 0;
    reset_mask &= ~(lbl_80347AC8 | lbl_80347ACC);
    lbl_80347AC0 |= reset_mask;
    enabled_bits = lbl_80347AC0 & lbl_80347ABC;
    lbl_80347ABC &= ~reset_mask;
    if (lbl_803468F8 == 4) {
        lbl_80347AC4 |= reset_mask;
    }
    fn_80265DDC(enabled_bits);
    if (lbl_803468EC == 32) {
        PADDoReset();
    }
    OSRestoreInterrupts(enabled);
}

static inline void PADDisable(s32 channel)
{
    BOOL enabled;
    u32 channel_bit;

    enabled = OSDisableInterrupts();
    channel_bit = 0x80000000U >> channel;
    fn_80265DDC(channel_bit);
    lbl_80347ABC &= ~channel_bit;
    lbl_80347AC8 &= ~channel_bit;
    lbl_80347ACC &= ~channel_bit;
    lbl_80347AD0 &= ~channel_bit;
    fn_802374D0(channel, 0);
    OSRestoreInterrupts(enabled);
}

u32 fn_8024084C(PADStatus *status)
{
    BOOL level;
    s32 channel;
    u32 response[2];
    u32 channel_bit;
    u32 si_status;
    s32 channel_shift;
    u32 motor_bits;
    u32 type;

    level = OSDisableInterrupts();
    motor_bits = 0;
    channel = 0;
    while (channel < 4) {
        channel_bit = 0x80000000U >> channel;
        channel_shift = 8 * (3 - channel);
        if (lbl_80347AD0 & channel_bit) {
            PADReset(0);
            status->error = -2;
            memset(status, 0, 10);
        } else if ((lbl_80347AC0 & channel_bit) || lbl_803468EC == channel) {
            status->error = -2;
            memset(status, 0, 10);
        } else if (!(lbl_80347ABC & channel_bit)) {
            status->error = -1;
            memset(status, 0, 10);
        } else if (fn_802650A0(channel)) {
            status->error = -3;
            memset(status, 0, 10);
        } else {
            si_status = fn_80265C34(channel);
            if (si_status & 0x8U) {
                fn_80265F1C(channel, response);
                if (lbl_80347AC8 & channel_bit) {
                    status->error = 0;
                    memset(status, 0, 10);
                    if (!(lbl_80347ACC & channel_bit)) {
                        lbl_80347ACC |= channel_bit;
                        fn_80266634(channel, fn_802402FC);
                    }
                } else {
                    PADDisable(channel);
                    status->error = -1;
                    memset(status, 0, 10);
                }
            } else {
                type = SIGetType(channel);
                if (!(type & 0x20000000U)) {
                    motor_bits |= channel_bit;
                }
                if (!fn_80265F1C(channel, response)) {
                    status->error = -3;
                    memset(status, 0, 10);
                    goto next_channel;
                }
                if (response[0] & 0x80000000U) {
                    status->error = -3;
                    memset(status, 0, 10);
                    goto next_channel;
                }
                lbl_803468FC(channel, status, response);
                if (status->button & 0x2000) {
                    status->error = -3;
                    memset(status, 0, 10);
                    SITransfer(channel, &lbl_80346900, 1,
                               &lbl_80318320[channel], 10,
                               fn_8023FE38, 0);
                } else {
                    status->error = 0;
                    status->button &= ~0x80;
                }
            }
        }
next_channel:
        channel++;
        status++;
    }
    OSRestoreInterrupts(level);
    return motor_bits;
}
