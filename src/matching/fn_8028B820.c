typedef signed int s32;
typedef float f32;

typedef union EffectStateSlot {
    s32 integer;
    f32 real;
} EffectStateSlot;

enum EffectStateLayout {
    EFFECT_STATE_WORDS = 24,
    EFFECT_STATE_MODE = 4,
    EFFECT_STATE_COUNT = 8,
};

extern EffectStateSlot light_bank2[];

void light_bank2_switch(s32 index, s32 mode)
{
    s32 state_index;

    if (index != 0) {
        light_bank2[(index - 1) * EFFECT_STATE_WORDS + EFFECT_STATE_MODE].integer = mode;
        return;
    }

    for (state_index = 0; state_index < EFFECT_STATE_COUNT; state_index++) {
        light_bank2[state_index * EFFECT_STATE_WORDS + EFFECT_STATE_MODE].integer = mode;
    }
}
