typedef signed char s8;
typedef unsigned char u8;

typedef struct Fn800972E0State {
    u8 value;
    s8 flags;
    u8 pad2[0xA];
} Fn800972E0State;

extern Fn800972E0State camera_request;

/* Clears request flag 2 when enabled, sets it otherwise. */
void camera_request_flag2_set(s8 enabled) {
    if (enabled == 0) {
        camera_request.flags |= 2;
    } else {
        camera_request.flags &= ~2;
    }
}
