typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct Vec3i {
    s32 x;
    s32 y;
    s32 z;
} Vec3i;

typedef struct State {
    u8 pad_000[0x38];
    Vec3f position_38;
    Vec3i rotation_44;
    u8 pad_050[0x98];
    void *animation_E8;
    void *current_EC;
    void *saved_F0;
    void *saved_F4;
    u8 pad_0F8[0x0C];
    Vec3f target_104;
    Vec3i output_110;
    u8 pad_11C[0x4C];
    s16 mode_168;
    u8 pad_16A[0x22];
    f32 frame_18C;
    f32 duration_190;
    u8 pad_194[4];
    u32 changed_198;
    u32 active_19C;
    f32 saved_frame_1A0;
    u8 pad_1A4[0x68];
    Vec3i saved_output_20C;
} State;

typedef struct Owner {
    u8 pad_00[8];
    State *state_08;
    u8 pad_0C[0x14];
    f32 value_20;
    u8 pad_24[0x154];
    u32 status_178;
} Owner;

typedef struct Root {
    u8 pad_000[0x1D8];
    Owner *owner_1D8;
} Root;

typedef struct Event {
    u8 pad_00[0x1C];
    Vec3f rotation_1C;
    u32 value_28;
    u32 route_2C;
    s32 resource_30;
    f32 speed_34;
} Event;

extern const f32 lbl_8034AA80;
extern const f32 lbl_8034AA88;
extern const f32 lbl_8034AA98;
extern const f32 lbl_8034AAA8;

extern void angle_step_minimum(State *state, Vec3i *output, u32 value, void *owner);
extern void actor_route_animation_if_new(s32 route, State *state, f32 speed);
extern void *route_chain_list_word(State *state, s32 resource);
extern s32 actor_step_angles_publish(State *state, f32 value);
extern void actor_copy_motion_state(Root *root, State *state);

s32 script_cmd_turn_animating(Root *root_arg, Event *event_arg)
{
    Root *root = root_arg;
    Event *event = event_arg;
    Owner *owner = root->owner_1D8;
    State *state = owner->state_08;
    s32 status;
    s32 active;
    s32 saved_x;
    s32 saved_y;
    s32 saved_z;

    if (owner == 0) {
        active = 0;
    } else {
        status = owner->status_178;
        active = status == 1 || status == 3;
        active = (u32)(-active | active) >> 31;
    }
    if (active != 0) {
        return 0;
    }

    switch (state->mode_168) {
    case 0: {
        f32 scale = lbl_8034AAA8;
        f32 speed;
        u32 route;

        state->output_110.x = (s32)(scale * event->rotation_1C.x);
        state->output_110.y = (s32)(scale * event->rotation_1C.y);
        state->output_110.z = (s32)(scale * event->rotation_1C.z);
        angle_step_minimum(state, &state->output_110, event->value_28,
                    (u8 *)owner + 0x20);
        state->saved_output_20C.x = state->output_110.x;
        state->saved_output_20C.y = state->output_110.y;
        state->saved_output_20C.z = state->output_110.z;

        speed = event->speed_34;
        if (lbl_8034AA98 == speed) {
            speed = lbl_8034AA88;
        }
        if (lbl_8034AA80 != speed) {
            speed = lbl_8034AA88 / speed;
        }

        route = event->route_2C;
        if (route == 0xFFFFFFFF) {
            state->saved_F0 = state->animation_E8;
            state->saved_frame_1A0 = state->frame_18C;
            state->animation_E8 = 0;
            state->frame_18C = lbl_8034AA80;
            state->duration_190 = lbl_8034AA80;
            state->active_19C = 1;
            state->changed_198 = 1;
        } else if (route == 0x7FFFFFFF) {
            actor_route_animation_if_new(0xFF, state, speed);
        } else {
            actor_route_animation_if_new(route, state, speed);
        }

        if (event->resource_30 == 0x7FFFFFFF) {
            state->saved_F4 = state->current_EC;
            state->current_EC = 0;
        } else {
            void *resource = route_chain_list_word(state, event->resource_30);
            if (resource != state->current_EC) {
                state->saved_F4 = state->current_EC;
                state->current_EC = resource;
            }
        }
        state->mode_168 = 2;
        /* fall through */
    }
    case 1:
    case 2:
        state->target_104.x = state->position_38.x;
        state->target_104.y = state->position_38.y;
        state->target_104.z = state->position_38.z;
        saved_x = state->rotation_44.x;
        saved_y = state->rotation_44.y;
        saved_z = state->rotation_44.z;
        state->output_110.x = state->saved_output_20C.x;
        state->output_110.y = state->saved_output_20C.y;
        state->output_110.z = state->saved_output_20C.z;
        if (actor_step_angles_publish(state, owner->value_20) != 0) {
            state->output_110.x = saved_x;
            state->output_110.y = saved_y;
            state->output_110.z = saved_z;
            actor_copy_motion_state(root, state);
            return 0;
        }
        break;
    default:
        break;
    }

    state->output_110.x = saved_x;
    state->output_110.y = saved_y;
    state->output_110.z = saved_z;
    actor_copy_motion_state(root, state);
    return 1;
}
