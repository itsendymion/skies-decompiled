typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned short u16;
typedef float f32;

typedef struct ParserState {
    u8 pad_00[0x1C];
    u32 cursor;
} ParserState;

extern u8 field_script_state[];
extern f32 lbl_8034C1E0;
extern f32 script_eval_expression(u8 **cursor);
extern void scene_light_set_colour(s32 identifier, f32 first, f32 second, f32 third);

s32 script_cmd_camera_track1_set(u32 flags, ParserState *state) {
    s32 identifier;
    u16 masked_flags = flags;

    if ((flags & 1) != 0) {
        u8 *cursor = (u8 *)(state->cursor + 4);
        f32 first;
        f32 second;
        f32 third;

        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            identifier = 0x7FFFFFFF;
        } else {
            identifier = (s32)script_eval_expression(&cursor);
        }

        first = script_eval_expression(&cursor);
        second = script_eval_expression(&cursor);
        third = script_eval_expression(&cursor);
        scene_light_set_colour(identifier, first, second, third);

        state->cursor = (u32)cursor;
        *(u32 *)(field_script_state + 0xC6C) = 0;
        *(u16 *)(field_script_state + 0xC86) = 0;
    }

    if ((masked_flags & 8) != 0) {
        return 0;
    }
    return 0;
}
