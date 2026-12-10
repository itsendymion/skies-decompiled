typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Vec3f {
    float x;
    float y;
    float z;
} Vec3f;

typedef struct Path {
    u8 pad_00[4];
    u32 count_04;
} Path;

typedef struct Object {
    u8 pad_00[0x0C];
    Vec3f position_0C;
    u8 pad_18[0x0C];
    Vec3f position_24;
    Vec3f position_offset_30;
    u8 pad_3C[4];
    s32 transform_40[3];
    Vec3f transform_output_4C;
    Vec3f path_output_58;
    Vec3f path_base_64;
    u8 pad_70[4];
    s32 angle_74;
    u8 pad_78[4];
    Vec3f world_position_7C;
    s32 rotation_88[2];
    u8 pad_90[0x48];
    s32 angle_offset_D8;
    u8 pad_DC[0x34];
    Path *path_110;
    float frame_114;
    float frame_step_118;
    Path *path_11C;
    float frame_120;
    float frame_step_124;
} Object;

extern const float lbl_80349054;
extern s32 angle_undefined_flags[];

extern void motion_drive_targets_from_path(Path *path, Vec3f *current, float frame,
                        Vec3f *next);
extern void matrix_transform_point(Vec3f *destination, const Vec3f *source,
                        s32 transform);
extern void camera_rotation_from_points(s32 rotation[3], Vec3f *first, Vec3f *second);

void camera_kind7_update_paths(Object *object) {
    s32 rotation[3];
    Vec3f current;
    float max_frame;

    if (object->path_110 != 0) {
        motion_drive_targets_from_path(object->path_110, &current, object->frame_114, 0);
        matrix_transform_point(&object->path_output_58, &current,
                    object->angle_74);
        if (lbl_80349054 == object->frame_step_118) {
            object->path_110 = 0;
        } else {
            object->frame_114 = object->frame_114 + object->frame_step_118;
            max_frame = (float)(object->path_110->count_04 - 1);
            if (object->frame_114 > max_frame) {
                object->frame_114 = max_frame;
                object->frame_step_118 = lbl_80349054;
            }
        }
    }

    object->world_position_7C.x =
        object->path_base_64.x + object->path_output_58.x;
    object->world_position_7C.y =
        object->path_base_64.y + object->path_output_58.y;
    object->world_position_7C.z =
        object->path_base_64.z + object->path_output_58.z;

    if (object->path_11C != 0) {
        motion_drive_targets_from_path(object->path_11C, &current, object->frame_120, 0);
        matrix_transform_point(&object->position_offset_30, &current,
                    object->angle_offset_D8);
        if (lbl_80349054 == object->frame_step_124) {
            object->path_11C = 0;
        } else {
            object->frame_120 = object->frame_120 + object->frame_step_124;
            max_frame = (float)(object->path_11C->count_04 - 1);
            if (object->frame_120 > max_frame) {
                object->frame_120 = max_frame;
                object->frame_step_124 = lbl_80349054;
            }
        }
    }

    object->position_24.x = object->position_0C.x + object->position_offset_30.x;
    object->position_24.y = object->position_0C.y + object->position_offset_30.y;
    object->position_24.z = object->position_0C.z + object->position_offset_30.z;

    camera_rotation_from_points(rotation, &object->position_24, &object->world_position_7C);
    if (angle_undefined_flags[0] == 0) {
        object->rotation_88[0] = rotation[0];
    }
    if (angle_undefined_flags[1] == 0) {
        object->rotation_88[1] = rotation[1];
    }
}
