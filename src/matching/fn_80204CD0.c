typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ParserState {
    u8 pad_00[0x1C];
    u8 *cursor_1C;
} ParserState;

typedef struct ScriptCmdCameraSetPoseGlobal {
    u8 pad_0000[0x18FC];
    f32 first_18FC;
    f32 second_1900;
    f32 third_1904;
    s32 fourth_1908;
    s32 fifth_190C;
    s32 sixth_1910;
} ScriptCmdCameraSetPoseGlobal;

extern const f32 lbl_8034C1F0;
extern ScriptCmdCameraSetPoseGlobal field_script_state;
extern f32 script_eval_expression(u8 **cursor);
extern void script_camera_path_free(void);

s32 script_cmd_camera_set_pose(u32 flags, ParserState *state)
{
    f32 first;
    f32 second;
    f32 third;
    f32 fourth;
    f32 fifth;
    f32 sixth;
    u16 masked_flags = flags;
    u8 *cursor;

    if ((flags & 1) != 0) {
        cursor = state->cursor_1C;

        script_camera_path_free();
        cursor += 4;
        first = script_eval_expression(&cursor);
        second = script_eval_expression(&cursor);
        third = script_eval_expression(&cursor);
        fourth = script_eval_expression(&cursor);
        fifth = script_eval_expression(&cursor);
        sixth = script_eval_expression(&cursor);
        state->cursor_1C = cursor;
        field_script_state.first_18FC = first;
        field_script_state.second_1900 = second;
        field_script_state.third_1904 = third;
        field_script_state.fourth_1908 = (s32)(lbl_8034C1F0 * fourth);
        field_script_state.fifth_190C = (s32)(lbl_8034C1F0 * fifth);
        field_script_state.sixth_1910 = (s32)(lbl_8034C1F0 * sixth);
    }

    if ((masked_flags & 8) != 0) {
        return 1;
    }
    return 0;
}
