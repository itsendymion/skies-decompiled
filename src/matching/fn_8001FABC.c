typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct BattleActorTurnTowardTargetEntry {
    s16 kind_00;
    u8 pad_02[6];
    u32 flags_08;
    u8 pad_0C[0xC];
} BattleActorTurnTowardTargetEntry;

typedef struct BattleActorTurnTowardTargetState {
    u8 pad_00[6];
    s16 mode_06;
    u8 pad_08[0xD4];
    BattleActorTurnTowardTargetEntry *entries_DC;
    u8 pad_E0[4];
    s16 index_E4;
    u8 pad_E6[6];
    u32 flags_EC;
    u32 flags_F0;
    u8 pad_F4[0x10];
    Vec3f step_104;
    Vec3f target_110;
    f32 from_11C;
    f32 to_120;
    f32 rate_124;
    f32 limit_128;
    f32 speed_12C;
    f32 fast_130;
} BattleActorTurnTowardTargetState;

typedef struct BattleActorTurnTowardTargetOwner {
    u8 pad_00[0x1C];
    f32 x_1C;
    u8 pad_20[4];
    f32 z_24;
    u8 pad_28[4];
    s32 heading_2C;
    u8 pad_30[0x1C];
    BattleActorTurnTowardTargetState *state_4C;
} BattleActorTurnTowardTargetOwner;

typedef struct BattleActorTurnTowardTargetTask {
    u8 pad_00[0x24];
    BattleActorTurnTowardTargetOwner *owner_24;
} BattleActorTurnTowardTargetTask;

extern const f32 lbl_803482D0;
extern const f32 lbl_80348314;

extern s32 battle_actor_find_target_position(BattleActorTurnTowardTargetTask *task, Vec3f *out);
extern void battle_vector_copy(const void *source, void *destination);
extern s8 battle_actor_classify_state_record(BattleActorTurnTowardTargetState *state);
extern s32 battle_heading_to_point(f32 *object, f32 x, f32 z);
extern s32 heading_between_xz_points(f32 x0, f32 z0, f32 x1, f32 z1);
extern void battle_vector_from_angle(f32 *out, f32 scale, s32 angle);
extern f32 u16_scale_to_float_wrapped(s32 angle);
extern s32 battle_headings_to_common_range(f32 *lhs, f32 *rhs);

s32 battle_actor_turn_toward_target(BattleActorTurnTowardTargetTask *task)
{
    BattleActorTurnTowardTargetState *state;
    BattleActorTurnTowardTargetOwner *owner;
    s32 heading;
    s16 kind;
    s32 initial;
    Vec3f target;
    f32 delta;

    owner = task->owner_24;
    state = owner->state_4C;

    if (battle_actor_find_target_position(task, &target) == 0) {
        return 0;
    }
    battle_vector_copy(&target, &state->target_110);

    if ((state->entries_DC[state->index_E4].flags_08 & 0x10000000) != 0 ||
        (state->flags_EC & 0x00800000) != 0 || battle_actor_classify_state_record(state) != 0) {
        return 0;
    }
    if (target.x == owner->x_1C && target.z == owner->z_24) {
        return 0;
    }

    kind = state->entries_DC[state->index_E4].kind_00;
    heading = battle_heading_to_point((f32 *)owner, target.x, target.z);
    initial = heading;
    switch (kind) {
    case 0x13:
        heading = heading_between_xz_points(target.x, target.z, owner->x_1C, owner->z_24);
        break;
    }

    if ((state->entries_DC[state->index_E4].flags_08 & 0x01000000) != 0 ||
        (state->flags_F0 & 0x20000000) != 0) {
        switch (state->mode_06) {
        case 0x13:
            battle_vector_from_angle(&state->step_104.x, state->fast_130, initial);
            break;
        default:
            battle_vector_from_angle(&state->step_104.x, state->speed_12C, initial);
            break;
        }
    }

    if ((state->entries_DC[state->index_E4].flags_08 & 0x00010000) != 0) {
        heading = battle_heading_to_point((f32 *)owner, lbl_803482D0, lbl_803482D0);
    }

    switch (kind) {
    case 0xB:
    case 0xC:
    case 0xD:
    case 0x20:
        if ((state->flags_F0 & 0x40000000) != 0) {
            state->flags_F0 |= 0x200;
            return 0;
        }
        break;
    }

    delta = u16_scale_to_float_wrapped(heading - owner->heading_2C);
    if (delta < lbl_803482D0) {
        delta = lbl_80348314 * delta;
    }
    if (delta < state->limit_128) {
        owner->heading_2C = heading;
        state->flags_F0 |= 0x200;
        return 0;
    }

    switch (kind) {
    case 0x9:
    case 0xA:
    case 0xB:
    case 0xC:
    case 0xD:
    case 0x20:
        state->from_11C = u16_scale_to_float_wrapped(owner->heading_2C);
        state->to_120 = u16_scale_to_float_wrapped(heading);
        state->rate_124 = lbl_803482D0;
        owner->heading_2C = heading;
        state->flags_F0 |= 0x200;
        return 0;
    }

    state->from_11C = u16_scale_to_float_wrapped(owner->heading_2C);
    state->to_120 = u16_scale_to_float_wrapped(heading);
    battle_headings_to_common_range(&state->from_11C, &state->to_120);
    if (state->to_120 - state->from_11C < lbl_803482D0) {
        state->rate_124 = lbl_80348314 * state->limit_128;
    } else {
        state->rate_124 = state->limit_128;
    }
    return 1;
}
