typedef signed int s32;
typedef float f32;

typedef struct Fn8022D9C4Block {
    s32 word[16];
} Fn8022D9C4Block;

typedef struct Fn8022D9C4Current {
    s32 id;
    s32 type;
    void *position;
    void *context;
    f32 value;
} Fn8022D9C4Current;

typedef struct Fn8022D9C4State {
    s32 mode;
    s32 id;
    void *position;
    void *context;
    char pad_10[0x28];
    f32 value;
} Fn8022D9C4State;

typedef struct Fn8022D9C4Vector {
    f32 x;
    f32 y;
    f32 z;
} Fn8022D9C4Vector;

extern Fn8022D9C4Block camera_active_request;
extern Fn8022D9C4Block camera_default_request;
extern Fn8022D9C4Current camera_current_request;
extern Fn8022D9C4State live_camera;
extern Fn8022D9C4Vector camera_request_zero_position;
extern char camera_request_zero_rotation[0xC];
extern s32 camera_update_result;

extern s32 camera_dispatch_and_update(void);

void camera_start_transition(void) {
    Fn8022D9C4State *state = &live_camera;
    Fn8022D9C4Current *current = &camera_current_request;
    Fn8022D9C4Block *source = &camera_default_request;
    Fn8022D9C4Block *destination = &camera_active_request;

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
