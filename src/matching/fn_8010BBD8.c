typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct MessageWindowParseMessageCursor {
    u8 *cursor_00;
} MessageWindowParseMessageCursor;

typedef struct MessageWindowParseMessageNode {
    struct MessageWindowParseMessageNode *next_00;
    void *field_04;
    u32 color_08;
    f32 field_0C;
    f32 field_10;
    u16 flags_14;
    s16 size_16;
    s16 span_18;
    u8 text_1A[2];
} MessageWindowParseMessageNode;

typedef struct MessageWindowParseMessageState {
    u8 pad_00[0x14];
    s16 field_14;
    s16 field_16;
    u8 pad_18[0x1E];
    s16 total_36;
    u8 pad_38[4];
    s16 field_3C;
    s16 count_3E;
    MessageWindowParseMessageNode *head_40;
    MessageWindowParseMessageNode *tail_44;
    u32 color_48;
    f32 scale_4C;
    f32 scale_50;
} MessageWindowParseMessageState;

extern const f32 lbl_80349C8C;
extern const f32 lbl_80349C90;

extern u32 message_window_read_character(MessageWindowParseMessageCursor *cursor);
extern MessageWindowParseMessageNode *message_window_append_text_node(MessageWindowParseMessageState *state, s32 length);
extern void *memcpy(void *destination, const void *source, u32 length);
extern s32 message_window_parse_number(MessageWindowParseMessageCursor *cursor);
extern void message_window_parse_speaker(MessageWindowParseMessageState *state, MessageWindowParseMessageCursor *cursor);
extern u32 message_window_parse_colour(MessageWindowParseMessageCursor *cursor);

/* Reuses the open tail node when it is still a plain text node, else opens a new one. */
static inline MessageWindowParseMessageNode *fn_8010BBD8_open(MessageWindowParseMessageState *state)
{
    MessageWindowParseMessageNode *node;

    if (state->count_3E != 0) {
        node = state->tail_44;
        if ((node->flags_14 & ~0x900) != 0 && !(node->flags_14 & 0x400) && node->field_04 == 0) {
            return node;
        }
        return message_window_append_text_node(state, 0);
    }
    return message_window_append_text_node(state, 0);
}

void message_window_parse_message(MessageWindowParseMessageState *state, u8 *text)
{
    MessageWindowParseMessageCursor cursor;
    u8 *start;
    u8 *end;
    s32 count;
    s32 chars;
    u32 code;
    MessageWindowParseMessageNode *node;
    s32 value;
    u32 color;

    cursor.cursor_00 = text;
    do {
        start = cursor.cursor_00;
        count = 0;
        chars = 0;
        do {
            end = cursor.cursor_00;
            code = message_window_read_character(&cursor);
            if (!(code & 0x80000000) && code != 0) {
                if (code >= 0x100) {
                count += 2;
                chars++;
            } else if (code >= 0x20) {
                count++;
                chars++;
            } else {
                node = message_window_append_text_node(state, count + 1);
                if (node != 0) {
                    node->span_18 = chars;
                    memcpy(node->text_1A, start, end - start);
                    node->text_1A[count] = code;
                    node->text_1A[count + 1] = 0;
                    state->total_36 += chars;
                }
                break;
                }
            } else {
                if (count != 0) {
                    node = message_window_append_text_node(state, count);
                    if (node != 0) {
                        node->span_18 = chars;
                        memcpy(node->text_1A, start, count);
                        node->text_1A[count] = 0;
                        state->total_36 += chars;
                    }
                }
                if (code == 0) {
                    break;
                }
                switch (code ^ 0x80000000) {
                case 0:
                    node = fn_8010BBD8_open(state);
                    if (node != 0) {
                        node->flags_14 |= 0x40;
                        state->total_36++;
                    }
                    value = message_window_parse_number(&cursor);
                    if (node != 0) {
                        node->size_16 = (value < 0) ? 0x14 : value;
                    }
                    state->scale_4C = lbl_80349C8C;
                    state->scale_50 = lbl_80349C8C;
                    break;
                case 1:
                    state->scale_4C = lbl_80349C90;
                    state->scale_50 = lbl_80349C90;
                    break;
                case 2:
                    node = fn_8010BBD8_open(state);
                    if (node != 0) {
                        node->flags_14 |= 0x80;
                        state->total_36++;
                    }
                    state->color_48 = 0xFFC0C0C0;
                    state->field_3C = 1;
                    state->scale_4C = lbl_80349C8C;
                    state->scale_50 = lbl_80349C8C;
                    break;
                case 3:
                    node = message_window_append_text_node(state, 0);
                    if (node != 0) {
                        node->flags_14 |= 0x100;
                        state->total_36++;
                    }
                    break;
                case 4:
                    node = fn_8010BBD8_open(state);
                    if (node != 0) {
                        node->flags_14 |= 0x200;
                        state->total_36++;
                    }
                    state->scale_4C = lbl_80349C8C;
                    state->scale_50 = lbl_80349C8C;
                    break;
                case 5:
                    message_window_parse_speaker(state, &cursor);
                    break;
                case 6:
                    color = message_window_parse_colour(&cursor);
                    if (color != 0) {
                        state->color_48 = color;
                    } else {
                        cursor.cursor_00 = start + 1;
                    }
                    break;
                case 7:
                    state->color_48 = 0xFFC0C0C0;
                    state->field_3C = 1;
                    state->scale_4C = lbl_80349C8C;
                    state->scale_50 = lbl_80349C8C;
                    break;
                case 8:
                    value = message_window_parse_number(&cursor);
                    if (value >= 0) {
                        state->field_3C = value;
                    } else if (value == -1) {
                        state->field_3C = 1;
                    } else {
                        cursor.cursor_00 = start + count + 1;
                    }
                    break;
                case 9:
                    node = message_window_append_text_node(state, 0);
                    if (node != 0) {
                        node->flags_14 |= 0x800;
                        state->total_36++;
                    }
                    break;
                case 10:
                    node = fn_8010BBD8_open(state);
                    if (node != 0) {
                        node->flags_14 |= 0x1000;
                        state->total_36++;
                    }
                    break;
                case 11:
                    value = message_window_parse_number(&cursor);
                    if (value >= 0) {
                        state->field_16 = value;
                    } else if (value == -1) {
                        state->field_16 = 0x0A;
                    } else {
                        cursor.cursor_00 = start + count + 1;
                    }
                    break;
                case 12:
                    value = message_window_parse_number(&cursor);
                    if (value >= 0) {
                        state->field_14 = value;
                    } else if (value == -1) {
                        state->field_14 = 0x0A;
                    } else {
                        cursor.cursor_00 = start + count + 1;
                    }
                    break;
                }
                break;
            }
        } while (code != 0);
    } while (code != 0);
}
