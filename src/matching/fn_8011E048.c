typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

typedef struct StreakLightFalloffVertex {
    u8 pad_00[0x0C];
    u32 color;
} StreakLightFalloffVertex;

typedef struct StreakLightFalloffLight {
    u32 flags;
    f32 x;
    f32 y;
    u8 pad_0C[0x38];
    f32 inner_radius;
    f32 outer_radius;
    u8 pad_4C[0x40];
    StreakLightFalloffVertex vertices[4];
    u8 pad_CC[4];
    s32 alpha;
    s32 alpha_min;
} StreakLightFalloffLight;

extern double __fabs(double value);
#include "msl_sqrtf.h"

f32 streak_light_falloff(StreakLightFalloffLight *light, f32 x, f32 y)
{
    f32 dx;
    f32 dy;
    double squared;
    f32 length;
    f32 distance;
    f32 inner;
    f32 outer;
    f32 ratio;
    s32 alpha_min;
    u32 color;

    dx = x - light->x;
    dy = y - light->y;
    squared = __fabs(dx * dx + dy * dy);
    length = sqrtf((f32)squared);
    distance = length;
    inner = light->inner_radius;
    outer = light->outer_radius;
    if (length < 0.025f) {
        distance = 0.0f;
    }
    if (distance >= outer) {
        return 0.0f;
    }
    if (distance <= inner) {
        ratio = distance / inner;
        if (light->flags & 0x100) {
            color = light->vertices[0].color & 0x00FFFFFF;
            if (light->flags & 0x200) {
                alpha_min = light->alpha_min;
                color |= (alpha_min
                          + (s32)((1.0f - ratio)
                                  * (f32)(light->alpha - alpha_min)))
                         << 24;
            } else {
                color |= ((s32)((f32)light->alpha * (1.0f - ratio))) << 24;
            }
            light->vertices[3].color = color;
            light->vertices[2].color = color;
            light->vertices[1].color = color;
            light->vertices[0].color = color;
            light->flags |= 0x20000u;
        }
    } else {
        ratio = 1.0f - (distance - inner) / (outer - inner);
        if (light->flags & 0x200) {
            light->vertices[0].color = light->vertices[1].color
                = light->vertices[2].color = light->vertices[3].color
                = (((s32)((f32)light->alpha_min * ratio)) << 24)
                  | (light->vertices[0].color & 0x00FFFFFF);
            light->flags |= 0x20000u;
        }
    }
    return ratio;
}
