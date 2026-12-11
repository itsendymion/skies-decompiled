typedef signed short s16;
typedef unsigned short u16;
typedef unsigned char u8;
typedef float f32;

typedef struct CameraRequestSetOpt1000ValueScalarState {
    u8 pad0[0x2];
    s16 flags;
    u8 pad4[0x5C];
    s16 value;
    u8 pad62[0x2];
    f32 scalar;
} CameraRequestSetOpt1000ValueScalarState;

extern CameraRequestSetOpt1000ValueScalarState camera_request;

/* Request setter on camera_request (see camera_view_request_start): value at +0x60, scalar at +0x64, option bit 0x1000. */
void camera_request_set_opt1000_value_scalar(s16 value, f32 scalar) {
    s16 flags = camera_request.flags;

    camera_request.value = value;
    camera_request.flags = (u16)flags | 0x1000;
    camera_request.scalar = scalar;
}
