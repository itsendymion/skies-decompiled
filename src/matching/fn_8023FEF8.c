typedef signed int s32;
typedef unsigned int u32;

__declspec(section ".sdata") extern u32 lbl_80347ABC;
__declspec(section ".sdata") extern s32 lbl_803468EC;
__declspec(section ".sdata") extern u32 lbl_80347AC8;
__declspec(section ".sdata") extern u32 lbl_803468F4;
extern u32 lbl_80347AC0;

extern u32 fn_80265F1C(s32 channel, u32 response[2]);
extern void fn_80265CB0(s32 channel, u32 command);
extern void fn_80265D40(u32 channel_bits);
extern void fn_80266634(s32 channel, void (*callback)(s32, u32));
extern void fn_8023FFD0(s32 channel, u32 type);
extern int __cntlzw(u32 value);
extern void *memset(void *destination, int value, u32 length);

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

extern PADStatus lbl_80318320[4];

static inline void PADEnable(s32 channel)
{
    u32 channel_bit;
    u32 response[2];

    channel_bit = 0x80000000U >> channel;
    lbl_80347ABC |= channel_bit;
    fn_80265F1C(channel, response);
    fn_80265CB0(channel, lbl_803468F4 | 0x00400000U);
    fn_80265D40(lbl_80347ABC);
}

static inline void DoReset(void)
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

void fn_8023FEF8(s32 channel, u32 error, void *context)
{
    u32 channel_bit;

    if (!(error & 0x0FU)) {
        PADEnable(lbl_803468EC);
        channel_bit = 0x80000000U >> lbl_803468EC;
        lbl_80347AC8 |= channel_bit;
    }
    DoReset();
}
