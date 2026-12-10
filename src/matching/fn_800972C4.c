typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;
typedef float f32;

typedef struct Fn800972C4State {
    s8 value;
    u8 byte1;
    s16 flags;
    f32 scalar0;
    f32 scalar1;
    f32 scalar2;
} Fn800972C4State;

extern Fn800972C4State camera_request;

void camera_request_clear(void) {
    Fn800972C4State* state = &camera_request;
    s16 flags = 0;

    state->value = -1;
    state->flags = flags;
    state->byte1 = 0;
}
