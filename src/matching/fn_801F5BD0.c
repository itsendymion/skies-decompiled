typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct ParserState801F5BD0 {
    u32 fields_00[7];
    u32 cursor;
} ParserState801F5BD0;

typedef struct BattleRouteState801F5BD0 {
    unsigned char pad_0000[0xA];
    s16 field_000A;
    unsigned char pad_000C[0x1868];
    u32 field_1874;
    unsigned char pad_1878[2];
    s16 return_depth_187A;
    u32 return_cursors[0x21];
} BattleRouteState801F5BD0;

extern BattleRouteState801F5BD0 field_script_state;

int script_cmd_return(void *unused, ParserState801F5BD0 *state)
{
    BattleRouteState801F5BD0 *route = &field_script_state;
    u32 cursor = state->cursor;

    if (route->return_depth_187A <= 0) {
        if (route->field_000A <= 1) {
            route->field_1874 = 0;
            state->cursor = cursor;
            return 0;
        }
        return 1;
    }

    {
        s32 depth = route->return_depth_187A;

        route->return_depth_187A = depth - 1;
        state->cursor = route->return_cursors[depth];
    }
    return 0;
}
