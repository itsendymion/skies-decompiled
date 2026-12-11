typedef signed short s16;
typedef unsigned short u16;
typedef unsigned char u8;
typedef float f32;

typedef struct CameraRequestSetVector10State {
    u8 pad0[0x2];
    s16 flags;
    u8 pad4[0xC];
    f32 scalar0;
    f32 scalar1;
    f32 scalar2;
} CameraRequestSetVector10State;

extern CameraRequestSetVector10State camera_request;

/* Request setter on camera_request (see camera_view_request_start): vector at +0x10, option bit 0x4. */
void camera_request_set_vector10(f32 scalar0, f32 scalar1, f32 scalar2) {
    s16 flags = camera_request.flags;

    camera_request.scalar0 = scalar0;
    camera_request.flags = (u16)flags | 0x4;
    camera_request.scalar1 = scalar1;
    camera_request.scalar2 = scalar2;
}
