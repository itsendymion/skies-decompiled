typedef signed short s16;
typedef unsigned char u8;

typedef struct Fn8009574CState {
    u8 value;
    u8 pad1;
    s16 flags;
    u8 pad4[0x5e];
} Fn8009574CState;

typedef struct Fn8009574CGate {
    s16 value;
    u8 pad2[0x32e];
} Fn8009574CGate;

extern s16 field_camera_init_state;
extern Fn8009574CGate field_camera_state;
extern Fn8009574CState camera_request;

int camera_look_mode_leave(void) {
    int result = 0;

    if (field_camera_init_state == 2) {
        if (field_camera_state.value == 12) {
            camera_request.value = 15;
            camera_request.flags = 0;
            result = 1;
        }
    }
    return result;
}
