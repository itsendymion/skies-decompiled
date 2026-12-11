typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef float f32;
typedef double f64;

typedef f32 Matrix4x4[4][4];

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

/* Matching-only layout (as in camera_orbit_toward_reference): retail keeps the eye point and the rotation
 * angles in one address-taken block of 0x24 bytes (stack +0x20..+0x44) whose last twelve
 * bytes are never accessed; the reserved member reproduces that size and keeps the angle
 * stores in memory and ordered against the pointer loads, as retail does. */
typedef struct CameraPlaceShipRelativeWork {
    Vec3f point;
    Rotation angles;
    Vec3f reserved;
} CameraPlaceShipRelativeWork;

/* Matching-only layout: the ship offset is stored beside the delta vector whose address is
 * passed to vector_length (stack +0x8..+0x20); retail writes the offset there and never reads
 * it back. */
typedef struct CameraPlaceShipRelativeSpan {
    Vec3f delta;
    Vec3f shift;
} CameraPlaceShipRelativeSpan;

typedef struct CameraPlaceShipRelativeCamera {
    u8 pad_00[0x0C];
    f32 zoom_0C;
    s32 pitch_10;
    u8 pad_14[0x04];
    s32 roll_18;
    Vec3f offset_1C;
    u8 pad_28[0x04];
    f32 fov_2C;
    u8 pad_30[0x0C];
    struct CameraPlaceShipRelativeCamera *transition_3C;
} CameraPlaceShipRelativeCamera;

typedef struct CameraPlaceShipRelativeView {
    u8 pad_00[0x18];
    f32 scale_18;
    u8 pad_1C[0x0C];
    f32 width_28;
} CameraPlaceShipRelativeView;

typedef struct CameraPlaceShipRelativeShip {
    u8 pad_00[0x38];
    Vec3f position_38;
    u8 pad_44[0xC0];
    Vec3f target_104;
} CameraPlaceShipRelativeShip;

typedef struct CameraPlaceShipRelativeReference {
    u8 pad_00[0x10];
    Vec3f position_10;
} CameraPlaceShipRelativeReference;

typedef struct CameraPlaceShipRelativeScreen {
    u8 pad_00[0x1A];
    s16 angle_1A;
} CameraPlaceShipRelativeScreen;

extern CameraPlaceShipRelativeReference live_camera;
extern CameraPlaceShipRelativeShip *player_actor;
extern CameraPlaceShipRelativeView camera_projection;
extern CameraPlaceShipRelativeScreen camera_view;
extern f32 camera_field_of_view;

extern const f32 lbl_8034C6C8;
extern const f32 lbl_8034C6CC;
extern const f32 lbl_8034C6D0;
extern const f32 lbl_8034C6D4;
extern const f32 lbl_8034C6E0;
extern const f32 lbl_8034C6E4;
extern const f32 lbl_8034C6E8;
extern const f32 lbl_8034C6EC;

extern void render_matrix_set_identity(Matrix4x4 matrix);
extern void render_matrix_translate(Matrix4x4 matrix, f32 x, f32 y, f32 z);
extern void render_matrix_rotate_zyx(Matrix4x4 matrix, s32 x, s32 y, s32 z);
extern void render_matrix_transform_point(Matrix4x4 matrix, const Vec3f *source, Vec3f *destination);
extern f64 fn_802629B0(f32 y, f32 x);
extern f32 math_signed_sqrt(f32 value);
extern f32 render_math_angle_function(s32 angle);
extern f32 vector_length(const Vec3f *vector);
extern void view_set_projection_centre(CameraPlaceShipRelativeView *view);
extern u32 camera_keep_within_radius(Vec3f *position, Vec3f *point, Vec3f *reference, CameraPlaceShipRelativeCamera *camera);
extern void camera_turn_rotation_limited(Vec3f *position, Vec3f *point, Vec3f *origin, CameraPlaceShipRelativeCamera *camera);

s32 camera_place_ship_relative(Vec3f *position, Vec3f *target, Rotation *rotation, CameraPlaceShipRelativeCamera *camera)
{
    CameraPlaceShipRelativeWork work;
    CameraPlaceShipRelativeSpan span;
    f32 sx;
    f32 sy;
    f32 sz;
    f32 dz;
    f32 dy;
    f32 dx;
    f32 near;
    f32 zoom;
    f32 far;
    f32 fov;
    f32 length;
    s32 angle;

    sx = player_actor->position_38.x - player_actor->target_104.x;
    sy = player_actor->position_38.y - player_actor->target_104.y;
    sz = player_actor->position_38.z - player_actor->target_104.z;
    span.shift.x = sx;
    position->x = live_camera.position_10.x + sx;
    span.shift.y = sy;
    span.shift.z = sz;
    position->y = live_camera.position_10.y + sy;
    position->z = live_camera.position_10.z + sz;

    dx = (target->x + camera->offset_1C.x) - position->x;
    dy = (target->y + camera->offset_1C.y) - position->y;
    dz = (target->z + camera->offset_1C.z) - position->z;
    length = math_signed_sqrt(dx * dx + dz * dz);
    work.angles.x = 0x4000 - (s32)(lbl_8034C6D4 * (f32)fn_802629B0(length, dy));
    work.angles.y = -0x4000 - (s32)(lbl_8034C6D4 * (f32)fn_802629B0(dz, dx));
    work.angles.z = 0;
    camera_turn_rotation_limited(position, &work.point, position, camera);

    if (camera->transition_3C != 0) {
        work.point.x = target->x + camera->offset_1C.x;
        work.point.y = target->y + camera->offset_1C.y;
        work.point.z = target->z + camera->offset_1C.z;
        near = (camera_projection.width_28 * lbl_8034C6CC) / render_math_angle_function((s32)(lbl_8034C6C8 * (camera->fov_2C * lbl_8034C6CC)));
        far = (camera_projection.width_28 * lbl_8034C6CC) / render_math_angle_function((s32)(lbl_8034C6C8 * (camera->transition_3C->fov_2C * lbl_8034C6CC))) - near;
        zoom = camera->transition_3C->zoom_0C - camera->zoom_0C;
        span.delta.x = position->x - work.point.x;
        span.delta.y = position->y - work.point.y;
        span.delta.z = position->z - work.point.z;
        camera_projection.scale_18 = far * ((vector_length(&span.delta) - camera->zoom_0C) / zoom) + near;
        angle = (s32)(lbl_8034C6D4 * (f32)fn_802629B0(camera_projection.width_28 * lbl_8034C6CC, camera_projection.scale_18));
        camera_field_of_view = lbl_8034C6D0 * (f32)(s32)(u16)(angle << 1);
        view_set_projection_centre(&camera_projection);
        camera_view.angle_1A = (s16)(s32)(lbl_8034C6C8 * camera_field_of_view);
        camera->transition_3C = 0;
    } else {
        fov = camera->fov_2C;
        if (fov != camera_field_of_view) {
            camera_field_of_view = fov;
            if (fov <= lbl_8034C6E0) {
                fov = lbl_8034C6E4;
            } else if (fov >= lbl_8034C6E8) {
                fov = lbl_8034C6EC;
            }
            camera_projection.scale_18 = (camera_projection.width_28 * lbl_8034C6CC) / render_math_angle_function((s32)(lbl_8034C6C8 * (fov * lbl_8034C6CC)));
            view_set_projection_centre(&camera_projection);
            camera_view.angle_1A = (s16)(s32)(lbl_8034C6C8 * fov);
        }
    }
    return 1;
}
