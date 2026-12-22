typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ScriptCmdCreateSlotObjectObject {
    u32 state;
    u8 pad_04[0x14];
    u16 identifier;
    u8 pad_1A[2];
    u32 slot;
} ScriptCmdCreateSlotObjectObject;

typedef struct ScriptCmdCreateSlotObjectState {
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
    ScriptCmdCreateSlotObjectObject *object;
} ScriptCmdCreateSlotObjectState;

typedef struct ScriptCmdCreateSlotObjectGlobal {
    u32 fields_00[6];
    struct {
        u32 state;
        u32 field_04;
    } entries[0x100];
} ScriptCmdCreateSlotObjectGlobal;

__declspec(section ".sdata2") extern const f32 lbl_8034C1E0;
extern char script_cmd_create_slot_object_message[];
extern ScriptCmdCreateSlotObjectGlobal field_script_state;

extern f32 script_eval_expression(u8 **cursor);
extern void debug_print_compiled_out(char *format, ...);
extern s32 field_message_post(void *arg0, void *arg1, void *arg2, void *arg3);
extern ScriptCmdCreateSlotObjectObject *script_slot_object_post(ScriptCmdCreateSlotObjectState *state, u32 identifier);
extern int __cntlzw(u32 value);

s32 script_cmd_create_slot_object(u32 flags, ScriptCmdCreateSlotObjectState *state)
{
    u16 flag_bits;
    ScriptCmdCreateSlotObjectObject *object;
    u8 *cursor;
    s32 value;

    flag_bits = (u16)flags;

    if (flags & 1) {
        cursor = state->cursor;
        cursor += 4;
        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        state->cursor = cursor;
        if (script_slot_object_post(state, value) == 0) {
            return 0;
        }
    }

    if (flag_bits & 2) {
        object = state->object;
        if (state->handle == 0) {
            state->handle = field_message_post(state->handle_arg0, state->handle_arg1,
                                        state->handle_arg2, state->handle_arg3);
            state->retry_count++;
            if (state->retry_count == 5) {
                debug_print_compiled_out(script_cmd_create_slot_object_message, object->identifier);
            }
        } else if (object->state == 2) {
            field_script_state.entries[object->slot].state = 2;
            return 0;
        }
    }

    return (u32)__cntlzw(flag_bits & 8) >> 5;
}
