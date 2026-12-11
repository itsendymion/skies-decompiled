typedef signed short s16;
typedef unsigned short u16;
typedef unsigned char u8;

typedef struct CameraRequestSetValue62State {
    u8 pad0[0x2];
    s16 flags;
    u8 pad4[0x5E];
    s16 value;
} CameraRequestSetValue62State;

extern CameraRequestSetValue62State camera_request;

/* Request setter on camera_request (see camera_view_request_start): value at +0x62, option bit 0x1000. */
void camera_request_set_value62(s16 value) {
    s16 flags = camera_request.flags;

    camera_request.value = value;
    camera_request.flags = (u16)flags | 0x1000;
}
