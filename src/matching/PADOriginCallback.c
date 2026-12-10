typedef signed char s8;
typedef unsigned char u8;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct PADStatus {
    u16 button;
    s8 stick_x;
    s8 stick_y;
    s8 substick_x;
    s8 substick_y;
    u8 trigger_l;
    u8 trigger_r;
    u8 analog_a;
    u8 analog_b;
    s8 error;
} PADStatus;

typedef void (*SITypeAndStatusCallback)(s32 channel, u32 type);

__declspec(section ".sdata") extern u32 lbl_80347ABC;
__declspec(section ".sdata") extern s32 lbl_803468EC;
__declspec(section ".sdata") extern u32 lbl_803468F4;
extern u32 lbl_80347AC0;
extern PADStatus lbl_80318320[4];

extern int __cntlzw(u32 value);
extern void fn_8023FBD0(s32 channel);
extern u32 fn_80265F1C(s32 channel, u32 response[2]);
extern void fn_80265CB0(s32 channel, u32 command);
extern void fn_80265D40(u32 channel_bits);
extern u32 fn_80266634(s32 channel, SITypeAndStatusCallback callback);
extern void fn_8023FFD0(s32 channel, u32 type);
extern void *memset(void *destination, int value, u32 length);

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

void fn_8023FD74(s32 channel, u32 error, void *context)
{
    if (!(error & 0x0FU)) {
        fn_8023FBD0(lbl_803468EC);
        PADEnable(lbl_803468EC);
    }
    DoReset();
}
