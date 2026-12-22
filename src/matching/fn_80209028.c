typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ScriptCmdCreateObjectsTag1eObject {
    u32 state;
    u8 pad_04[0x14];
    u16 identifier;
    u8 pad_1A[2];
    u32 value;
} ScriptCmdCreateObjectsTag1eObject;

typedef struct ScriptCmdCreateObjectsTag1eInput {
    u32 first_identifier;
    f32 value;
    u32 count;
} ScriptCmdCreateObjectsTag1eInput;

typedef struct ScriptCmdCreateObjectsTag1eState {
    s32 active;
    u8 pad_04[4];
    s32 handle;
    u8 pad_0C[4];
    s16 retry_count;
    u8 pad_12[0xA];
    ScriptCmdCreateObjectsTag1eInput *cursor;
    u32 handle_arg0;
    u32 handle_arg1;
    u32 handle_arg2;
    u32 handle_arg3;
    ScriptCmdCreateObjectsTag1eObject *object;
} ScriptCmdCreateObjectsTag1eState;

typedef struct ScriptCmdCreateObjectsTag1eGlobal {
    u8 pad_00[8];
    s16 next_id;
} ScriptCmdCreateObjectsTag1eGlobal;

__declspec(section ".sdata2") extern const f32 lbl_8034C1E0;
extern char script_cmd_create_objects_tag1e_message1[];
extern char script_cmd_create_objects_tag1e_message2[];
extern ScriptCmdCreateObjectsTag1eGlobal field_script_state;

extern f32 script_eval_expression(u8 **cursor);
extern void debug_print_compiled_out(char *format, ...);
extern ScriptCmdCreateObjectsTag1eObject *arena_allocate_counted_list0(u32 count, u32 size);
extern s32 field_message_post(void *arg0, void *arg1, void *arg2, void *arg3);
extern void script_create_objects_tag1e_all_slots(u32 arg0, u32 arg1);
extern void script_command_post_object(ScriptCmdCreateObjectsTag1eState *state, u32 type,
                        u32 identifier, u32 tag, u32 instance,
                        ScriptCmdCreateObjectsTag1eObject *object);
extern void script_task_record_insert(ScriptCmdCreateObjectsTag1eState *state);

s32 script_cmd_create_objects_tag1e(u32 flags, ScriptCmdCreateObjectsTag1eState *state)
{
    s32 value;
    u16 flag_bits;
    ScriptCmdCreateObjectsTag1eInput *input;
    u8 *cursor;
    u8 *values;
    ScriptCmdCreateObjectsTag1eObject *object;
    u32 first_identifier;
    u32 count;
    s32 identifier;
    s32 index;

    flag_bits = flags;

    if (flags & 1) {
        input = state->cursor;
        cursor = (u8 *)input;
        cursor += 4;
        first_identifier = input->first_identifier;

        if (lbl_8034C1E0 == input->value) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }

        values = cursor;
        cursor += 4;
        count = *(u32 *)values;

        if (count == 0x10000) {
            script_create_objects_tag1e_all_slots(first_identifier, value);
            return 0;
        }

        for (index = 0; index < count; index++) {
            object = arena_allocate_counted_list0(1, 0x44);
            if (object == 0) {
                debug_print_compiled_out(script_cmd_create_objects_tag1e_message1, index);
            }
            state->object = object;
            object->state = 0;

            if (lbl_8034C1E0 == *(f32 *)cursor) {
                cursor += 4;
                identifier = 0x7FFFFFFF;
            } else {
                identifier = (s32)script_eval_expression(&cursor);
            }
            object->identifier = (u16)identifier;
            object->value = value;
            script_command_post_object(state, 6, object->identifier, 0x1E,
                        field_script_state.next_id, object);

            state->active = 1;
            state->retry_count = 0;
            script_task_record_insert(state);
        }

        state->cursor = (ScriptCmdCreateObjectsTag1eInput *)cursor;
        return 0;
    }

    if (flag_bits & 2) {
        object = state->object;
        if (state->handle == 0) {
            state->handle = field_message_post((void *)state->handle_arg0,
                                        (void *)state->handle_arg1,
                                        (void *)state->handle_arg2,
                                        (void *)state->handle_arg3);
            state->retry_count++;
            if (state->retry_count == 5) {
                debug_print_compiled_out(script_cmd_create_objects_tag1e_message2);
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
