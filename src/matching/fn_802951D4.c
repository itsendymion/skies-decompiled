typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct MotionResolveNodeNode {
    u32 flags;
    u32 field_4;
    f32 pos[3];
    union {
        s32 angles[3];
        f32 quat[3];
    } rot;
    f32 scale[3];
    u32 field_2C;
    u32 field_30;
    f32 quat_w;
} MotionResolveNodeNode;

typedef struct MotionResolveNodeDispatch {
    u32 field_0;
    u32 field_4;
    u32 field_8;
    u32 field_C;
    u32 field_10;
    f32 field_14;
    u32 field_18;
    u32 index;
    u32 field_20;
    u32 (*field_24)(void *);
    u32 (*field_28)(void *);
    u32 (*field_2C)(void *);
    u32 (*field_30)(void *);
    s32 (*read_pos)(f32 *);
    s32 (*read_angles)(s32 *);
    s32 (*read_scale)(f32 *);
    s32 (*read_rot)(f32 *);
    s32 (*read_short_angles)(s16 *);
} MotionResolveNodeDispatch;

extern MotionResolveNodeDispatch *motion_dispatch;
extern s32 motion_has_visibility;
extern u16 motion_node_visibility;

extern s32 motion_read_s16_nearest(void *arg0);
extern void motion_step_record(void);

s32 motion_resolve_node(MotionResolveNodeNode *node, f32 *pos, s32 *angles, f32 *scale, f32 *rot) {
    MotionResolveNodeDispatch *state;
    s32 (*read_angles)(s32 *);
    s32 (*read_short_angles)(s16 *);
    s32 (*read_rot)(f32 *);
    s16 short_angles[3];
    s32 result;

    result = (s32)((node->flags & 0x20) >> 5);

    if ((node->flags & 0x40) == 0) {
        if (motion_dispatch->read_pos(pos) == 0) {
            pos[0] = node->pos[0];
            pos[1] = node->pos[1];
            pos[2] = node->pos[2];
        }

        state = motion_dispatch;
        read_angles = state->read_angles;
        if (read_angles != 0) {
            if (read_angles(angles) != 0) {
                result = (s32)((node->flags & 0x20) >> 5);
            } else if ((node->flags & 0x400) != 0) {
                result = 2;
                rot[3] = node->quat_w;
                rot[0] = node->rot.quat[0];
                rot[1] = node->rot.quat[1];
                rot[2] = node->rot.quat[2];
            } else {
                angles[0] = node->rot.angles[0];
                angles[1] = node->rot.angles[1];
                angles[2] = node->rot.angles[2];
                result = (s32)((node->flags & 0x20) >> 5);
            }
        } else if ((read_short_angles = state->read_short_angles) != 0) {
            if (read_short_angles(short_angles) != 0) {
                angles[0] = short_angles[0];
                angles[1] = short_angles[1];
                angles[2] = short_angles[2];
                result = (s32)((node->flags & 0x20) >> 5);
            } else if ((node->flags & 0x400) != 0) {
                result = 2;
                rot[3] = node->quat_w;
                rot[0] = node->rot.quat[0];
                rot[1] = node->rot.quat[1];
                rot[2] = node->rot.quat[2];
            } else {
                angles[0] = node->rot.angles[0];
                angles[1] = node->rot.angles[1];
                angles[2] = node->rot.angles[2];
                result = (s32)((node->flags & 0x20) >> 5);
            }
        } else if ((read_rot = state->read_rot)(rot) != 0) {
            result = 2;
        } else if ((node->flags & 0x400) != 0) {
            result = 2;
            rot[3] = node->quat_w;
            rot[0] = node->rot.quat[0];
            rot[1] = node->rot.quat[1];
            rot[2] = node->rot.quat[2];
        } else {
            angles[0] = node->rot.angles[0];
            angles[1] = node->rot.angles[1];
            angles[2] = node->rot.angles[2];
            result = (s32)((node->flags & 0x20) >> 5);
        }

        if (motion_dispatch->read_scale(scale) == 0) {
            scale[0] = node->scale[0];
            scale[1] = node->scale[1];
            scale[2] = node->scale[2];
        }

        if (motion_has_visibility != 0) {
            if (motion_read_s16_nearest(&motion_node_visibility) == 0) {
                if ((node->flags & 8) != 0) {
                    motion_node_visibility |= 1;
                } else {
                    motion_node_visibility &= ~1u;
                }
            }
        }

        motion_step_record();
    } else {
        pos[0] = node->pos[0];
        pos[1] = node->pos[1];
        pos[2] = node->pos[2];
        scale[0] = node->scale[0];
        scale[1] = node->scale[1];
        scale[2] = node->scale[2];

        if ((node->flags & 0x400) != 0) {
            result = 2;
            rot[3] = node->quat_w;
            rot[0] = node->rot.quat[0];
            rot[1] = node->rot.quat[1];
            rot[2] = node->rot.quat[2];
        } else {
            angles[0] = node->rot.angles[0];
            angles[1] = node->rot.angles[1];
            angles[2] = node->rot.angles[2];
            result = (s32)((node->flags & 0x20) >> 5);
        }
    }

    return result;
}
