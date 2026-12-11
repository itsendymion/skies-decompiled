typedef signed short s16;
typedef unsigned char u8;
typedef unsigned short u16;

typedef struct MessageWindowParseSpeakerNode {
    struct MessageWindowParseSpeakerNode *next_00;
    void *field_04;
    unsigned int color_08;
    float field_0C;
    float field_10;
    u16 active_14;
    s16 field_16;
    s16 span_18;
    u8 text_1A[1];
} MessageWindowParseSpeakerNode;

typedef struct MessageWindowParseSpeakerState {
    u8 pad_00[0x36];
    s16 field_36;
} MessageWindowParseSpeakerState;

typedef struct MessageWindowParseSpeakerCursor {
    u8 *cursor_00;
} MessageWindowParseSpeakerCursor;

extern u16 text_read_character_code(MessageWindowParseSpeakerCursor *state);
extern MessageWindowParseSpeakerNode *message_window_append_text_node(MessageWindowParseSpeakerState *state, int length);
extern void *memcpy(void *destination, const void *source, unsigned int length);
extern const float lbl_80349C8C;

void message_window_parse_speaker(MessageWindowParseSpeakerState *state, MessageWindowParseSpeakerCursor *cursor) {
    u8 *saved;
    u16 code;
    int length;
    s16 count;
    MessageWindowParseSpeakerNode *node;

    saved = cursor->cursor_00;
    code = text_read_character_code(cursor);
    if (code == '(') {
        count = 0;
        length = 0;
        do {
            code = text_read_character_code(cursor);
            if (code == ')') {
                node = message_window_append_text_node(state, length);
                if (node == 0) {
                    return;
                }
                if (length != 0) {
                    memcpy(node->text_1A, saved + 1, length);
                    node->text_1A[length] = 0;
                }
                node->span_18 = count;
                node->field_0C = lbl_80349C8C;
                node->field_10 = lbl_80349C8C;
                node->active_14 = 0x400;
                state->field_36++;
                return;
            }
            if (code >= 0x100) {
                length += 2;
                count++;
            } else if (code >= 0x20) {
                length++;
                count++;
            } else {
                length++;
            }
        } while (code != 0);
    }
    cursor->cursor_00 = saved;
}
