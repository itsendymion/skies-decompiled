typedef unsigned char u8;
typedef signed int s32;
typedef float f32;

typedef struct Fn8020F078Vector {
    f32 x;
    f32 y;
    f32 z;
} Fn8020F078Vector;

typedef struct Fn8020F078State {
    Fn8020F078Vector position;
    s32 rotationX;
    s32 rotationY;
    s32 rotationZ;
} Fn8020F078State;

typedef struct Fn8020F078Global {
    u8 unknown_0000[0x18FC];
    Fn8020F078State state;
} Fn8020F078Global;

extern Fn8020F078Global field_script_state;
extern const f32 lbl_8034C2C0;

void script_pose_set_position_rotation(const Fn8020F078Vector *position,
                 const Fn8020F078Vector *rotation)
{
    field_script_state.state.position.x = position->x;
    field_script_state.state.position.y = position->y;
    field_script_state.state.position.z = position->z;
    field_script_state.state.rotationX = (s32)(lbl_8034C2C0 * rotation->x);
    field_script_state.state.rotationY = (s32)(lbl_8034C2C0 * rotation->y);
    field_script_state.state.rotationZ = (s32)(lbl_8034C2C0 * rotation->z);
}
