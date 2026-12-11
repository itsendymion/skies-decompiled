typedef signed int s32;
typedef unsigned short u16;
typedef float f32;
typedef unsigned int u32;

typedef struct MotionDriveTargetsFromPathObject {
    void **list_00;
    char pad_04[0x04];
    u16 flags_08;
    u16 mode_0A;
} MotionDriveTargetsFromPathObject;

extern void motion_sampler_select(MotionDriveTargetsFromPathObject *object, f32 frame);
extern void motion_sampler_position_channel(void *handle, s32 kind);
extern void motion_sampler_rotation_channel(void *handle, s32 kind);

/* Applies an animated path to its one or two targets; returns the flags that were applied. */
u16 motion_drive_targets_from_path(MotionDriveTargetsFromPathObject *object, void *first, f32 frame, void *second)
{
    s32 mode;
    s32 kind;
    s32 index;
    void **list;
    u16 flags;

    mode = object->mode_0A & 0xF;
    flags = object->flags_08 & 3;

    if (mode == 1) {
        if (object->list_00[0] == 0) {
            return 0;
        }
        kind = (object->mode_0A >> 6) & 1;
        motion_sampler_select(object, frame);
        if (first != 0 && (flags & 1)) {
            motion_sampler_position_channel(first, kind);
        } else if (second != 0 && (flags & 2)) {
            motion_sampler_rotation_channel(second, kind);
        } else {
            flags = 0;
        }
    } else if (mode == 2) {
        list = object->list_00;
        kind = (object->mode_0A >> 6) & 1;
        index = 0;
        motion_sampler_select(object, frame);
        if (flags & 1) {
            if (first != 0 && list[0] != 0) {
                motion_sampler_position_channel(first, kind);
            } else {
                flags &= 0xFFFE;
            }
            index = 1;
        }
        if (list[index] != 0 && (flags & 2) && second != 0) {
            motion_sampler_rotation_channel(second, kind);
        } else {
            flags &= (u16)~2;
        }
    } else {
        return 0;
    }
    return flags;
}
