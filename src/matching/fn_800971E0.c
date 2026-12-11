typedef int s32;
typedef signed short s16;
typedef unsigned short u16;
typedef unsigned char u8;

typedef struct CameraRequestSetWords34State {
    u8 pad0[0x2];
    s16 flags;
    u8 pad4[0x30];
    s32 value0;
    s32 value1;
    s32 value2;
} CameraRequestSetWords34State;

extern CameraRequestSetWords34State camera_request;

/* Request setter on camera_request (see camera_view_request_start): three words at +0x34..+0x3C, option bit 0x20. */
void camera_request_set_words34(s32 value0, s32 value1, s32 value2) {
    s16 flags = camera_request.flags;

    camera_request.value0 = value0;
    camera_request.flags = (u16)flags | 0x20;
    camera_request.value1 = value1;
    camera_request.value2 = value2;
}
