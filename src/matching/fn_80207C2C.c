typedef signed int s32;
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef float f32;

typedef struct ScriptCmdPlayerChangeState {
    u8 pad_00[0x1C];
    u32 cursor_1C;
} ScriptCmdPlayerChangeState;

extern f32 lbl_8034C1E0;
extern f32 script_eval_expression(u8 **cursor);
extern void player_change_post(s32 value);

s32 script_cmd_player_change(u32 flags, ScriptCmdPlayerChangeState *state)
{
    u16 options;
    u8 *cursor;
    s32 value;

    options = flags;
    if ((flags & 1) != 0) {
        cursor = (u8 *)state->cursor_1C;
        cursor += 4;
        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        state->cursor_1C = (u32)cursor;
        player_change_post(value);
    }
    if ((options & 8) != 0) {
        return 1;
    }
    return 0;
}
