typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct CameraKind9UpdateCamera {
    u8 pad_00[0x0C];
    Vec3f transform_0C;
    u8 pad_18[0x24 - 0x18];
    Vec3f position_24;
    u8 pad_30[0x4C - 0x30];
    Vec3f target_4C;
    u8 pad_58[0x64 - 0x58];
    Vec3f eye_64;
    u8 pad_70[0x94 - 0x70];
    Vec3f side_94;
    Vec3f forward_A0;
    Vec3f base_AC;
} CameraKind9UpdateCamera;

typedef struct CameraKind9UpdateState {
    u32 words[12];
} CameraKind9UpdateState;

extern Vec3f camera_kind9_up;
extern const f32 lbl_80349054;
extern const f32 lbl_80349058;
extern const f32 lbl_80349068;
extern const f32 lbl_8034906C;

extern void camera_tracked_actor_pose(Vec3f *position, Vec3f *rotation);
extern void camera_basis_from_player(Vec3f *side, Vec3f *forward);
extern void camera_follower_ease_toward(Vec3f *target, Vec3f *base);
extern void ground_probe_state_init(s32 first, s32 second, CameraKind9UpdateState *state);
extern s32 ground_probe_segment(Vec3f *from, Vec3f *to, Vec3f *result, CameraKind9UpdateState *state);
extern f32 math_signed_sqrt(double value);
extern void geometry_three_point_normal(Vec3f *a, Vec3f *b, Vec3f *c, Vec3f *normal);
extern void angle_pitch_and_yaw_of_vector(s32 rotation[3], Vec3f *vector);
extern s32 rotation_roll_of_vector(Vec3f *source, s32 rotation[3]);
extern s32 angle_difference_wrapped(s32 first, s32 second);
extern s32 angle_step_toward_scaled(s32 value, s32 current, s32 minimum, s32 maximum);
extern void rotation_scaled_fixed_vector(Vec3f *destination, s32 rotation[3], s32 z, f32 scale);

void camera_kind9_update(CameraKind9UpdateCamera *camera)
{
    CameraKind9UpdateState state;
    Vec3f eye_delta;
    Vec3f target_delta;
    Vec3f normal;
    s32 rotation[3];
    Vec3f up = camera_kind9_up;
    f32 eye_distance;
    f32 target_distance;
    f32 angle_span;
    f32 angle_step;
    s32 eye_angle;
    s32 target_angle;
    f32 dx, dy, dz;

    camera_tracked_actor_pose(&camera->transform_0C, 0);
    camera_basis_from_player(&camera->side_94, &camera->forward_A0);
    camera_follower_ease_toward(&camera->transform_0C, &camera->base_AC);
    camera->position_24.x = lbl_80349058 * camera->forward_A0.x + camera->base_AC.x;
    camera->position_24.y = lbl_80349058 * camera->forward_A0.y + camera->base_AC.y;
    camera->position_24.z = lbl_80349058 * camera->forward_A0.z + camera->base_AC.z;
    camera->eye_64.x = (lbl_80349068 * camera->forward_A0.x + camera->base_AC.x) - lbl_8034906C * camera->side_94.x;
    camera->eye_64.y = (lbl_80349068 * camera->forward_A0.y + camera->base_AC.y) - lbl_8034906C * camera->side_94.y;
    camera->eye_64.z = (lbl_80349068 * camera->forward_A0.z + camera->base_AC.z) - lbl_8034906C * camera->side_94.z;
    ground_probe_state_init(0xFFFF, 0xFFFF, &state);
    ground_probe_segment(&camera->eye_64, &camera->position_24, &camera->eye_64, &state);
    dx = eye_delta.x = camera->eye_64.x - camera->position_24.x;
    dy = eye_delta.y = camera->eye_64.y - camera->position_24.y;
    dz = eye_delta.z = camera->eye_64.z - camera->position_24.z;
    eye_distance = math_signed_sqrt(dx * dx + dy * dy + dz * dz);
    dx = target_delta.x = camera->target_4C.x - camera->position_24.x;
    dy = target_delta.y = camera->target_4C.y - camera->position_24.y;
    dz = target_delta.z = camera->target_4C.z - camera->position_24.z;
    target_distance = math_signed_sqrt(dx * dx + dy * dy + dz * dz);
    geometry_three_point_normal(&eye_delta, &up, &target_delta, &normal);
    angle_pitch_and_yaw_of_vector(rotation, &normal);
    eye_angle = rotation_roll_of_vector(&eye_delta, rotation);
    target_angle = rotation_roll_of_vector(&target_delta, rotation);
    if (eye_angle != target_angle) {
        angle_span = (f32)angle_difference_wrapped(eye_angle, target_angle);
        if (lbl_80349054 > angle_span) {
            angle_span = -angle_span;
        }
        target_angle = angle_step_toward_scaled(eye_angle, target_angle, 0x400, 0x1000);
        angle_step = (f32)angle_difference_wrapped(eye_angle, target_angle);
        if (lbl_80349054 > angle_step) {
            angle_step = -angle_step;
        }
        eye_distance = (angle_step / angle_span) * (target_distance - eye_distance) + eye_distance;
    }
    rotation_scaled_fixed_vector(&eye_delta, rotation, target_angle, eye_distance);
    camera->target_4C.x = camera->position_24.x + eye_delta.x;
    camera->target_4C.y = camera->position_24.y + eye_delta.y;
    camera->target_4C.z = camera->position_24.z + eye_delta.z;
}
