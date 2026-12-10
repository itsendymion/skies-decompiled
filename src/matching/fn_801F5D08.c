typedef signed short s16;
typedef int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct ParserState {
    u8 pad_00[0x1C];
    u8* cursor_1C;
} ParserState;

typedef struct BattleRouteState {
    u8 pad_0000[0x1674];
    f32 values_1674[1];
} BattleRouteState;

extern BattleRouteState field_script_state;
extern f32 script_eval_expression(u8** cursor);

s32 script_cmd_set_route_float(u32 unused, ParserState* state)
{
    u8* cursor;
    s16 index;

    cursor = state->cursor_1C;
    cursor += 4;
    index = (s16)(*(u32*)cursor - 0x40000000);
    field_script_state.values_1674[index] = script_eval_expression(&cursor);
    state->cursor_1C = cursor;

    return 0;
}
