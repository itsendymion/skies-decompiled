typedef unsigned char u8;
typedef signed int s32;
typedef float f32;

typedef struct ScriptCameraTakeLivePoseSnapshot {
    f32 first;
    f32 second;
    f32 third;
    s32 fourth;
    s32 fifth;
    s32 sixth;
} ScriptCameraTakeLivePoseSnapshot;

typedef struct ScriptCameraTakeLivePoseSourceState {
    u8 unknown_00[0x10];
    ScriptCameraTakeLivePoseSnapshot snapshot;
} ScriptCameraTakeLivePoseSourceState;

typedef struct ScriptCameraTakeLivePoseGlobalState {
    u8 unknown_0000[0x18FC];
    ScriptCameraTakeLivePoseSnapshot snapshot;
} ScriptCameraTakeLivePoseGlobalState;

extern ScriptCameraTakeLivePoseSourceState live_camera;
extern ScriptCameraTakeLivePoseGlobalState field_script_state;
extern void camera_view_request_start(s32 value);

void script_camera_take_live_pose(void) {
    f32 first = live_camera.snapshot.first;
    f32 second = live_camera.snapshot.second;
    f32 third = live_camera.snapshot.third;
    s32 fourth = live_camera.snapshot.fourth;
    s32 fifth = live_camera.snapshot.fifth;
    s32 sixth = live_camera.snapshot.sixth;

    field_script_state.snapshot.first = first;
    field_script_state.snapshot.second = second;
    field_script_state.snapshot.third = third;
    field_script_state.snapshot.fourth = fourth;
    field_script_state.snapshot.fifth = fifth;
    field_script_state.snapshot.sixth = sixth;
    camera_view_request_start(0);
}
