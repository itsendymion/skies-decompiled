typedef unsigned short u16;
typedef signed int s32;

typedef struct FadeWavePrimaryStartBoundedState {
    u16 mode_00;
    u16 pad_02;
    float start_04;
    float pad_08;
    float end_0C;
    s32 value_10;
    s32 step_14;
} FadeWavePrimaryStartBoundedState;

extern float lbl_80349408;
extern FadeWavePrimaryStartBoundedState fade_waves;

void fade_wave_primary_start_bounded(s32 value, s32 count, float start, float end) {
    if (lbl_80349408 > end && count > 1) {
        fade_waves.mode_00 = 2;
        fade_waves.start_04 = start;
        fade_waves.end_0C = end;
        fade_waves.value_10 = value;
        fade_waves.step_14 = 0x10000 / count;
    } else {
        fade_waves.mode_00 = 0;
    }
}
