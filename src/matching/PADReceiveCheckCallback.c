typedef unsigned int u32;
typedef signed long long s64;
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

typedef void (*SITransferCallback)(int channel, u32 error, void *context);

__declspec(section ".sdata") extern u32 lbl_80346900;
__declspec(section ".sdata") extern u32 lbl_80347ABC;
__declspec(section ".sdata") extern u32 lbl_80347AC8;
__declspec(section ".sdata") extern u32 lbl_80347ACC;
__declspec(section ".sdata") extern u32 lbl_80347AD0;
extern PADStatus lbl_80318320[4];

BOOL OSDisableInterrupts(void);
void OSRestoreInterrupts(BOOL enabled);
void fn_8023FE38(int channel, u32 error, void *context);
void fn_80265DDC(u32 channel_bits);
void fn_802374D0(int channel, u32 wireless_id);
BOOL SITransfer(int channel, void *output, u32 output_bytes, void *input,
                u32 input_bytes, SITransferCallback callback, s64 delay);

static inline void PADDisable(int channel)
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

void fn_802402FC(int channel, u32 type)
{
    u32 error;
    u32 channel_bit;

    channel_bit = 0x80000000U >> channel;
    if (!(lbl_80347ABC & channel_bit)) {
        return;
    }

    error = type & 0xFFU;
    type &= ~0xFFU;

    lbl_80347AC8 &= ~channel_bit;
    lbl_80347ACC &= ~channel_bit;

    if (!(error & 0x0F) && (type & 0x80000000) &&
        (type & 0x00100000) && (type & 0x40000000) &&
        !(type & 0x04000000) && !(type & 0x00080000) &&
        !(type & 0x00040000)) {
        SITransfer(channel, &lbl_80346900, 1, &lbl_80318320[channel], 10,
                   fn_8023FE38, 0);
    } else {
        PADDisable(channel);
    }
}
