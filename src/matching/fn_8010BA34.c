typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;

typedef struct MessageWindowParseNumberCursor {
    u8 *cursor_00;
} MessageWindowParseNumberCursor;

extern u16 text_read_character_code(MessageWindowParseNumberCursor *state);

s32 message_window_parse_number(MessageWindowParseNumberCursor *state) {
    u8 *saved;
    u16 code;
    s32 value;

    saved = state->cursor_00;
    code = text_read_character_code(state);
    if (code == '(') {
        value = 0;
        do {
            code = text_read_character_code(state);
            if (code == ')') {
                if (saved + 2 == state->cursor_00) {
                    value = -1;
                }
                return value;
            }
            if (code < '0' || code > '9') {
                break;
            }
            value = (code - '0') + value * 10;
        } while (code != 0);
    }

    state->cursor_00 = saved;
    return -2;
}
