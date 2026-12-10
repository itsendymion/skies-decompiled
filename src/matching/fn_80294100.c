typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct Choice {
    u16 pad_0;
    u16 value_2;
} Choice;

extern const f32 lbl_8034D228;
extern void motion_find_keys_16bit(void *item, u32 kind, u32 value,
                        Choice **first, Choice **second, f32 *metric,
                        f32 scale);

void motion_s16_nearest_at(void *item, u32 value, u16 *out, f32 scale)
{
    f32 metric;
    Choice *first;
    Choice *second;

    motion_find_keys_16bit(item, 4, value, &first, &second, &metric, scale);
    if (metric <= lbl_8034D228) {
        *out = first->value_2;
    } else {
        *out = second->value_2;
    }
}
