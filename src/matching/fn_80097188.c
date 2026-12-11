typedef signed short s16;
typedef unsigned short u16;
typedef unsigned char u8;
typedef float f32;

typedef struct CameraRequestSetScalars545cState {
    u8 pad0[0x2];
    s16 flags;
    u8 pad4[0x50];
    f32 scalar0;
    u8 pad58[0x4];
    f32 scalar1;
} CameraRequestSetScalars545cState;

extern CameraRequestSetScalars545cState camera_request;

/* Request setter on camera_request (see camera_view_request_start): scalars at +0x54 and +0x5C, option bit 0x800. */
void camera_request_set_scalars54_5c(f32 scalar0, f32 scalar1) {
    s16 flags = camera_request.flags;

    camera_request.scalar0 = scalar0;
    camera_request.flags = (u16)flags | 0x800;
    camera_request.scalar1 = scalar1;
}
