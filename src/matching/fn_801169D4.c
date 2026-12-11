typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

typedef struct PoseFindFreeSpotAlongAxisVec3 {
    f32 x;
    f32 y;
    f32 z;
} PoseFindFreeSpotAlongAxisVec3;

typedef struct PoseFindFreeSpotAlongAxisPose {
    PoseFindFreeSpotAlongAxisVec3 position_00;
    u8 pad_0C[4];
    s32 angle_10;
    u8 pad_14[0x10];
} PoseFindFreeSpotAlongAxisPose;

typedef f32 Fn801169D4Matrix[4][4];

extern u8 player_floor_probe_offsets[];
extern const f32 lbl_80349E18;
extern const f32 lbl_80349E40;
extern const f32 lbl_80349E44;
extern const f32 lbl_80349E48;

extern void words_copy_block(void *destination, const void *source, s32 size);
extern void render_matrix_set_identity(Fn801169D4Matrix matrix);
extern void render_matrix_rotate_y(Fn801169D4Matrix matrix, s32 angle);
extern void render_matrix_transform_point(Fn801169D4Matrix matrix, PoseFindFreeSpotAlongAxisVec3 *in, PoseFindFreeSpotAlongAxisVec3 *out);
extern s32 floor_probe_sample_points(s32 mode, PoseFindFreeSpotAlongAxisPose *pose, void *data, void *owner);

s32 pose_find_free_spot_along_axis(s32 axis, PoseFindFreeSpotAlongAxisPose *pose, void *owner, f32 limit, f32 step)
{
    Fn801169D4Matrix matrix;
    PoseFindFreeSpotAlongAxisPose probe;
    PoseFindFreeSpotAlongAxisVec3 offset;
    PoseFindFreeSpotAlongAxisVec3 moved;
    f32 y;
    f32 x;
    f32 z;
    f32 t;

    x = lbl_80349E18;
    z = x;
    if (axis == 0) {
        x = lbl_80349E40;
    } else if (axis == 1) {
        x = lbl_80349E44;
    } else {
        z = lbl_80349E48;
    }
    words_copy_block(&probe, pose, 0x24);
    y = lbl_80349E18;
    for (t = step; t <= limit; t += step) {
        render_matrix_set_identity(matrix);
        render_matrix_rotate_y(matrix, pose->angle_10);
        offset.x = x * t;
        offset.y = y * t;
        offset.z = z * t;
        render_matrix_transform_point(matrix, &offset, &moved);
        probe.position_00.x = pose->position_00.x + moved.x;
        probe.position_00.y = pose->position_00.y + moved.y;
        probe.position_00.z = pose->position_00.z + moved.z;
        if (floor_probe_sample_points(3, &probe, player_floor_probe_offsets, owner) == 0) {
            pose->position_00.x = probe.position_00.x;
            pose->position_00.y = probe.position_00.y;
            pose->position_00.z = probe.position_00.z;
            return 1;
        }
    }
    return 0;
}
