typedef signed short s16;
typedef unsigned short u16;
typedef unsigned char u8;

typedef struct CameraSetEnabledState {
    u8 pad0[0x2];
    s16 flags;
    u8 pad4[0x8];
} CameraSetEnabledState;

extern CameraSetEnabledState field_camera_state;

/* Camera state (field_camera_state) flag 0x8 is a "disabled" bit: set when
 * `enabled` is zero, cleared otherwise. */
void camera_set_enabled(int enabled) {
    if (enabled == 0) {
        field_camera_state.flags |= 8;
    } else {
        field_camera_state.flags &= ~8;
    }
}
