typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ScriptCmdPostObjectTag1bObject {
    u32 state;
    u8 pad_04[0x14];
    u16 first_identifier;
    u16 second_identifier;
    f32 first_value;
    f32 second_value;
    f32 third_value;
} ScriptCmdPostObjectTag1bObject;

typedef struct ScriptCmdPostObjectTag1bState {
    u8 pad_00[8];
    s32 handle;
    u8 pad_0C[4];
    s16 retry_count;
    u8 pad_12[0xA];
    u8 *cursor;
    void *handle_arg0;
    void *handle_arg1;
    void *handle_arg2;
    void *handle_arg3;
    ScriptCmdPostObjectTag1bObject *object;
} ScriptCmdPostObjectTag1bState;

typedef struct ScriptCmdPostObjectTag1bGlobal {
    u8 pad_00[8];
    s16 next_id;
} ScriptCmdPostObjectTag1bGlobal;

__declspec(section ".sdata2") extern const f32 lbl_8034C1E0;
extern char script_cmd_post_object_tag1b_message1[];
extern char script_cmd_post_object_tag1b_message2[];
extern ScriptCmdPostObjectTag1bGlobal field_script_state;

extern f32 script_eval_expression(u8 **cursor);
extern void debug_print_compiled_out(char *format, ...);
extern ScriptCmdPostObjectTag1bObject *arena_allocate_counted_list0(u32 count, u32 size);
extern s32 field_message_post(void *arg0, void *arg1, void *arg2, void *arg3);
extern void script_command_post_object(ScriptCmdPostObjectTag1bState *state, u32 type,
                        u32 identifier, u32 tag, u32 instance,
                        ScriptCmdPostObjectTag1bObject *object);

s32 script_cmd_post_object_tag1b(u32 flags, ScriptCmdPostObjectTag1bState *state)
{
    u16 flag_bits;
    u8 *cursor;
    ScriptCmdPostObjectTag1bObject *object;
    s32 value;
    s32 first_identifier;
    s32 second_identifier;
    f32 first_value;
    f32 second_value;
    f32 third_value;

    flag_bits = (u16)flags;

    if (flags & 1) {
        cursor = state->cursor;
        cursor += 4;
        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        first_identifier = (u16)value;
        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        second_identifier = (u16)value;
        first_value = script_eval_expression(&cursor);
        second_value = script_eval_expression(&cursor);
        third_value = script_eval_expression(&cursor);
        state->cursor = cursor;
        object = arena_allocate_counted_list0(1, 0x44);
        if (object == 0) {
            debug_print_compiled_out(script_cmd_post_object_tag1b_message1);
        }
        state->object = object;
        object->state = 0;
        object->first_identifier = (u16)first_identifier;
        object->second_identifier = (u16)second_identifier;
        object->first_value = first_value;
        object->second_value = second_value;
        object->third_value = third_value;
        script_command_post_object(state, 6, first_identifier, 0x1B,
                    field_script_state.next_id, object);
    }

    if (flag_bits & 2) {
        object = state->object;
        if (state->handle == 0) {
            state->handle = field_message_post(state->handle_arg0, state->handle_arg1,
                                        state->handle_arg2, state->handle_arg3);
            state->retry_count++;
            if (state->retry_count == 5) {
                debug_print_compiled_out(script_cmd_post_object_tag1b_message2);
            }
        } else if (object->state == 2) {
            return 0;
        }
    }

    if (flag_bits & 8) {
        return 1;
    }
    return 1;
}
