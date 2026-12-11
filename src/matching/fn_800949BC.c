typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct CameraFollowTurnResolveObject {
    u8 pad_000[0x3C];
    s32 angle_3C;
    u8 pad_040[0x0C];
    Vec3f anchor_4C;
    u8 pad_058[0x0C];
    Vec3f origin_64;
    s32 pitch_70;
    s32 yaw_74;
    u8 pad_078[0x5C];
    f32 length_D4;
    u8 pad_0D8[0x18];
    Vec3f target_F0;
    u8 pad_0FC[0x10];
    s32 mode_10C;
} CameraFollowTurnResolveObject;

extern void angle_pitch_and_yaw_of_vector(s32 rotation[3], const Vec3f *vector);
extern s32 angle_yaw_of_xz(f32 x, f32 z);
extern s32 camera_probe_resolve_pairs(s32 yaw, s32 turn, Vec3f *origin, CameraFollowTurnResolveObject *object);
extern f32 camera_probe_resolve(s32 rotation[3], s32 value, Vec3f *origin, CameraFollowTurnResolveObject *object);

static inline s32 angle_difference(s32 arg0, s32 arg1) {
    return (s32)(u16)(arg0 + (0x8000 - (u16)arg1)) - 0x8000;
}

void camera_follow_turn_resolve(CameraFollowTurnResolveObject *object) {
    s32 rotation[3];
    Vec3f delta;
    s32 turn;
    s32 difference;

    delta.x = object->target_F0.x - object->origin_64.x;
    delta.y = object->target_F0.y - object->origin_64.y;
    delta.z = object->target_F0.z - object->origin_64.z;
    angle_pitch_and_yaw_of_vector(rotation, &delta);
    turn = 0;
    if (object->mode_10C != 0) {
        difference = angle_difference(object->yaw_74, angle_yaw_of_xz(object->target_F0.x - object->anchor_4C.x, object->target_F0.z - object->anchor_4C.z));
        if (difference < 0) {
            difference = (s32)(0U - (u32)difference);
        }
        if (difference < 0x1000) {
            if (object->mode_10C == 0x10000) {
                difference = angle_difference(object->angle_3C, rotation[1]);
                turn = difference;
                if (difference > 0x200) {
                    turn = 0x200;
                } else if (difference < -0x200) {
                    turn = -0x200;
                }
            } else {
                turn = object->mode_10C;
            }
        } else {
            turn = 0;
        }
        object->mode_10C = 0;
    }
    turn = camera_probe_resolve_pairs(rotation[1], turn, &object->origin_64, object);
    object->length_D4 = camera_probe_resolve(rotation, turn, &object->origin_64, object);
    object->pitch_70 = rotation[0];
    object->yaw_74 = rotation[1];
}
