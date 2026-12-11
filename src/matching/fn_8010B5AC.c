typedef signed char s8;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct MessageWindowReadCharacterCursor {
    u8 *cursor_00;
} MessageWindowReadCharacterCursor;

extern u16 text_read_character_code(MessageWindowReadCharacterCursor *state);
extern const s8 text_backslash_codes[];

u32 message_window_read_character(MessageWindowReadCharacterCursor *state) {
    u16 value;
    u16 code;
    u16 next;
    u8 *saved;
    u32 i;

    value = text_read_character_code(state);
    if (value == 0x5C) {
        saved = state->cursor_00;
        code = text_read_character_code(state);
        if (code == 0x6E) {
            return 10;
        }

        for (i = 0; i < 11; i++) {
            if (text_backslash_codes[i] == code) {
                return 0x80000000 | i;
            }
        }

        if (code == 0x77) {
            next = text_read_character_code(state);
            if (next == 0x63) {
                return 0x8000000B;
            }
            if (next == 0x6F) {
                return 0x8000000C;
            }
        }

        state->cursor_00 = saved;
        return 0x5C;
    } else {
        return value;
    }
}
