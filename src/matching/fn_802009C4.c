typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct ParserState {
    u8 pad_00[0x1C];
    u32 cursor;
} ParserState;

extern f32 lbl_8034C1E0;
extern f32 script_eval_expression(u8 **cursor);
extern void scene_light_set_numbered(s32 first_identifier, s32 second_identifier,
                        f32 first, f32 second, f32 third, f32 fourth,
                        f32 fifth, f32 sixth, f32 seventh, f32 eighth);

s32 script_cmd_camera_record_set(u32 flags, ParserState *state) {
    if ((flags & 1) != 0) {
        u8 *cursor = (u8 *)(state->cursor + 4);
        s32 value;
        f32 first;
        f32 second;
        f32 third;
        f32 fourth;
        f32 fifth;
        f32 sixth;
        f32 seventh;
        f32 eighth;
        s32 first_identifier;

        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        first_identifier = value;

        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }

        first = script_eval_expression(&cursor);
        second = script_eval_expression(&cursor);
        third = script_eval_expression(&cursor);
        fourth = script_eval_expression(&cursor);
        fifth = script_eval_expression(&cursor);
        sixth = script_eval_expression(&cursor);
        seventh = script_eval_expression(&cursor);
        eighth = script_eval_expression(&cursor);
        scene_light_set_numbered(first_identifier, value, first, second,
                    third, fourth, fifth, sixth, seventh, eighth);

        state->cursor = (u32)cursor;
    }
    return 0;
}
