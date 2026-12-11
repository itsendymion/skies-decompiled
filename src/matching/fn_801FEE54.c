typedef int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct ScriptCmdRequestStreamState {
    char pad_0[0x1C];
    u32 cursor;
} ScriptCmdRequestStreamState;

extern f32 lbl_8034C1E0;
extern f32 script_eval_expression(u8 **cursor);
extern void audio_stream_request_by_name(s32 value, u8 *target);

s32 script_cmd_request_stream(u32 flags, ScriptCmdRequestStreamState *state) {
    u8 *cursor;
    s32 value;
    u8 *target;

    if (flags & 1) {
        cursor = (u8 *)(state->cursor + 4);
        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        target = cursor + *(u32 *)cursor;
        cursor += 4;
        state->cursor = (u32)cursor;
        audio_stream_request_by_name(value, target);
    }

    return 0;
}
