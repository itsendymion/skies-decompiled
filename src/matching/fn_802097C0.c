typedef signed int s32;
typedef signed short s16;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn802097C0Object {
    u32 state;
    u8 pad_04[0x14];
    u16 identifier;
    u8 pad_1A[2];
    s32 first_value;
    u8 pad_20[4];
    f32 second_value;
} Fn802097C0Object;

typedef struct Fn802097C0State {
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
    Fn802097C0Object *object;
} Fn802097C0State;

typedef struct Fn802097C0Global {
    u8 pad_00[8];
    s16 next_id;
} Fn802097C0Global;

__declspec(section ".sdata2") extern const f32 lbl_8034C1E0;
extern char lbl_802D544C[];
extern char lbl_802D5468[];
extern Fn802097C0Global field_script_state;

extern f32 script_eval_expression(u8 **cursor);
extern void debug_print_compiled_out(char *format, ...);
extern Fn802097C0Object *arena_allocate_counted_list0(u32 count, u32 size);
extern s32 field_message_post(void *arg0, void *arg1, void *arg2, void *arg3);
extern void script_command_post_object(Fn802097C0State *state, u32 type,
                        u32 identifier, u32 tag, u32 instance,
                        Fn802097C0Object *object);

s32 script_cmd_post_object_tag2a(u16 flags, Fn802097C0State *state)
{
    u8 *cursor;
    Fn802097C0Object *object;
    s32 value;
    u16 flag_bits;

    flag_bits = flags;

    if (flag_bits & 1) {
        cursor = (u8 *)state->cursor;
        object = arena_allocate_counted_list0(1, 0x44);
        if (object == 0) {
            debug_print_compiled_out(lbl_802D544C);
        }
        state->object = object;

        cursor += 4;
        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        object->identifier = (u16)value;

        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        object->first_value = value;
        object->second_value = script_eval_expression(&cursor);
        object->state = 0;
        script_command_post_object(state, 6, object->identifier, 0x2A,
                    field_script_state.next_id, object);
        state->cursor = (u32)cursor;
    }

    if (flag_bits & 2) {
        object = state->object;
        if (state->handle == 0) {
            state->handle = field_message_post(state->handle_arg0, state->handle_arg1,
                                        state->handle_arg2, state->handle_arg3);
            state->retry_count++;
            if (state->retry_count == 5) {
                debug_print_compiled_out(lbl_802D5468);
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
