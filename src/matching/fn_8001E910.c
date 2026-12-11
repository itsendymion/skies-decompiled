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

typedef struct BattleActorMoveFinishedEntry {
    u8 pad_00[8];
    u32 flags_08;
    u8 pad_0C[0xC];
} BattleActorMoveFinishedEntry;

typedef struct BattleActorMoveFinishedState {
    u8 pad_00[6];
    s16 mode_06;
    u8 pad_08[0x48];
    u32 flags_50;
    u8 pad_54[0x1C];
    s32 field_70;
    u8 pad_74[0x68];
    BattleActorMoveFinishedEntry *entries_DC;
    u8 pad_E0[4];
    s16 index_E4;
    u8 pad_E6[0xA];
    u32 flags_F0;
    u8 pad_F4[0x10];
    Vec3f velocity_104;
    f32 target_x_110;
    u8 pad_114[4];
    f32 target_z_118;
    u8 pad_11C[0xDC];
    s16 counter_1F8;
} BattleActorMoveFinishedState;

typedef struct BattleActorMoveFinishedOwner {
    u8 pad_00[0x1C];
    Vec3f position_1C;
    u8 pad_28[0x24];
    BattleActorMoveFinishedState *state_4C;
} BattleActorMoveFinishedOwner;

typedef struct BattleActorMoveFinishedTask {
    u8 pad_00[0x24];
    BattleActorMoveFinishedOwner *owner_24;
} BattleActorMoveFinishedTask;

typedef struct BattleActorMoveFinishedGlobals {
    u8 pad_000[0x10];
    void *field_10;
    u8 pad_014[0x170];
    void *field_184;
} BattleActorMoveFinishedGlobals;

extern BattleActorMoveFinishedGlobals battle_state;
extern const f32 lbl_803482F0;

extern s16 battle_match_dispatch_list_nodes(void *object, s32 first, s32 second, void *third, void *list);
extern s32 battle_resources_ready(void);
extern s32 vec3_step_xz_toward_targets(Vec3f *current, Vec3f *delta, f32 target_x, f32 target_z);

s32 battle_actor_move_finished(BattleActorMoveFinishedTask *task)
{
    BattleActorMoveFinishedOwner *owner = task->owner_24;
    BattleActorMoveFinishedState *state = owner->state_4C;
    Vec3f delta;
    s32 done;

    switch (state->mode_06) {
    case 0x15:
    case 0x16:
        if (state->counter_1F8 == 0) {
            state->counter_1F8 = 100;
            done = 0;
        } else {
            state->counter_1F8--;
            if (state->counter_1F8 == 0) {
                done = 1;
            } else {
                done = 0;
            }
        }
        if ((s8)done != 0) {
            if ((state->flags_50 & 0x00800000) != 0 && (state->flags_50 & 0x00020000) == 0) {
                battle_match_dispatch_list_nodes(task, 30, 43, battle_state.field_10, battle_state.field_184);
            }
        }
        return done;
    case 0x10:
    case 0x17:
        if (battle_resources_ready() != 0 && state->field_70 != 0) {
            return 1;
        }
        return 0;
    case 0x13:
        delta.x = lbl_803482F0 * state->velocity_104.x;
        delta.y = lbl_803482F0 * state->velocity_104.y;
        delta.z = lbl_803482F0 * state->velocity_104.z;
        break;
    default:
        delta.x = state->velocity_104.x;
        delta.y = state->velocity_104.y;
        delta.z = state->velocity_104.z;
        break;
    }

    if ((state->flags_50 & 0x00010000) != 0) {
        return 1;
    }

    if (state->field_70 != 0) {
        if ((state->entries_DC[state->index_E4].flags_08 & 0x08000000) != 0) {
            return ((state->entries_DC[state->index_E4].flags_08 >> 25) & 1) + 1;
        }
        if ((state->entries_DC[state->index_E4].flags_08 & 0x01000000) != 0 ||
            (state->flags_F0 & 0x20000000) != 0) {
            if (vec3_step_xz_toward_targets(&owner->position_1C, &delta, state->target_x_110, state->target_z_118) != 0) {
                return ((state->entries_DC[state->index_E4].flags_08 >> 25) & 1) + 1;
            }
            return 0;
        }
        return 1;
    }

    if ((state->entries_DC[state->index_E4].flags_08 & 0x01000000) != 0) {
        if (vec3_step_xz_toward_targets(&owner->position_1C, &delta, state->target_x_110, state->target_z_118) != 0) {
            return ((state->entries_DC[state->index_E4].flags_08 >> 25) & 1) + 1;
        }
        return 0;
    }
    return 0;
}
