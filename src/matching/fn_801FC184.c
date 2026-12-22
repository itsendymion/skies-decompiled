typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ScriptCmdPostType6Tag0bBlock {
    u32 state;
    u8 pad_04[0x14];
    u16 identifier;
    u8 pad_1A[2];
    f32 value_1C;
    f32 value_20;
    f32 value_24;
    u32 value_28;
    u32 value_2C;
    u32 value_30;
    f32 value_34;
} ScriptCmdPostType6Tag0bBlock;

typedef struct ScriptCmdPostType6Tag0bState {
    u8 pad_00[0x8];
    s32 handle;
    u8 pad_0C[0x4];
    s16 retry_count;
    u8 pad_12[0xA];
    u32 cursor;
    void *handle_arg0;
    void *handle_arg1;
    void *handle_arg2;
    void *handle_arg3;
    ScriptCmdPostType6Tag0bBlock *block;
} ScriptCmdPostType6Tag0bState;

typedef struct ScriptCmdPostType6Tag0bGlobal {
    u8 pad_00[0x8];
    s16 next_id;
} ScriptCmdPostType6Tag0bGlobal;

extern const f32 lbl_8034C1A0;
extern char script_cmd_post_type6_tag0b_message1[];
extern char script_cmd_post_type6_tag0b_message2[];
extern ScriptCmdPostType6Tag0bGlobal field_script_state;
extern f32 script_eval_expression(u8 **cursor);
extern void debug_print_compiled_out(char *format, ...);
extern void *arena_allocate_counted_list0(s32 heap, u32 size);
extern void arena_free_list0(void *resource);
extern void *field_record_find_first(u32 kind, u32 identifier);
extern s32 field_message_post(void *arg0, void *arg1, void *arg2, void *arg3);
extern void script_command_post_object(ScriptCmdPostType6Tag0bState *state, u32 type, u32 identifier,
                        u32 tag, u32 instance, ScriptCmdPostType6Tag0bBlock *block);

s32 script_cmd_post_type6_tag0b(u32 flags, ScriptCmdPostType6Tag0bState *state) {
    u16 flag_bits;
    ScriptCmdPostType6Tag0bBlock *block;
    u8 *cursor;
    s32 value;

    flag_bits = (u16)flags;

    if (flags & 1) {
        cursor = (u8 *)state->cursor;
        cursor += 4;
        block = arena_allocate_counted_list0(1, 0x44);
        if (block == 0) {
            debug_print_compiled_out(script_cmd_post_type6_tag0b_message1);
        }
        state->block = block;

        if (lbl_8034C1A0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        block->identifier = (u16)value;

        block->value_1C = script_eval_expression(&cursor);
        block->value_20 = script_eval_expression(&cursor);
        block->value_24 = script_eval_expression(&cursor);

        if (lbl_8034C1A0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        block->value_28 = value;

        if (lbl_8034C1A0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        block->value_2C = value;

        if (lbl_8034C1A0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        block->value_30 = value;

        block->value_34 = script_eval_expression(&cursor);
        state->cursor = (u32)cursor;

        if (flag_bits & 4) {
            if (field_record_find_first(6, block->identifier) != 0) {
                arena_free_list0(block);
                return 0;
            }
        }

        block->state = 0;
        script_command_post_object(state, 6, block->identifier, 0xB,
                    field_script_state.next_id, block);
    }

    if (flag_bits & 2) {
        ScriptCmdPostType6Tag0bBlock *current = state->block;

        if (state->handle == 0) {
            state->handle = field_message_post(state->handle_arg0, state->handle_arg1,
                                        state->handle_arg2, state->handle_arg3);
            state->retry_count++;
            if (state->retry_count == 5) {
                debug_print_compiled_out(script_cmd_post_type6_tag0b_message2);
            }
        } else if (current->state == 2) {
            return 0;
        }
    }

    if (flag_bits & 8) {
        return 1;
    }
    return 1;
}
