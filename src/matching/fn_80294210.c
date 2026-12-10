typedef signed short s16;
typedef unsigned int u32;
typedef float f32;

#pragma fp_contract on

typedef struct Choice {
    s16 pad_0;
    s16 value_2;
    s16 value_4;
    s16 value_6;
} Choice;

extern void motion_find_keys_16bit(void *item, u32 kind, u32 value,
                        Choice **first, Choice **second, f32 *metric,
                        f32 scale);

void motion_s16_angles_at(void *item, u32 value, s16 *out, f32 scale)
{
    f32 metric;
    s16 first_value;
    s16 second_value;
    s16 difference;
    Choice *first;
    Choice *second;

    motion_find_keys_16bit(item, 8, value, &first, &second, &metric, scale);
    first_value = first->value_2;
    second_value = second->value_2;
    difference = second_value - first_value;
    out[0] = first_value + metric * difference;

    first_value = first->value_4;
    second_value = second->value_4;
    difference = second_value - first_value;
    out[1] = first_value + metric * difference;

    first_value = first->value_6;
    second_value = second->value_6;
    difference = second_value - first_value;
    out[2] = first_value + metric * difference;
}

#pragma fp_contract reset
