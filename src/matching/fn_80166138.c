typedef signed int s32;
typedef signed short s16;
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef float f32;

typedef struct ActorPathMoveGoalAndMotionInner ActorPathMoveGoalAndMotionInner;
typedef struct ActorPathMoveGoalAndMotionOwner ActorPathMoveGoalAndMotionOwner;
typedef struct ActorPathMoveGoalAndMotionCandidate ActorPathMoveGoalAndMotionCandidate;
typedef struct ActorPathMoveGoalAndMotionEntry ActorPathMoveGoalAndMotionEntry;
typedef struct ActorPathMoveGoalAndMotionSelf ActorPathMoveGoalAndMotionSelf;

struct ActorPathMoveGoalAndMotionInner {
    u8 pad_000[0x170];
    u16 route_170;
    u16 route_172;
    u8 pad_174[0x24];
    s32 mode_198;
};

struct ActorPathMoveGoalAndMotionOwner {
    u8 pad_00[0x8];
    ActorPathMoveGoalAndMotionInner *inner_08;
    u8 pad_0C[0xE];
    s16 index_1A;
};

struct ActorPathMoveGoalAndMotionEntry {
    u8 pad_00[0x2C];
    u32 mode_2C;
};

struct ActorPathMoveGoalAndMotionCandidate {
    u8 pad_00[0x1C];
    u32 count_1C;
    ActorPathMoveGoalAndMotionEntry *entries_20;
};

struct ActorPathMoveGoalAndMotionSelf {
    u8 pad_000[0x1D8];
    ActorPathMoveGoalAndMotionOwner *owner_1D8;
};

extern s32 script_cmd_move_velocity_goal(ActorPathMoveGoalAndMotionSelf *self, ActorPathMoveGoalAndMotionCandidate *candidate);
extern void actor_switch_motion(s32 index, ActorPathMoveGoalAndMotionInner *inner, f32 value);
extern const f32 lbl_8034AAF0;

static inline s32 fn_80166138HasCandidate(ActorPathMoveGoalAndMotionOwner *owner,
                                           ActorPathMoveGoalAndMotionCandidate *candidate) {
    if (owner != 0 && candidate != 0 && candidate->entries_20 != 0 &&
        candidate->count_1C != 0 && candidate->count_1C > owner->index_1A) {
        return 1;
    }
    return 0;
}

s32 actor_path_move_goal_and_motion(ActorPathMoveGoalAndMotionSelf *self, ActorPathMoveGoalAndMotionCandidate *candidate) {
    ActorPathMoveGoalAndMotionOwner *owner = self->owner_1D8;
    ActorPathMoveGoalAndMotionInner *inner = owner->inner_08;
    s32 result = script_cmd_move_velocity_goal(self, candidate);

    if (fn_80166138HasCandidate(self->owner_1D8, candidate)) {
        ActorPathMoveGoalAndMotionEntry *entry = candidate->entries_20 + owner->index_1A;
        if (inner->route_170 != inner->route_172 && entry->mode_2C != 1 &&
            inner->mode_198 != 0) {
            actor_switch_motion(inner->route_172, inner, lbl_8034AAF0);
        }
    }

    return result;
}
