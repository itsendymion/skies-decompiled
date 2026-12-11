typedef signed short s16;
typedef unsigned short u16;
typedef unsigned char u8;

typedef struct CameraRequestSetAngleState {
    u8 pad0[0x2];
    s16 flags;
    u8 pad4[0x56];
    s16 value;
} CameraRequestSetAngleState;

extern CameraRequestSetAngleState camera_request;

/* Request setter on camera_request (see camera_view_request_start): angle at +0x5A, option bit 0x400. */
void camera_request_set_angle(s16 value) {
    s16 flags = camera_request.flags;

    camera_request.value = value;
    camera_request.flags = (u16)flags | 0x400;
}
