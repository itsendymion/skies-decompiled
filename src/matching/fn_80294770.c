typedef unsigned int u32;
typedef float f32;

typedef struct Choice {
    u32 pad_0;
    f32 value_4[4];
} Choice;

extern void motion_find_keys_32bit(void *item, u32 kind, u32 value,
                        Choice **first, Choice **second, f32 *metric,
                        f32 scale);
extern void vector_blend(const f32 *first, const f32 *second,
                        f32 *output, f32 blend);

void motion_quaternion_at(void *item, u32 value, f32 *out, f32 scale)
{
    f32 metric;
    Choice *first;
    Choice *second;

    motion_find_keys_32bit(item, 0x14, value, &first, &second, &metric, scale);
    vector_blend(first->value_4, second->value_4, out, metric);
}
