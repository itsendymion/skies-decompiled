typedef signed short s16;
typedef unsigned int u32;
typedef float f32;

#pragma fp_contract on

extern void motion_find_keys_16bit(void *item, u32 kind, u32 value,
                        void **first, void **second, f32 *metric,
                        f32 scale);

void motion_s16_value_at(void *item, u32 value, s16 *out, f32 scale)
{
    f32 metric;
    s16 first_value;
    s16 second_value;
    s16 difference;
    void *first;
    void *second;

    motion_find_keys_16bit(item, 4, value, &first, &second, &metric, scale);
    first_value = *(s16 *)((char *)first + 2);
    second_value = *(s16 *)((char *)second + 2);
    difference = second_value - first_value;
    *out = first_value + metric * difference;
}

#pragma fp_contract reset
