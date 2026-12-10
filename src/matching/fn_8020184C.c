typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn8020184CObject {
    u32 state;
    u8 pad_04[0x14];
    u16 identifier;
    u8 pad_1A[2];
    u32 value;
    u8 pad_20[0x24];
} Fn8020184CObject;

typedef struct Fn8020184CState {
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
    Fn8020184CObject *object;
} Fn8020184CState;

typedef struct Fn8020184CGlobal {
    u8 pad_00[8];
    s16 next_id;
} Fn8020184CGlobal;

__declspec(section ".sdata2") extern const f32 lbl_8034C1E0;
extern char lbl_802D4E70[];
extern char lbl_802D4E84[];
extern Fn8020184CGlobal field_script_state;

extern f32 script_eval_expression(u8 **cursor);
extern void debug_print_compiled_out(char *format, ...);
extern Fn8020184CObject *arena_allocate_counted_list0(u32 count, u32 size);
extern s32 field_message_post(void *arg0, void *arg1, void *arg2, void *arg3);
extern void script_command_post_object(Fn8020184CState *state, u32 type,
                        u32 identifier, u32 tag, u32 instance,
                        Fn8020184CObject *object);

s32 script_cmd_queue_type6_tag27(u16 flags, Fn8020184CState *state)
{
    u16 flag_bits;
    u8 *cursor;
    s32 value;
    Fn8020184CObject *object;

    flag_bits = flags;
    if (flags & 1) {
        cursor = state->cursor + 4;
        object = arena_allocate_counted_list0(1, sizeof(Fn8020184CObject));
        if (object == 0) {
            debug_print_compiled_out(lbl_802D4E70);
        }
        state->object = object;
        object->state = 0;

        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        object->identifier = (s16)value;

        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        object->value = (u16)value;

        state->cursor = cursor;
        script_command_post_object(state, 6, object->identifier, 0x27,
                    field_script_state.next_id, object);
    }

    if (flag_bits & 2) {
        object = state->object;
        if (state->handle == 0) {
            state->handle = field_message_post(state->handle_arg0, state->handle_arg1,
                                        state->handle_arg2, state->handle_arg3);
            state->retry_count++;
            if (state->retry_count == 5) {
                debug_print_compiled_out(lbl_802D4E84);
            }
        } else if (object->state == 2) {
            return 0;
        }
    }

    if (flag_bits & 8) {
        return 0;
    }
    return 1;
}
