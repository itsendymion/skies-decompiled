typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct CommandObject {
    f32 first;
    f32 second;
    f32 third;
    f32 fourth;
    f32 fifth;
    f32 sixth;
    f32 seventh;
    f32 eighth;
    s32 value;
} CommandObject;

typedef struct ParserState {
    u8 pad_00[0x4];
    u32 field_04;
    u8 pad_08[0x14];
    u8 *cursor_1C;
    u32 counter_20;
    u8 pad_24[0xC];
    CommandObject *object_30;
} ParserState;

extern const f32 lbl_8034C1E0;
extern f32 script_eval_expression(u8 **cursor);
extern void script_camera_path_free(void);
extern CommandObject *arena_allocate_counted_list0(s32 heap, u32 size);
extern void camera_request_set_scalar50(f32 scalar);
extern void camera_request_set_scalar4c(f32 scalar);
extern void camera_request_set_vector28(f32 scalar0, f32 scalar1, f32 scalar2);
extern void camera_request_set_vector10(f32 scalar0, f32 scalar1, f32 scalar2);
extern void camera_view_request_start(u8 value);
extern void camera_request_set_flag0(s8 enabled);

s16 script_cmd_camera_effect3_delayed(u32 flags, ParserState *state)
{
    CommandObject *object;
    s32 value;
    u16 masked_flags = flags;
    u8 *cursor;

    if ((flags & 1) != 0) {
        cursor = state->cursor_1C;

        script_camera_path_free();
        cursor += 4;
        object = arena_allocate_counted_list0(1, sizeof(CommandObject));
        object->first = script_eval_expression(&cursor);
        object->second = script_eval_expression(&cursor);
        object->third = script_eval_expression(&cursor);
        object->fourth = script_eval_expression(&cursor);
        object->fifth = script_eval_expression(&cursor);
        object->sixth = script_eval_expression(&cursor);
        object->seventh = script_eval_expression(&cursor);
        object->eighth = script_eval_expression(&cursor);
        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        object->value = value;
        state->object_30 = object;
        state->cursor_1C = cursor;
        state->counter_20 = 2;
        state->field_04 = 0;
        return 1;
    }

    if ((masked_flags & 2) != 0) {
        if (--state->counter_20 == 0) {
            object = state->object_30;
            state->counter_20 = 0;
            camera_view_request_start(3);
            if (lbl_8034C1E0 != object->first) {
                camera_request_set_vector28(object->first, object->second, object->third);
            }
            if (lbl_8034C1E0 != object->fourth) {
                camera_request_set_vector10(object->fourth, object->fifth, object->sixth);
            }
            if (lbl_8034C1E0 != object->seventh) {
                camera_request_set_scalar4c(object->seventh);
            }
            if (lbl_8034C1E0 != object->eighth) {
                camera_request_set_scalar50(object->eighth);
            }
            if (object->value == 0) {
                camera_request_set_flag0(1);
            } else {
                camera_request_set_flag0(0);
            }
            return 0;
        }
        return 1;
    }

    if ((masked_flags & 8) != 0) {
        return 1;
    }
    return 0;
}
