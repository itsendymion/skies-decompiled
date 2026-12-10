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
    u8 pad_0000[0x1544];
    s32 values_1544[2];
} BattleRouteState;

typedef struct BattleSettings {
    u8 pad_0000[0x348];
    s16 value_0348;
    u8 pad_034A[2];
    s32 value_034C;
} BattleSettings;

extern const f32 lbl_8034C168;
extern BattleRouteState field_script_state;
extern BattleSettings game_progress;
extern f32 script_eval_expression(u8** cursor);
extern void party_work_out_vyse_title(void);

s32 script_cmd_set_battle_setting(u32 unused, ParserState* state)
{
    u8* cursor;
    f32 encoded;
    s16 index;

    cursor = state->cursor_1C;
    cursor += 4;
    encoded = *(f32*)cursor;
    index = (s16)(*(u32*)cursor - 0x50000000);

    field_script_state.values_1544[index] =
        lbl_8034C168 == encoded
            ? (cursor += 4, 0x7FFFFFFF)
            : (s32)script_eval_expression(&cursor);

    switch (index) {
    case 1:
        if (field_script_state.values_1544[index] > 255) {
            field_script_state.values_1544[index] = 255;
        } else if (field_script_state.values_1544[index] < 0) {
            field_script_state.values_1544[index] = 0;
        }
        game_progress.value_0348 = field_script_state.values_1544[index];
        party_work_out_vyse_title();
        break;
    case 0:
        if (field_script_state.values_1544[index] > 99999999) {
            field_script_state.values_1544[index] = 99999999;
        } else if (field_script_state.values_1544[index] < 0) {
            field_script_state.values_1544[index] = 0;
        }
        game_progress.value_034C = field_script_state.values_1544[index];
        break;
    }

    state->cursor_1C = cursor;
    return 0;
}
