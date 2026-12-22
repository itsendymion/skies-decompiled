typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ParserState {
    u8 pad_00[0x1C];
    u8 *cursor_1C;
} ParserState;

typedef struct Vector {
    f32 x;
    f32 y;
    f32 z;
} Vector;

typedef struct Interpolation {
    u32 field_00;
    u8 pad_04[0x14];
    u32 duration_18;
    f32 scalar_1C;
    u32 frame_20;
    f32 base_x_24;
    f32 base_y_28;
    f32 base_z_2C;
    u8 pad_30[0x14];
} Interpolation;

typedef struct State {
    u8 pad_00[0x1C];
    u8 *cursor_1C;
    u8 pad_20[0x10];
    Interpolation *interpolation_30;
} State;

typedef struct GlobalState {
    u8 pad_0000[0x15CC];
    s32 active_15CC;
    u8 pad_15D0[0x32C];
    Vector vector_18FC;
    s32 angles_1908[3];
} GlobalState;

typedef struct ScalarInput {
    f32 pad_00[2];
    f32 scalar_08;
} ScalarInput;

extern f32 lbl_8034C1E0;
extern GlobalState field_script_state;
extern ScalarInput script_camera_pull_back_vector;
extern char script_cmd_camera_pull_back_message[];

extern f32 script_eval_expression(u8 **cursor);
extern void *arena_allocate_counted_list0(s32 heap, u32 size);
extern void debug_print_compiled_out(char *format, ...);
extern void vector_rotate_by_angles(const void *input,
                        void *output,
                        s32 x,
                        s32 y,
                        s32 z);

s16 script_cmd_camera_pull_back(u32 flags, State *state)
{
    u16 masked_flags = flags;
    Interpolation *interpolation;

    if ((flags & 1) != 0) {
        u8 *cursor = state->cursor_1C + 4;
        f32 scalar;
        s32 parsed_duration;
        u32 duration;

        scalar = script_eval_expression(&cursor);
        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            duration = 0x7FFFFFFF;
        } else {
            parsed_duration = (s32)script_eval_expression(&cursor);
            duration = parsed_duration;
        }

        if (duration == 0 || duration == 1) {
            return 0;
        }

        field_script_state.active_15CC = 1;
        interpolation = arena_allocate_counted_list0(1, 0x44);
        if (interpolation == 0) {
            debug_print_compiled_out(script_cmd_camera_pull_back_message);
        }
        state->interpolation_30 = interpolation;
        interpolation->field_00 = 0;
        interpolation->frame_20 = 0;
        interpolation->duration_18 = duration;
        interpolation->scalar_1C = scalar;
        interpolation->base_x_24 = field_script_state.vector_18FC.x;
        interpolation->base_y_28 = field_script_state.vector_18FC.y;
        interpolation->base_z_2C = field_script_state.vector_18FC.z;
        state->cursor_1C = cursor;
    }

    if ((masked_flags & 2) != 0) {
        Vector transformed;
        f32 progress;
        f32 duration;
        f32 ratio;

        state = (State *)state->interpolation_30;
        interpolation = (Interpolation *)state;
        script_camera_pull_back_vector.scalar_08 = interpolation->scalar_1C;
        vector_rotate_by_angles(&script_camera_pull_back_vector,
                    &transformed,
                    field_script_state.angles_1908[0],
                    field_script_state.angles_1908[1],
                    field_script_state.angles_1908[2]);
        progress = (f32)interpolation->frame_20;
        duration = (f32)interpolation->duration_18;
        ratio = progress / duration;
        field_script_state.vector_18FC.x = interpolation->base_x_24 -
                                     transformed.x * ratio;
        field_script_state.vector_18FC.y = interpolation->base_y_28 -
                                     transformed.y * ratio;
        field_script_state.vector_18FC.z = interpolation->base_z_2C -
                                     transformed.z * ratio;
        if (interpolation->frame_20++ == interpolation->duration_18) {
            field_script_state.active_15CC = 0;
            return 0;
        }
    }

    if ((masked_flags & 8) != 0) {
        field_script_state.active_15CC = 0;
    }
    return 1;
}
