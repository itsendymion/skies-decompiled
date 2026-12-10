typedef unsigned int u32;
typedef float f32;

#pragma fp_contract on

typedef struct Choice {
    u32 pad_0;
    f32 value_4[3];
} Choice;

extern void motion_find_keys_32bit(void *item, u32 kind, u32 value,
                        Choice **first, Choice **second, f32 *metric,
                        f32 scale);

void motion_f32_vector_at(void *item, u32 value, f32 *out, f32 scale)
{
    f32 metric;
    Choice *first;
    Choice *second;

    motion_find_keys_32bit(item, 0x10, value, &first, &second, &metric, scale);
    out[0] = first->value_4[0] + metric * (second->value_4[0] - first->value_4[0]);
    out[1] = first->value_4[1] + metric * (second->value_4[1] - first->value_4[1]);
    out[2] = first->value_4[2] + metric * (second->value_4[2] - first->value_4[2]);
}

#pragma fp_contract reset
