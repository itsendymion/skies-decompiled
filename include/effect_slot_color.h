#ifndef EFFECT_SLOT_COLOR_H
#define EFFECT_SLOT_COLOR_H

#include "effect_color.h"

typedef struct EffectColorSlot {
    u8 pad_00[0x48];
    u8 red;
    u8 green;
    u8 blue;
    u8 alpha;
    u8 pad_4C[0x14];
} EffectColorSlot;

#define EFFECT_SLOT_AT(bank, offset) ((EffectColorSlot *)((u8 *)(bank) + (offset)))

static inline void write_effect_slot_rgb(EffectColorSlot *bank, s32 offset, f32 red, f32 green, f32 blue)
{
    EffectColorSlot *slot = EFFECT_SLOT_AT(bank, offset);

    slot->red = red;
    slot->green = green;
    slot->blue = blue;
}

#endif
