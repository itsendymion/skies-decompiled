typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct State { u8 pad_00[0x1C]; u8 *cursor_1C; } State;
extern void screen_transition_release(u8 *cursor);

int script_cmd_release_transition(u32 flags, State *state)
{
    u8 *cursor;
    u16 value = flags;
    if (value & 1) {
        cursor = state->cursor_1C;
        state->cursor_1C = cursor + 4;
        screen_transition_release(cursor);
    }
    if (value & 8) return 1;
    return 0;
}
