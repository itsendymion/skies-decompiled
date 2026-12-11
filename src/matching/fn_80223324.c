typedef unsigned short u16;
typedef signed int s32;
typedef float f32;

typedef struct PathObjectApplyFrameVec3f {
    f32 x;
    f32 y;
    f32 z;
} PathObjectApplyFrameVec3f;

typedef struct PathObjectApplyFrameVec3i {
    s32 x;
    s32 y;
    s32 z;
} PathObjectApplyFrameVec3i;

typedef struct PathObjectApplyFrameObject {
    unsigned char pad_00[6];
    u16 flags_06;
    unsigned char pad_08[4];
    void *path_0C;
    f32 frame_10;
    unsigned char pad_14[0x14];
    PathObjectApplyFrameVec3f *position_28;
    PathObjectApplyFrameVec3i *rotation_2C;
    unsigned char pad_30[0x24];
    PathObjectApplyFrameVec3f cached_position_54;
    PathObjectApplyFrameVec3i cached_rotation_60;
} PathObjectApplyFrameObject;

extern void motion_drive_targets_from_path(void *path, f32 frame,
                         PathObjectApplyFrameVec3f *current, PathObjectApplyFrameVec3i *next);

void path_object_apply_frame(PathObjectApplyFrameObject *object)
{
    if (object->path_0C != 0) {
        f32 frame = object->frame_10;

        motion_drive_targets_from_path(object->path_0C, frame, object->position_28,
                    object->rotation_2C);

        if (object->position_28->x != object->cached_position_54.x ||
            object->position_28->y != object->cached_position_54.y ||
            object->position_28->z != object->cached_position_54.z) {
            object->flags_06 |= 2;
        } else if (object->rotation_2C->x != object->cached_rotation_60.x ||
                   object->rotation_2C->y != object->cached_rotation_60.y ||
                   object->rotation_2C->z != object->cached_rotation_60.z) {
            object->flags_06 |= 2;
        }
    }
}
