typedef signed int s32;
typedef unsigned int u32;
typedef unsigned short u16;
typedef float f32;

typedef s32 (*DispatchCallback)(void *arg);

typedef struct DispatchState {
    u32 field_0;
    u32 field_4;
    u32 field_8;
    u32 field_C;
    u32 field_10;
    f32 field_14;
    u32 field_18;
    u32 field_1C;
    u32 flags;
    u32 field_24;
    u32 field_28;
    u32 field_2C;
    u32 field_30;
    DispatchCallback callback0;
    DispatchCallback callback1;
    DispatchCallback callback2;
    DispatchCallback callback3;
    DispatchCallback callback4;
} DispatchState;

extern DispatchState *motion_dispatch;
extern s32 motion_has_visibility;
extern u16 motion_node_visibility;

extern void motion_start_record(void *object, f32 value);
extern s32 motion_read_f32_vector(void *arg);
extern s32 motion_read_s32_angles(void *arg);
extern s32 motion_read_s16_angles(void *arg);
extern s32 motion_read_quaternion(void *arg);
extern s32 motion_missing_angles_reader(void *arg);
extern s32 motion_missing_vector_reader(void *arg);

void motion_setup_active_record(void *object, f32 value) {
    DispatchState *state;
    u32 flags;

    motion_start_record(object, value);
    state = motion_dispatch;
    flags = state->flags;

    if (flags & 1) {
        state->callback0 = motion_read_f32_vector;
    } else {
        state->callback0 = motion_missing_vector_reader;
    }

    if (flags & 2) {
        motion_dispatch->callback1 = motion_read_s32_angles;
        motion_dispatch->callback3 = 0;
        motion_dispatch->callback4 = 0;
    } else if (flags & 0x20) {
        motion_dispatch->callback1 = 0;
        motion_dispatch->callback3 = 0;
        motion_dispatch->callback4 = motion_read_s16_angles;
    } else if (flags & 0x2000) {
        motion_dispatch->callback1 = 0;
        motion_dispatch->callback3 = motion_read_quaternion;
        motion_dispatch->callback4 = 0;
    } else {
        motion_dispatch->callback1 = motion_missing_angles_reader;
        motion_dispatch->callback3 = 0;
        motion_dispatch->callback4 = 0;
    }

    if (flags & 4) {
        motion_dispatch->callback2 = motion_read_f32_vector;
    } else {
        motion_dispatch->callback2 = motion_missing_vector_reader;
    }

    if ((flags & 8) || (flags & 0x40)) {
        motion_dispatch->field_1C++;
    }

    if (flags & 0x8000) {
        motion_has_visibility = 1;
        motion_node_visibility = 0;
    } else {
        motion_has_visibility = 0;
        motion_node_visibility = 0;
    }
}
