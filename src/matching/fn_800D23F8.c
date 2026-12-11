typedef unsigned short u16;
typedef signed int s32;

typedef struct FadeWaveSecondaryStartState {
    u16 pad_00;
    u16 mode_02;
    char pad_04[0x18];
    float start_1C;
    float end_20;
    char pad_24[8];
    s32 step_2C;
    s32 value_30;
} FadeWaveSecondaryStartState;

extern float lbl_803493C8;
extern FadeWaveSecondaryStartState fade_waves;

void fade_wave_secondary_start(s32 value, s32 count, float start, float end) {
    fade_waves.mode_02 = 1;
    fade_waves.start_1C = start;
    fade_waves.end_20 = end;
    fade_waves.value_30 = value > 1 ? value : 1;

    if (count < 2) {
        fade_waves.end_20 = lbl_803493C8;
    } else {
        fade_waves.step_2C = 0x10000 / count;
    }
}
