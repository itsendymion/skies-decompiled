typedef signed short s16;
typedef unsigned short u16;
typedef unsigned char u8;
typedef float f32;

typedef struct CameraRequestSetEyeState {
    u8 pad0[0x2];
    s16 flags;
    f32 scalar0;
    f32 scalar1;
    f32 scalar2;
} CameraRequestSetEyeState;

extern CameraRequestSetEyeState camera_request;

/* Request setter on camera_request (see camera_view_request_start): eye vector at +0x04, option bit 0x2. */
void camera_request_set_eye(f32 scalar0, f32 scalar1, f32 scalar2) {
    s16 flags = camera_request.flags;

    camera_request.scalar0 = scalar0;
    camera_request.flags = (u16)flags | 0x2;
    camera_request.scalar1 = scalar1;
    camera_request.scalar2 = scalar2;
}
