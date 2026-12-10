typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

typedef struct Fn80117088Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Fn80117088Vec3;

typedef struct Fn80117088Pose {
    Fn80117088Vec3 position_00;
    u8 pad_0C[4];
    s32 angle_10;
    u8 pad_14[0x10];
} Fn80117088Pose;

typedef f32 Fn80117088Matrix[4][4];

extern u8 player_floor_probe_offsets[];
extern double __fabs(double value);
extern f32 vector_length(Fn80117088Vec3 *vector);

extern void words_copy_block(void *destination, const void *source, s32 size);
extern void render_matrix_set_identity(Fn80117088Matrix matrix);
extern void render_matrix_rotate_y(Fn80117088Matrix matrix, s32 angle);
extern void render_matrix_transform_point(Fn80117088Matrix matrix, Fn80117088Vec3 *in, Fn80117088Vec3 *out);
extern s32 floor_probe_sample_points(s32 mode, Fn80117088Pose *pose, void *data, void *owner);

s32 pose_find_free_spot_on_arc(Fn80117088Vec3 *center, Fn80117088Pose *pose,
                f32 start_angle, f32 end_angle, f32 step, void *owner)
{
    Fn80117088Matrix matrix;
    Fn80117088Pose probe;
    Fn80117088Vec3 offset;
    f32 current;
    f32 distance;
    f32 angle;

    current = start_angle;
    offset.x = pose->position_00.x - center->x;
    offset.y = pose->position_00.y - center->y;
    offset.z = pose->position_00.z - center->z;
    distance = vector_length(&offset);
    offset.z = 0.8f * distance;
    offset.x = 0.0f;
    offset.y = 0.0f;
    words_copy_block(&probe, pose, 0x24);
    angle = (360.0f / 65536.0f) * (f32)pose->angle_10;
    current += angle;
    end_angle += angle;
    while ((f32)__fabs(end_angle - current) >= (f32)__fabs(step)) {
        render_matrix_set_identity(matrix);
        render_matrix_rotate_y(matrix, (s32)((65536.0f / 360.0f) * current));
        render_matrix_transform_point(matrix, &offset, &probe.position_00);
        probe.position_00.x += center->x;
        probe.position_00.y += center->y;
        probe.position_00.z += center->z;
        if (floor_probe_sample_points(3, &probe, player_floor_probe_offsets, owner) == 0) {
            pose->position_00.x = probe.position_00.x;
            pose->position_00.y = probe.position_00.y;
            pose->position_00.z = probe.position_00.z;
            return 1;
        }
        current += step;
    }
    return 0;
}
