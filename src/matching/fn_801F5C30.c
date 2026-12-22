typedef signed short s16;
typedef unsigned char u8;

typedef struct ParserState {
    u8 pad_00[0x1C];
    u8* cursor_1C;
} ParserState;

typedef struct BattleRouteState {
    u8 pad_0000[0x187A];
    s16 return_depth_187A;
    u8* return_cursors_187C[0x21];
} BattleRouteState;

extern BattleRouteState field_script_state;
extern const char script_cmd_call_message[];
extern void debug_print_compiled_out(const char* format, ...);

int script_cmd_call(void* unused, ParserState* state)
{
    u8* cursor;

    cursor = state->cursor_1C;
    if (field_script_state.return_depth_187A >= 0x20) {
        debug_print_compiled_out(script_cmd_call_message);
    }

    field_script_state.return_cursors_187C[++field_script_state.return_depth_187A] =
        cursor + 8;

    cursor += 4;
    cursor += *(unsigned int*)cursor & ~3U;
    state->cursor_1C = cursor;
    return 0;
}
