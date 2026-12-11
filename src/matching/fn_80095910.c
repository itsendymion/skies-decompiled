typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct CameraFollowStepVec3 {
    f32 x;
    f32 y;
    f32 z;
} CameraFollowStepVec3;

typedef struct CameraFollowStepQuery {
    CameraFollowStepVec3 position;
    f32 height;
    s16 valid;
    u16 flags;
} CameraFollowStepQuery;

typedef struct CameraFollowStepTarget {
    u8 pad_00[0x14];
    s16 flags_14;
} CameraFollowStepTarget;

typedef struct CameraFollowStepOwner {
    u8 pad_000[0x1B8];
    struct CameraFollowStepAnchor *anchor_1B8;
} CameraFollowStepOwner;

typedef struct CameraFollowStepAnchor {
    u8 pad_00[0x24];
    u16 flags_24;
} CameraFollowStepAnchor;

typedef struct CameraFollowStepCamera {
    u8 pad_000[2];
    s16 flags_02;
    s16 field_04;
    s16 field_06;
    s16 mode_08;
    u8 pad_00A[2];
    CameraFollowStepVec3 position_0C;
    CameraFollowStepVec3 previous_18;
    CameraFollowStepVec3 view_24;
    u8 pad_030[4];
    f32 height_34;
    u8 pad_038[4];
    s32 yaw_3C;
    u8 pad_040[0xC];
    CameraFollowStepVec3 eye_4C;
    u8 pad_058[0xC];
    CameraFollowStepVec3 focus_64;
    s32 rotation_70[3];
    f32 x_7C;
    f32 y_80;
    f32 z_84;
    u32 value_88;
    u32 value_8C;
    u32 value_90;
    u8 pad_094[0x18];
    CameraFollowStepVec3 follow_AC;
    f32 follow_limit_B8;
    u8 pad_0BC[0x18];
    f32 distance_D4;
    u8 pad_0D8[4];
    f32 speed_DC;
    u32 value_E0;
    s16 value_E4;
    u8 pad_0E6[0xA];
    CameraFollowStepVec3 base_F0;
    f32 lift_FC;
    u8 pad_100[8];
    CameraFollowStepTarget *target_108;
    void *handle_10C;
} CameraFollowStepCamera;

typedef struct CameraFollowStepDefaults {
    u8 pad_00[0x10];
    f32 x_10;
    f32 y_14;
    f32 z_18;
    u32 value_1C;
    u32 value_20;
    u32 value_24;
} CameraFollowStepDefaults;

extern CameraFollowStepOwner *player_actor;
extern CameraFollowStepDefaults live_camera;

extern s32 actor_has_script_target(CameraFollowStepOwner *owner);
extern void *camera_input_step(s32 mode);
extern void camera_actor_pose(CameraFollowStepOwner *owner, CameraFollowStepVec3 *position, s32 *rotation);
extern void camera_follow_dispatch(CameraFollowStepCamera *camera);
extern void camera_follower_ease_toward(CameraFollowStepVec3 *position, CameraFollowStepVec3 *eye);
extern void camera_follow_heading_step(CameraFollowStepCamera *camera);
extern void rotation_length_vector(CameraFollowStepVec3 *destination, const s32 rotation[3], f32 scale);
extern f32 math_signed_sqrt(double value);
extern s32 ground_heights_below(s32 selector, CameraFollowStepQuery *query, s32 count);
extern void collision_list_update_world(CameraFollowStepTarget *target);
extern void camera_input_step_ground(CameraFollowStepCamera *camera);
extern f32 angle_sine_16bit(s32 angle);

/* Follows the tracked object and returns the squared distance the camera target moved. */
static inline f32 fn_80095910_track(CameraFollowStepCamera *camera, s32 *rotation)
{
    f32 dy;
    f32 dx;
    f32 dz;

    if (player_actor != 0) {
        camera_actor_pose(player_actor, &camera->position_0C, rotation);
    }
    camera->yaw_3C = rotation[1] + 0x8000;
    dy = camera->previous_18.y - camera->position_0C.y;
    dx = camera->previous_18.x;
    dx -= camera->position_0C.x;
    dz = camera->previous_18.z - camera->position_0C.z;
    return dx * dx + dy * dy + dz * dz;
}

/* Keeps a point at least 12 units from the tracked object horizontally by raising it. */
static inline void fn_80095910_lift(CameraFollowStepCamera *camera, CameraFollowStepVec3 *point)
{
    f32 dy;
    f32 dx;
    f32 dz;
    f32 planar;
    f32 lift;
    f32 rise;

    dz = point->z - camera->position_0C.z;
    dx = point->x - camera->position_0C.x;
    dy = point->y - camera->base_F0.y;
    planar = dx * dx + dz * dz;
    if (dy * dy + planar < 144.0f) {
        rise = 0.5f * math_signed_sqrt(144.0f - planar);
        lift = camera->base_F0.y + rise;
        if (point->y < lift) {
            point->y = lift;
        }
    }
}

void camera_follow_step(CameraFollowStepCamera *camera)
{
    s32 rotation[3];
    CameraFollowStepVec3 offset;
    CameraFollowStepQuery query;
    s32 reset;
    f32 dx;
    f32 dz;
    f32 saved_limit;
    f32 limit;

    if (player_actor->anchor_1B8 != 0) {
        if ((player_actor->anchor_1B8->flags_24 & 0x1800) == 0x1800) {
            camera->flags_02 |= 0x20;
            return;
        }
        if (camera->flags_02 & 0x20) {
            camera->x_7C = live_camera.x_10;
            camera->y_80 = live_camera.y_14;
            camera->z_84 = live_camera.z_18;
            camera->value_88 = (u16)live_camera.value_1C;
            camera->value_8C = (u16)live_camera.value_20;
            camera->value_90 = (u16)live_camera.value_24;
            camera->field_04 = 4;
            camera->field_06 = 6;
            camera->speed_DC = 0.5f;
            camera->value_E0 = 0x100;
            camera->value_E4 = 0x78;
            camera->flags_02 &= ~0x20;
        }
    }
    if ((camera->flags_02 & 0x10) == 0 && actor_has_script_target(player_actor) == 0) {
        camera->handle_10C = camera_input_step(1);
    }
    reset = 0;
    switch (camera->mode_08) {
    case 0:
        if (0.010000001f > fn_80095910_track(camera, rotation)) {
        } else {
            reset = 1;
            camera_follow_dispatch(camera);
            break;
        }
        /* fallthrough */
    case 1:
        camera->mode_08 = 2;
        /* fallthrough */
    case 2:
        if (0.010000001f > fn_80095910_track(camera, rotation)) {
            saved_limit = camera->follow_limit_B8;
            camera->follow_limit_B8 = 0.0f;
            camera_follower_ease_toward(&camera->position_0C, &camera->follow_AC);
            camera->follow_limit_B8 = saved_limit;
            camera->base_F0.x = camera->follow_AC.x;
            camera->base_F0.y = camera->follow_AC.y + camera->height_34;
            camera->base_F0.z = camera->follow_AC.z;
            camera_follow_heading_step(camera);
            camera->target_108->flags_14 &= ~0x4000;
            break;
        }
        /* fallthrough */
    case 3:
        camera->mode_08 = 0;
        reset = 1;
        camera_follow_dispatch(camera);
        break;
    }
    rotation_length_vector(&offset, camera->rotation_70, -camera->distance_D4);
    camera->focus_64.x = camera->base_F0.x + offset.x;
    camera->focus_64.y = camera->base_F0.y + offset.y;
    camera->focus_64.z = camera->base_F0.z + offset.z;
    fn_80095910_lift(camera, &camera->focus_64);
    camera->eye_4C.x = camera->eye_4C.x + (camera->focus_64.x - camera->eye_4C.x) / 5.0f;
    camera->eye_4C.y = camera->eye_4C.y + (camera->focus_64.y - camera->eye_4C.y) / 5.0f;
    camera->eye_4C.z = camera->eye_4C.z + (camera->focus_64.z - camera->eye_4C.z) / 5.0f;
    fn_80095910_lift(camera, &camera->eye_4C);
    query.position.x = camera->eye_4C.x;
    query.position.y = camera->eye_4C.y;
    query.position.z = camera->eye_4C.z;
    ground_heights_below(0, &query, 1);
    if (query.valid != 0 && (query.flags & 0x400)) {
        camera->eye_4C.y = query.height;
    }
    collision_list_update_world(camera->target_108);
    camera_input_step_ground(camera);
    dz = camera->eye_4C.z - camera->base_F0.z;
    dx = camera->eye_4C.x - camera->base_F0.x;
    if (dx * dx + dz * dz < 144.0f) {
        limit = 0.5f * -angle_sine_16bit(camera->rotation_70[0]);
    } else {
        limit = 0.0f;
    }
    camera->lift_FC += (12.0f * limit - camera->lift_FC) / 10.0f;
    camera->view_24.x = camera->base_F0.x;
    camera->view_24.y = camera->base_F0.y + camera->lift_FC;
    camera->view_24.z = camera->base_F0.z;
    if (reset) {
        camera->previous_18.x = camera->position_0C.x;
        camera->previous_18.y = camera->position_0C.y;
        camera->previous_18.z = camera->position_0C.z;
    }
}
