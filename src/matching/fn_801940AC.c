typedef signed int s32;

extern s32 lbl_80307628[];
s32 rumble_channel_available(s32 value);

s32 settings_rumble_option_available(void) {
    s32 result = rumble_channel_available(0);
    s32 is_ready;

    if (result == 1) {
        is_ready = 1;
    } else {
        is_ready = 0;
    }
    lbl_80307628[2] = result;
    if (is_ready == 1) {
        return 1;
    }
    return 0;
}
