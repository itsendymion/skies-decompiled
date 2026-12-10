typedef float f32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct MotionState {
    u8 pad_00[4];
    u16 field_04;
    u16 field_06;
    u8 pad_08[0xD4];
    f32 scalar_DC;
    u32 step_E0;
    u16 timer_E4;
} MotionState;

extern const f32 lbl_80348BA4;

void camera_motion_state_init(MotionState* state, u16 first, u16 second) {
    state->field_04 = first;
    state->field_06 = second;
    state->scalar_DC = lbl_80348BA4;
    state->step_E0 = 0x100;
    state->timer_E4 = 0x78;
}
