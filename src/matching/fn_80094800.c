typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct CameraFollowHeadingStepVec3f {
    f32 x;
    f32 y;
    f32 z;
} CameraFollowHeadingStepVec3f;

typedef struct CameraFollowHeadingStepCamera {
    u8 pad_000[0x3C];
    s32 yaw_03C;
    u8 pad_040[0x0C];
    f32 anchor_x_04C;
    u8 pad_050[0x04];
    f32 anchor_z_054;
    u8 pad_058[0x0C];
    CameraFollowHeadingStepVec3f focus_064;
    s32 pitch_070;
    s32 heading_074;
    u8 pad_078[0x5C];
    f32 limit_0D4;
    u8 pad_0D8[0x18];
    CameraFollowHeadingStepVec3f view_0F0;
    u8 pad_0FC[0x10];
    s32 request_10C;
} CameraFollowHeadingStepCamera;

extern void angle_pitch_and_yaw_of_vector(s32 rotation[3], CameraFollowHeadingStepVec3f *direction);
extern s32 angle_yaw_of_xz(f32 x, f32 z);
extern s32 camera_probe_path_sides(s32 heading, s32 step, CameraFollowHeadingStepVec3f *focus, CameraFollowHeadingStepCamera *camera);
extern f32 camera_probe_step_toward(s32 rotation[3], s32 value, CameraFollowHeadingStepVec3f *focus, CameraFollowHeadingStepCamera *camera);

static inline s32 fn_80094800_angle_delta(s32 base, s32 angle)
{
    return (s32)(u16)(base + (0x8000 - (u16)angle)) - 0x8000;
}

void camera_follow_heading_step(CameraFollowHeadingStepCamera *camera)
{
    s32 rotation[3];
    CameraFollowHeadingStepVec3f direction;
    s32 step;
    s32 delta;
    s32 request;
    f32 limit;

    direction.x = camera->view_0F0.x - camera->focus_064.x;
    direction.y = camera->view_0F0.y - camera->focus_064.y;
    direction.z = camera->view_0F0.z - camera->focus_064.z;
    angle_pitch_and_yaw_of_vector(rotation, &direction);
    step = 0;
    if (camera->request_10C != 0) {
        delta = fn_80094800_angle_delta(camera->heading_074, angle_yaw_of_xz(camera->view_0F0.x - camera->anchor_x_04C, camera->view_0F0.z - camera->anchor_z_054));
        if (delta < 0) {
            delta = (s32)(0U - (u32)delta);
        }
        if (delta < 0x1000) {
            request = camera->request_10C;
            if (request == 0x10000) {
                delta = fn_80094800_angle_delta(camera->yaw_03C, rotation[1]);
                step = delta;
                if (delta > 0x200) {
                    step = 0x200;
                } else if (delta < -0x200) {
                    step = -0x200;
                }
            } else {
                step = request;
            }
        } else {
            step = 0;
        }
        camera->request_10C = 0;
    }
    if (step == 0) {
        step = camera_probe_path_sides(rotation[1], 0, &camera->focus_064, camera);
    }
    limit = camera_probe_step_toward(rotation, step, &camera->focus_064, camera);
    if (step == 0) {
        if (limit < camera->limit_0D4) {
            camera->limit_0D4 = limit;
        }
    } else {
        camera->limit_0D4 = limit;
    }
    camera->heading_074 = (u16)camera->heading_074;
    rotation[1] = (u16)rotation[1];
    if (camera->heading_074 != rotation[1]) {
        camera->pitch_070 = rotation[0];
        camera->heading_074 = rotation[1];
    }
}
