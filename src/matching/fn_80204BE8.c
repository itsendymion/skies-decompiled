typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ParserState {
    u8 pad_00[0x1C];
    u8 *cursor;
} ParserState;

typedef struct Vector {
    f32 x;
    f32 y;
    f32 z;
} Vector;

typedef struct GlobalState {
    u8 pad_0000[0x18FC];
    Vector vector_18FC;
    s32 angles_1908[3];
} GlobalState;

extern GlobalState field_script_state;
extern f32 script_eval_expression(u8 **cursor);
extern void script_camera_path_free(void);
extern void points_to_rotation(Vector *first, Vector *second, s32 *out);

s16 script_cmd_camera_place_aim(u32 flags, ParserState *state)
{
    u16 narrowed_flags = flags;

    if ((flags & 1) != 0) {
        u8 *cursor;
        Vector first;
        Vector second;

        cursor = state->cursor;
        script_camera_path_free();
        cursor += 4;

        first.x = script_eval_expression(&cursor);
        first.y = script_eval_expression(&cursor);
        first.z = script_eval_expression(&cursor);
        second.x = script_eval_expression(&cursor);
        second.y = script_eval_expression(&cursor);
        second.z = script_eval_expression(&cursor);

        state->cursor = cursor;
        field_script_state.vector_18FC.x = first.x;
        field_script_state.vector_18FC.y = first.y;
        field_script_state.vector_18FC.z = first.z;
        points_to_rotation(&second, &first,
                    field_script_state.angles_1908);
    }

    if ((narrowed_flags & 8) != 0) {
        return 1;
    }
    return 0;
}
