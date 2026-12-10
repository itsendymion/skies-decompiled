typedef signed int s32;
typedef float f32;

typedef union EffectStateSlot {
    s32 integer;
    f32 real;
} EffectStateSlot;

enum EffectStateField {
    EFFECT_STATE_WORDS = 24,
    EFFECT_STATE_OWNER = 3,
    EFFECT_STATE_ENABLED = 4,
    EFFECT_STATE_MODE = 5,
    EFFECT_STATE_X = 6,
    EFFECT_STATE_Y = 7,
    EFFECT_STATE_Z = 8,
};

extern s32 light_bank2_masks[];
extern EffectStateSlot light_bank2[];

void light_bank2_set_point(s32 index, f32 x, f32 y, f32 z)
{
    if (index == 0) {
        return;
    }

    --index;
    light_bank2[index * EFFECT_STATE_WORDS + EFFECT_STATE_OWNER].integer =
        light_bank2_masks[index];
    light_bank2[index * EFFECT_STATE_WORDS + EFFECT_STATE_ENABLED].integer =
        1;
    light_bank2[index * EFFECT_STATE_WORDS + EFFECT_STATE_MODE].integer = 3;
    light_bank2[index * EFFECT_STATE_WORDS + EFFECT_STATE_X].real = x;
    light_bank2[index * EFFECT_STATE_WORDS + EFFECT_STATE_Y].real = y;
    light_bank2[index * EFFECT_STATE_WORDS + EFFECT_STATE_Z].real = z;
}
