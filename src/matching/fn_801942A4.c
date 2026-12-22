typedef signed int s32;
typedef signed char s8;
typedef unsigned int u32;

extern u32 event_flag_bits[];
extern s32 sound_mode_setting;
extern s8 settings_option_values[4];

static inline s32 flag_get(u32 n)
{
    return (event_flag_bits[n >> 5] >> (n & 0x1F)) & 1;
}

static inline u32 flag_test(u32 n)
{
    return event_flag_bits[n >> 5] & (1U << (n & 0x1F));
}

void settings_refresh_option_bytes(void)
{
    s32 set;

    settings_option_values[0] = sound_mode_setting != 0;
    set = flag_get(0x443);
    if (set) {
        settings_option_values[1] = 1;
    } else {
        settings_option_values[1] = 0;
    }
    if (flag_test(0x444)) {
        settings_option_values[2] = 0;
    } else {
        settings_option_values[2] = 1;
    }
    if (flag_test(0x445)) {
        settings_option_values[3] = 1;
    } else {
        settings_option_values[3] = 0;
    }
}
