extern void sound_effect_play(int, int, int);

typedef signed char s8;

void ship_sound_event_post(s8 arg0, s8 arg1, int arg2) {
    sound_effect_play(arg2, arg0, arg1);
}
