typedef signed int s32;
typedef signed short s16;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ScriptCmdPostObjectTag08Object {
    u32 state;
    u8 pad_04[0x14];
    u16 identifier;
    u8 pad_1A[2];
    f32 value;
} ScriptCmdPostObjectTag08Object;

typedef struct ScriptCmdPostObjectTag08State {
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
    ScriptCmdPostObjectTag08Object *object;
} ScriptCmdPostObjectTag08State;

typedef struct ScriptCmdPostObjectTag08Global {
    u8 pad_00[8];
    s16 next_id;
} ScriptCmdPostObjectTag08Global;

__declspec(section ".sdata2") extern const f32 lbl_8034C1E0;
extern char script_cmd_post_object_tag08_message1[];
extern char script_cmd_post_object_tag08_message2[];
extern ScriptCmdPostObjectTag08Global field_script_state;

extern f32 script_eval_expression(u8 **cursor);
extern void debug_print_compiled_out(char *format, ...);
extern ScriptCmdPostObjectTag08Object *arena_allocate_counted_list0(u32 count, u32 size);
extern s32 field_message_post(void *arg0, void *arg1, void *arg2, void *arg3);
extern void script_command_post_object(ScriptCmdPostObjectTag08State *state, u32 type,
                        u32 identifier, u32 tag, u32 instance,
                        ScriptCmdPostObjectTag08Object *object);

s32 script_cmd_post_object_tag08(u16 flags, ScriptCmdPostObjectTag08State *state)
{
    u8 *cursor;
    ScriptCmdPostObjectTag08Object *object;
    s32 value;
    u16 flag_bits;

    flag_bits = flags;

    if (flags & 1) {
        cursor = (u8 *)state->cursor;
        cursor += 4;
        object = arena_allocate_counted_list0(1, 0x44);
        if (object == 0) {
            debug_print_compiled_out(script_cmd_post_object_tag08_message1);
        }
        state->object = object;

        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        object->identifier = (u16)value;
        object->value = script_eval_expression(&cursor);
        state->cursor = (u32)cursor;
        object->state = 0;
        script_command_post_object(state, 6, object->identifier, 8,
                    field_script_state.next_id, object);
    }

    if (flag_bits & 2) {
        object = state->object;
        if (state->handle == 0) {
            state->handle = field_message_post(state->handle_arg0, state->handle_arg1,
                                        state->handle_arg2, state->handle_arg3);
            state->retry_count++;
            if (state->retry_count == 5) {
                debug_print_compiled_out(script_cmd_post_object_tag08_message2);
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
