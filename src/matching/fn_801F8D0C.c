typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct CommandObject {
    u32 state;
    u8 pad_04[0x14];
    u16 identifier;
    u8 pad_1A[2];
    s32 first_value;
    s32 second_value;
    f32 first_float;
    f32 second_float;
    s32 third_value;
} CommandObject;

typedef struct ParserState {
    u8 pad_00[0x8];
    s32 handle;
    u8 pad_0C[0x4];
    s16 retry_count;
    u8 pad_12[0xA];
    u8 *cursor;
    void *handle_arg0;
    void *handle_arg1;
    void *handle_arg2;
    void *handle_arg3;
    CommandObject *object;
} ParserState;

typedef struct RuntimeGlobal {
    u8 pad_00[0x8];
    s16 next_id;
} RuntimeGlobal;

__declspec(section ".sdata2") extern const f32 lbl_8034C1A0;
__declspec(section ".sdata2") extern const f32 lbl_8034C1B0;
extern RuntimeGlobal field_script_state;
extern char script_cmd_post_type6_tag20_message1[];
extern char script_cmd_post_type6_tag20_message2[];
extern f32 script_eval_expression(u8 **cursor);
extern CommandObject *arena_allocate_counted_list0(s32 heap, u32 size);
extern void debug_print_compiled_out(const char *format, ...);
extern s32 field_message_post(void *arg0, void *arg1, void *arg2, void *arg3);
extern void script_command_post_object(ParserState *state, u32 type, u32 identifier,
                        u32 tag, u32 instance, CommandObject *object);

s32 script_cmd_post_type6_tag20(u32 flags, ParserState *state)
{
    u16 masked_flags;
    u8 *cursor;
    CommandObject *object;
    s32 value;
    f32 second_float;

    masked_flags = (u16)flags;
    if (flags & 1) {
        cursor = state->cursor;
        object = arena_allocate_counted_list0(1, 0x44);
        if (object == 0) {
            debug_print_compiled_out(script_cmd_post_type6_tag20_message1);
        }
        state->object = object;
        cursor += 4;

        if (lbl_8034C1A0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        object->identifier = (u16)value;

        if (lbl_8034C1A0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        object->first_value = value;

        if (lbl_8034C1A0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        object->second_value = value;

        object->first_float = script_eval_expression(&cursor);
        object->second_float = script_eval_expression(&cursor);

        if (lbl_8034C1A0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        object->third_value = value;

        second_float = object->second_float;
        if (lbl_8034C1A0 == second_float) {
            object->second_float = lbl_8034C1B0;
        }
        if (object->third_value == 0x7FFFFFFF) {
            object->third_value = 0;
        }
        object->state = 0;
        script_command_post_object(state, 6, object->identifier, 0x20,
                    field_script_state.next_id, object);
        state->cursor = cursor;
    }

    if (masked_flags & 2) {
        object = state->object;
        if (state->handle == 0) {
            state->handle = field_message_post(state->handle_arg0, state->handle_arg1,
                                        state->handle_arg2, state->handle_arg3);
            state->retry_count++;
            if (state->retry_count == 5) {
                debug_print_compiled_out(script_cmd_post_type6_tag20_message2);
            }
        } else if (object->state == 2) {
            return 0;
        }
    }

    if (masked_flags & 8) {
        return 1;
    }
    return 1;
}
