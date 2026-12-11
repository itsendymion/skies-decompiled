typedef int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct ScriptCmdAudioStreamStartState {
    char pad_0[0x1c];
    u32 cursor;
} ScriptCmdAudioStreamStartState;

extern f32 lbl_8034C1E0;
extern f32 script_eval_expression(u8 **cursor);
extern void audio_stream_start_request(s32 value);

/*
 * Script command handler (descriptor script_opcode_table[0xD8], flags 1): message 1 = parse
 * (script_command_parse), 2 = per-tick update (field_script_runtime_tick), 8 = destruct gate.
 * Decodes one integer and calls audio_stream_start_request, which ignores it (stream start).
 */
s32 script_cmd_audio_stream_start(u32 flags, ScriptCmdAudioStreamStartState *state) {
    u8 *cursor;
    s32 value;

    if (flags & 1) {
        cursor = (u8 *)(state->cursor + 4);
        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7fffffff;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        state->cursor = (u32)cursor;
        audio_stream_start_request(value);
    }

    return 0;
}
