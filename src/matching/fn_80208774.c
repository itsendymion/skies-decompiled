typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ScriptCmdPostObjectTag11Object {
    u32 state;
    u8 pad_04[0x14];
    u16 identifier;
    u8 pad_1A[2];
    u32 slot;
} ScriptCmdPostObjectTag11Object;

typedef struct ScriptCmdPostObjectTag11State {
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
    ScriptCmdPostObjectTag11Object *object;
} ScriptCmdPostObjectTag11State;

typedef struct ScriptCmdPostObjectTag11Global {
    u8 pad_00[8];
    s16 next_id;
} ScriptCmdPostObjectTag11Global;

__declspec(section ".sdata2") extern const f32 lbl_8034C1E0;
extern char script_cmd_post_object_tag11_message1[];
extern char script_cmd_post_object_tag11_message2[];
extern ScriptCmdPostObjectTag11Global field_script_state;

extern f32 script_eval_expression(u8 **cursor);
extern void debug_print_compiled_out(char *format, ...);
extern ScriptCmdPostObjectTag11Object *arena_allocate_counted_list0(u32 count, u32 size);
extern s32 field_message_post(void *arg0, void *arg1, void *arg2, void *arg3);
extern void script_command_post_object(ScriptCmdPostObjectTag11State *state, u32 type,
                        u32 identifier, u32 tag, u32 instance,
                        ScriptCmdPostObjectTag11Object *object);

s32 script_cmd_post_object_tag11(u32 flags, ScriptCmdPostObjectTag11State *state)
{
    u16 flag_bits;
    ScriptCmdPostObjectTag11Object *object;
    u8 *cursor;
    s32 value;

    flag_bits = (u16)flags;

    if (flags & 1) {
        cursor = state->cursor;
        object = arena_allocate_counted_list0(1, 0x44);
        if (object == 0) {
            debug_print_compiled_out(script_cmd_post_object_tag11_message1);
        }
        state->object = object;

        cursor += 4;
        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        object->identifier = (u16)value;
        object->state = 0;
        script_command_post_object(state, 6, object->identifier, 0x11,
                    field_script_state.next_id, object);
        state->cursor = cursor;
    }

    if (flag_bits & 2) {
        object = state->object;
        if (state->handle == 0) {
            state->handle = field_message_post(state->handle_arg0, state->handle_arg1,
                                        state->handle_arg2, state->handle_arg3);
            state->retry_count++;
            if (state->retry_count == 5) {
                debug_print_compiled_out(script_cmd_post_object_tag11_message2);
            }
        } else if (object->state == 2) {
            return 0;
        }
    }

    return 1;
}
