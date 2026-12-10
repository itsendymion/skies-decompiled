typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef float f32;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef f32 Matrix4x4[4][4];

typedef struct CollisionState {
    u8 pad_00[0x28];
    u16 field_28;
    u16 field_2A;
} CollisionState;

typedef struct TargetObject {
    u8 pad_00[0x38];
    Vec3 position_38;
    u8 pad_44[0x174];
    CollisionState *collision_1B8;
} TargetObject;

extern const f32 lbl_80349D40;
extern const f32 lbl_80349D44;
extern const f32 lbl_80349DB4;

extern void render_matrix_set_identity(Matrix4x4 matrix);
extern void render_matrix_rotate_zyx(Matrix4x4 matrix, s32 x, s32 y, s32 z);
extern void render_matrix_transform_point(Matrix4x4 matrix, Vec3 *input, Vec3 *output);
extern s32 ground_floor_position_unless_barred(Vec3 *position, CollisionState *collision);

s32 actor_floor_ahead_test(s32 angle, TargetObject *object) {
    Vec3 position;
    Vec3 output;
    Matrix4x4 matrix;
    s32 result;

    render_matrix_set_identity(matrix);
    render_matrix_rotate_zyx(matrix, 0, angle, 0);

    position.x = lbl_80349D44;
    position.y = lbl_80349D44;
    position.z = lbl_80349DB4;
    render_matrix_transform_point(matrix, &position, &output);

    position.x = object->position_38.x + output.x;
    position.y = object->position_38.y + output.y + lbl_80349DB4;
    position.z = object->position_38.z + output.z;

    result = 1;
    object->collision_1B8->field_28 = 0xFFFF;
    object->collision_1B8->field_2A = 0xFFFF;
    ground_floor_position_unless_barred(&position, object->collision_1B8);

    if (lbl_80349D40 + object->position_38.y < position.y) {
        result = 0;
    }
    return result;
}
