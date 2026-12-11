typedef signed short s16;
typedef unsigned short u16;

typedef struct MessageWindowShowUpToNode {
    struct MessageWindowShowUpToNode *next_00;
    void *field_04;
    unsigned int field_08;
    float field_0C;
    float field_10;
    u16 active_14;
    s16 field_16;
    s16 span_18;
} MessageWindowShowUpToNode;

typedef struct MessageWindowShowUpToState {
    unsigned char pad_00[0x36];
    s16 field_36;
    unsigned char pad_38[2];
    s16 field_3A;
    unsigned char pad_3C[4];
    MessageWindowShowUpToNode *field_40;
} MessageWindowShowUpToState;

extern void message_window_apply_control_node(MessageWindowShowUpToState *state, MessageWindowShowUpToNode *node);

u16 message_window_show_up_to(MessageWindowShowUpToState *state, s16 count) {
    MessageWindowShowUpToNode *node;
    s16 result;

    if (state->field_36 < count) {
        return 0;
    }

    node = state->field_40;
    result = 1;
    while (node != 0 && count > 0) {
        result = node->field_16;
        if (count == 1) {
            if (node->active_14 != 0) {
                message_window_apply_control_node(state, node);
                state->field_3A = result;
                return node->active_14;
            }
            break;
        }

        if (node->active_14 == 0) {
            count -= node->span_18;
        } else {
            count--;
        }
        node = node->next_00;
    }

    if (state->field_3A <= 0) {
        state->field_3A = result;
    }
    return 0;
}
