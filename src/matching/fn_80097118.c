typedef signed short s16;
typedef unsigned short u16;
typedef unsigned char u8;
typedef float f32;

typedef struct CameraRequestSetScalar4cState {
    u8 pad0[0x2];
    s16 flags;
    u8 pad4[0x48];
    f32 scalar;
} CameraRequestSetScalar4cState;

extern CameraRequestSetScalar4cState camera_request;

/* Request setter on camera_request (see camera_view_request_start): scalar at +0x4C, option bit 0x40. */
void camera_request_set_scalar4c(f32 scalar) {
    s16 flags = camera_request.flags;

    camera_request.scalar = scalar;
    camera_request.flags = (u16)flags | 0x40;
}
