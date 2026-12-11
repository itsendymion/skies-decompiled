typedef signed short s16;
typedef unsigned short u16;
typedef unsigned char u8;
typedef float f32;

typedef struct CameraRequestSetScalar54State {
    u8 pad0[0x2];
    s16 flags;
    u8 pad4[0x50];
    f32 scalar;
} CameraRequestSetScalar54State;

extern CameraRequestSetScalar54State camera_request;

/* Request setter on camera_request (see camera_view_request_start): scalar at +0x54, option bit 0x100. */
void camera_request_set_scalar54(f32 scalar) {
    s16 flags = camera_request.flags;

    camera_request.scalar = scalar;
    camera_request.flags = (u16)flags | 0x100;
}
