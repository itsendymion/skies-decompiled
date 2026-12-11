typedef signed int s32;
typedef signed short s16;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct ActorPathFollowStepVector {
    f32 x;
    f32 y;
    f32 z;
} ActorPathFollowStepVector;

typedef struct ActorPathFollowStepEntry {
    ActorPathFollowStepVector position;
    u8 pad_0C[0x0C];
    f32 duration_18;
    u8 pad_1C[0x0C];
    u32 resource_28;
    u8 pad_2C[4];
} ActorPathFollowStepEntry;

typedef struct ActorPathFollowStepCandidate {
    u8 pad_00[0x1C];
    s32 index_1C;
    ActorPathFollowStepEntry *entries_20;
} ActorPathFollowStepCandidate;

typedef struct ActorPathFollowStepState {
    u8 pad_00[0x38];
    ActorPathFollowStepVector position_38;
    u32 value_44;
    u32 value_48;
    u32 value_4C;
    u8 pad_50[0xB4];
    ActorPathFollowStepVector target_104;
    u32 output_110;
    u32 output_114;
    u32 output_118;
    u8 pad_11C[0x4C];
    s16 mode_168;
    u8 pad_16A[0x26];
    f32 value_190;
    u8 pad_194[0xB8];
    ActorPathFollowStepVector saved_24C;
} ActorPathFollowStepState;

typedef struct ActorPathFollowStepOwner {
    u8 pad_00[8];
    ActorPathFollowStepState *state_08;
    u8 pad_0C[0x0E];
    s16 index_1A;
    u8 pad_1C[0x74];
    void *field_90;
    u8 pad_94[0xE4];
    u32 state_178;
    u8 pad_17C[0x5C];
} ActorPathFollowStepOwner;

typedef struct ActorPathFollowStepSelf {
    u8 pad_00[0x1D8];
    ActorPathFollowStepOwner *owner_1D8;
} ActorPathFollowStepSelf;

extern const f32 lbl_8034AA80;
extern const f32 lbl_8034AA9C;
extern const f32 lbl_8034AADC;

extern void actor_start_path_move(ActorPathFollowStepSelf *self,
                        ActorPathFollowStepCandidate *candidate);
extern s32 actor_path_move_goal_and_motion(ActorPathFollowStepSelf *self,
                       ActorPathFollowStepCandidate *candidate);
extern s32 script_cmd_turn_to_goal(ActorPathFollowStepSelf *self,
                       ActorPathFollowStepCandidate *candidate);
extern void actor_path_aim_at_entry(ActorPathFollowStepSelf *self,
                        ActorPathFollowStepCandidate *candidate);
extern void actor_snap_to_named_floor(ActorPathFollowStepState *state, u32 value);
extern void actor_switch_animation(void *field, ActorPathFollowStepState *state,
                        f32 current, f32 delta);
extern void actor_copy_motion_state(ActorPathFollowStepSelf *self,
                        ActorPathFollowStepState *state);

s32 actor_path_follow_step(ActorPathFollowStepSelf *self_arg,
                ActorPathFollowStepCandidate *candidate_arg) {
    ActorPathFollowStepCandidate *candidate = candidate_arg;
    ActorPathFollowStepSelf *self = self_arg;
    ActorPathFollowStepOwner *owner = self->owner_1D8;
    ActorPathFollowStepState *state = owner->state_08;
    s32 status;
    s32 active;
    s32 result;

    if (owner == 0) {
        active = 0;
    } else {
        status = owner->state_178;
        active = status == 1 || status == 3;
        active = (u32)(-active | active) >> 31;
    }
    if (active != 0) {
        return 0;
    }

    switch (state->mode_168) {
    case 0:
        owner->index_1A = 0;
    case 1:
        actor_start_path_move(self, candidate);
        state->mode_168 = 2;
    case 2:
        if (script_cmd_turn_to_goal(self, candidate) != 0) {
            state->mode_168 = 3;
        } else {
            goto fallback;
        }
        break;
    case 3:
        actor_path_aim_at_entry(self, candidate);
        state->saved_24C.x = state->target_104.x;
        state->saved_24C.y = state->target_104.y;
        state->saved_24C.z = state->target_104.z;
        state->mode_168 = 4;
    case 4:
        state->output_110 = state->value_44;
        state->output_114 = state->value_48;
        state->output_118 = state->value_4C;
        state->target_104.x = state->saved_24C.x;
        state->target_104.y = state->saved_24C.y;
        state->target_104.z = state->saved_24C.z;
        result = actor_path_move_goal_and_motion(self, candidate);
        switch (result) {
        case 2:
            goto finish;
        case 0:
            goto fallback;
        case 1:
            owner->index_1A++;
            state->mode_168 = 1;
            goto fallback;
        case 3:
            break;
        default:
            goto finish;
        }

        state->position_38.x =
            candidate->entries_20[candidate->index_1C - 1].position.x;
        if (candidate->entries_20[candidate->index_1C - 1].position.y !=
            lbl_8034AA9C) {
            state->position_38.y =
                candidate->entries_20[candidate->index_1C - 1].position.y;
        }
        state->position_38.z =
            candidate->entries_20[candidate->index_1C - 1].position.z;

        if (candidate->entries_20[candidate->index_1C - 1].resource_28 !=
                0x7FFFFFFF &&
            candidate->entries_20[candidate->index_1C - 1].resource_28 !=
                0xFFFFFFFFU) {
            actor_snap_to_named_floor(
                state,
                candidate->entries_20[candidate->index_1C - 1].resource_28);
        }

        if (owner->field_90 == 0) {
            state->value_190 = lbl_8034AA80;
        } else {
            actor_switch_animation(owner->field_90, state,
                        state->value_190, lbl_8034AADC);
        }

finish:
        state->target_104.x = state->position_38.x;
        state->target_104.y = state->position_38.y;
        state->target_104.z = state->position_38.z;
        actor_copy_motion_state(self, state);
        return 0;
    default:
        goto fallback;
    }

fallback:
    state->target_104.x = state->position_38.x;
    state->target_104.y = state->position_38.y;
    state->target_104.z = state->position_38.z;
    actor_copy_motion_state(self, state);
    return 1;
}
