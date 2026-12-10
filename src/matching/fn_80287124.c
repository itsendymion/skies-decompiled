#include "effect_slot_color.h"

extern EffectColorSlot light_bank1[];

void light_bank1_set_colour(s32 index, f32 red, f32 green, f32 blue)
{
    s32 offset;

    if (index == 0) {
        return;
    }

    offset = (index - 1) * (s32)sizeof(EffectColorSlot);
    EFFECT_SLOT_AT(light_bank1, offset)->alpha = 0xFF;
    SCALE_EFFECT_CHANNEL(red);
    SCALE_EFFECT_CHANNEL(green);
    SCALE_EFFECT_CHANNEL(blue);

    write_effect_slot_rgb(light_bank1, offset, red, green, blue);
}
