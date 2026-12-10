typedef signed char s8;
typedef signed int s32;
typedef signed short s16;
typedef unsigned short u16;
typedef unsigned char u8;

typedef struct Fn8009701CState {
    u8 pad0[0x2];
    s16 flags;
    u8 pad4[0x5C];
    s16 value;
} Fn8009701CState;

extern Fn8009701CState camera_request;

void camera_request_set_opt1000_byte(s8 value) {
    Fn8009701CState *state = &camera_request;
    s32 flags = state->flags | 0x1000;

    state->value = value;
    state->flags = flags;
}
