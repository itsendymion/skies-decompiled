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
};

extern u32 light_bank1_masks[];
extern EffectStateSlot light_bank1[];

void light_bank1_set_point(s32 index, f32 x, f32 y, f32 z)
{
    if (index == 0) {
        return;
    }

    index--;
    light_bank1[index * EFFECT_STATE_WORDS + EFFECT_STATE_RESOURCE].word =
        light_bank1_masks[index];
    light_bank1[index * EFFECT_STATE_WORDS + EFFECT_STATE_MODE].integer = 1;
    light_bank1[index * EFFECT_STATE_WORDS + EFFECT_STATE_KIND].integer = 3;
    light_bank1[index * EFFECT_STATE_WORDS + EFFECT_STATE_X].real = x;
    light_bank1[index * EFFECT_STATE_WORDS + EFFECT_STATE_Y].real = y;
    light_bank1[index * EFFECT_STATE_WORDS + EFFECT_STATE_Z].real = z;
}
