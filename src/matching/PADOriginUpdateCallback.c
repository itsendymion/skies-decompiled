typedef unsigned int u32;
typedef int BOOL;

__declspec(section ".sdata") extern u32 lbl_80347ABC;
__declspec(section ".sdata") extern u32 lbl_80347AC8;
__declspec(section ".sdata") extern u32 lbl_80347ACC;
__declspec(section ".sdata") extern u32 lbl_80347AD0;

BOOL OSDisableInterrupts(void);
void OSRestoreInterrupts(BOOL enabled);
void fn_8023FBD0(int channel);
void fn_80265DDC(u32 channel_bits);
void fn_802374D0(int channel, u32 wireless_id);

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

void fn_8023FE38(int channel, u32 error, void *context)
{
    u32 channel_bit;

    channel_bit = 0x80000000U >> channel;
    if (!(lbl_80347ABC & channel_bit)) {
        return;
    }

    if (!(error & 0x0FU)) {
        fn_8023FBD0(channel);
    }

    if (error & 0x08U) {
        PADDisable(channel);
    }
}
