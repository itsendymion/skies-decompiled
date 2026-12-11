typedef struct SoundEffectStartKeepState {
    unsigned char pad[0x157C];
    void *value;
} SoundEffectStartKeepState;

extern SoundEffectStartKeepState field_script_state;
extern void *sound_effect_play(int first, int second, int third);

void sound_effect_start_keep(int first, int second, int third)
{
    void *value = sound_effect_play(first, second, third);

    if (value != 0) {
        field_script_state.value = value;
    } else {
        field_script_state.value = 0;
    }
}
