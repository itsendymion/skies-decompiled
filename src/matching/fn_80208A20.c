typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct ScriptCmdChangePartsObject {
    u32 state;
    u8 pad_04[0x14];
    u16 identifier;
    u8 pad_1A[2];
    u32 value_1C;
    u32 value_20;
} ScriptCmdChangePartsObject;

typedef struct ScriptCmdChangePartsState {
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
    ScriptCmdChangePartsObject *object;
} ScriptCmdChangePartsState;

typedef struct ScriptCmdChangePartsGlobal {
    u8 pad_00[8];
    s16 next_id;
} ScriptCmdChangePartsGlobal;

__declspec(section ".sdata2") extern const f32 lbl_8034C1E0;
extern char script_cmd_change_parts_message1[];
extern char script_cmd_change_parts_message2[];
extern ScriptCmdChangePartsGlobal field_script_state;

extern f32 script_eval_expression(u8 **cursor);
extern void debug_print_compiled_out(char *format, ...);
extern ScriptCmdChangePartsObject *arena_allocate_counted_list0(u32 count, u32 size);
extern s32 field_message_post(void *arg0, void *arg1, void *arg2, void *arg3);
extern void script_command_post_object(ScriptCmdChangePartsState *state, u32 type,
                        u32 identifier, u32 tag, u32 instance,
                        ScriptCmdChangePartsObject *object);

/*
 * Script command handler (descriptor script_opcode_table[0x61], flags 1): message 1 = parse
 * (script_command_parse), 2 = per-tick update (field_script_runtime_tick), 8 = destruct gate.
 * "ChangeParts": posts a type-6 message (tag 0x0E) for a new 0x44-byte object, retries
 * the post each tick while unhandled, and finishes at object state 2.
 */
s32 script_cmd_change_parts(u32 flags, ScriptCmdChangePartsState *state)
{
    u16 flag_bits;
    ScriptCmdChangePartsObject *object;
    u8 *cursor;
    s32 value;
    u16 identifier;

    flag_bits = flags;

    if (flags & 1) {
        cursor = (u8 *)state->cursor;
        cursor += 4;

        object = arena_allocate_counted_list0(1, 0x44);
        if (object == 0) {
            debug_print_compiled_out(script_cmd_change_parts_message1);
        }
        state->object = object;

        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        identifier = (u16)value;
        object->identifier = identifier;

        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        object->value_1C = value;

        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        object->value_20 = value;

        state->cursor = (u32)cursor;
        object->state = 0;
        script_command_post_object(state, 6, object->identifier, 0x0E, /* type 6, tag 0x0E */
                    field_script_state.next_id, object);
    }

    if (flag_bits & 2) {
        object = state->object;
        if (state->handle == 0) {
            state->handle = field_message_post(state->handle_arg0, state->handle_arg1,
                                        state->handle_arg2, state->handle_arg3);
            state->retry_count++;
            if (state->retry_count == 5) { /* logs once at the fifth failed post, keeps retrying */
                debug_print_compiled_out(script_cmd_change_parts_message2);
            }
        } else if (object->state == 2) { /* receiver finished: record is removed */
            return 0;
        }
    }

    if (flag_bits & 8) {
        return 1;
    }
    return 1;
}
