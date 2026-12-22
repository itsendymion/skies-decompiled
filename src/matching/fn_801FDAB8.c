typedef signed int s32;
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef float f32;

typedef struct ScriptCmdWaitButtonObject {
    u8 pad_00[0x1C];
    s32 state;
    s32 remaining;
} ScriptCmdWaitButtonObject;

typedef struct ScriptCmdWaitButtonState {
    u8 pad_00[0x1C];
    u8 *cursor;
    u8 pad_20[0x10];
    ScriptCmdWaitButtonObject *object;
} ScriptCmdWaitButtonState;

typedef struct ScriptCmdWaitButtonController {
    u8 pad_00[0x8];
    u32 flags;
} ScriptCmdWaitButtonController;

extern const f32 lbl_8034C1E0;
extern char script_cmd_wait_button_message[];
extern ScriptCmdWaitButtonController *pad_record_table[];
extern void *arena_allocate_counted_list0(s32 kind, u32 size);
extern void debug_print_compiled_out(const char *format, ...);
extern f32 script_eval_expression(u8 **cursor);

s32 script_cmd_wait_button(u32 flags, ScriptCmdWaitButtonState *state)
{
    u16 local_flags = flags;

    if (flags & 1) {
        u8 *cursor = state->cursor + 4;
        ScriptCmdWaitButtonObject *object = arena_allocate_counted_list0(1, 0x44);
        s32 value;

        if (object == 0) {
            debug_print_compiled_out(script_cmd_wait_button_message);
        }
        state->object = object;

        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        object->state = value;

        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        object->remaining = value;
        state->cursor = cursor;
    }

    if (local_flags & 2) {
        ScriptCmdWaitButtonObject *object = state->object;

        if (--object->remaining == 0) {
            return 0;
        }
        switch (object->state) {
        case 0:
            if ((pad_record_table[0]->flags & 0x100) != 0) {
                return 0;
            }
        case 1:
            if ((pad_record_table[0]->flags & 0x1000) != 0) {
                return 0;
            }
        case 2:
            if ((pad_record_table[0]->flags & 0x1F00) != 0) {
                return 0;
            }
        default:
            break;
        }
    }

    if (local_flags & 8) {
        return 0;
    }
    return 1;
}
