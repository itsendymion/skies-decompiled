typedef signed char s8;
typedef signed int s32;
typedef signed short s16;

typedef struct CameraKindCurrentState {
    s16 value;
    unsigned char pad2[0x32e];
} CameraKindCurrentState;

extern CameraKindCurrentState field_camera_state;
extern s16 field_camera_init_state;

/* Returns the camera kind (field_camera_state +0) while the camera selector
 * field_camera_init_state is 2, otherwise -1. */
s32 camera_kind_current(void) {
    s16 state = field_camera_init_state;
    s32 result = -1;

    if (state == 2) {
        CameraKindCurrentState *record = &field_camera_state;
        result = record->value;
    }
    return (s8)result;
}
