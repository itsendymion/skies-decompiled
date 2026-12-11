typedef int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct ScriptCmdWaitTicksState {
    char pad_0[0x4];
    s32 field_04;
    char pad_8[0x14];
    u32 cursor;
} ScriptCmdWaitTicksState;

extern f32 lbl_8034C168;
extern s32 script_wait_tick_count;
extern s32 script_wait_tick_elapsed;

extern f32 script_eval_expression(u8 **cursor);

/*
 * Script command handler (descriptor script_opcode_table[0x10], flags 1): message 1 = parse
 * (script_command_parse), 2 = per-tick update (field_script_runtime_tick), 8 = destruct gate.
 * Waits N ticks: stores N in script_wait_tick_count and clears the record flags
 * (blocking); each tick counts script_wait_tick_elapsed up and finishes at N.
 */
s32 script_cmd_wait_ticks(u32 flags, ScriptCmdWaitTicksState *state) {
    u32 local_flags;
    u8 *cursor;
    s32 count;

    local_flags = flags & 0xffff;

    if (local_flags & 1) {
        cursor = (u8 *)state->cursor;
        cursor += 4;
        if (lbl_8034C168 == *(f32 *)cursor) { /* FLT_MAX sentinel = operand omitted */
            cursor += 4;
            count = 0x7fffffff;
        } else {
            count = (s32)script_eval_expression(&cursor);
        }

        script_wait_tick_count = count;
        state->field_04 = 0; /* record flags word: 0 = blocks further parsing */
        state->cursor = (u32)cursor;

        if (script_wait_tick_count <= 0) {
            return 0;
        }
        script_wait_tick_elapsed = 0;
    }

    if (local_flags & 2) {
        script_wait_tick_elapsed++;
        if (script_wait_tick_elapsed >= script_wait_tick_count) {
            return 0;
        }
    }

    if (local_flags & 8) {
        return 0;
    }

    return 1;
}
