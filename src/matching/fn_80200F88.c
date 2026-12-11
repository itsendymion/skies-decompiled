typedef unsigned int u32;
typedef unsigned char u8;

typedef struct ScriptCmdFadeModeOffParserState {
    u8 pad_00[0x1C];
    u8* cursor_1C;
} ScriptCmdFadeModeOffParserState;

extern void fade_layer_set_mode(int value);

int script_cmd_fade_mode_off(u32 flags, ScriptCmdFadeModeOffParserState* state) {
    if (flags & 1) {
        state->cursor_1C += 4;
        fade_layer_set_mode(0);
    }
    return 0;
}
