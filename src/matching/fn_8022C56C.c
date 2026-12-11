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

/* Matching-only layout: retail keeps the eye point and the rotation angles in one
 * address-taken block of 0x24 bytes (stack +0x2C..+0x50) whose last twelve bytes are
 * never accessed; the reserved member reproduces that size and keeps the angle
 * stores in memory and ordered against the pointer loads, as retail does. */
typedef struct CameraOrbitTowardReferenceWork {
    Vec3f point;
    Rotation angles;
    Vec3f reserved;
} CameraOrbitTowardReferenceWork;

typedef struct CameraOrbitTowardReferenceCamera {
    u8 pad_00[0x0C];
    f32 zoom_0C;
    s32 pitch_10;
    u8 pad_14[0x04];
    s32 roll_18;
    Vec3f offset_1C;
    u8 pad_28[0x04];
    f32 fov_2C;
    u8 pad_30[0x0C];
    struct CameraOrbitTowardReferenceCamera *transition_3C;
} CameraOrbitTowardReferenceCamera;

typedef struct CameraOrbitTowardReferenceView {
    u8 pad_00[0x18];
    f32 scale_18;
    u8 pad_1C[0x0C];
    f32 width_28;
} CameraOrbitTowardReferenceView;

typedef struct CameraOrbitTowardReferenceReference {
    u8 pad_00[0x10];
    Vec3f position_10;
} CameraOrbitTowardReferenceReference;

typedef struct CameraOrbitTowardReferenceScreen {
    u8 pad_00[0x1A];
    s16 angle_1A;
} CameraOrbitTowardReferenceScreen;

extern CameraOrbitTowardReferenceReference live_camera;
extern CameraOrbitTowardReferenceView camera_projection;
extern CameraOrbitTowardReferenceScreen camera_view;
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
extern f64 fn_802629B0(double y, double x);
extern f32 math_signed_sqrt(double value);
extern f32 render_math_angle_function(s32 angle);
extern f32 vector_length(const Vec3f *vector);
extern void view_set_projection_centre(CameraOrbitTowardReferenceView *view);
extern u32 camera_keep_within_radius(Vec3f *position, Vec3f *point, Vec3f *reference, CameraOrbitTowardReferenceCamera *camera);
extern u32 camera_turn_rotation_limited(Vec3f *position, Vec3f *point, Vec3f *origin, CameraOrbitTowardReferenceCamera *camera);

u32 camera_orbit_toward_reference(Vec3f *position, Vec3f *target, Rotation *rotation, CameraOrbitTowardReferenceCamera *camera)
{
    Matrix4x4 matrix;
    CameraOrbitTowardReferenceWork work;
    Vec3f offset;
    Vec3f transformed;
    Vec3f delta;
    u32 result;
    Vec3f *reference;
    f32 dz;
    f32 dy;
    f32 dx;
    f32 near;
    f32 zoom;
    f32 far;
    f32 fov;
    f32 length;
    s32 angle;

    reference = &live_camera.position_10;
    offset.x = lbl_8034C6E0;
    offset.y = lbl_8034C6E0;
    offset.z = camera->zoom_0C;
    render_matrix_set_identity(matrix);
    work.angles.x = camera->pitch_10 - rotation->x;
    work.angles.y = (s32)(lbl_8034C6D4 * (f32)fn_802629B0(target->z - live_camera.position_10.z, target->x - live_camera.position_10.x));
    work.angles.z = rotation->z + camera->roll_18;
    render_matrix_translate(matrix, camera->offset_1C.x, camera->offset_1C.y, camera->offset_1C.z);
    render_matrix_rotate_zyx(matrix, work.angles.x, work.angles.y, work.angles.z);
    render_matrix_transform_point(matrix, &offset, &transformed);
    work.point.x = target->x + transformed.x;
    work.point.y = target->y + transformed.y;
    work.point.z = target->z + transformed.z;
    result = camera_keep_within_radius(position, &work.point, reference, camera);

    dx = (target->x + camera->offset_1C.x) - position->x;
    dy = (target->y + camera->offset_1C.y) - position->y;
    dz = (target->z + camera->offset_1C.z) - position->z;
    length = math_signed_sqrt(dx * dx + dz * dz);
    work.angles.x = 0x4000 - (s32)(lbl_8034C6D4 * (f32)fn_802629B0(length, dy));
    work.angles.y = -0x4000 - (s32)(lbl_8034C6D4 * (f32)fn_802629B0(dz, dx));
    work.angles.z = 0;
    result &= camera_turn_rotation_limited(position, &work.point, position, camera);

    if (camera->transition_3C != 0) {
        work.point.x = target->x + camera->offset_1C.x;
        work.point.y = target->y + camera->offset_1C.y;
        work.point.z = target->z + camera->offset_1C.z;
        near = (camera_projection.width_28 * lbl_8034C6CC) / render_math_angle_function((s32)(lbl_8034C6C8 * (camera->fov_2C * lbl_8034C6CC)));
        far = (camera_projection.width_28 * lbl_8034C6CC) / render_math_angle_function((s32)(lbl_8034C6C8 * (camera->transition_3C->fov_2C * lbl_8034C6CC))) - near;
        zoom = camera->transition_3C->zoom_0C - camera->zoom_0C;
        delta.x = position->x - work.point.x;
        delta.y = position->y - work.point.y;
        delta.z = position->z - work.point.z;
        camera_projection.scale_18 = far * ((vector_length(&delta) - camera->zoom_0C) / zoom) + near;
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
    return result;
}
