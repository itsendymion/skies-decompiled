typedef signed char s8;
typedef signed int s32;
typedef signed short s16;
typedef unsigned short u16;
typedef unsigned char u8;

typedef struct CameraRequestSetOpt1000ByteState {
    u8 pad0[0x2];
    s16 flags;
    u8 pad4[0x5C];
    s16 value;
} CameraRequestSetOpt1000ByteState;

extern CameraRequestSetOpt1000ByteState camera_request;

void camera_request_set_opt1000_byte(s8 value) {
    CameraRequestSetOpt1000ByteState *state = &camera_request;
    s32 flags = state->flags | 0x1000;

    state->value = value;
    state->flags = flags;
}
