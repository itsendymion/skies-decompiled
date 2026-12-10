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

__declspec(section ".sdata") extern u32 lbl_803468F4;
extern PADStatus lbl_80318320[4];

static inline s8 ClampS8(s8 value, s8 origin)
{
    if (0 < origin) {
        s8 minimum = (s8)(-128 + origin);
        if (value < minimum) {
            value = minimum;
        }
    } else if (origin < 0) {
        s8 maximum = (s8)(127 + origin);
        if (maximum < value) {
            value = maximum;
        }
    }
    return value -= origin;
}

static inline u8 ClampU8(u8 value, u8 origin)
{
    if (value < origin) {
        value = origin;
    }
    return value -= origin;
}

void fn_80240FE4(s32 channel, PADStatus *status, u32 data[2])
{
    PADStatus *origin;

    status->button = (u16)((data[0] >> 16) & 0x3FFF);
    status->stick_x = (s8)(data[0] >> 8);
    status->stick_y = (s8)data[0];

    switch (lbl_803468F4 & 0x00000700) {
    case 0x00000000:
    case 0x00000500:
    case 0x00000600:
    case 0x00000700:
        status->substick_x = (s8)(data[1] >> 24);
        status->substick_y = (s8)(data[1] >> 16);
        status->trigger_l = (u8)(((data[1] >> 12) & 0x0F) << 4);
        status->trigger_r = (u8)(((data[1] >> 8) & 0x0F) << 4);
        status->analog_a = (u8)(((data[1] >> 4) & 0x0F) << 4);
        status->analog_b = (u8)((data[1] & 0x0F) << 4);
        break;
    case 0x00000100:
        status->substick_x = (s8)(((data[1] >> 28) & 0x0F) << 4);
        status->substick_y = (s8)(((data[1] >> 24) & 0x0F) << 4);
        status->trigger_l = (u8)(data[1] >> 16);
        status->trigger_r = (u8)(data[1] >> 8);
        status->analog_a = (u8)(((data[1] >> 4) & 0x0F) << 4);
        status->analog_b = (u8)((data[1] & 0x0F) << 4);
        break;
    case 0x00000200:
        status->substick_x = (s8)(((data[1] >> 28) & 0x0F) << 4);
        status->substick_y = (s8)(((data[1] >> 24) & 0x0F) << 4);
        status->trigger_l = (u8)(((data[1] >> 20) & 0x0F) << 4);
        status->trigger_r = (u8)(((data[1] >> 16) & 0x0F) << 4);
        status->analog_a = (u8)(data[1] >> 8);
        status->analog_b = (u8)data[1];
        break;
    case 0x00000300:
        status->substick_x = (s8)(data[1] >> 24);
        status->substick_y = (s8)(data[1] >> 16);
        status->trigger_l = (u8)(data[1] >> 8);
        status->trigger_r = (u8)data[1];
        status->analog_a = 0;
        status->analog_b = 0;
        break;
    case 0x00000400:
        status->substick_x = (s8)(data[1] >> 24);
        status->substick_y = (s8)(data[1] >> 16);
        status->trigger_l = 0;
        status->trigger_r = 0;
        status->analog_a = (u8)(data[1] >> 8);
        status->analog_b = (u8)data[1];
        break;
    }

    status->stick_x -= 128;
    status->stick_y -= 128;
    status->substick_x -= 128;
    status->substick_y -= 128;

    origin = &lbl_80318320[channel];
    status->stick_x = ClampS8(status->stick_x, origin->stick_x);
    status->stick_y = ClampS8(status->stick_y, origin->stick_y);
    status->substick_x =
        ClampS8(status->substick_x, origin->substick_x);
    status->substick_y =
        ClampS8(status->substick_y, origin->substick_y);
    status->trigger_l = ClampU8(status->trigger_l, origin->trigger_l);
    status->trigger_r = ClampU8(status->trigger_r, origin->trigger_r);
}
