typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ScriptCmdCameraAnglesEasedObject {
    s32 count;
    s32 delta_x;
    s32 delta_y;
    s32 delta_z;
    s32 target_x;
    s32 target_y;
    s32 target_z;
} ScriptCmdCameraAnglesEasedObject;

typedef struct ScriptCmdCameraAnglesEasedState {
    u8 pad_00[0x10];
    s16 frame;
    u8 pad_12[0xA];
    u8 *cursor;
    u8 pad_20[0x10];
    ScriptCmdCameraAnglesEasedObject *object;
} ScriptCmdCameraAnglesEasedState;

typedef struct ScriptCmdCameraAnglesEasedGlobal {
    u8 pad_0000[0x15CC];
    s32 active;
    u8 pad_15D0[0x338];
    s32 angle_x;
    s32 angle_y;
    s32 angle_z;
} ScriptCmdCameraAnglesEasedGlobal;

extern f32 lbl_8034C1E0;
extern f32 lbl_8034C1F0;
extern ScriptCmdCameraAnglesEasedGlobal field_script_state;

extern f32 script_eval_expression(u8 **cursor);
extern void script_camera_path_free(void);
extern ScriptCmdCameraAnglesEasedObject *arena_allocate_counted_list0(s32 heap, u32 size);

s16 script_cmd_camera_angles_eased(u32 flags, ScriptCmdCameraAnglesEasedState *state)
{
    s32 value;
    u16 masked_flags;
    s32 first;
    s32 second;
    s32 third;
    u8 *cursor;

    masked_flags = flags;

    if ((flags & 1) != 0) {
        ScriptCmdCameraAnglesEasedObject *object;

        cursor = state->cursor;
        script_camera_path_free();
        cursor += 4;
        first = (s32)(script_eval_expression(&cursor) * lbl_8034C1F0);
        second = (s32)(script_eval_expression(&cursor) * lbl_8034C1F0);
        third = (s32)(script_eval_expression(&cursor) * lbl_8034C1F0);
        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        state->cursor = cursor;
        if (value <= 0 || value == 1) {
            field_script_state.angle_x = first;
            field_script_state.angle_y = second;
            field_script_state.angle_z = third;
            return 0;
        }

        field_script_state.active = 1;
        object = arena_allocate_counted_list0(1, 0x1C);
        object->count = value;
        object->delta_x = (s16)(first - field_script_state.angle_x) / value;
        object->delta_y = (s16)(second - field_script_state.angle_y) / value;
        object->delta_z = (s16)(third - field_script_state.angle_z) / value;
        object->target_x = first;
        object->target_y = second;
        object->target_z = third;
        state->object = object;
    }

    if ((masked_flags & 2) != 0) {
        ScriptCmdCameraAnglesEasedObject *object = state->object;
        s16 frame;

        field_script_state.angle_x += object->delta_x;
        field_script_state.angle_y += object->delta_y;
        field_script_state.angle_z += object->delta_z;
        frame = state->frame;
        state->frame = frame + 1;
        if (frame == object->count) {
            field_script_state.active = 0;
            return 0;
        }
    }

    if ((masked_flags & 8) != 0) {
        field_script_state.active = 0;
    }
    return 1;
}
