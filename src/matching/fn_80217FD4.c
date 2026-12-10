extern void *sound_effect_play(int first, int second, int third);

void *sound_effect_play_wrapper(int first, int second, int third) {
    return sound_effect_play(first, second, third);
}
