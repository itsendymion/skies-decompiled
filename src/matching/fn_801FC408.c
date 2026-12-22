typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct ScriptCmdPostType6Tag0aObject {
    u32 state;
    u8 pad_04[0x14];
    u16 identifier;
    u8 pad_1A[2];
    f32 field_1C;
    f32 field_20;
    f32 field_24;
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    f32 field_34;
} ScriptCmdPostType6Tag0aObject;

typedef struct ScriptCmdPostType6Tag0aState {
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
    ScriptCmdPostType6Tag0aObject *object;
} ScriptCmdPostType6Tag0aState;

typedef struct ScriptCmdPostType6Tag0aGlobal {
    u8 pad_00[8];
    s16 next_id;
} ScriptCmdPostType6Tag0aGlobal;

extern char script_cmd_post_type6_tag0a_message1[];
extern char script_cmd_post_type6_tag0a_message2[];
extern const f32 lbl_8034C1A0;
extern ScriptCmdPostType6Tag0aGlobal field_script_state;

extern f32 script_eval_expression(u8 **cursor);
extern void debug_print_compiled_out(char *format, ...);
extern void *arena_allocate_counted_list0(s32 heap, u32 size);
extern void arena_free_list0(void *resource);
extern void *field_record_find_first(u32 kind, u32 identifier);
extern s32 field_message_post(void *arg0, void *arg1, void *arg2, void *arg3);
extern void script_command_post_object(ScriptCmdPostType6Tag0aState *state, s32 type, s32 identifier,
                        s32 tag, s32 instance, ScriptCmdPostType6Tag0aObject *object);

s32 script_cmd_post_type6_tag0a(u32 flags, ScriptCmdPostType6Tag0aState *state) {
    u16 flag_bits;
    ScriptCmdPostType6Tag0aObject *object;
    u8 *cursor;
    s32 value;

    flag_bits = (u16)flags;

    if (flags & 1) {
        cursor = (u8 *)state->cursor;
        cursor += 4;
        object = arena_allocate_counted_list0(1, 0x44);
        if (object == 0) {
            debug_print_compiled_out(script_cmd_post_type6_tag0a_message1);
        }
        state->object = object;

        if (lbl_8034C1A0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7fffffff;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        object->identifier = value;
        object->field_1C = script_eval_expression(&cursor);
        object->field_20 = script_eval_expression(&cursor);
        object->field_24 = script_eval_expression(&cursor);

        if (lbl_8034C1A0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7fffffff;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        object->field_28 = value;

        if (lbl_8034C1A0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7fffffff;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        object->field_2C = value;

        if (lbl_8034C1A0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7fffffff;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        object->field_30 = value;
        object->field_34 = script_eval_expression(&cursor);
        state->cursor = (u32)cursor;

        if (flag_bits & 4) {
            if (field_record_find_first(6, object->identifier) != 0) {
                arena_free_list0(object);
                return 0;
            }
        }

        object->state = 0;
        script_command_post_object(state, 6, object->identifier, 0xA,
                    field_script_state.next_id, object);
    }

    if (flag_bits & 2) {
        ScriptCmdPostType6Tag0aObject *current = state->object;

        if (state->handle == 0) {
            state->handle = field_message_post(state->handle_arg0, state->handle_arg1,
                                        state->handle_arg2, state->handle_arg3);
            state->retry_count++;
            if (state->retry_count == 5) {
                debug_print_compiled_out(script_cmd_post_type6_tag0a_message2);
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
