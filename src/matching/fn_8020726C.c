typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct ScriptCmdCameraPoseFromLiveContext {
    u8 pad_00[0x1C];
    u8 *cursor_1C;
} ScriptCmdCameraPoseFromLiveContext;

typedef struct ScriptCmdCameraPoseFromLiveSnapshot {
    f32 first;
    f32 second;
    f32 third;
    s32 fourth;
    s32 fifth;
    s32 sixth;
} ScriptCmdCameraPoseFromLiveSnapshot;

typedef struct ScriptCmdCameraPoseFromLiveSourceState {
    u8 unknown_00[0x10];
    ScriptCmdCameraPoseFromLiveSnapshot snapshot;
} ScriptCmdCameraPoseFromLiveSourceState;

typedef struct ScriptCmdCameraPoseFromLiveGlobalState {
    u8 unknown_0000[0x18FC];
    ScriptCmdCameraPoseFromLiveSnapshot snapshot;
} ScriptCmdCameraPoseFromLiveGlobalState;

extern ScriptCmdCameraPoseFromLiveSourceState live_camera;
extern ScriptCmdCameraPoseFromLiveGlobalState field_script_state;
extern void script_camera_path_free(void);
extern void camera_view_request_start(s32 value);

s32 script_cmd_camera_pose_from_live(u32 flags, ScriptCmdCameraPoseFromLiveContext *context) {
    u16 options = flags;

    if ((flags & 1) != 0) {
        u8 *cursor = context->cursor_1C;
        f32 first;
        f32 second;
        f32 third;
        s32 fourth;
        s32 fifth;
        s32 sixth;

        script_camera_path_free();
        context->cursor_1C = cursor + 4;
        first = live_camera.snapshot.first;
        second = live_camera.snapshot.second;
        third = live_camera.snapshot.third;
        fourth = live_camera.snapshot.fourth;
        fifth = live_camera.snapshot.fifth;
        sixth = live_camera.snapshot.sixth;
        field_script_state.snapshot.first = first;
        field_script_state.snapshot.second = second;
        field_script_state.snapshot.third = third;
        field_script_state.snapshot.fourth = fourth;
        field_script_state.snapshot.fifth = fifth;
        field_script_state.snapshot.sixth = sixth;
        camera_view_request_start(0);
    }

    if ((options & 8) != 0) {
        return 1;
    }
    return 0;
}
