typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ScriptCmdCreateObjectsTag0fObject {
    u32 state;
    u8 pad_04[0x14];
    u16 identifier;
    u8 pad_1A[2];
    u32 value;
} ScriptCmdCreateObjectsTag0fObject;

typedef struct ScriptCmdCreateObjectsTag0fInput {
    u32 first_identifier;
    f32 value;
    u32 count;
} ScriptCmdCreateObjectsTag0fInput;

typedef struct ScriptCmdCreateObjectsTag0fState {
    s32 active;
    u8 pad_04[4];
    s32 handle;
    u8 pad_0C[4];
    s16 retry_count;
    u8 pad_12[0xA];
    ScriptCmdCreateObjectsTag0fInput *cursor;
    u32 handle_arg0;
    u32 handle_arg1;
    u32 handle_arg2;
    u32 handle_arg3;
    ScriptCmdCreateObjectsTag0fObject *object;
} ScriptCmdCreateObjectsTag0fState;

typedef struct ScriptCmdCreateObjectsTag0fGlobal {
    u8 pad_00[8];
    s16 next_id;
} ScriptCmdCreateObjectsTag0fGlobal;

__declspec(section ".sdata2") extern const f32 lbl_8034C1E0;
extern char script_cmd_create_objects_tag0f_message1[];
extern char script_cmd_create_objects_tag0f_message2[];
extern ScriptCmdCreateObjectsTag0fGlobal field_script_state;

extern f32 script_eval_expression(u8 **cursor);
extern void debug_print_compiled_out(char *format, ...);
extern ScriptCmdCreateObjectsTag0fObject *arena_allocate_counted_list0(u32 count, u32 size);
extern s32 field_message_post(void *arg0, void *arg1, void *arg2, void *arg3);
extern void resource_slots_post_create(u32 arg0, u32 arg1);
extern void script_command_post_object(ScriptCmdCreateObjectsTag0fState *state, u32 type,
                        u32 identifier, u32 tag, u32 instance,
                        ScriptCmdCreateObjectsTag0fObject *object);
extern void script_task_record_insert(ScriptCmdCreateObjectsTag0fState *state);

s32 script_cmd_create_objects_tag0f(u32 flags, ScriptCmdCreateObjectsTag0fState *state)
{
    s32 value;
    u16 flag_bits;
    ScriptCmdCreateObjectsTag0fInput *input;
    u8 *cursor;
    u8 *values;
    ScriptCmdCreateObjectsTag0fObject *object;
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
            resource_slots_post_create(first_identifier, value);
            return 0;
        }

        for (index = 0; index < count; index++) {
            object = arena_allocate_counted_list0(1, 0x44);
            if (object == 0) {
                debug_print_compiled_out(script_cmd_create_objects_tag0f_message1, index);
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
            script_command_post_object(state, 6, object->identifier, 0xF,
                        field_script_state.next_id, object);

            state->active = 1;
            state->retry_count = 0;
            script_task_record_insert(state);
        }

        state->cursor = (ScriptCmdCreateObjectsTag0fInput *)cursor;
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
                debug_print_compiled_out(script_cmd_create_objects_tag0f_message2);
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
