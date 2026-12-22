typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ScriptCmdStatisticsMessageObject {
    u32 state;
    u8 pad_04[4];
    void *resource;
} ScriptCmdStatisticsMessageObject;

typedef struct ScriptCmdStatisticsMessageState {
    u8 pad_00[8];
    s32 handle;
    u8 pad_0C[4];
    s16 retry_count;
    u8 pad_12[0xA];
    u32 cursor;
    void *handle_arg0;
    void *handle_arg1;
    void *handle_arg2;
    void *handle_arg3;
    ScriptCmdStatisticsMessageObject *object;
} ScriptCmdStatisticsMessageState;

typedef struct ScriptCmdStatisticsMessageGlobal {
    u8 pad_00[8];
    s16 next_id;
    u8 pad_0A[0x15BE];
    s32 active;
} ScriptCmdStatisticsMessageGlobal;

extern f32 lbl_8034C248;
extern ScriptCmdStatisticsMessageGlobal field_script_state;
extern char script_cmd_sennin_message1[];
extern char script_cmd_sennin_message2[];

extern f32 script_eval_expression(u8 **cursor);
extern void debug_print_compiled_out(char *format, ...);
extern ScriptCmdStatisticsMessageObject *arena_allocate_counted_list0(s32 heap, u32 size);
extern s32 field_message_post(void *arg0, void *arg1, void *arg2, void *arg3);
extern void arena_free_list0(void *resource);
/* script_statistics_text_build is defined `char *script_statistics_text_build(s32 kind)`: it returns the
   formatted 0x96-byte message text. */
extern void *script_statistics_text_build(s32 value);
extern void script_command_post_object_unlinked(ScriptCmdStatisticsMessageState *state, s32 type, s32 identifier,
                         s32 tag, s16 instance, ScriptCmdStatisticsMessageObject *object);

/* Script opcode 0x103 (script_opcode_table handler): post the script_statistics_text_build statistics text
 * of a script-chosen kind as a type-5 message, poll until it finishes, then free
 * the text. */
s32 script_cmd_statistics_message(u32 flags, ScriptCmdStatisticsMessageState *state) {
    u16 masked_flags;
    u8 *cursor;
    s32 value;
    ScriptCmdStatisticsMessageObject *object;
    void *text;

    masked_flags = flags;
    /* Message 1 (parse, from script_command_parse): read operands, build and post the message block. */
    if (flags & 1) {
        cursor = (u8 *)(state->cursor + 4);
        if (lbl_8034C248 == *(f32 *)cursor) {
            cursor += 4;
            /* FLT_MAX in the operand stream means "no value". */
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        state->cursor = (u32)cursor;
        /* A sentinel kind hits script_statistics_text_build's default case (unformatted text). */
        text = script_statistics_text_build(value);
        /* Busy flag (field_script_state + 0x15C8): a script message is in progress. */
        field_script_state.active = 1;
        object = arena_allocate_counted_list0(1, 0xC);
        if (object == 0) {
            debug_print_compiled_out(script_cmd_sennin_message1);
        }
        state->object = object;
        object->state = 0;
        object->resource = text;
        /* Post as type 5; +0x08 receives the field_message_post queue result, +0x20..+0x2C the post words. */
        script_command_post_object_unlinked(state, 5, 0, 0, field_script_state.next_id, object);
    }

    /* Message 2 (tick, from field_script_runtime_tick): retry the post until the queue accepts it, then wait for block state 2 (message finished). */
    if (masked_flags & 2) {
        object = state->object;
        if (state->handle == 0) {
            state->handle = field_message_post(state->handle_arg0, state->handle_arg1,
                                        state->handle_arg2, state->handle_arg3);
            state->retry_count++;
            if (state->retry_count == 5) {
                debug_print_compiled_out(script_cmd_sennin_message2);
            }
        } else if (object->state == 2) {
            field_script_state.active = 0;
            if (object->resource != 0) {
                arena_free_list0(object->resource);
                object->resource = 0;
            }
            return 0;
        }
    }

    /* Message 8 (destruct): drop the busy flag. */
    if (masked_flags & 8) {
        field_script_state.active = 0;
        return 0;
    }
    return 1;
}
