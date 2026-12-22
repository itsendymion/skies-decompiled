typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ScriptCmdCreateObjectsTag1dInput {
    u32 field_00;
    f32 field_04;
    u32 field_08;
    u32 field_0C;
    u32 field_10;
} ScriptCmdCreateObjectsTag1dInput;

typedef struct ScriptCmdCreateObjectsTag1dObject {
    u32 state;
    u8 pad_04[0x14];
    u16 identifier;
    u8 pad_1A[2];
    u32 field_1C;
} ScriptCmdCreateObjectsTag1dObject;

typedef struct ScriptCmdCreateObjectsTag1dRecord {
    s32 active;
    u32 field_04;
    s32 field_08;
    void *object_0C;
    s16 field_10;
    u16 field_12;
    u32 field_14;
    u32 field_18;
    ScriptCmdCreateObjectsTag1dInput *cursor_1C;
    u32 handle_arg0;
    u32 handle_arg1;
    u32 handle_arg2;
    u32 handle_arg3;
    ScriptCmdCreateObjectsTag1dObject *object;
} ScriptCmdCreateObjectsTag1dRecord;

typedef struct ScriptCmdCreateObjectsTag1dGlobal {
    u8 pad_00[8];
    s16 next_id;
} ScriptCmdCreateObjectsTag1dGlobal;

__declspec(section ".sdata2") extern const f32 lbl_8034C1E0;
extern char script_cmd_create_objects_tag1d_message1[];
extern char script_cmd_create_objects_tag1d_message2[];
extern ScriptCmdCreateObjectsTag1dGlobal field_script_state;

extern f32 script_eval_expression(u8 **cursor);
extern void debug_print_compiled_out(char *format, ...);
extern ScriptCmdCreateObjectsTag1dObject *arena_allocate_counted_list0(u32 count, u32 size);
extern s32 field_message_post(void *arg0, void *arg1, void *arg2, void *arg3);
extern void script_create_objects_tag1d_all_slots(u32 arg0, u32 arg1);
extern void script_command_post_object(ScriptCmdCreateObjectsTag1dRecord *record, u32 type,
                        u32 identifier, u32 tag, u32 instance,
                        ScriptCmdCreateObjectsTag1dObject *object);
extern void script_task_record_insert(ScriptCmdCreateObjectsTag1dRecord *record);

s32 script_cmd_create_objects_tag1d(u32 flags, ScriptCmdCreateObjectsTag1dRecord *record)
{
    u16 flag_bits;
    s32 value;
    ScriptCmdCreateObjectsTag1dInput *input;
    u8 *cursor;
    u8 *values;
    ScriptCmdCreateObjectsTag1dObject *object;
    u32 first;
    u32 count;
    s32 identifier;
    s32 index;

    flag_bits = flags;

    if (flags & 1) {
        input = record->cursor_1C;
        cursor = (u8 *)input;
        cursor += 4;
        first = input->field_00;
        if (lbl_8034C1E0 == input->field_04) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        values = cursor;
        cursor += 4;
        count = *(u32 *)values;
        if (count == 0x10000) {
            script_create_objects_tag1d_all_slots(first, value);
            return 0;
        }

        for (index = 0; index < count; index++) {
            object = arena_allocate_counted_list0(1, 0x44);
            if (object == 0) {
                debug_print_compiled_out(script_cmd_create_objects_tag1d_message1, index);
            }
            record->object = object;
            object->state = 0;
            if (lbl_8034C1E0 == *(f32 *)cursor) {
                cursor += 4;
                identifier = 0x7FFFFFFF;
            } else {
                identifier = (s32)script_eval_expression(&cursor);
            }
            object->identifier = (u16)identifier;
            object->field_1C = value;
            script_command_post_object(record, 6, object->identifier, 0x1D,
                        field_script_state.next_id, object);
            record->active = 1;
            record->field_10 = 0;
            script_task_record_insert(record);
        }
        record->cursor_1C = (ScriptCmdCreateObjectsTag1dInput *)cursor;
        return 0;
    }

    if (flag_bits & 2) {
        object = record->object;
        if (record->field_08 == 0) {
            record->field_08 = field_message_post((void *)record->handle_arg0,
                                           (void *)record->handle_arg1,
                                           (void *)record->handle_arg2,
                                           (void *)record->handle_arg3);
            record->field_10++;
            if (record->field_10 == 5) {
                debug_print_compiled_out(script_cmd_create_objects_tag1d_message2);
            }
        }
        if (object->state == 2) {
            return 0;
        }
    }

    if (flag_bits & 8) {
        return 1;
    }
    return 1;
}
