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

typedef struct CameraApplyViewRequestDefaults {
    u8 pad00[0x10];
    f32 x;
    f32 y;
    f32 z;
    u32 a;
    u32 b;
    u32 c;
} CameraApplyViewRequestDefaults;

typedef struct CameraApplyViewRequestInput {
    u8 kind;
    u8 flags;
    s16 options;
    Vec3f vec_04;
    Vec3f vec_10;
    Vec3f vec_1C;
    Vec3f vec_28;
    u32 field_34;
    u32 field_38;
    u32 field_3C;
    s32 rotation[3];
} CameraApplyViewRequestInput;

typedef struct CameraApplyViewRequestState {
    s16 kind;
    s16 flags;
    u8 pad04[0x4];
    s16 field_08;
    u8 pad0A[0x2];
    Vec3f vec_0C;
    u8 pad18[0x18];
    Vec3f vec_30;
    u32 field_3C;
    u32 field_40;
    u32 field_44;
    u32 field_48;
    Vec3f vec_4C;
    Vec3f vec_58;
    Vec3f vec_64;
    u32 field_70;
    u32 field_74;
    u32 field_78;
    Vec3f vec_7C;
    u32 field_88;
    u32 field_8C;
    u32 field_90;
    f32 field_94;
    f32 field_98;
    f32 field_9C;
    f32 field_A0;
    f32 field_A4;
    f32 field_A8;
    u8 padB0[0x80];
    s16 field_12C;
} CameraApplyViewRequestState;

extern CameraApplyViewRequestDefaults live_camera;
extern u8 party_route[];
extern u8 *player_actor;
extern const f32 lbl_80348B58;
extern const f32 lbl_80348B6C;
extern const f32 lbl_80348B80;
extern void camera_basis_rebuild(CameraApplyViewRequestState *state);
extern void camera_basis_to_rotation(CameraApplyViewRequestState *state);
extern void camera_actor_pose(void *state, Vec3f *position, Vec3f *rotation);
extern void rotation_turn_fixed_pair(f32 *a, f32 *b, const s32 *rotation);
extern void (*camera_kind_setup_handlers[])(CameraApplyViewRequestState *, CameraApplyViewRequestInput *);

/* Applies a pending view request (camera_request) to the camera state:
   resets from the live_camera defaults, copies the optional fields selected
   by the option bits, and runs the kind's setup handler. */
void camera_apply_view_request(CameraApplyViewRequestState *state, CameraApplyViewRequestInput *input) {
    Vec3f rotation;
    s16 zero = 0;

    state->field_08 = zero;
    state->vec_4C.x = live_camera.x;
    state->vec_4C.y = live_camera.y;
    state->vec_4C.z = live_camera.z;
    state->field_40 = live_camera.a & 0xFFFF;
    state->field_44 = live_camera.b & 0xFFFF;
    state->field_48 = live_camera.c & 0xFFFF;
    state->vec_7C.x = live_camera.x;
    state->vec_7C.y = live_camera.y;
    state->vec_7C.z = live_camera.z;
    state->field_88 = live_camera.a & 0xFFFF;
    state->field_8C = live_camera.b & 0xFFFF;
    state->field_90 = live_camera.c & 0xFFFF;

    /* Kinds 15 and above fall back to kind 0. */
    if ((s8)input->kind >= 0xF) {
        state->kind = zero;
        camera_basis_rebuild(state);
        state->flags |= input->flags & 1;
    } else {
        camera_basis_to_rotation(state);
        state->kind = (s8)input->kind;
        state->vec_64.x = live_camera.x;
        state->vec_64.y = live_camera.y;
        state->vec_64.z = live_camera.z;
        state->field_70 = live_camera.a & 0xFFFF;
        state->field_74 = live_camera.b & 0xFFFF;
        state->field_78 = live_camera.c & 0xFFFF;

        if (player_actor != 0) {
            camera_actor_pose(player_actor, &state->vec_0C, &rotation);
        }
        /* rotation is unset when the anchor is null; field_camera_task prevents that. */
        state->field_3C = *(u32 *)&rotation.y;
        state->vec_30.z = lbl_80348B58;
        state->vec_30.y = lbl_80348B58;
        state->vec_30.x = lbl_80348B58;
        state->flags &= ~3;
        state->flags |= input->flags & 3;

        if ((input->options & 2) != 0) {
            state->vec_0C.x = input->vec_04.x;
            state->vec_0C.y = input->vec_04.y;
            state->vec_0C.z = input->vec_04.z;
        }
        if ((input->options & 4) != 0) {
            state->vec_30.x = input->vec_10.x;
            state->vec_30.y = input->vec_10.y;
            state->vec_30.z = input->vec_10.z;
        }
        if ((input->options & 8) != 0) {
            state->vec_64.x = input->vec_1C.x;
            state->vec_64.y = input->vec_1C.y;
            state->vec_64.z = input->vec_1C.z;
        }
        if ((input->options & 0x10) != 0) {
            state->vec_58.x = input->vec_28.x;
            state->vec_58.y = input->vec_28.y;
            state->vec_58.z = input->vec_28.z;
        } else {
            state->vec_58.x = state->vec_4C.x - state->vec_0C.x;
            state->vec_58.y = state->vec_4C.y - state->vec_0C.y;
            state->vec_58.z = state->vec_4C.z - state->vec_0C.z;
        }
        if ((input->options & 0x20) != 0) {
            state->field_70 = input->field_34;
            state->field_74 = input->field_38;
            state->field_78 = input->field_3C;
        }
        if ((input->options & 0x4000) != 0) {
            rotation_turn_fixed_pair(&state->field_94, &state->field_A0, input->rotation);
        } else {
            f32 fallback_one;
            f32 fallback_zero;

            /* Scene id 0x1C, variant 'a': flipped up vector. */
            if (*(s32 *)party_route == 0x1C &&
                (s8)party_route[8] == 0x61) {
                state->field_A4 = lbl_80348B6C;
            } else {
                state->field_A4 = lbl_80348B80;
            }
            fallback_one = lbl_80348B80;
            fallback_zero = lbl_80348B58;
            state->field_A8 = fallback_zero;
            state->field_A0 = fallback_zero;
            state->field_98 = fallback_zero;
            state->field_94 = fallback_zero;
            state->field_9C = fallback_one;
        }
    }

    state->field_12C = zero;
    /* Per-kind setup handler. */
    camera_kind_setup_handlers[state->kind](state, input);
}
