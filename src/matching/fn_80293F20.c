typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct MotionF32VectorSplineAtKey {
    u32 time;
    f32 x;
    f32 y;
    f32 z;
} MotionF32VectorSplineAtKey;

extern u32 fn_8025A1A4(f32 value);
extern u32 motion_search_last_key(MotionF32VectorSplineAtKey *keys, u32 stride, u32 count, u32 time);

static inline MotionF32VectorSplineAtKey *KeyAt(MotionF32VectorSplineAtKey *keys, u32 index)
{
    return &keys[index];
}

/* Cyclic cubic interpolation over four neighboring keys. Nonpositive signed
   time spans use a unit denominator, as recorded in the retail scale pair. */
void motion_f32_vector_spline_at(MotionF32VectorSplineAtKey *keys, u32 count, f32 *out, f32 frame)
{
    MotionF32VectorSplineAtKey *current;
    MotionF32VectorSplineAtKey *next;
    MotionF32VectorSplineAtKey *previous;
    MotionF32VectorSplineAtKey *following;
    f32 scales[2] = { 1.0f, 1.0f };
    u32 index;
    s32 delta;
    f32 t;
    f32 t2;
    f32 t3;
    f32 previous_weight;
    f32 current_weight;
    f32 next_weight;
    f32 following_weight;

    index = motion_search_last_key(keys, 0x10, count, fn_8025A1A4(frame));
    previous = KeyAt(keys, (index + count - 1) % count);
    next = KeyAt(keys, (index + 1) % count);
    current = KeyAt(keys, index);
    following = KeyAt(keys, (index + 2) % count);
    delta = next->time - current->time;
    scales[1] = (u32)delta;
    t = (frame - current->time) / scales[delta > 0];
    t2 = t * t;
    t3 = t2 * t;
    previous_weight = 0.5f * ((-t3 + 2.0f * t2) - t);
    current_weight = 1.0f + (1.5f * t3 - 2.5f * t2);
    next_weight = 0.5f * t + (-1.5f * t3 + 2.0f * t2);
    following_weight = 0.5f * (t3 - t2);
    out[0] = previous_weight * previous->x + current_weight * current->x +
             next_weight * next->x + following_weight * following->x;
    out[1] = previous_weight * previous->y + current_weight * current->y +
             next_weight * next->y + following_weight * following->y;
    out[2] = previous_weight * previous->z + current_weight * current->z +
             next_weight * next->z + following_weight * following->z;
}
