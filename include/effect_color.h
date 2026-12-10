#ifndef EFFECT_COLOR_H
#define EFFECT_COLOR_H

typedef float f32;
typedef signed int s32;
typedef unsigned char u8;

typedef struct EffectColorState {
    u8 pad_000[0x33C];
    u8 red_33C;
    u8 green_33D;
    u8 blue_33E;
    u8 alpha_33F;
} EffectColorState;

/* The two banks scale each channel and clamp only its upper bound. */
#define SCALE_EFFECT_CHANNEL(channel) do {          \
    f32 limit = 255.0f;                             \
    f32 scale = 128.0f;                             \
    (channel) *= scale;                             \
    if ((channel) > limit) {                        \
        (channel) = limit;                          \
    }                                               \
} while (0)

static inline void write_effect_rgb(EffectColorState *state, s32 red, s32 green, s32 blue)
{
    state->red_33C = red;
    state->green_33D = green;
    state->blue_33E = blue;
}

#endif
