typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;
#define NULL ((void *)0)

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct Record {
    s32 count_00;
    u32 identity_04;
    char pad_08[0x10 - 0x08];
    s32 initial_count_10;
} Record;

typedef struct Context {
    char pad_00[0x04];
    u32 identity_04;
    char pad_08[0x10 - 0x08];
    Record *record_10;
} Context;

typedef struct Attached {
    char pad_00[0x06];
    u16 flags_06;
    char pad_08[0x0C - 0x08];
    Record *record_0C;
    f32 value_10;
    char pad_14[0x2A - 0x14];
    u16 identity_2A;
    char pad_2C[0x30 - 0x2C];
    Vec3f position_30;
} Attached;

typedef struct MotionState {
    char pad_000[0x38];
    Vec3f position_038;
    char pad_044[0x5C - 0x44];
    char orientation_05C[0xE4 - 0x5C];
    void *handle_0E4;
    char pad_0E8[0x158 - 0xE8];
    Vec3f reference_158;
    char pad_164[0x188 - 0x164];
    s32 flags_188;
    char pad_18C[0x190 - 0x18C];
    f32 frame_190;
    char pad_194[0x1B4 - 0x194];
    Attached *attached_1B4;
    char pad_1B8[0x1C8 - 0x1B8];
    Context *context_1C8;
    char pad_1CC[0x1EC - 0x1CC];
    s8 next_1EC;
    s8 branch_1ED;
    s8 branch_1EE;
    char pad_1EF[0x24C - 0x1EF];
    f32 speed_24C;
    char pad_250[0x25C - 0x250];
    void *update_position_25C;
} MotionState;

typedef struct MotionTask {
    char pad_00[0x19];
    u8 state_19;
    char pad_1A[0x20 - 0x1A];
    f32 initial_count_20;
    MotionState *motion_24;
} MotionTask;

typedef struct WorldState {
    char pad_000[0x38];
    Vec3f position_038;
    char pad_044[0x1B8 - 0x44];
    Attached *current_1B8;
} WorldState;

extern WorldState *player_actor;
extern f32 lbl_80349500;
extern f32 lbl_80349504;
extern double lbl_80349508;
extern double lbl_80349518;
extern f32 lbl_80349520;

void route_task_release_models(MotionTask *task);
void object_textures_register(MotionState *state);
s32 fade_layer_object_shown(MotionState *state);
void route_object_draw_with_textures(MotionState *state);
void path_object_apply_frame(Attached *attached);
void pool_resource_moved(Attached *attached);
void resource_carry_point_two(Vec3f *destination, Vec3f *source, void *transform);
f32 vector_dot_product(Vec3f *delta, void *orientation);
void door_actor_motion_start(MotionState *state);
void door_motion_start(MotionState *state);
s8 route_object_mode_setup(MotionState *state);
u8 door_actor_attach(MotionState *state);
void door_actor_task(MotionTask *task);

static inline void update_attached_position(MotionState *state) {
    Attached *attached = state->attached_1B4;
    void *transform;

    if (attached != NULL) {
        pool_resource_moved(attached);
        transform = state->update_position_25C;
        if (transform != NULL) {
            resource_carry_point_two(&state->position_038, &state->position_038, transform);
            if ((state->position_038.x != attached->position_30.x) ||
                (state->position_038.y != attached->position_30.y) ||
                (state->position_038.z != attached->position_30.z)) {
                attached->flags_06 |= 1;
            }
        }
    }
}

void door_actor_task(MotionTask *task) {
    Vec3f delta;
    f32 world_z;
    f32 world_y;
    f32 saved_frame_state1;
    f32 saved_frame_state2;
    f32 saved_frame_state3;
    f32 saved_frame_state4;
    f32 saved_frame_state5;
    f32 saved_frame_state6;
    f32 saved_frame_state7;
    f32 saved_frame_state8;
    s32 initial_count;
    s32 transition_ready;
    s32 use_alternate_state;
    s8 next_state_2;
    s8 next_state_3;
    s8 next_state_4;
    u8 current_state;
    u8 next_state_4_branch;
    u8 next_state_5;
    u8 next_state_6;
    u8 next_state_7;
    u8 next_state_8;
    MotionState *state;
    Record *record;
    Attached *current_target;
    Attached *current_attachment;

    current_state = task->state_19;
    state = task->motion_24;
    switch ((s32) current_state) {
    case 0x0:
        object_textures_register(state);
        task->state_19 = door_actor_attach(state);
        record = state->context_1C8->record_10;
        if ((s32) record->count_00 > 3) {
            initial_count = record->initial_count_10;
        } else {
            initial_count = 0;
        }
        if (initial_count > 0) {
            task->initial_count_20 = lbl_80349520 + (f32) initial_count;
        }
        break;
    case 0x1:
        update_attached_position(state);
        route_object_mode_setup(state);
        if (((void *) state->handle_0E4 != NULL) && (fade_layer_object_shown(state) != 0)) {
            saved_frame_state1 = state->frame_190;
            if (state->flags_188 & 1) {
                state->frame_190 = lbl_80349504;
            }
            route_object_draw_with_textures(state);
            state->frame_190 = saved_frame_state1;
            return;
        }
        break;
    case 0x2: {
        update_attached_position(state);
        next_state_2 = route_object_mode_setup(state);
        if (next_state_2 > 0) {
            task->state_19 = (u8) next_state_2;
        }
        if (((void *) state->handle_0E4 != NULL) && (fade_layer_object_shown(state) != 0)) {
            saved_frame_state2 = state->frame_190;
            if (state->flags_188 & 1) {
                state->frame_190 = lbl_80349504;
            }
            route_object_draw_with_textures(state);
            state->frame_190 = saved_frame_state2;
            return;
        }
        break;
    }
    case 0x3: {
        update_attached_position(state);
        next_state_3 = route_object_mode_setup(state);
        if (next_state_3 > 0) {
            task->state_19 = (u8) next_state_3;
        } else {
            use_alternate_state = 0;
            if ((WorldState *) player_actor != NULL) {
                current_attachment = player_actor->current_1B8;
                if ((current_attachment != NULL) && ((u16) state->context_1C8->identity_04 != current_attachment->identity_2A)) {
                    use_alternate_state = 1;
                }
            }
            if (use_alternate_state != 0) {
                task->state_19 = 4;
            }
        }
        if (((void *) state->handle_0E4 != NULL) && (fade_layer_object_shown(state) != 0)) {
            saved_frame_state3 = state->frame_190;
            if (state->flags_188 & 1) {
                state->frame_190 = lbl_80349504;
            }
            route_object_draw_with_textures(state);
            state->frame_190 = saved_frame_state3;
            return;
        }
        break;
    }
    case 0x4: {
        update_attached_position(state);
        next_state_4 = route_object_mode_setup(state);
        if (next_state_4 > 0) {
            task->state_19 = (u8) next_state_4;
        } else {
            if ((WorldState *) player_actor == NULL) {
                transition_ready = 0;
            } else {
                current_target = player_actor->current_1B8;
                transition_ready = 0;
                if ((current_target != NULL) && ((u16) state->context_1C8->identity_04 == current_target->identity_2A)) {
                    world_y = player_actor->position_038.y;
                    world_z = player_actor->position_038.z;
                    delta.x = player_actor->position_038.x - state->reference_158.x;
                    delta.y = world_y - state->reference_158.y;
                    delta.z = world_z - state->reference_158.z;
                    if (lbl_80349504 < vector_dot_product(&delta, state->orientation_05C)) {
                        transition_ready = 1;
                    }
                }
            }
            if (transition_ready != 0) {
                next_state_4_branch = 8;
                if ((s8) (u8) state->branch_1EE == 0) {
                    next_state_4_branch = 6;
                }
                task->state_19 = next_state_4_branch;
            }
        }
        if (((void *) state->handle_0E4 != NULL) && (fade_layer_object_shown(state) != 0)) {
            saved_frame_state4 = state->frame_190;
            if (state->flags_188 & 1) {
                state->frame_190 = lbl_80349504;
            }
            route_object_draw_with_textures(state);
            state->frame_190 = saved_frame_state4;
            return;
        }
        break;
    }
    case 0x5: {
        update_attached_position(state);
        route_object_mode_setup(state);
        door_motion_start(state);
        if (((void *) state->handle_0E4 != NULL) && (fade_layer_object_shown(state) != 0)) {
            saved_frame_state5 = state->frame_190;
            if (state->flags_188 & 1) {
                state->frame_190 = lbl_80349504;
            }
            route_object_draw_with_textures(state);
            state->frame_190 = saved_frame_state5;
        }
        next_state_5 = 6;
        if ((s8) (u8) state->branch_1ED != 0) {
            next_state_5 = 3;
        }
        task->state_19 = next_state_5;
        return;
    }
    case 0x6: {
        Attached *moving;
        s32 ended;
        f32 lower_bound;
        f32 step;
        f32 upper_bound;

        update_attached_position(state);
        route_object_mode_setup(state);
        if (!(state->flags_188 & 1)) {
            moving = state->attached_1B4;
            ended = 0;
            step = state->speed_24C;
            lower_bound = lbl_80349504;
            moving->value_10 = moving->value_10 + step;
            if (lower_bound > step) {
                if (lower_bound >= moving->value_10) {
                    moving->value_10 = lower_bound;
                    ended = 1;
                }
            } else {
                upper_bound = (f32) moving->record_0C->identity_04 - lbl_80349500;
                if (upper_bound <= moving->value_10) {
                    moving->value_10 = upper_bound;
                    ended = 1;
                }
            }
            path_object_apply_frame(moving);
            if (ended != 0) {
                next_state_6 = 2;
                if ((s8) (u8) state->next_1EC != 0) {
                    next_state_6 = 7;
                }
                task->state_19 = next_state_6;
            }
        }
        if (((void *) state->handle_0E4 != NULL) && (fade_layer_object_shown(state) != 0)) {
            saved_frame_state6 = state->frame_190;
            if (state->flags_188 & 1) {
                state->frame_190 = lbl_80349504;
            }
            route_object_draw_with_textures(state);
            state->frame_190 = saved_frame_state6;
            return;
        }
        break;
    }
    case 0x7: {
        update_attached_position(state);
        route_object_mode_setup(state);
        door_actor_motion_start(state);
        if (((void *) state->handle_0E4 != NULL) && (fade_layer_object_shown(state) != 0)) {
            saved_frame_state7 = state->frame_190;
            if (state->flags_188 & 1) {
                state->frame_190 = lbl_80349504;
            }
            route_object_draw_with_textures(state);
            state->frame_190 = saved_frame_state7;
        }
        next_state_7 = 8;
        if ((s8) (u8) state->branch_1ED != 0) {
            next_state_7 = 3;
        }
        task->state_19 = next_state_7;
        return;
    }
    case 0x8: {
        Attached *moving;
        s32 ended;
        f32 lower_bound;
        f32 step;
        f32 upper_bound;

        update_attached_position(state);
        route_object_mode_setup(state);
        if (!(state->flags_188 & 1)) {
            moving = state->attached_1B4;
            ended = 0;
            step = state->speed_24C;
            lower_bound = lbl_80349504;
            moving->value_10 = moving->value_10 + step;
            if (lower_bound > step) {
                if (lower_bound >= moving->value_10) {
                    moving->value_10 = lower_bound;
                    ended = 1;
                }
            } else {
                upper_bound = (f32) moving->record_0C->identity_04 - lbl_80349500;
                if (upper_bound <= moving->value_10) {
                    moving->value_10 = upper_bound;
                    ended = 1;
                }
            }
            path_object_apply_frame(moving);
            if (ended != 0) {
                next_state_8 = 2;
                if ((s8) (u8) state->next_1EC != 0) {
                    next_state_8 = 5;
                }
                task->state_19 = next_state_8;
            }
        }
        if (((void *) state->handle_0E4 != NULL) && (fade_layer_object_shown(state) != 0)) {
            saved_frame_state8 = state->frame_190;
            if (state->flags_188 & 1) {
                state->frame_190 = lbl_80349504;
            }
            route_object_draw_with_textures(state);
            state->frame_190 = saved_frame_state8;
            return;
        }
        break;
    }
    case 0xFE:
        break;
    default:
        route_task_release_models(task);
        break;
    }
}
