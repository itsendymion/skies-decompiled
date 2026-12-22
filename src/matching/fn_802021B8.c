typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct CommandObject {
    u32 state;
    u8 pad_04[0x14];
    s32 value;
    s32 second_value;
    s32 third_value;
    u8 pad_24[0x20];
} CommandObject;

typedef struct ParserState {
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
    CommandObject *object;
} ParserState;

typedef struct RuntimeGlobal {
    u8 pad_00[0x8];
    s16 next_id;
} RuntimeGlobal;

extern char script_cmd_queue_type7_tag0_message1[];
extern char script_cmd_queue_type7_tag0_message2[];
extern const f32 lbl_8034C1E0;
extern RuntimeGlobal field_script_state;
extern f32 script_eval_expression(u8 **cursor);
extern void debug_print_compiled_out(char *format, ...);
extern CommandObject *arena_allocate_counted_list0(s32 heap, u32 size);
extern s32 field_message_post(void *arg0, void *arg1, void *arg2, void *arg3);
extern void script_command_post_object_unlinked(ParserState *state, s32 type, s32 value,
                       s32 tag, s16 instance, CommandObject *object);

s32 script_cmd_queue_type7_tag0(u16 flags, ParserState *state) {
    u8 *cursor;
    CommandObject *object;
    s32 value;
    u16 masked_flags;

    masked_flags = flags;
    if ((flags & 1) != 0) {
        cursor = (u8 *)state->cursor;
        cursor += 4;
        object = arena_allocate_counted_list0(1, sizeof(CommandObject));
        if (object == 0) {
            debug_print_compiled_out(script_cmd_queue_type7_tag0_message1);
        }
        state->object = object;

        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        object->value = value;

        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        object->second_value = value;

        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        object->third_value = value;
        state->cursor = (u32)cursor;
        if (object->third_value == 0x7FFFFFFF) {
            object->third_value = 0;
        }
        object->state = 0;
        script_command_post_object_unlinked(state, 7, object->value, 0,
                    field_script_state.next_id, object);
    }

    if ((masked_flags & 2) != 0) {
        object = state->object;
        if (state->handle == 0) {
            state->handle = field_message_post(state->handle_arg0, state->handle_arg1,
                                        state->handle_arg2, state->handle_arg3);
            state->retry_count++;
            if (state->retry_count == 5) {
                debug_print_compiled_out(script_cmd_queue_type7_tag0_message2);
            }
        } else if (object->state == 2) {
            return 0;
        }
    }

    if ((masked_flags & 8) != 0) {
        return 0;
    }
    return 1;
}
