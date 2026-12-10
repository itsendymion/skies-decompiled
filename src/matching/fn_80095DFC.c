typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct MotionDefaults {
    u8 pad_00[0x10];
    f32 x;
    f32 y;
    f32 z;
    u32 a;
    u32 b;
    u32 c;
} MotionDefaults;

typedef struct MotionCollision {
    u8 pad_00[0x14];
    s16 flags_14;
} MotionCollision;

typedef struct MotionInput {
    u8 pad_00[2];
    s16 flags_02;
    u8 pad_04[0x56];
    u16 angle_5a;
    f32 limit_5c;
} MotionInput;

typedef struct MotionState {
    u8 pad_00[2];
    s16 flags_02;
    s16 mode_04;
    s16 subtype_06;
    s16 state_08;
    u8 pad_0A[2];
    Vec3 base_0C;
    Vec3 position_18;
    Vec3 offset_24;
    Vec3 velocity_30;
    u8 pad_3C[4];
    s32 rotation_40[3];
    Vec3 current_4C;
    Vec3 offset_58;
    Vec3 output_64;
    s32 rotation_70[3];
    u8 pad_7C[0x30];
    Vec3 position_ac;
    f32 field_b8;
    f32 field_bc;
    u8 pad_c4[0x0C];
    f32 distance_cc;
    f32 limit_d0;
    f32 distance_d4;
    u8 pad_d8[4];
    f32 scalar_dc;
    u32 step_e0;
    s16 timer_e4;
    u8 pad_e6[0x0A];
    Vec3 final_f0;
    f32 field_fc;
    s32 input_100;
    s32 output_104;
    MotionCollision *collision_108;
    s32 resource_10c;
} MotionState;


extern void *player_actor;
extern MotionDefaults live_camera;
extern void camera_actor_pose(void *state, Vec3 *position, s32 *rotation);
extern void rotation_length_vector(Vec3 *output, const s32 rotation[3], f32 scale);
extern void angle_pitch_and_yaw_of_vector(s32 rotation[3], const Vec3 *direction);
extern f32 math_signed_sqrt(double value);

#pragma fp_contract on
void camera_follow_setup(MotionState *state, MotionInput *input)
{
    Vec3 direction;
    s32 angles[3];
    Vec3 branch_delta;
    Vec3 normal_delta;
    f32 focus_y;
    f32 focus_z;
    f32 focus_x;

    if (state->collision_108 != 0) {
        s16 flags;
        flags = state->collision_108->flags_14;
        state->collision_108->flags_14 = flags & ~0x8000;
    }

    if (player_actor != 0) {
        camera_actor_pose(player_actor, &state->position_ac, 0);
    }

    state->field_b8 = 4.0f;
    state->field_bc = 10.0f;
    state->resource_10c = 0;
    state->flags_02 &= (s16)~0x20;

    if ((state->flags_02 & 4) != 0) {
        focus_y = state->position_ac.y + state->velocity_30.y;
        focus_x = state->position_ac.x;
        focus_z = state->position_ac.z;
        goto finish;
    }

    if ((input->flags_02 & 4) == 0) {
        state->velocity_30.z = 0.0f;
        state->velocity_30.x = 0.0f;
        state->velocity_30.y = 14.0f;
    }

    state->rotation_70[2] = 0;
    state->field_fc = 0.0f;
    state->output_104 = state->input_100 = (input->flags_02 & 0x400)
        ? input->angle_5a : 0xF800;
    state->rotation_70[0] = state->input_100;

    state->limit_d0 = (input->flags_02 & 0x800)
        ? input->limit_5c : 50.0f;

    state->current_4C.x = live_camera.x;
    state->current_4C.y = live_camera.y;
    state->current_4C.z = live_camera.z;
    state->rotation_40[0] = live_camera.a & 0xffff;
    state->rotation_40[1] = live_camera.b & 0xffff;
    state->rotation_40[2] = live_camera.c & 0xffff;

    focus_y = state->position_ac.y + state->velocity_30.y;
    focus_x = state->position_ac.x;
    focus_z = state->position_ac.z;

    if ((input->flags_02 & 0x10) != 0) {
        state->output_64.x = focus_x + state->offset_58.x;
        state->output_64.y = state->position_ac.y + state->offset_58.y;
        state->output_64.z = state->position_ac.z + state->offset_58.z;
        input->flags_02 &= (s16)~0x10;
        input->flags_02 |= 8;
    }

    if ((input->flags_02 & 8) != 0) {
        branch_delta.x = focus_x - state->output_64.x;
        branch_delta.y = focus_y - state->output_64.y;
        branch_delta.z = focus_z - state->output_64.z;
        angle_pitch_and_yaw_of_vector(angles, &branch_delta);
        {
            f32 dy;
            f32 dz;
            f32 dx;
            dx = focus_x - state->output_64.x;
            dy = focus_y - state->output_64.y;
            dz = focus_z - state->output_64.z;
            state->distance_d4 = math_signed_sqrt(dx * dx + dy * dy + dz * dz);
        }
        if (state->limit_d0 < state->distance_d4) {
            state->distance_d4 = state->limit_d0;
            rotation_length_vector(&direction, angles,
                        -state->limit_d0);
            state->output_64.x = focus_x + direction.x;
            state->output_64.y = focus_y + direction.y;
            state->output_64.z = focus_z + direction.z;
        }
        state->rotation_70[0] = angles[0];
        state->rotation_70[1] = angles[1];
    } else if ((input->flags_02 & 0x20) != 0) {
        rotation_length_vector(&direction, state->rotation_70,
                    -state->limit_d0);
        state->output_64.x = focus_x + direction.x;
        state->output_64.y = focus_y + direction.y;
        state->output_64.z = focus_z + direction.z;
        state->distance_d4 = state->limit_d0;
    } else {
        normal_delta.x = focus_x - state->current_4C.x;
        normal_delta.y = focus_y - state->current_4C.y;
        normal_delta.z = focus_z - state->current_4C.z;
        angle_pitch_and_yaw_of_vector(state->rotation_70, &normal_delta);
        {
            f32 dy;
            f32 dz;
            f32 dx;
            dx = focus_x - state->current_4C.x;
            dy = focus_y - state->current_4C.y;
            dz = focus_z - state->current_4C.z;
            state->distance_d4 = math_signed_sqrt(dx * dx + dy * dy + dz * dz);
        }
        if (state->limit_d0 < state->distance_d4) {
            state->distance_d4 = state->limit_d0;
        }
        rotation_length_vector(&direction, state->rotation_70,
                    -state->distance_d4);
        state->output_64.x = focus_x + direction.x;
        state->output_64.y = focus_y + direction.y;
        state->output_64.z = focus_z + direction.z;
    }

finish:
    state->final_f0.x = focus_x;
    state->final_f0.y = focus_y;
    state->final_f0.z = focus_z;
    state->distance_cc = state->distance_d4;
    state->current_4C.x = state->output_64.x;
    state->current_4C.y = state->output_64.y;
    state->current_4C.z = state->output_64.z;
    state->rotation_40[0] = state->rotation_70[0];
    state->rotation_40[1] = state->rotation_70[1];
    state->rotation_40[2] = state->rotation_70[2];
    state->mode_04 = (state->flags_02 & 1) ? 6 : 4;
    state->subtype_06 = 6;
    state->scalar_dc = 0.5f;
    state->step_e0 = 0x100;
    state->timer_e4 = 0x78;
}
#pragma fp_contract reset
