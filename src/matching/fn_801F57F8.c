typedef int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct ScriptCmdRegisterPayloadState {
    char pad_0[0x1c];
    u32 cursor;
} ScriptCmdRegisterPayloadState;

extern f32 lbl_8034C168;
extern char field_script_runtime_init_message[];

extern f32 script_eval_expression(u8 **cursor);
extern s32 script_call_queue_deferred(s32 arg0, u8 *arg1);
extern void debug_print_compiled_out(char *format, ...);

/*
 * Script command handler (descriptor script_opcode_table[0x81], flags 0): message 1 = parse
 * (script_command_parse), 2 = per-tick update (field_script_runtime_tick), 8 = destruct gate.
 * Reads a value and an inline byte payload, then registers them in the
 * 0x180-entry lazy buffer (script_call_queue_deferred); logs "scptWWW: No Empty LazyBuffer".
 */
s32 script_cmd_register_payload(u32 flags, ScriptCmdRegisterPayloadState *state) {
    u8 *cursor;
    s32 value;
    u32 count;
    u8 *payload;

    if (flags & 1) {
        cursor = (u8 *)(state->cursor + 4);
        if (lbl_8034C168 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7fffffff;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }

        count = *(u32 *)cursor;
        payload = cursor + 4;
        cursor += ((count >> 2) + 1) << 2; /* padded to whole words */
        state->cursor = (u32)cursor;
        if (script_call_queue_deferred(value, payload) == 0) {
            debug_print_compiled_out(field_script_runtime_init_message);
        }
    }

    return 0;
}
