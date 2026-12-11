typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct ScriptCmdRequestBattleState {
    u8 pad_00[0x4];
    s32 field_04;
    u8 pad_08[0x14];
    u32 cursor;
} ScriptCmdRequestBattleState;

extern f32 lbl_8034C1E0;
extern f32 script_eval_expression(u8 **cursor);
extern void encounter_request_battle(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

s32 script_cmd_request_battle(u32 flags, ScriptCmdRequestBattleState *state)
{
    u8 *cursor;
    s32 value;
    s32 first_value;
    s32 arg1;
    s32 arg2;
    s32 arg3;

    if (flags & 1) {
        cursor = (u8 *)(state->cursor + 4);
        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        first_value = value;

        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        arg1 = value;

        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        arg2 = value;

        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        arg3 = value;

        state->cursor = (u32)cursor;
        encounter_request_battle(first_value, arg1, arg2, arg3);
        state->field_04 = 0;
    }

    return 0;
}
