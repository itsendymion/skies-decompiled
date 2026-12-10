typedef signed char s8;

extern void sound_handle_fade_volume(void *object, int value, int mode);

void sound_handle_set_volume(void *object, int value) {
    if (object != 0) {
        s8 clamped = -126;

        if ((s8)value > -127) {
            clamped = (s8)value;
        }
        sound_handle_fade_volume(object, clamped, 0);
    }
}
