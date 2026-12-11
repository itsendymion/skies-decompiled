typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;
typedef double f64;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct Rotation {
    s32 x;
    s32 y;
    s32 z;
} Rotation;

/* Matching-only layout (as in camera_orbit_toward_reference): the callee writes the eye point and the
 * rotation angles into one address-taken block of 0x24 bytes. */
typedef struct CameraDispatchAndUpdateWork {
    Vec3f point;
    Rotation angles;
    Vec3f reserved;
} CameraDispatchAndUpdateWork;

typedef struct CameraDispatchAndUpdateCamera {
    s32 mode_00;
    u8 pad_04[4];
    Vec3f *eye_08;
    Rotation *rotation_0C;
    Vec3f position_10;
    Rotation angles_1C;
    u8 pad_28[0xC];
    u32 roll_34; /* z/roll angle offset added by camera_face_matrix_z/fn_8022BC24 (medium) */
    f32 fov_38;
    u8 pad_3C[0x10];
    s32 steps_4C;
    f32 current_50;
    f32 target_54;
} CameraDispatchAndUpdateCamera;

typedef struct CameraDispatchAndUpdateConfig {
    u8 pad_00[0xC];
    f32 radius_0C;
    u8 pad_10[0xC];
    Vec3f offset_1C;
    u32 roll_28;
    f32 fov_2C;
} CameraDispatchAndUpdateConfig;

typedef struct CameraDispatchAndUpdateView {
    u8 pad_00[0x18];
    f32 scale_18;
    u8 pad_1C[0xC];
    f32 width_28;
} CameraDispatchAndUpdateView;

typedef struct CameraDispatchAndUpdateOutput {
    Vec3f position;
    u8 matrix_0C[0xC];
    u16 flags_18;
    s16 angle_1A;
} CameraDispatchAndUpdateOutput;

extern CameraDispatchAndUpdateCamera live_camera;
extern CameraDispatchAndUpdateConfig camera_active_request;
extern CameraDispatchAndUpdateView camera_projection;
extern CameraDispatchAndUpdateOutput camera_view;
extern f32 camera_field_of_view;
extern u32 render_matrix_depth;
extern u32 matrix_stack_base;
extern u32 matrix_stack_top;
extern const f32 lbl_8034C6C8;
extern const f32 lbl_8034C6CC;
extern const f32 lbl_8034C6D4;
extern const f32 lbl_8034C6E0;
extern const f32 lbl_8034C6E4;
extern const f32 lbl_8034C6E8;
extern const f32 lbl_8034C6EC;

extern void render_matrix_set_identity(void *matrix);
extern void render_camera_look_through(Vec3f *position);
extern void motion_sample_vectors_and_angles(Vec3f *eye, Rotation *rotation, f32 fov);
extern f32 render_math_angle_function(s32 angle);
extern void view_set_projection_centre(CameraDispatchAndUpdateView *view);
extern f32 math_signed_sqrt(f32 value);
extern f64 fn_802629B0(f32 y, f32 x);
extern u32 camera_orbit_with_rig_yaw(Vec3f *position, Vec3f *target, Rotation *rotation, CameraDispatchAndUpdateConfig *camera);
extern u32 camera_orbit_toward_reference(Vec3f *position, Vec3f *target, Rotation *rotation, CameraDispatchAndUpdateConfig *camera);
extern s32 camera_place_ship_relative(Vec3f *position, Vec3f *target, Rotation *rotation, CameraDispatchAndUpdateConfig *camera);
extern void camera_keep_outside_radius(Vec3f *out, Vec3f *position, f32 radius);
extern void camera_offset_eye(Vec3f *output, CameraDispatchAndUpdateCamera *camera, Rotation *rotation);
extern void rotation_turn_fixed_vector(void *matrix, Rotation *rotation);

#define APPLY_FOV(value)                                                                   \
    fov = (value);                                                                         \
    if (fov != camera_field_of_view) {                                                             \
        camera_field_of_view = fov;                                                                \
        if (fov <= lbl_8034C6E0) {                                                         \
            fov = lbl_8034C6E4;                                                            \
        } else if (fov >= lbl_8034C6E8) {                                                  \
            fov = lbl_8034C6EC;                                                            \
        }                                                                                  \
        camera_projection.scale_18 = camera_projection.width_28 * lbl_8034C6CC /                     \
                                render_math_angle_function((s32)(lbl_8034C6C8 * (fov * lbl_8034C6CC)));   \
        view_set_projection_centre(&camera_projection);                                                        \
        camera_view.angle_1A = (s16)(s32)(lbl_8034C6C8 * fov);                            \
    }

u32 camera_dispatch_and_update(void) {
    CameraDispatchAndUpdateWork work;
    Rotation angles;
    CameraDispatchAndUpdateCamera *camera;
    Vec3f *eye;
    u32 result;
    f32 fov;
    f32 x;
    f32 y;
    f32 z;

    camera = &live_camera;
    result = 1;
    switch (camera->mode_00) {
    case 0:
        matrix_stack_top = matrix_stack_base;
        eye = camera->eye_08;
        render_matrix_depth = 1;
        render_matrix_set_identity(0);
        render_camera_look_through(eye);
        break;
    case 1:
        motion_sample_vectors_and_angles(camera->eye_08, camera->rotation_0C, camera->fov_38);
        break;
    case 2:
        live_camera.angles_1C.x = camera->rotation_0C->x;
        angles.x = live_camera.angles_1C.x;
        live_camera.angles_1C.y = camera->rotation_0C->y;
        angles.y = live_camera.angles_1C.y;
        live_camera.angles_1C.z = camera->rotation_0C->z;
        angles.z = live_camera.angles_1C.z;
        live_camera.position_10.x = camera->eye_08->x;
        x = live_camera.position_10.x;
        live_camera.position_10.y = camera->eye_08->y;
        y = live_camera.position_10.y;
        live_camera.position_10.z = camera->eye_08->z;
        z = live_camera.position_10.z;
        APPLY_FOV(camera_active_request.fov_2C);
        break;
    case 3:
        x = (camera->eye_08->x + camera_active_request.offset_1C.x) - camera->position_10.x;
        y = (camera->eye_08->y + camera_active_request.offset_1C.y) - camera->position_10.y;
        z = (camera->eye_08->z + camera_active_request.offset_1C.z) - camera->position_10.z;
        work.angles.x = 0x4000 - (s32)(lbl_8034C6D4 * (f32)fn_802629B0(math_signed_sqrt(x * x + z * z), y));
        work.angles.y = -0x4000 - (s32)(lbl_8034C6D4 * (f32)fn_802629B0(z, x));
        work.angles.z = 0;
        x = camera->position_10.x;
        y = camera->position_10.y;
        z = camera->position_10.z;
        live_camera.angles_1C.x = work.angles.x;
        angles.x = live_camera.angles_1C.x;
        live_camera.angles_1C.y = work.angles.y;
        angles.y = live_camera.angles_1C.y;
        live_camera.angles_1C.z = work.angles.z;
        angles.z = live_camera.angles_1C.z;
        result = 1;
        break;
    case 4:
    case 5:
    case 6:
        result = camera_orbit_with_rig_yaw(&work.point, live_camera.eye_08, live_camera.rotation_0C, &camera_active_request);
        live_camera.angles_1C.x = work.angles.x;
        angles.x = live_camera.angles_1C.x;
        live_camera.angles_1C.y = work.angles.y;
        angles.y = live_camera.angles_1C.y;
        live_camera.angles_1C.z = work.angles.z;
        angles.z = live_camera.angles_1C.z;
        live_camera.position_10.x = work.point.x;
        x = live_camera.position_10.x;
        live_camera.position_10.y = work.point.y;
        y = live_camera.position_10.y;
        live_camera.position_10.z = work.point.z;
        z = live_camera.position_10.z;
        break;
    case 7:
        result = camera_orbit_with_rig_yaw(&work.point, camera->eye_08, camera->rotation_0C, &camera_active_request);
        camera_keep_outside_radius(&work.point, camera->eye_08, camera_active_request.radius_0C);
        live_camera.angles_1C.x = work.angles.x;
        angles.x = live_camera.angles_1C.x;
        live_camera.angles_1C.y = work.angles.y;
        angles.y = live_camera.angles_1C.y;
        live_camera.angles_1C.z = work.angles.z;
        angles.z = live_camera.angles_1C.z;
        live_camera.position_10.x = work.point.x;
        x = live_camera.position_10.x;
        live_camera.position_10.y = work.point.y;
        y = live_camera.position_10.y;
        live_camera.position_10.z = work.point.z;
        z = live_camera.position_10.z;
        break;
    case 8:
        result = camera_orbit_toward_reference(&work.point, camera->eye_08, camera->rotation_0C, &camera_active_request);
        live_camera.angles_1C.x = work.angles.x;
        angles.x = live_camera.angles_1C.x;
        live_camera.angles_1C.y = work.angles.y;
        angles.y = live_camera.angles_1C.y;
        live_camera.angles_1C.z = work.angles.z;
        angles.z = live_camera.angles_1C.z;
        live_camera.position_10.x = work.point.x;
        x = live_camera.position_10.x;
        live_camera.position_10.y = work.point.y;
        y = live_camera.position_10.y;
        live_camera.position_10.z = work.point.z;
        z = live_camera.position_10.z;
        break;
    case 10:
        camera_place_ship_relative(&work.point, camera->eye_08, camera->rotation_0C, &camera_active_request);
        live_camera.angles_1C.x = work.angles.x;
        angles.x = live_camera.angles_1C.x;
        live_camera.angles_1C.y = work.angles.y;
        angles.y = live_camera.angles_1C.y;
        live_camera.angles_1C.z = work.angles.z;
        angles.z = live_camera.angles_1C.z;
        live_camera.position_10.x = work.point.x;
        x = live_camera.position_10.x;
        live_camera.position_10.y = work.point.y;
        y = live_camera.position_10.y;
        live_camera.position_10.z = work.point.z;
        z = live_camera.position_10.z;
        break;
    }
    if (live_camera.mode_00 >= 2) {
        if (live_camera.steps_4C >= 0) {
            if (live_camera.steps_4C > 0) {
                live_camera.current_50 += (live_camera.target_54 - live_camera.current_50) /
                                            (f32)live_camera.steps_4C;
                live_camera.steps_4C--;
            } else {
                live_camera.current_50 = live_camera.target_54;
            }
            APPLY_FOV(live_camera.current_50);
        }
        camera_view.position.x = x;
        camera_view.position.y = y;
        camera_view.position.z = z;
        camera_offset_eye(&camera_view.position, &live_camera, &angles);
        rotation_turn_fixed_vector(camera_view.matrix_0C, &angles);
        live_camera.roll_34 = camera_active_request.roll_28;
        camera_view.flags_18 = (u16)camera_active_request.roll_28;
        matrix_stack_top = matrix_stack_base;
        render_matrix_depth = 1;
        render_matrix_set_identity(0);
        render_camera_look_through(&camera_view.position);
        live_camera.fov_38 = camera_active_request.fov_2C;
    }
    return result;
}
