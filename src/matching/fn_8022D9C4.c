typedef signed int s32;
typedef float f32;

typedef struct CameraStartTransitionBlock {
    s32 word[16];
} CameraStartTransitionBlock;

typedef struct CameraStartTransitionCurrent {
    s32 id;
    s32 type;
    void *position;
    void *context;
    f32 value;
} CameraStartTransitionCurrent;

typedef struct CameraStartTransitionState {
    s32 mode;
    s32 id;
    void *position;
    void *context;
    char pad_10[0x28];
    f32 value;
} CameraStartTransitionState;

typedef struct CameraStartTransitionVector {
    f32 x;
    f32 y;
    f32 z;
} CameraStartTransitionVector;

extern CameraStartTransitionBlock camera_active_request;
extern CameraStartTransitionBlock camera_default_request;
extern CameraStartTransitionCurrent camera_current_request;
extern CameraStartTransitionState live_camera;
extern CameraStartTransitionVector camera_request_zero_position;
extern char camera_request_zero_rotation[0xC];
extern s32 camera_update_result;

extern s32 camera_dispatch_and_update(void);

void camera_start_transition(void) {
    CameraStartTransitionState *state = &live_camera;
    CameraStartTransitionCurrent *current = &camera_current_request;
    CameraStartTransitionBlock *source = &camera_default_request;
    CameraStartTransitionBlock *destination = &camera_active_request;

    state->mode = current->type;
    state->id = current->id;
    state->position = current->position;
    state->context = current->context;
    state->value = current->value;
    camera_update_result = camera_dispatch_and_update();
    current->type = 2;
    current->id = 8;
    current->position = &camera_request_zero_position;
    current->context = camera_request_zero_rotation;
    *destination = *source;
}
