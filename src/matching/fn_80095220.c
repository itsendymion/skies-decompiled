typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct Vec3f80095220 {
    f32 x;
    f32 y;
    f32 z;
} Vec3f80095220;

typedef struct GazeObject80095220 {
    u8 pad_000[0x38];
    Vec3f80095220 position_038;
    s32 rotation_044[3];
    u8 pad_050[0x64];
    Vec3f80095220 offset_0B4;
    s32 offset_rotation_0C0[3];
    u8 pad_0CC[0xA0];
    s16 attached_16C;
    u8 pad_16E[0x6A];
    struct GazeLink80095220 *link_1D8;
} GazeObject80095220;

typedef struct GazeLink80095220 {
    u8 pad_00[0x08];
    GazeObject80095220 *target_08;
} GazeLink80095220;

extern s32 actor_has_script_target(GazeObject80095220 *object);
extern void render_matrix_set_identity(void *matrix);
extern void render_matrix_translate(void *matrix, f32 x, f32 y, f32 z);
extern void render_matrix_rotate_yxz(void *matrix, s32 x, s32 y, s32 z);
extern void render_matrix_transform_point(void *matrix, Vec3f80095220 *input, Vec3f80095220 *output);

void camera_actor_pose(GazeObject80095220 *source, Vec3f80095220 *position, s32 *rotation)
{
    Vec3f80095220 origin = { 0.0f, 0.0f, 0.0f };
    f32 matrix[4][4];
    GazeObject80095220 *object = source;

    if (actor_has_script_target(object) != 0 && object->link_1D8 != 0 && object->link_1D8->target_08 != 0) {
        object = object->link_1D8->target_08;
    }
    if (position != 0) {
        if (object->attached_16C != 0) {
            render_matrix_set_identity(matrix);
            render_matrix_translate(matrix, object->position_038.x, object->position_038.y, object->position_038.z);
            render_matrix_rotate_yxz(matrix, object->rotation_044[0], object->rotation_044[1], object->rotation_044[2]);
            render_matrix_translate(matrix, object->offset_0B4.x, object->offset_0B4.y, object->offset_0B4.z);
            render_matrix_rotate_yxz(matrix, object->offset_rotation_0C0[0], object->offset_rotation_0C0[1], object->offset_rotation_0C0[2]);
            render_matrix_transform_point(matrix, &origin, position);
        } else {
            position->x = object->position_038.x;
            position->y = object->position_038.y;
            position->z = object->position_038.z;
        }
    }
    if (rotation != 0) {
        rotation[0] = object->rotation_044[0];
        rotation[1] = object->rotation_044[1];
        rotation[2] = object->rotation_044[2];
    }
}
