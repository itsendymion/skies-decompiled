typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;

typedef struct CameraRequestResetAndRearmState {
    s8 value;
    u8 byte1;
    s16 flags;
    u8 pad4[0x6C];
} CameraRequestResetAndRearmState;

extern CameraRequestResetAndRearmState camera_request;
extern s16 field_camera_init_state;
extern s16 camera_task_stopped;

void camera_request_reset_and_rearm(void) {
    s8 value = -1;
    s16 one = 1;
    s16 zero = 0;
    CameraRequestResetAndRearmState *state = &camera_request;

    state->value = value;
    field_camera_init_state = zero;
    camera_task_stopped = one;
    state->flags = zero;
    state->byte1 = zero;
}
