typedef signed short s16;
typedef unsigned char u8;
typedef unsigned short u16;

typedef struct Fn8010BAE0Node {
    struct Fn8010BAE0Node *next_00;
    void *field_04;
    unsigned int color_08;
    float field_0C;
    float field_10;
    u16 active_14;
    s16 field_16;
    s16 span_18;
    u8 text_1A[1];
} Fn8010BAE0Node;

typedef struct Fn8010BAE0State {
    u8 pad_00[0x36];
    s16 field_36;
} Fn8010BAE0State;

typedef struct Fn8010BAE0Cursor {
    u8 *cursor_00;
} Fn8010BAE0Cursor;

extern u16 text_read_character_code(Fn8010BAE0Cursor *state);
extern Fn8010BAE0Node *message_window_append_text_node(Fn8010BAE0State *state, int length);
extern void *memcpy(void *destination, const void *source, unsigned int length);
extern const float lbl_80349C8C;

void message_window_parse_speaker(Fn8010BAE0State *state, Fn8010BAE0Cursor *cursor) {
    u8 *saved;
    u16 code;
    int length;
    s16 count;
    Fn8010BAE0Node *node;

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
