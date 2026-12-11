typedef signed short s16;
typedef unsigned short u16;
typedef unsigned char u8;
typedef float f32;

typedef struct CameraRequestSetLimitState {
    u8 pad0[0x2];
    s16 flags;
    u8 pad4[0x58];
    f32 scalar;
} CameraRequestSetLimitState;

extern CameraRequestSetLimitState camera_request;

/* Request setter on camera_request (see camera_view_request_start): limit at +0x5C, option bit 0x800. */
void camera_request_set_limit(f32 scalar) {
    s16 flags = camera_request.flags;

    camera_request.scalar = scalar;
    camera_request.flags = (u16)flags | 0x800;
}
