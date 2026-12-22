typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct ScriptCmdPostTag25Object {
    u32 state;
    u8 pad_04[0x14];
    u16 field_18;
    u8 pad_1A[2];
    u32 field_1C;
    u32 field_20;
    f32 field_24;
    f32 field_28;
    u32 field_2C;
} ScriptCmdPostTag25Object;

typedef struct ScriptCmdPostTag25State {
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
    ScriptCmdPostTag25Object *object;
} ScriptCmdPostTag25State;

typedef struct ScriptCmdPostTag25Global {
    u8 pad_00[8];
    s16 next_id;
} ScriptCmdPostTag25Global;

__declspec(section ".sdata2") extern const f32 lbl_8034C1A0;
__declspec(section ".sdata2") extern const f32 lbl_8034C1B0;
extern char script_cmd_post_tag25_message1[];
extern char script_cmd_post_tag25_message2[];
extern ScriptCmdPostTag25Global field_script_state;

extern f32 script_eval_expression(u8 **cursor);
extern void debug_print_compiled_out(char *format, ...);
extern ScriptCmdPostTag25Object *arena_allocate_counted_list0(u32 count, u32 size);
extern s32 field_message_post(void *arg0, void *arg1, void *arg2, void *arg3);
extern void script_command_post_object(ScriptCmdPostTag25State *state, u32 type,
                        u32 identifier, u32 tag, u32 instance,
                        ScriptCmdPostTag25Object *object);

s32 script_cmd_post_tag25(u32 flags, ScriptCmdPostTag25State *state)
{
    u16 flag_bits;
    u8 *cursor;
    ScriptCmdPostTag25Object *object;
    s32 value;
    u16 high;

    flag_bits = (u16)flags;

    if (flags & 1) {
        cursor = state->cursor;
        object = arena_allocate_counted_list0(1, 0x44);
        if (object == 0) {
            debug_print_compiled_out(script_cmd_post_tag25_message1);
        }
        state->object = object;
        cursor += 4;

        if (lbl_8034C1A0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7fffffff;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        object->field_18 = (u16)value;

        if (lbl_8034C1A0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7fffffff;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        object->field_1C = value;

        if (lbl_8034C1A0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7fffffff;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        object->field_20 = value;

        object->field_24 = script_eval_expression(&cursor);
        object->field_28 = script_eval_expression(&cursor);

        if (lbl_8034C1A0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7fffffff;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        object->field_2C = value;

        if (lbl_8034C1A0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7fffffff;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        high = (u16)value;

        if (lbl_8034C1A0 == object->field_28) {
            object->field_28 = lbl_8034C1B0;
        }
        if (object->field_2C == 0x7fffffff) {
            object->field_2C = 0;
        }
        object->field_2C = (u16)object->field_2C;
        object->field_2C |= (u32)high << 16;

        object->state = 0;
        script_command_post_object(state, 6, object->field_18, 0x25,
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
                debug_print_compiled_out(script_cmd_post_tag25_message2);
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
