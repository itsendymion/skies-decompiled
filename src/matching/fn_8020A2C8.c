typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct ParserState {
    u8 pad_00[0x1C];
    u8 *cursor_1c;
} ParserState;

typedef struct BattleRouteState {
    u8 pad_0000[0x1574];
    s32 selected_1574;
} BattleRouteState;

extern BattleRouteState field_script_state;

extern s32 player_action_class(void);

s16 script_cmd_variable12_from_query(u32 flags, ParserState *state) {
    u16 narrowed_flags = flags;
    u8 *cursor = state->cursor_1c;

    if ((narrowed_flags & 1) != 0) {
        s32 selected;

        state->cursor_1c = cursor + 4;
        selected = player_action_class();
        if (selected != -1) {
            field_script_state.selected_1574 = selected;
        } else {
            field_script_state.selected_1574 = 0;
        }
    }

    return (narrowed_flags >> 3) & 1;
}
