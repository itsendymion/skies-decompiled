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

void fn_80240CFC(s32 channel, PADStatus *status, u32 data[2])
{
    status->button = 0;
    status->button |= ((data[0] >> 16) & 0x0008) ? 0x0100 : 0;
    status->button |= ((data[0] >> 16) & 0x0020) ? 0x0200 : 0;
    status->button |= ((data[0] >> 16) & 0x0100) ? 0x0400 : 0;
    status->button |= ((data[0] >> 16) & 0x0001) ? 0x0800 : 0;
    status->button |= ((data[0] >> 16) & 0x0010) ? 0x1000 : 0;
    status->stick_x = (s8)(data[1] >> 16);
    status->stick_y = (s8)(data[1] >> 24);
    status->substick_x = (s8)data[1];
    status->substick_y = (s8)(data[1] >> 8);
    status->trigger_l = (u8)(data[0] >> 8);
    status->trigger_r = (u8)data[0];
    status->analog_a = 0;
    status->analog_b = 0;
    if (170 <= status->trigger_l) {
        status->button |= 0x0040;
    }
    if (170 <= status->trigger_r) {
        status->button |= 0x0020;
    }
    status->stick_x -= 128;
    status->stick_y -= 128;
    status->substick_x -= 128;
    status->substick_y -= 128;
}

void fn_80240E70(s32 channel, PADStatus *status, u32 data[2])
{
    status->button = 0;
    status->button |= ((data[0] >> 16) & 0x0080) ? 0x0100 : 0;
    status->button |= ((data[0] >> 16) & 0x0100) ? 0x0200 : 0;
    status->button |= ((data[0] >> 16) & 0x0020) ? 0x0400 : 0;
    status->button |= ((data[0] >> 16) & 0x0010) ? 0x0800 : 0;
    status->button |= ((data[0] >> 16) & 0x0200) ? 0x1000 : 0;
    status->stick_x = (s8)(data[1] >> 16);
    status->stick_y = (s8)(data[1] >> 24);
    status->substick_x = (s8)data[1];
    status->substick_y = (s8)(data[1] >> 8);
    status->trigger_l = (u8)(data[0] >> 8);
    status->trigger_r = (u8)data[0];
    status->analog_a = 0;
    status->analog_b = 0;
    if (170 <= status->trigger_l) {
        status->button |= 0x0040;
    }
    if (170 <= status->trigger_r) {
        status->button |= 0x0020;
    }
    status->stick_x -= 128;
    status->stick_y -= 128;
    status->substick_x -= 128;
    status->substick_y -= 128;
}
