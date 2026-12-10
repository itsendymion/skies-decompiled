typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#pragma fp_contract on

typedef struct Choice {
    u32 pad_0;
    s32 value_4;
} Choice;

extern s32 motion_angle_no_wrap;

extern void motion_find_keys_32bit(void *item, u32 kind, u32 value,
                        Choice **first, Choice **second, f32 *metric,
                        f32 scale);

void motion_s32_angle_at(void *item, u32 value, s32 *out, f32 scale)
{
    f32 metric;
    Choice *first;
    Choice *second;

    motion_find_keys_32bit(item, 8, value, &first, &second, &metric, scale);
    if (motion_angle_no_wrap != 0) {
        *out = first->value_4 + metric * (second->value_4 - first->value_4);
    } else {
        s16 difference;

        difference = second->value_4 - first->value_4;
        *out = first->value_4 + metric * difference;
    }
}

#pragma fp_contract reset
