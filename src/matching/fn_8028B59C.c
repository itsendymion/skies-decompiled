typedef signed int s32;
typedef float f32;

typedef union EffectStateSlot {
    s32 integer;
    f32 real;
} EffectStateSlot;

enum EffectStateField {
    EFFECT_STATE_SCALE = 19,
    EFFECT_STATE_RATE,
    EFFECT_STATE_DEFAULT_SCALE,
    EFFECT_STATE_DEFAULT_RATE,
    EFFECT_STATE_ENABLED,
    EFFECT_STATE_VALUE,
    EFFECT_STATE_INACTIVE,
};

extern EffectStateSlot light_bank2[];

void light_bank2_set_range(s32 index, f32 scale, f32 rate) {
    EffectStateSlot* state;

    if (index == 0) {
        return;
    }

    index--;
    state = light_bank2 + index * 24;
    state[EFFECT_STATE_SCALE].real = scale;
    state[EFFECT_STATE_RATE].real = rate;
    state[EFFECT_STATE_DEFAULT_SCALE].real = 1.0f;
    state[EFFECT_STATE_DEFAULT_RATE].real = 0.1f;
    state[EFFECT_STATE_ENABLED].integer = 1;
    state[EFFECT_STATE_VALUE].real = 0.0f;
    state[EFFECT_STATE_INACTIVE].integer = 0;
}
