typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct MessageWindowParseColourCursor {
    u8 *cursor_00;
} MessageWindowParseColourCursor;

extern u16 text_read_character_code(MessageWindowParseColourCursor *state);

u32 message_window_parse_colour(MessageWindowParseColourCursor *state) {
    u8 *saved;
    u16 code;
    u32 color;
    u8 component;

    saved = state->cursor_00;
    code = text_read_character_code(state);
    if (code == '(') {
        color = 0;
        component = 0;
        do {
            code = text_read_character_code(state);
            if (code == ')') {
                if (saved + 2 == state->cursor_00) {
                    color = 0xFFC0C0C0;
                } else {
                    color <<= 8;
                    color |= 0xFF000000 | component;
                }
                return color;
            }
            if (code == ',') {
                color <<= 8;
                color |= component;
                component = 0;
            } else if (code < '0' || code > '9') {
                break;
            } else {
                component = component * 10 + (u8)(code - '0');
            }
        } while (code != 0);
    }

    state->cursor_00 = saved;
    return 0;
}
