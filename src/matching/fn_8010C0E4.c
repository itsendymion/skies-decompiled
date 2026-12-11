typedef signed short s16;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct MessageWindowApplyControlNodeNode {
    struct MessageWindowApplyControlNodeNode *next_00;
    u32 *field_04;
    u32 field_08;
    float field_0C;
    float field_10;
    u16 flags_14;
    s16 field_16;
    s16 span_18;
    char text_1A[1];
} MessageWindowApplyControlNodeNode;

typedef struct MessageWindowApplyControlNodeState {
    u16 flags_00;
    char pad_02[0x0E];
    u16 field_10;
    u16 field_12;
    char pad_14[6];
    s16 field_1A;
    char pad_1C[0x16];
    s16 field_32;
    char pad_34[0x20];
    u16 field_54;
    char text_56[0x30];
} MessageWindowApplyControlNodeState;

extern char *text_copy_shift_jis(char *destination, const char *source, s16 count);
extern u32 text_string_length(const char *string);

void message_window_apply_control_node(MessageWindowApplyControlNodeState *state, MessageWindowApplyControlNodeNode *node) {
    u16 flags;
    u32 *value;
    char *end;

    flags = node->flags_14;
    if ((flags & 0x6000) != 0) {
        value = node->field_04;
        if (value != 0) {
            if ((flags & 0x2000) != 0) {
                *value = 1;
            } else {
                *value = 2;
            }
            node->field_04 = 0;
        }
        return;
    }

    if ((flags & 0x2C0) != 0) {
        if ((flags & 0x80) != 0) {
            state->flags_00 |= 0x88;
            state->flags_00 &= (u16)~0x240;
        } else if ((flags & 0x200) != 0) {
            state->flags_00 |= 0x208;
            state->flags_00 &= (u16)~0x40;
        } else {
            state->flags_00 |= 0x40;
            state->field_1A = node->field_16;
        }
    }

    if ((flags & 0x900) != 0) {
        if ((flags & 0x100) != 0) {
            state->flags_00 |= 0x100;
            state->flags_00 &= (u16)~0x8800;
            state->field_10 = 0x20;
            state->field_12 = 0x178;
        } else {
            state->flags_00 |= 0x8800;
            state->flags_00 &= (u16)~0x100;
            state->field_10 = 0x14;
            state->field_12 = 0x24;
        }
    }

    if ((flags & 0x400) != 0) {
        if (node->span_18 != 0) {
            state->flags_00 |= 4;
            end = text_copy_shift_jis(state->text_56, node->text_1A, 0x30);
            *end = 0;
            state->field_54 = text_string_length(state->text_56);
            state->field_32 = 0;
        } else {
            state->flags_00 &= (u16)~4;
            state->text_56[0] = 0;
            state->field_54 = 0;
            state->field_32 = -0x18;
        }
    }

    if ((flags & 0x1000) != 0) {
        state->flags_00 |= 0x1000;
        state->flags_00 &= (u16)~0x20;
    }
}
