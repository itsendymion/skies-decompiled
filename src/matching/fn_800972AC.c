typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;
typedef float f32;

typedef struct CameraRequestSetKind15State {
    s8 value;
    u8 byte1;
    s16 flags;
    f32 scalar0;
    f32 scalar1;
    f32 scalar2;
} CameraRequestSetKind15State;

extern CameraRequestSetKind15State camera_request;

void camera_request_set_kind15(void) {
    CameraRequestSetKind15State* state = &camera_request;
    u8 value = 0xF;
    s16 flags = 0;

    state->value = value;
    state->flags = flags;
}
