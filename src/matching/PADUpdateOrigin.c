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

__declspec(section ".sdata") extern u32 lbl_803468F0;
__declspec(section ".sdata") extern u32 lbl_803468F4;
extern PADStatus lbl_80318320[4];

u32 SIGetType(s32 channel);

void fn_8023FBD0(s32 channel)
{
    PADStatus *origin;
    u32 channel_bit = 0x80000000U >> channel;

    origin = &lbl_80318320[channel];
    switch (lbl_803468F4 & 0x00000700U) {
    case 0x00000000U:
    case 0x00000500U:
    case 0x00000600U:
    case 0x00000700U:
        origin->trigger_l &= ~15;
        origin->trigger_r &= ~15;
        origin->analog_a &= ~15;
        origin->analog_b &= ~15;
        break;
    case 0x00000100U:
        origin->substick_x &= ~15;
        origin->substick_y &= ~15;
        origin->analog_a &= ~15;
        origin->analog_b &= ~15;
        break;
    case 0x00000200U:
        origin->substick_x &= ~15;
        origin->substick_y &= ~15;
        origin->trigger_l &= ~15;
        origin->trigger_r &= ~15;
        break;
    case 0x00000300U:
        break;
    case 0x00000400U:
        break;
    }

    origin->stick_x -= 128;
    origin->stick_y -= 128;
    origin->substick_x -= 128;
    origin->substick_y -= 128;

    if (lbl_803468F0 & channel_bit) {
        if (64 < origin->stick_x &&
            (SIGetType(channel) & 0xFFFF0000U) == 0x09000000U) {
            origin->stick_x = 0;
        }
    }
}
