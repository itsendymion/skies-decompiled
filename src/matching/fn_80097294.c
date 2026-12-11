typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;
typedef float f32;

typedef struct CameraViewRequestStartState {
    s8 value;
    u8 byte1;
    s16 flags;
    f32 scalar0;
    f32 scalar1;
    f32 scalar2;
} CameraViewRequestStartState;

extern CameraViewRequestStartState camera_request;

/* Starts a new view request of the given kind: stores the kind and clears
   the option halfword and flag byte of camera_request. */
void camera_view_request_start(u8 value) {
    CameraViewRequestStartState* state = &camera_request;

    state->value = value;
    state->flags = 0;
    state->byte1 = 0;
}
