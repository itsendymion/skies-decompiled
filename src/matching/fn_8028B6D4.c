#include "effect_slot_color.h"

extern EffectColorSlot light_bank2[];

void light_bank2_set_colour(s32 index, f32 red, f32 green, f32 blue)
{
    s32 offset;

    if (index == 0) {
        return;
    }

    offset = (index - 1) * (s32)sizeof(EffectColorSlot);
    EFFECT_SLOT_AT(light_bank2, offset)->alpha = 0xFF;
    SCALE_EFFECT_CHANNEL(red);
    SCALE_EFFECT_CHANNEL(green);
    {
        f32 scale = 128.0f;
        blue *= scale;
        if (blue > scale) {
            blue = 255.0f;
        }
    }

    write_effect_slot_rgb(light_bank2, offset, red, green, blue);
}
