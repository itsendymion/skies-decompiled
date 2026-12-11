typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct FieldCameraTaskDefaults {
    u8 pad00[0x10];
    f32 x;
    f32 y;
    f32 z;
    u32 a;
    u32 b;
    u32 c;
} FieldCameraTaskDefaults;

typedef struct FieldCameraTaskCameraRequest {
    s8 mode_00;
    u8 flag_01;
    s16 value_02;
    u8 pad_04[0x6C];
} FieldCameraTaskCameraRequest;

typedef struct FieldCameraTaskState {
    s16 kind;
    s16 flags;
    u8 pad04[0x4];
    s16 field_08;
    u8 pad0A[0x72];
    Vec3f vec_7C;
    u32 field_88;
    u32 field_8C;
    u32 field_90;
    u8 pad94[0x74];
    void *resource_108;
    u8 pad10C[0x1C];
    void *marker_128;
    s16 field_12C;
} FieldCameraTaskState;

typedef struct FieldCameraTaskObject {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    FieldCameraTaskState *state_24;
} FieldCameraTaskObject;

extern FieldCameraTaskDefaults live_camera;
extern FieldCameraTaskCameraRequest camera_request;
extern void (*field_camera_kind_updates[])(FieldCameraTaskState *);
extern s16 camera_task_stopped;
extern s16 field_camera_init_state;
extern u8 *player_actor;

extern void camera_state_init(FieldCameraTaskObject *object, FieldCameraTaskState *state);
extern void camera_apply_view_request(FieldCameraTaskState *state, FieldCameraTaskCameraRequest *request);
extern void camera_state_update(FieldCameraTaskState *state);
extern s32 camera_submit_request(Vec3f *position, void *context, const void *input);
extern void collision_sorted_node_remove(void *resource);
extern void arena_free_list0_clone(void *resource);

void field_camera_task(FieldCameraTaskObject *object) {
    FieldCameraTaskState *state = object->state_24;
    s16 mode;

    if (camera_task_stopped != 0) {
        object->state_19 = 0xFF;
    } else {
        if (object->state_19 == 0xFE || object->state_19 == 0) {
            if ((camera_request.mode_00 < 0 && field_camera_init_state != 1) || player_actor == 0) {
                return;
            }
            camera_state_init(object, state);
            state->field_12C = 0;
        }
        if (camera_request.mode_00 >= 0) {
            camera_apply_view_request(state, &camera_request);
            camera_request.mode_00 = -1;
            camera_request.value_02 = 0;
            camera_request.flag_01 = 0;
        }
    }

    switch (object->state_19) {
    case 1:
        if (state->kind != 0) {
            state->field_08 = 0;
            object->state_19 = 2;
        } else {
            state->vec_7C.x = live_camera.x;
            state->vec_7C.y = live_camera.y;
            state->vec_7C.z = live_camera.z;
            state->field_88 = live_camera.a & 0xFFFF;
            state->field_8C = live_camera.b & 0xFFFF;
            state->field_90 = live_camera.c & 0xFFFF;
            state->field_12C = 7;
            camera_submit_request(&state->vec_7C, &state->field_88, &state->field_12C);
            break;
        }
        /* fallthrough */
    case 2:
        mode = state->kind;
        if (mode != 0 && mode < 0xF) {
            field_camera_kind_updates[mode](state);
            camera_state_update(state);
            state->field_12C = 3;
        } else {
            state->vec_7C.x = live_camera.x;
            state->vec_7C.y = live_camera.y;
            state->vec_7C.z = live_camera.z;
            state->field_88 = live_camera.a & 0xFFFF;
            state->field_8C = live_camera.b & 0xFFFF;
            state->field_90 = live_camera.c & 0xFFFF;
            camera_submit_request(&state->vec_7C, &state->field_88, &state->field_12C);
            object->state_19 = 1;
        }
        break;
    default:
        if (state->resource_108 != 0) {
            collision_sorted_node_remove(state->resource_108);
            state->resource_108 = 0;
        }
        if (state->marker_128 != 0) {
            arena_free_list0_clone(state->marker_128);
            state->marker_128 = 0;
        }
        field_camera_init_state = 0;
        camera_request.mode_00 = -1;
        camera_request.value_02 = 0;
        camera_request.flag_01 = 0;
        camera_task_stopped = 1;
        object->state_24 = 0;
        object->flags_18 |= 0x40;
        break;
    }
}
