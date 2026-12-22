typedef int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct ScriptCmdParentOffState {
    char pad_0[0x1c];
    u32 cursor;
} ScriptCmdParentOffState;

typedef struct ScriptCmdParentOffObj {
    char pad_0[0x24];
    void *field_24;
} ScriptCmdParentOffObj;

extern f32 lbl_8034C1E0;
extern char script_cmd_parent_off_message[];

extern f32 script_eval_expression(u8 **cursor);
extern ScriptCmdParentOffObj *field_index_spawned_object(s32 id);
extern void debug_print_compiled_out(char *format, ...);
extern void pose_link_end(void *arg);

/*
 * Script command handler (descriptor script_opcode_table[0xDD], flags 1): message 1 = parse
 * (script_command_parse), 2 = per-tick update (field_script_runtime_tick), 8 = destruct gate.
 * "scptParentOffD": looks up entity `id` (field_index_spawned_object) and clears its actor's
 * pose link (pose_link_end). A failed lookup is logged and then dereferenced.
 */
s32 script_cmd_parent_off(u32 flags, ScriptCmdParentOffState *state) {
    u8 *cursor;
    s32 id;
    ScriptCmdParentOffObj *obj;

    if (flags & 1) {
        cursor = (u8 *)(state->cursor + 4);
        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
        } else {
            script_eval_expression(&cursor); /* first operand decoded and discarded */
        }

        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            id = 0x7fffffff;
        } else {
            id = (s32)script_eval_expression(&cursor);
        }

        state->cursor = (u32)cursor;
        obj = field_index_spawned_object(id);
        if (obj == 0) {
            debug_print_compiled_out(script_cmd_parent_off_message, id); /* "task nothing #%d"; no-op sink, obj stays null */
        }
        pose_link_end(obj->field_24);
        return 0;
    }

    return 1;
}
