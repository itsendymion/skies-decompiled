typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef float f32;
typedef double f64;

typedef struct CameraSetDefaultProjectionCamera {
    char pad_00[0x08];
    f32 field_08;
    f32 field_0C;
    char pad_10[0x08];
    f32 field_18;
    char pad_1C[0x0C];
    f32 field_28;
    f32 field_2C;
} CameraSetDefaultProjectionCamera;

typedef struct CameraSetDefaultProjectionOutput {
    char pad_00[0x1A];
    s16 field_1A;
} CameraSetDefaultProjectionOutput;

extern CameraSetDefaultProjectionCamera camera_projection;
extern CameraSetDefaultProjectionOutput camera_view;
extern f32 camera_field_of_view;

extern const f32 lbl_8034C6C8;
extern const f32 lbl_8034C6D0;
extern const f32 lbl_8034C6D4;
extern const f32 lbl_8034C6F0;
extern const f32 lbl_8034C6F4;
extern const f32 lbl_8034C6F8;
extern const f32 lbl_8034C6FC;
extern const f32 lbl_8034C700;
extern const f64 lbl_8034C708;
extern const f64 lbl_8034C710;

extern double fn_802629B0(double y, double x);
extern void view_set_projection_centre(CameraSetDefaultProjectionCamera *camera);

void camera_set_default_projection(void) {
    f32 angle;
    f32 scaled;
    s32 quantized;

    camera_projection.field_18 = lbl_8034C6F0;
    camera_projection.field_28 = lbl_8034C6F4;
    camera_projection.field_2C = lbl_8034C6F8;
    camera_projection.field_08 = lbl_8034C6FC;
    camera_projection.field_0C = lbl_8034C700;

    angle = (f32)fn_802629B0(lbl_8034C708, lbl_8034C710);
    scaled = lbl_8034C6D4 * angle;
    quantized = (u16)((s32)scaled * 2);
    camera_field_of_view = lbl_8034C6D0 * quantized;

    view_set_projection_centre(&camera_projection);
    camera_view.field_1A = (s16)(lbl_8034C6C8 * camera_field_of_view);
}
