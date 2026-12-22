typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct ScriptCmdPostObjectTag03Object {
    u32 state;
    u8 pad_04[0x14];
    u16 value;
    u8 pad_1A[2];
    u32 value_1C;
    u8 pad_20[0x24];
} ScriptCmdPostObjectTag03Object;

typedef struct ScriptCmdPostObjectTag03State {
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
    ScriptCmdPostObjectTag03Object *object;
} ScriptCmdPostObjectTag03State;

typedef struct ScriptCmdPostObjectTag03Global {
    u8 pad_00[8];
    s16 next_id;
} ScriptCmdPostObjectTag03Global;

__declspec(section ".sdata2") extern const f32 lbl_8034C1E0;
extern char script_cmd_post_object_tag03_message1[];
extern char script_cmd_post_object_tag03_message2[];
extern ScriptCmdPostObjectTag03Global field_script_state;

extern f32 script_eval_expression(u8 **cursor);
extern void debug_print_compiled_out(char *format, ...);
extern ScriptCmdPostObjectTag03Object *arena_allocate_counted_list0(u32 count, u32 size);
extern s32 field_message_post(void *arg0, void *arg1, void *arg2, void *arg3);
extern void script_command_post_object(ScriptCmdPostObjectTag03State *state, u32 type,
                        u32 identifier, u32 tag, u32 instance,
                        ScriptCmdPostObjectTag03Object *object);

s32 script_cmd_post_object_tag03(u32 flags, ScriptCmdPostObjectTag03State *state)
{
    u16 flag_bits;
    ScriptCmdPostObjectTag03Object *object;
    u8 *cursor;
    s32 value;

    flag_bits = (u16)flags;

    if (flags & 1) {
        cursor = state->cursor;
        cursor += 4;
        object = arena_allocate_counted_list0(1, 0x44);
        if (object == 0) {
            debug_print_compiled_out(script_cmd_post_object_tag03_message1);
        }
        state->object = object;

        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        object->value = (u16)value;

        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        object->value_1C = value;

        state->cursor = cursor;
        object->state = 0;
        script_command_post_object(state, 6, object->value, 3,
                    field_script_state.next_id, object);
    }

    if (flag_bits & 2) {
        object = state->object;
        if (state->handle == 0) {
            state->handle = field_message_post(state->handle_arg0, state->handle_arg1,
                                        state->handle_arg2, state->handle_arg3);
            state->retry_count++;
            if (state->retry_count == 5) {
                debug_print_compiled_out(script_cmd_post_object_tag03_message2);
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
