typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct MessageWindowTakePostedNode {
    struct MessageWindowTakePostedNode *next_00;
    void *field_04;
    u32 field_08;
    f32 field_0C;
    f32 field_10;
    u16 active_14;
    s16 field_16;
    s16 span_18;
} MessageWindowTakePostedNode;

typedef struct MessageWindowTakePostedState {
    u16 flags_00;
    s16 field_02;
    f32 field_04;
    u8 pad_08[0x0C];
    s16 field_14;
    s16 field_16;
    u8 pad_18[0x04];
    s16 field_1C;
    s16 field_1E;
    s16 field_20;
    s16 field_22;
    void *field_24;
    u8 pad_28[0x0E];
    s16 count_36;
    s16 cursor_38;
    u8 pad_3A[0x06];
    MessageWindowTakePostedNode *head_40;
} MessageWindowTakePostedState;

typedef struct MessageWindowTakePostedEvent {
    u8 pad_00[8];
    u32 type_08;
    void *payload_0C;
} MessageWindowTakePostedEvent;

typedef struct MessageWindowTakePostedPayload {
    u8 pad_00[8];
    u32 field_08;
    void *text_0C;
} MessageWindowTakePostedPayload;

extern MessageWindowTakePostedNode *message_window_append_text_node(MessageWindowTakePostedState *state, s32 length);
extern void message_window_parse_message(MessageWindowTakePostedState *state, void *text);
extern u16 message_window_show_up_to(MessageWindowTakePostedState *state, s16 count);
extern void message_window_highlight_line(MessageWindowTakePostedNode *node, s32 slots, s16 amount);
extern void debug_print_compiled_out(const char *format, ...);
extern const f32 lbl_80349C88;
extern const f32 lbl_80349C8C;
extern const char message_window_take_posted_message1[];
extern const char message_window_take_posted_message2[];

s32 message_window_take_posted(MessageWindowTakePostedState *state, MessageWindowTakePostedEvent *event) {
    MessageWindowTakePostedNode *node;
    MessageWindowTakePostedPayload *payload;
    s32 result = 8;
    s32 type = (s32)(event->type_08 >> 16);

    switch (type) {
    case 0:
        payload = event->payload_0C;
        if (payload == 0) {
            break;
        }
        node = message_window_append_text_node(state, 0);
        if (node != 0) {
            node->active_14 |= 0x2000;
            state->count_36++;
        }
        if (node != 0) {
            node->field_04 = payload;
            message_window_parse_message(state, (void *)payload->field_08);

            node = message_window_append_text_node(state, 0);
            if (node != 0) {
                node->active_14 |= 0x4000;
                state->count_36++;
            }
            if (node != 0) {
                node->field_04 = payload;
                state->flags_00 |= 2;
                if (state->cursor_38 == 0) {
                    while (message_window_show_up_to(state, (s16)(state->cursor_38 + 1)) != 0) {
                        state->cursor_38++;
                    }
                }
                switch (state->field_02) {
                case 0:
                    state->field_02 = 1;
                    break;
                case 1:
                    state->field_02 = 1;
                    break;
                default:
                    break;
                }
                result = 3;
            } else {
                debug_print_compiled_out(message_window_take_posted_message1, (void *)payload->field_08);
            }
        } else {
            debug_print_compiled_out(message_window_take_posted_message2, (void *)payload->field_08);
        }
        break;

    case 1:
        payload = event->payload_0C;
        if (payload == 0) {
            break;
        }
        node = message_window_append_text_node(state, 0);
        if (node != 0) {
            node->active_14 |= 0x2000;
            state->count_36++;
        }
        if (node != 0) {
            node->field_04 = payload;
            message_window_parse_message(state, payload->text_0C);

            node = message_window_append_text_node(state, 0);
            if (node != 0) {
                node->active_14 |= 0x4000;
                state->count_36++;
            }
            if (node != 0) {
                message_window_highlight_line(state->head_40, 0, (s16)(state->count_36 - 1));
                state->field_20 = (s16)payload->field_08;
                state->field_1C = 0;
                state->field_1E = -1;
                state->field_24 = payload;
                state->field_22 = 15;
                payload->field_08 = 0;
                node->field_04 = payload;
                do {
                    state->cursor_38++;
                    message_window_show_up_to(state, state->cursor_38);
                } while (state->count_36 - 1 > state->cursor_38);
                state->flags_00 |= 0x10;
                state->flags_00 &= (u16)~8;
                result = 6;
            } else {
                debug_print_compiled_out(message_window_take_posted_message1, (void *)payload->field_08);
            }
        } else {
            debug_print_compiled_out(message_window_take_posted_message2, (void *)payload->field_08);
        }
        break;

    case 2:
        payload = event->payload_0C;
        state->field_14 = (s16)*(u32 *)((u8 *)payload + 4);
        if ((state->flags_00 & 1) == 0 && lbl_80349C88 == state->field_04) {
            result = 2;
        } else {
            result = -1;
        }
        break;

    case 3:
        payload = event->payload_0C;
        state->field_16 = (s16)*(u32 *)((u8 *)payload + 4);
        if ((state->flags_00 & 1) != 0 && lbl_80349C8C == state->field_04) {
            result = 7;
        } else {
            result = -1;
        }
        break;
    }

    return result;
}
