typedef unsigned int u32;
typedef float f32;

typedef struct Input {
    u32 value;
} Input;

typedef struct QueueState {
    unsigned char pad_00[0x0C];
    void **items;
    u32 *values;
    f32 scale;
    unsigned char pad_18[4];
    u32 index;
    u32 flags;
} QueueState;

extern QueueState *shape_dispatch;

extern void shape_morph_between_keys(void *item, u32 kind, u32 value,
                        void *first, void *second, u32 *metric,
                        f32 scale);

void shape_morph_model(Input *input, u32 *output)
{
    void *first;
    u32 firstValue;
    void *second;
    u32 secondValue;
    u32 index;

    if (input->value == 0) {
        *output = 0;
        return;
    }

    if (shape_dispatch->flags & 0x10) {
        index = shape_dispatch->index;
        first = shape_dispatch->items[index];
        if (first != 0) {
            firstValue = shape_dispatch->values[index];
        }
        shape_dispatch->index++;
    } else {
        first = 0;
    }

    if (shape_dispatch->flags & 0x20) {
        index = shape_dispatch->index;
        second = shape_dispatch->items[index];
        if (second != 0) {
            secondValue = shape_dispatch->values[index];
        }
        shape_dispatch->index++;
    } else {
        second = 0;
    }

    if (first != 0 || second != 0) {
        shape_morph_between_keys(first, firstValue, (u32)second, (void *)secondValue,
                    (void *)input->value, output, shape_dispatch->scale);
    } else {
        *output = input->value;
    }
}
