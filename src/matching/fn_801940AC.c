typedef signed int s32;

extern s32 rumble_option_probe[];
s32 rumble_channel_available(s32 value);

s32 settings_rumble_option_available(void) {
    s32 result = rumble_channel_available(0);
    s32 is_ready;

    if (result == 1) {
        is_ready = 1;
    } else {
        is_ready = 0;
    }
    rumble_option_probe[2] = result;
    if (is_ready == 1) {
        return 1;
    }
    return 0;
}
