typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ScriptCmdCameraFacePointVector {
    f32 x;
    f32 y;
    f32 z;
} ScriptCmdCameraFacePointVector;

typedef struct ScriptCmdCameraFacePointObject {
    s32 count;
    s32 delta_x;
    s32 delta_y;
    s32 delta_z;
    s32 target_x;
    s32 target_y;
    s32 target_z;
} ScriptCmdCameraFacePointObject;

typedef struct ScriptCmdCameraFacePointState {
    u8 pad_00[0x10];
    s16 frame;
    u8 pad_12[0xA];
    u8 *cursor;
    u8 pad_20[0x10];
    ScriptCmdCameraFacePointObject *object;
} ScriptCmdCameraFacePointState;

typedef struct ScriptCmdCameraFacePointGlobal {
    u8 pad_0000[0x15CC];
    s32 active;
    u8 pad_15D0[0x32C];
    ScriptCmdCameraFacePointVector vector;
    s32 angles[3];
} ScriptCmdCameraFacePointGlobal;

extern f32 lbl_8034C1E0;
extern ScriptCmdCameraFacePointGlobal field_script_state;

extern f32 script_eval_expression(u8 **cursor);
extern void script_camera_path_free(void);
extern void points_to_rotation(ScriptCmdCameraFacePointVector *first,
                        ScriptCmdCameraFacePointVector *second,
                        s32 *out);
extern ScriptCmdCameraFacePointObject *arena_allocate_counted_list0(s32 heap, u32 size);

s16 script_cmd_camera_face_point(u32 flags, ScriptCmdCameraFacePointState *state)
{
    s32 count;
    u16 masked_flags;

    masked_flags = flags;
    if ((flags & 1) != 0) {
        ScriptCmdCameraFacePointObject *object;
        ScriptCmdCameraFacePointVector target;
        s32 angles[3];
        u8 *cursor;

        cursor = state->cursor;
        script_camera_path_free();
        cursor += 4;
        target.x = script_eval_expression(&cursor);
        target.y = script_eval_expression(&cursor);
        target.z = script_eval_expression(&cursor);
        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            count = 0x7FFFFFFF;
        } else {
            count = (s32)script_eval_expression(&cursor);
        }
        state->cursor = cursor;
        points_to_rotation(&target, &field_script_state.vector, angles);
        if (count <= 0 || count == 1) {
            field_script_state.angles[0] = angles[0];
            field_script_state.angles[1] = angles[1];
            field_script_state.angles[2] = angles[2];
            return 0;
        }

        field_script_state.active = 1;
        object = arena_allocate_counted_list0(1, 0x1C);
        object->count = count;
        object->delta_x = (s16)(angles[0] - field_script_state.angles[0]) / count;
        object->delta_y = (s16)(angles[1] - field_script_state.angles[1]) / count;
        object->delta_z = (s16)(angles[2] - field_script_state.angles[2]) / count;
        object->target_x = angles[0];
        object->target_y = angles[1];
        object->target_z = angles[2];
        state->object = object;
    }

    if ((masked_flags & 2) != 0) {
        ScriptCmdCameraFacePointObject *object = state->object;
        s16 frame;

        field_script_state.angles[0] += object->delta_x;
        field_script_state.angles[1] += object->delta_y;
        field_script_state.angles[2] += object->delta_z;
        frame = state->frame;
        frame++;
        state->frame = frame;
        if (frame == object->count) {
            field_script_state.angles[0] = object->target_x;
            field_script_state.angles[1] = object->target_y;
            field_script_state.angles[2] = object->target_z;
            field_script_state.active = 0;
            return 0;
        }
    }

    if ((masked_flags & 8) != 0) {
        field_script_state.active = 0;
    }
    return 1;
}
