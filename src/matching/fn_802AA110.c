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
extern f32 shape_motion_link_blend;

extern void shape_select_record(u32 select);
extern void shape_morph_between_blended(void *third, u32 thirdValue, void *fourth, u32 fourthValue,
                        void *first, u32 firstValue, void *second, u32 secondValue,
                        u32 value, u32 *output, f32 scale1, f32 scale0, f32 extra);

void shape_morph_model_blended(Input *input, u32 *output)
{
    void *third;
    void *fourth;
    u32 thirdValue;
    u32 fourthValue;
    void *first;
    void *second;
    u32 firstValue;
    u32 secondValue;
    u32 index;
    QueueState *state;
    f32 scale0;
    f32 scale1;

    if (input->value == 0) {
        *output = 0;
        return;
    }

    shape_select_record(1);
    state = shape_dispatch;
    if (state->flags & 0x10) {
        index = state->index;
        first = state->items[index];
        if (first != 0) {
            firstValue = state->values[index];
        }
        state->index++;
    } else {
        first = 0;
    }

    state = shape_dispatch;
    if (state->flags & 0x20) {
        index = state->index;
        second = state->items[index];
        if (second != 0) {
            secondValue = state->values[index];
        }
        state->index++;
    } else {
        second = 0;
    }

    state = shape_dispatch;
    scale0 = state->scale;
    shape_select_record(0);
    state = shape_dispatch;
    if (state->flags & 0x10) {
        index = state->index;
        third = state->items[index];
        if (third != 0) {
            thirdValue = state->values[index];
        }
        state->index++;
    } else {
        third = 0;
    }

    state = shape_dispatch;
    if (state->flags & 0x20) {
        index = state->index;
        fourth = state->items[index];
        if (fourth != 0) {
            fourthValue = state->values[index];
        }
        state->index++;
    } else {
        fourth = 0;
    }

    state = shape_dispatch;
    scale1 = state->scale;
    if (third != 0 || fourth != 0 || first != 0 || second != 0) {
        shape_morph_between_blended(third, thirdValue, fourth, fourthValue, first, firstValue,
                    second, secondValue, input->value, output, scale1,
                    scale0, shape_motion_link_blend);
    } else {
        *output = input->value;
    }
}
