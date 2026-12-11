typedef unsigned char u8;

typedef struct ScriptCmdSetModelPoseInner {
    u8 pad_00[0x38];
    float positionX;
    float positionY;
    float positionZ;
    int rotationX;
    int rotationY;
    int rotationZ;
    u8 pad_50[0xB4];
    float matrixPosition[3];
} ScriptCmdSetModelPoseInner;

typedef struct ScriptCmdSetModelPoseState {
    u8 pad_00[8];
    ScriptCmdSetModelPoseInner *inner;
} ScriptCmdSetModelPoseState;

typedef struct ScriptCmdSetModelPoseSelf {
    u8 pad_00[0x1D8];
    ScriptCmdSetModelPoseState *state;
} ScriptCmdSetModelPoseSelf;

typedef struct ScriptCmdSetModelPoseArg {
    u8 pad_00[0x1C];
    float positionX;
    float positionY;
    float positionZ;
    float rotationX;
    float rotationY;
    float rotationZ;
} ScriptCmdSetModelPoseArg;

__declspec(section ".sdata2") extern const float lbl_8034AA98;
__declspec(section ".sdata2") extern const float lbl_8034AAA8;

extern void actor_sync_collision_list(ScriptCmdSetModelPoseInner *inner);
extern void world_position_in_cell(float *position, float *matrixPosition);

int script_cmd_set_model_pose(ScriptCmdSetModelPoseSelf *self, ScriptCmdSetModelPoseArg *arg)
{
    ScriptCmdSetModelPoseState *state = self->state;
    ScriptCmdSetModelPoseInner *inner = state->inner;

    if (lbl_8034AA98 != arg->positionX) {
        inner->positionX = arg->positionX;
    }
    if (lbl_8034AA98 != arg->positionY) {
        inner->positionY = arg->positionY;
    }
    if (lbl_8034AA98 != arg->positionZ) {
        inner->positionZ = arg->positionZ;
    }
    if (lbl_8034AA98 != arg->rotationX) {
        inner->rotationX = lbl_8034AAA8 * arg->rotationX;
    }
    if (lbl_8034AA98 != arg->rotationY) {
        inner->rotationY = lbl_8034AAA8 * arg->rotationY;
    }
    if (lbl_8034AA98 != arg->rotationZ) {
        inner->rotationZ = lbl_8034AAA8 * arg->rotationZ;
    }

    actor_sync_collision_list(inner);
    world_position_in_cell(&inner->positionX, inner->matrixPosition);
    return 0;
}
