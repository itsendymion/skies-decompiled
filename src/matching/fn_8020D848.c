typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct ScriptCmdCreateType8Tag0Object {
    u32 state;
    u8 pad_04[0x14];
    u16 value_18;
    u8 pad_1A[2];
    s32 field_1C;
} ScriptCmdCreateType8Tag0Object;

typedef struct ScriptCmdCreateType8Tag0State {
    s32 active;
    u32 field_04;
    s32 handle;
    u8 pad_0C[4];
    s16 field_10;
    u8 pad_12[0x0A];
    u8 *cursor_1C;
    void *field_20;
    void *field_24;
    void *field_28;
    void *field_2C;
    ScriptCmdCreateType8Tag0Object *object_30;
} ScriptCmdCreateType8Tag0State;

typedef struct ScriptCmdCreateType8Tag0Global {
    u8 pad_00[8];
    s16 next_id;
} ScriptCmdCreateType8Tag0Global;

extern f32 lbl_8034C248;
extern ScriptCmdCreateType8Tag0Global field_script_state;
extern char script_cmd_create_type8_tag0_message1[];
extern char script_cmd_create_type8_tag0_message2[];
extern void *arena_allocate_counted_list0(s32 heap, u32 size);
extern f32 script_eval_expression(u8 **cursor);
extern void debug_print_compiled_out(char *message, ...);
extern void script_command_post_object_unlinked(ScriptCmdCreateType8Tag0State *state, u32 type,
                        u32 identifier, u32 tag, u32 instance,
                        ScriptCmdCreateType8Tag0Object *object);
extern void script_task_record_insert(ScriptCmdCreateType8Tag0State *state);
extern s32 field_message_post(void *type, void *identifier, void *tagged_id,
                       ScriptCmdCreateType8Tag0Object *object);

s32 script_cmd_create_type8_tag0(u16 flags, ScriptCmdCreateType8Tag0State *state)
{
    u16 masked_flags;
    u8 *cursor;
    u8 *values;
    s32 value;
    ScriptCmdCreateType8Tag0Object *object;
    s32 count;
    s32 index;
    s32 first_value;
    f32 sentinel;
    f32 first_sentinel;

    masked_flags = flags;

    if (flags & 1) {
        first_sentinel = lbl_8034C248;
        cursor = (u8 *)(state->cursor_1C += 4);
        if (first_sentinel == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        first_value = value;

        sentinel = lbl_8034C248;
        values = cursor;
        cursor += 4;
        count = *(s32 *)values;
        for (index = 0; index < count; index++) {
            object = arena_allocate_counted_list0(1, 0x44);
            if (object == 0) {
                debug_print_compiled_out(script_cmd_create_type8_tag0_message1);
            }
            state->object_30 = object;
            object->state = 0;
            if (sentinel == *(f32 *)cursor) {
                cursor += 4;
                value = 0x7FFFFFFF;
            } else {
                value = (s32)script_eval_expression(&cursor);
            }
            object->value_18 = value;
            object->field_1C = first_value;
            script_command_post_object_unlinked(state, 8, object->value_18, 0,
                        field_script_state.next_id, object);
            state->active = 1;
            state->field_10 = 0;
            script_task_record_insert(state);
        }

        state->cursor_1C = cursor;
        return 0;
    }

    if (masked_flags & 2) {
        ScriptCmdCreateType8Tag0Object *completion_object;

        completion_object = state->object_30;
        if (state->handle == 0) {
            state->handle = field_message_post(state->field_20, state->field_24,
                                        state->field_28, state->field_2C);
            state->field_10++;
            if (state->field_10 == 5) {
                debug_print_compiled_out(script_cmd_create_type8_tag0_message2);
            }
        } else if (completion_object->state == 2) {
            return 0;
        }
    }
    return 1;
}
