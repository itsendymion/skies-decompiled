typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ParserState {
    u8 pad_00[4];
    u32 field_04;
    u8 pad_08[0x14];
    u8 *cursor_1C;
    u32 field_20;
} ParserState;

typedef struct RouteRuntime {
    u8 pad_00[0x88];
    u32 flags_88;
} RouteRuntime;

extern f32 lbl_8034C1E0;
extern RouteRuntime event_flag_bits;
extern f32 script_eval_expression(u8 **cursor);
extern void script_camera_path_free(void);
extern s32 camera_kind_current(void);
extern void camera_request_set_kind15(void);
extern void camera_request_set_flag0(s8 enabled);

s16 script_cmd_camera_effect_end(u32 flags, ParserState *state)
{
    s32 value;
    u16 masked_flags = flags;
    s8 mode;
    u8 *cursor;

    if ((flags & 1) != 0) {
        cursor = state->cursor_1C;

        script_camera_path_free();
        cursor += 4;
        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        state->cursor_1C = cursor;

        mode = camera_kind_current();
        camera_request_set_kind15();
        if (value == 0) {
            camera_request_set_flag0(1);
        } else {
            camera_request_set_flag0(0);
        }

        if (mode == 2) {
            state->field_20 = 2;
            state->field_04 = 0;
            return 1;
        }
    }

    if ((masked_flags & 2) != 0) {
        if (--state->field_20 == 0) {
            event_flag_bits.flags_88 &= 0xFFFFFFFD;
            state->field_20 = 0;
            return 0;
        }
        return 1;
    }

    if ((masked_flags & 8) != 0) {
        return 1;
    }
    return 0;
}
