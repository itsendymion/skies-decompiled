typedef unsigned char u8;
typedef signed int s32;
typedef float f32;

typedef struct ScriptPoseSetPositionRotationVector {
    f32 x;
    f32 y;
    f32 z;
} ScriptPoseSetPositionRotationVector;

typedef struct ScriptPoseSetPositionRotationState {
    ScriptPoseSetPositionRotationVector position;
    s32 rotationX;
    s32 rotationY;
    s32 rotationZ;
} ScriptPoseSetPositionRotationState;

typedef struct ScriptPoseSetPositionRotationGlobal {
    u8 unknown_0000[0x18FC];
    ScriptPoseSetPositionRotationState state;
} ScriptPoseSetPositionRotationGlobal;

extern ScriptPoseSetPositionRotationGlobal field_script_state;
extern const f32 lbl_8034C2C0;

void script_pose_set_position_rotation(const ScriptPoseSetPositionRotationVector *position,
                 const ScriptPoseSetPositionRotationVector *rotation)
{
    field_script_state.state.position.x = position->x;
    field_script_state.state.position.y = position->y;
    field_script_state.state.position.z = position->z;
    field_script_state.state.rotationX = (s32)(lbl_8034C2C0 * rotation->x);
    field_script_state.state.rotationY = (s32)(lbl_8034C2C0 * rotation->y);
    field_script_state.state.rotationZ = (s32)(lbl_8034C2C0 * rotation->z);
}
