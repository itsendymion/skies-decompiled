typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef union EffectStateSlot {
    s32 integer;
    u32 word;
    f32 real;
} EffectStateSlot;

enum EffectStateLayout {
    EFFECT_STATE_WORDS = 24,
    EFFECT_STATE_RESOURCE = 3,
    EFFECT_STATE_MODE = 4,
    EFFECT_STATE_KIND = 5,
    EFFECT_STATE_X = 6,
    EFFECT_STATE_Y = 7,
    EFFECT_STATE_Z = 8,
    EFFECT_STATE_SCALE = 19,
    EFFECT_STATE_RATE = 20,
    EFFECT_STATE_DEFAULT_SCALE = 21,
    EFFECT_STATE_DEFAULT_RATE = 22,
    EFFECT_STATE_ENABLED = 23,
    EFFECT_STATE_VALUE = 24,
    EFFECT_STATE_INACTIVE = 25,
};

extern u32 light_bank2_masks[];
extern EffectStateSlot light_bank2[];

void light_bank2_set_directional(s32 index, f32 x, f32 y, f32 z)
{
    if (index == 0) {
        return;
    }

    index--;
    light_bank2[index * EFFECT_STATE_WORDS + EFFECT_STATE_RESOURCE].word =
        light_bank2_masks[index];
    light_bank2[index * EFFECT_STATE_WORDS + EFFECT_STATE_MODE].integer = 1;
    light_bank2[index * EFFECT_STATE_WORDS + EFFECT_STATE_KIND].integer = 0;
    light_bank2[index * EFFECT_STATE_WORDS + EFFECT_STATE_X].real =
        -x * 1048576.0f;
    light_bank2[index * EFFECT_STATE_WORDS + EFFECT_STATE_Y].real =
        -y * 1048576.0f;
    light_bank2[index * EFFECT_STATE_WORDS + EFFECT_STATE_Z].real =
        -z * 1048576.0f;
    light_bank2[index * EFFECT_STATE_WORDS + EFFECT_STATE_SCALE].real = 0.0f;
    light_bank2[index * EFFECT_STATE_WORDS + EFFECT_STATE_RATE].real =
        1048576.0f;
    light_bank2[index * EFFECT_STATE_WORDS +
                 EFFECT_STATE_DEFAULT_SCALE].real = 1.0f;
    light_bank2[index * EFFECT_STATE_WORDS +
                 EFFECT_STATE_DEFAULT_RATE].real = 0.99999f;
    light_bank2[index * EFFECT_STATE_WORDS + EFFECT_STATE_ENABLED].integer = 3;
    light_bank2[index * EFFECT_STATE_WORDS + EFFECT_STATE_VALUE].real = 0.0f;
    light_bank2[index * EFFECT_STATE_WORDS + EFFECT_STATE_INACTIVE].integer = 0;
}
