typedef signed short s16;
typedef unsigned short u16;
typedef unsigned char u8;
typedef float f32;

typedef struct Fn800970B4State {
    u8 pad0[0x2];
    s16 flags;
    u8 pad4[0x64];
    s16 value0;
    s16 value1;
    f32 scalar;
} Fn800970B4State;

extern Fn800970B4State camera_request;

/* Request setter on camera_request (see camera_view_request_start): values at +0x68/+0x6A, scalar at +0x6C, option bit 0x2000. */
void camera_request_set_opt2000_values_scalar(s16 value0, s16 value1, f32 scalar) {
    s16 flags = camera_request.flags;

    camera_request.value0 = value0;
    camera_request.flags = (u16)flags | 0x2000;
    camera_request.value1 = value1;
    camera_request.scalar = scalar;
}
