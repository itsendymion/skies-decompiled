typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ScriptCmdQueueType9Tag2FlaggedBlock {
    u32 state;
    u32 field_04;
    u32 field_08;
    u32 field_0C;
    u32 field_10;
    u32 field_14;
    u16 identifier;
    u16 field_1A;
    u32 identifier_copy;
} ScriptCmdQueueType9Tag2FlaggedBlock;

typedef struct ScriptCmdQueueType9Tag2FlaggedState {
    u32 active;
    u32 index;
    s32 handle;
    ScriptCmdQueueType9Tag2FlaggedBlock *object_0C;
    s16 retry_count;
    u16 field_12;
    u32 field_14;
    u32 field_18;
    u32 cursor;
    void *handle_arg0;
    void *handle_arg1;
    void *handle_arg2;
    void *handle_arg3;
    ScriptCmdQueueType9Tag2FlaggedBlock *block;
} ScriptCmdQueueType9Tag2FlaggedState;

typedef struct ScriptCmdQueueType9Tag2FlaggedGlobal {
    u32 field_00;
    u32 field_04;
    s16 next_id;
} ScriptCmdQueueType9Tag2FlaggedGlobal;

extern const f32 lbl_8034C1E0;
extern char script_cmd_queue_type9_tag2_message1[];
extern char script_cmd_queue_type9_tag2_message2[];
extern ScriptCmdQueueType9Tag2FlaggedGlobal field_script_state;

extern f32 script_eval_expression(u8 **cursor);
extern void debug_print_compiled_out(char *format, ...);
extern void *arena_allocate_counted_list0(s32 heap, u32 size);
extern s32 field_message_post(void *arg0, void *arg1, void *arg2, void *arg3);
extern void script_command_post_object(ScriptCmdQueueType9Tag2FlaggedState *state, s32 type, s32 identifier,
                        s32 tag, s32 instance, ScriptCmdQueueType9Tag2FlaggedBlock *block);
extern void script_task_record_insert(ScriptCmdQueueType9Tag2FlaggedState *state);

s32 script_cmd_queue_type9_tag2_flagged(u32 flags, ScriptCmdQueueType9Tag2FlaggedState *state) {
    u16 flag_bits;
    ScriptCmdQueueType9Tag2FlaggedBlock *block;
    u8 *cursor;
    u8 *values;
    s32 index;
    s32 count;
    s32 value;

    flag_bits = (u16)flags;

    if (flags & 1) {
        cursor = (u8 *)state->cursor;
        values = (cursor += 4);
        cursor += 4;
        count = *(s32 *)values;
        index = 0;
        while (index < count) {
            block = arena_allocate_counted_list0(1, 0x44);
            if (block == 0) {
                debug_print_compiled_out(script_cmd_queue_type9_tag2_message1, index);
            }
            state->block = block;
            block->state = 0;

            if (lbl_8034C1E0 == *(f32 *)cursor) {
                cursor += 4;
                value = 0x7FFFFFFF;
            } else {
                value = (s32)script_eval_expression(&cursor);
            }
            block->identifier = (u16)value;
            block->identifier_copy = block->identifier;
            script_command_post_object(state, 9, block->identifier, 2,
                        field_script_state.next_id, block);
            state->active = 1;
            state->retry_count = 0;
            script_task_record_insert(state);
            index++;
        }
        state->index = 1;
        state->cursor = (u32)cursor;
        return 0;
    }

    if (flag_bits & 2) {
        block = state->block;
        if (state->handle == 0) {
            state->handle = field_message_post(state->handle_arg0, state->handle_arg1,
                                        state->handle_arg2, state->handle_arg3);
            state->retry_count++;
            if (state->retry_count == 5) {
                debug_print_compiled_out(script_cmd_queue_type9_tag2_message2);
            }
        } else if (block->state == 2) {
            return 0;
        }
    }

    if (flag_bits & 8) {
        return 0;
    }
    return 1;
}
