typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct ScriptCmdMovePositionTimedData {
    char pad_00[0x50];
    f32 x_50;
    f32 y_54;
    f32 z_58;
    char pad_5C[0x168 - 0x5C];
    s16 phase_168;
} ScriptCmdMovePositionTimedData;

typedef struct ScriptCmdMovePositionTimedContext {
    char pad_00[0x08];
    ScriptCmdMovePositionTimedData *data_08;
} ScriptCmdMovePositionTimedContext;

typedef struct ScriptCmdMovePositionTimedObject {
    char pad_00[0x1D8];
    ScriptCmdMovePositionTimedContext *context_1D8;
} ScriptCmdMovePositionTimedObject;

typedef struct ScriptCmdMovePositionTimedMotion {
    char pad_00[0x1C];
    f32 x_1C;
    f32 y_20;
    f32 z_24;
    u32 steps_28;
} ScriptCmdMovePositionTimedMotion;

extern f32 lbl_8034AA40;

s32 script_cmd_move_position_timed(ScriptCmdMovePositionTimedObject *object, ScriptCmdMovePositionTimedMotion *motion)
{
    ScriptCmdMovePositionTimedData *data = object->context_1D8->data_08;
    f32 scale;
    f32 x;
    f32 y;
    f32 z;
    f32 vx;
    f32 vy;
    f32 vz;

    switch (data->phase_168) {
    case 0:
        if (motion->steps_28 <= 1) {
            x = motion->x_1C;
            y = motion->y_20;
            z = motion->z_24;
            data->z_58 = z;
            data->y_54 = y;
            data->x_50 = x;
            return 0;
        }
        x = motion->x_1C - data->x_50;
        y = motion->y_20 - data->y_54;
        z = motion->z_24 - data->z_58;
        scale = lbl_8034AA40 / (f32)motion->steps_28;
        motion->x_1C = x * scale;
        motion->y_20 = y * scale;
        motion->z_24 = z * scale;
        data->phase_168 = 1;
    case 1:
        x = data->x_50;
        y = data->y_54;
        z = data->z_58;
        vx = motion->x_1C;
        vy = motion->y_20;
        vz = motion->z_24;
        data->z_58 = z + vz;
        data->y_54 = y + vy;
        data->x_50 = x + vx;
        if (motion->steps_28 <= 1) {
            return 0;
        }
        motion->steps_28--;
        break;
    }
    return 1;
}
