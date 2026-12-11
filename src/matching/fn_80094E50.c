typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct CameraFollowDispatchVec3f {
    f32 x;
    f32 y;
    f32 z;
} CameraFollowDispatchVec3f;

typedef struct CameraFollowDispatchCameraTarget {
    u8 pad_00[0x14];
    s16 flags_14;
} CameraFollowDispatchCameraTarget;

typedef struct CameraFollowDispatchCamera {
    u8 pad_000[0x0C];
    CameraFollowDispatchVec3f position_00C;
    u8 pad_018[0x1C];
    f32 height_034;
    u8 pad_038[0x04];
    s32 yaw_03C;
    u8 pad_040[0x24];
    CameraFollowDispatchVec3f focus_064;
    u8 pad_070[0x3C];
    CameraFollowDispatchVec3f eye_0AC;
    u8 pad_0B8[0x1C];
    f32 limit_0D4;
    u8 pad_0D8[0x18];
    CameraFollowDispatchVec3f view_0F0;
    u8 pad_0FC[0x0C];
    CameraFollowDispatchCameraTarget *target_108;
} CameraFollowDispatchCamera;

extern f32 math_signed_sqrt(double value);
extern void camera_follower_ease_toward(CameraFollowDispatchVec3f *position, CameraFollowDispatchVec3f *eye);
extern void angle_pitch_and_yaw_of_vector(s32 rotation[3], CameraFollowDispatchVec3f *direction);
extern void camera_follow_turn_resolve(CameraFollowDispatchCamera *camera);
extern void camera_follow_heading_resolve(CameraFollowDispatchCamera *camera);

static inline s32 fn_80094E50_angle_delta(s32 base, s32 angle)
{
    return (s32)(u16)(base + (0x8000 - (u16)angle)) - 0x8000;
}

void camera_follow_dispatch(CameraFollowDispatchCamera *camera)
{
    s32 rotation[3];
    CameraFollowDispatchVec3f direction;
    f32 distance;
    s32 delta;
    s32 magnitude;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 position_z;
    f32 ex;
    f32 ey;
    f32 ez;

    dy = camera->position_00C.y + camera->height_034 - camera->focus_064.y;
    dx = camera->position_00C.x;
    dx -= camera->focus_064.x;
    position_z = camera->position_00C.z;
    dz = position_z - camera->focus_064.z;
    distance = math_signed_sqrt(dx * dx + dy * dy + dz * dz);
    camera_follower_ease_toward(&camera->position_00C, &camera->eye_0AC);
    ex = camera->eye_0AC.x;
    ey = camera->eye_0AC.y + camera->height_034;
    ez = camera->eye_0AC.z;
    camera->view_0F0.x = ex;
    camera->view_0F0.y = ey;
    camera->view_0F0.z = ez;
    direction.x = ex - camera->focus_064.x;
    direction.y = ey - camera->focus_064.y;
    direction.z = ez - camera->focus_064.z;
    angle_pitch_and_yaw_of_vector(rotation, &direction);
    delta = fn_80094E50_angle_delta(camera->yaw_03C, rotation[1]);
    rotation[0] = delta;
    if (camera->limit_0D4 > distance) {
        magnitude = delta;
        if (delta < 0) {
            magnitude = -delta;
        }
        if (magnitude > 0x4000) {
            camera_follow_turn_resolve(camera);
            goto done;
        }
    }
    camera_follow_heading_resolve(camera);
done:
    camera->target_108->flags_14 &= ~0x4000;
}
