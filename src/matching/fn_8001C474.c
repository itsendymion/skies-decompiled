typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleActorReactToHitPath {
    char pad_0[0x30];
    void *path;
} BattleActorReactToHitPath;

typedef struct BattleActorReactToHitState {
    char pad_0[0x10];
    BattleActorReactToHitPath *path_owner;
    char pad_14[0x38];
    struct BattleActorReactToHitActor *actor;
} BattleActorReactToHitState;

typedef struct BattleActorReactToHitObj {
    char pad_0[0x24];
    BattleActorReactToHitState *state;
} BattleActorReactToHitObj;

typedef struct BattleActorReactToHitActor {
    u8 player_id;
    char pad_1[0x47];
    s8 field_48;
    s16 mode;
    s16 field_4c;
    char pad_4e[0x9E];
    u32 flags_ec;
    u32 flags_f0;
    u32 flags_f4;
    char pad_f8[0x10C];
    s16 field_204;
    char pad_206[0x92];
    void *field_298;
} BattleActorReactToHitActor;

extern BattleActorReactToHitObj *battle_character_tasks[];
extern void *battle_state[];

extern s32 battle_slot_status_bits(u8 arg0, s32 arg1);
extern s32 battle_match_list_predicate(void *path, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, void *arg6);
extern s32 battle_match_dispatch_with_selectors(BattleActorReactToHitObj *obj, s32 arg1, s32 arg2, void *path, void *node, s32 build_node);
extern s32 battle_match_dispatch_resource_tables(BattleActorReactToHitObj *obj, s32 arg1, s32 arg2, void *path, void *node);

static inline BattleActorReactToHitObj *find_player(BattleActorReactToHitActor *actor) {
    s8 player = actor->field_48;
    s8 i;

    for (i = 0; i < 14; i++) {
        BattleActorReactToHitObj *entry = battle_character_tasks[i];

        if (entry != 0 && (s8)entry->state->actor->player_id == player) {
            return battle_character_tasks[i];
        }
    }

    return 0;
}

void battle_actor_react_to_hit(BattleActorReactToHitObj *obj) {
    BattleActorReactToHitActor *actor;
    s32 should_clear;

    should_clear = 0;
    actor = obj->state->actor;

    if (battle_slot_status_bits(actor->player_id, 0x10) != 0) {
        void *path = obj->state->path_owner->path;

        if (battle_match_list_predicate(path, 0x1E, 0x26, -1, -1, 0, actor->field_298) != 0) {
            battle_match_dispatch_with_selectors(obj, 0x1E, 0x26, path, 0, 1);
        } else {
            battle_match_dispatch_with_selectors(obj, 0x1E, 0x26, battle_state[4], 0, 1);
        }

        {
            BattleActorReactToHitObj *found = find_player(actor);

            if (found != 0) {
                s16 mode = actor->mode;

                switch (mode) {
                case 4:
                case 5:
                case 9:
                case 10:
                    should_clear = 1;
                    break;
                }
            }
        }
    }

    if ((actor->flags_ec & 0x2000) != 0 || should_clear != 0) {
        actor->flags_ec &= ~0x2000u;
        return;
    }

    if ((actor->flags_f0 & 0x04000000u) == 0 && actor->field_204 != 0 &&
        (actor->flags_f4 & 0x04000000u) != 0) {
        battle_match_dispatch_with_selectors(obj, 0x1E, 0x26, battle_state[4], 0, 1);
        return;
    }

    actor->flags_ec |= 0x800;
    if ((s16)battle_match_dispatch_resource_tables(obj, actor->mode, actor->field_4c, battle_state[3], battle_state[0x60]) == 0) {
        actor->flags_ec |= 0x1000;
        battle_match_dispatch_resource_tables(obj, 0x20, actor->field_4c, battle_state[3], battle_state[0x60]);
        actor->flags_ec &= ~0x1000u;
    }
    actor->flags_ec &= ~0x800u;
}
