typedef signed short s16;
typedef unsigned short u16;
typedef unsigned char u8;
typedef float f32;

typedef struct CameraRequestSetOpt1000ValueScalarsState {
    u8 pad0[0x2];
    s16 flags;
    u8 pad4[0x50];
    f32 scalar0;
    u8 pad58[0x4];
    f32 scalar1;
    s16 value;
} CameraRequestSetOpt1000ValueScalarsState;

extern CameraRequestSetOpt1000ValueScalarsState camera_request;
extern f32 lbl_80348B58;
extern f32 lbl_80348B80;

void camera_request_set_opt1000_value_scalars(s16 value, f32 scalar0, f32 scalar1) {
    CameraRequestSetOpt1000ValueScalarsState* state = &camera_request;
    f32 threshold0 = lbl_80348B58;
    s16 flags = state->flags;
    int clamp0 = threshold0 >= scalar0;

    state->value = value;
    state->flags = flags | 0x1000;
    if (clamp0) {
        scalar0 = lbl_80348B80;
    }
    camera_request.scalar0 = scalar0;
    if (lbl_80348B80 > scalar1) {
        scalar1 = lbl_80348B80;
    }
    camera_request.scalar1 = scalar1;
}
