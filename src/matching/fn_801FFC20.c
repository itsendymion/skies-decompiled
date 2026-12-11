typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ScriptCmdQueueType9Tag1Block {
    u32 state;
    u8 pad_04[0x14];
    u16 identifier;
    u8 pad_1A[2];
    u32 identifier_copy;
    u8 pad_20[0x24];
} ScriptCmdQueueType9Tag1Block;

typedef struct ScriptCmdQueueType9Tag1State {
    u32 active;
    u32 index;
    s32 handle;
    u8 pad_0C[4];
    s16 retry_count;
    u8 pad_12[0x0A];
    u32 cursor;
    void *handle_arg0;
    void *handle_arg1;
    void *handle_arg2;
    void *handle_arg3;
    ScriptCmdQueueType9Tag1Block *block;
} ScriptCmdQueueType9Tag1State;

typedef struct ScriptCmdQueueType9Tag1Global {
    u8 pad_00[8];
    s16 next_id;
} ScriptCmdQueueType9Tag1Global;

extern const f32 lbl_8034C1E0;
extern ScriptCmdQueueType9Tag1Global field_script_state;

extern f32 script_eval_expression(u8 **cursor);
extern void *arena_allocate_counted_list0(s32 heap, u32 size);
extern void *field_index_spawned_object(u32 identifier);
extern s32 field_message_post(void *arg0, void *arg1, void *arg2, void *arg3);
extern void script_command_post_object(ScriptCmdQueueType9Tag1State *state, s32 type, s32 identifier,
                        s32 tag, s32 instance, ScriptCmdQueueType9Tag1Block *block);
extern void script_task_record_insert(ScriptCmdQueueType9Tag1State *state);

s32 script_cmd_queue_type9_tag1(u32 flags, ScriptCmdQueueType9Tag1State *state) {
    u16 flag_bits;
    ScriptCmdQueueType9Tag1Block *block;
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
            field_index_spawned_object(block->identifier);
            script_command_post_object(state, 9, block->identifier, 1,
                        field_script_state.next_id, block);
            state->active = 1;
            state->retry_count = 0;
            script_task_record_insert(state);
            index++;
        }
        state->cursor = (u32)cursor;
        state->index = 0;
        return 0;
    }

    if (flag_bits & 2) {
        block = state->block;
        if (state->handle == 0) {
            state->handle = field_message_post(state->handle_arg0, state->handle_arg1,
                                        state->handle_arg2, state->handle_arg3);
            state->retry_count++;
        } else if (block->state == 2) {
            return 0;
        }
    }

    if (flag_bits & 8) {
        return 0;
    }
    return 1;
}
