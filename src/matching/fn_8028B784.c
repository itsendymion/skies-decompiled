#include "effect_color.h"

extern EffectColorState light_bank2;

static inline EffectColorState *effect_state(void)
{
    return &light_bank2;
}

void light_bank2_set_ambient(f32 red, f32 green, f32 blue)
{
    s32 red_component;

    effect_state()->alpha_33F = 0xFF;
    SCALE_EFFECT_CHANNEL(red);
    SCALE_EFFECT_CHANNEL(green);
    SCALE_EFFECT_CHANNEL(blue);

    red_component = (s32)red;
    write_effect_rgb(effect_state(), red_component, (s32)green, (s32)blue);
}
