typedef signed short s16;
typedef signed int s32;
typedef signed char s8;
typedef unsigned char u8;
typedef unsigned short u16;

typedef struct WorldmapFlyingCameraVec3f {
    float x;
    float y;
    float z;
} WorldmapFlyingCameraVec3f;

extern u8 pad_record_table[];
extern u16 worldmap_camera_view_steps[];
extern s32 worldmap_view_angle_offsets[];
extern s32 worldmap_camera_view;

extern s32 worldmap_camera_view_by_dpad(s32 index, s32 flags);
extern void camera_tracked_actor_pose(WorldmapFlyingCameraVec3f *position, s32 rotation[3]);
extern s32 angle_difference_wrapped(s32 angle, s32 offset);
extern void matrix_transform_point(WorldmapFlyingCameraVec3f *destination,
                        const WorldmapFlyingCameraVec3f *source, s32 transform);
extern void camera_rotation_from_points(s32 rotation[3], WorldmapFlyingCameraVec3f *first,
                        WorldmapFlyingCameraVec3f *second);
extern s32 angle_step_toward_scaled(s32 value, s32 current, s32 minimum, s32 maximum);
extern void rotation_length_vector(WorldmapFlyingCameraVec3f *output, const s32 rotation[3],
                        float scale);

void worldmap_flying_camera(u8 *object)
{
    WorldmapFlyingCameraVec3f displacement;
    WorldmapFlyingCameraVec3f rotated;
    WorldmapFlyingCameraVec3f position;
    s32 rotation[3];
    s32 angle;

    *(s16 *)(object + 0xE6) =
        (s16)worldmap_camera_view_by_dpad(*(s16 *)(object + 0xE6),
                         *(s32 *)(*(u8 **)(pad_record_table + 0x14) + 0x08));

    *(s16 *)(object + 0x08) =
        (s16)(s8)(worldmap_camera_view_steps[*(s16 *)(object + 0xE6)] & 0xFF);
    worldmap_camera_view = *(s16 *)(object + 0x08);

    camera_tracked_actor_pose(&position, rotation);

    displacement.x = position.x - *(float *)(object + 0x0C);
    displacement.y = position.y - *(float *)(object + 0x10);
    displacement.z = position.z - *(float *)(object + 0x14);

    angle = angle_difference_wrapped(rotation[1], *(s32 *)(object + 0x3C));
    if (angle != 0) {
        rotated.x = *(float *)(object + 0x4C) - *(float *)(object + 0x0C);
        rotated.y = *(float *)(object + 0x50) - *(float *)(object + 0x10);
        rotated.z = *(float *)(object + 0x54) - *(float *)(object + 0x14);
        matrix_transform_point(&rotated, &rotated, angle);

        *(float *)(object + 0x4C) = position.x + rotated.x;
        *(float *)(object + 0x50) = position.y + rotated.y;
        *(float *)(object + 0x54) = position.z + rotated.z;
    } else {
        *(float *)(object + 0x4C) += displacement.x;
        *(float *)(object + 0x50) += displacement.y;
        *(float *)(object + 0x54) += displacement.z;
    }

    *(float *)(object + 0x0C) = position.x;
    *(float *)(object + 0x10) = position.y;
    *(float *)(object + 0x14) = position.z;

    *(s32 *)(object + 0x40) = (-rotation[0]) / 2;
    *(s32 *)(object + 0x44) = rotation[1];
    *(s32 *)(object + 0x48) = rotation[2];
    *(s32 *)(object + 0x3C) = rotation[1];

    *(s32 *)(object + 0x40) +=
        worldmap_view_angle_offsets[*(s16 *)(object + 0x08) * 2];
    *(s32 *)(object + 0x44) +=
        worldmap_view_angle_offsets[*(s16 *)(object + 0x08) * 2 + 1];

    *(float *)(object + 0x24) =
        *(float *)(object + 0x0C) + *(float *)(object + 0x30);
    *(float *)(object + 0x28) =
        *(float *)(object + 0x10) + *(float *)(object + 0x34);
    *(float *)(object + 0x2C) =
        *(float *)(object + 0x14) + *(float *)(object + 0x38);

    camera_rotation_from_points((s32 *)(object + 0x70),
                (WorldmapFlyingCameraVec3f *)(object + 0x0C),
                (WorldmapFlyingCameraVec3f *)(object + 0x4C));
    *(s32 *)(object + 0x70) =
        angle_step_toward_scaled(*(s32 *)(object + 0x40), *(s32 *)(object + 0x70),
                    0x800, 0x1000);
    *(s32 *)(object + 0x74) =
        angle_step_toward_scaled(*(s32 *)(object + 0x44), *(s32 *)(object + 0x74),
                    0x800, 0x1000);

    rotation_length_vector(&displacement, (s32 *)(object + 0x70),
                -*(float *)(object + 0xCC));
    *(float *)(object + 0x4C) = *(float *)(object + 0x0C) + displacement.x;
    *(float *)(object + 0x50) = *(float *)(object + 0x10) + displacement.y;
    *(float *)(object + 0x54) = *(float *)(object + 0x14) + displacement.z;
}
