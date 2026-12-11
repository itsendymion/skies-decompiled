typedef unsigned short u16;
typedef signed int s32;

typedef struct FadeWavePrimaryStartState {
    u16 mode_00;
    u16 pad_02;
    float start_04;
    float end_08;
    char pad_0C[8];
    s32 step_14;
    s32 value_18;
} FadeWavePrimaryStartState;

extern float lbl_803493C8;
extern FadeWavePrimaryStartState fade_waves;

void fade_wave_primary_start(s32 value, s32 count, float start, float end) {
    fade_waves.mode_00 = 1;
    fade_waves.start_04 = start;
    fade_waves.end_08 = end;
    fade_waves.value_18 = value > 1 ? value : 1;

    if (count < 2) {
        fade_waves.end_08 = lbl_803493C8;
    } else {
        fade_waves.step_14 = 0x10000 / count;
    }
}
