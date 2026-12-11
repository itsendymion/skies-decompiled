typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleActorChooseAndQueueCommandState {
    s8 id_00;
    u8 pad_01[3];
    u8 turn_04;
    u8 pad_05;
    s16 type_06;
    s16 alternate_08;
    s16 previous_0A;
    s16 target_0C;
    s16 target_0E;
    s16 stored_10;
    s16 field_12;
    s16 mode_14;
    s16 value_16;
    s16 script_type_18;
    s16 script_alternate_1A;
    s16 last_1C;
    u8 pad_1E[2];
    s16 rank_20;
    u8 pad_22[2];
    s16 state_24;
    s16 state_26;
    u8 pad_28[0x28];
    u32 flags_50;
    u8 pad_54[0x90];
    s16 entry_E4;
    u8 pad_E6[2];
    s16 entry_E8;
    u8 pad_EA[2];
    u32 flags_EC;
    u32 flags_F0;
    u8 pad_F4[0x40];
    u32 counter_134;
    u8 pad_138[0xA4];
    void *entries_1DC;
    u8 pad_1E0[0x2C];
    s16 queued_type_20C;
    s16 queued_alternate_20E;
    s16 queued_target_210;
    s16 queued_target_212;
} BattleActorChooseAndQueueCommandState;

typedef struct BattleActorChooseAndQueueCommandInner {
    u8 pad_00[0x4C];
    BattleActorChooseAndQueueCommandState *state_4C;
} BattleActorChooseAndQueueCommandInner;

typedef struct BattleActorChooseAndQueueCommandObject {
    u8 pad_00[0x24];
    BattleActorChooseAndQueueCommandInner *inner_24;
} BattleActorChooseAndQueueCommandObject;

typedef struct BattleActorChooseAndQueueCommandStatus {
    s32 rank_00;
    u8 turn_04;
    u8 pad_05;
    s16 alternate_06;
    u8 pad_08;
    u8 flag_09;
    u8 pad_0A[6];
} BattleActorChooseAndQueueCommandStatus;

typedef struct BattleActorChooseAndQueueCommandGlobal {
    u8 pad_00[0x68];
    void *resource_68;
} BattleActorChooseAndQueueCommandGlobal;

extern BattleActorChooseAndQueueCommandStatus battle_slots[];
extern BattleActorChooseAndQueueCommandObject *battle_character_tasks[14];
extern BattleActorChooseAndQueueCommandGlobal battle_state;
extern s32 current_battle_phase;
extern void *battle_resource_registry;

extern s32 battle_slot_status_bits(s8 player_id, s32 mask);
extern s16 battle_selector_result_code(u32 type, u32 *flags);
extern s32 battle_actor_may_start_action(BattleActorChooseAndQueueCommandObject *object, s16 mode);
extern s16 battle_actor_find_record_with_callback(BattleActorChooseAndQueueCommandInner *inner, s32 type, s32 alternate, s32 arg3);
extern void battle_actor_substitute_action(s16 *type, s16 *alternate, BattleActorChooseAndQueueCommandObject *object);
extern s32 battle_character_must_change_motion(BattleActorChooseAndQueueCommandState *state, s16 entry_index, s16 type, s16 alternate);
extern void battle_actor_derive_request_bits(BattleActorChooseAndQueueCommandObject *object);
extern u32 battle_route_key_classify(s16 type, s16 alternate);
extern s32 battle_selection_pair_resolved(s16 *id, s16 *other);
extern void battle_resources_finish_cleanup(void);
extern s32 battle_action_collect_candidates(BattleActorChooseAndQueueCommandObject *object, void *entries, s16 arg2, s16 arg3);
extern void battle_start_character_file_loader(void);
extern void battle_character_history_push(BattleActorChooseAndQueueCommandState *state, s8 value);
extern s8 battle_actor_classify_state_record(BattleActorChooseAndQueueCommandState *state);

static inline s16 rank_kind(BattleActorChooseAndQueueCommandState *state, s16 kind, s32 rank)
{
    if (state->id_00 >= 12) {
        return kind;
    }
    if (current_battle_phase == 7) {
        return kind;
    }
    switch (rank) {
    case 0:
    case 1:
    case 2:
    case 3:
        if (battle_slot_status_bits(state->id_00, 0x400) != 0 || battle_slot_status_bits(state->id_00, 0x800) != 0) {
            return 0x1E;
        }
        return -1;
    default:
        return -1;
    }
}

static inline s16 choose_kind(BattleActorChooseAndQueueCommandState *state, s16 kind)
{
    s32 rank;

    if (state->entries_1DC == 0) {
        return 2;
    }
    rank = battle_slots[state->id_00].rank_00;
    state->state_24 = rank;
    kind = rank_kind(state, kind, rank);
    state->flags_EC &= ~0x100000U;
    if (kind < 0) {
        kind = battle_selector_result_code(rank, &state->flags_EC);
    }
    if (kind < 0) {
        kind = 2;
    }
    return kind;
}

static inline BattleActorChooseAndQueueCommandObject *find_actor(s32 id)
{
    s8 index;

    for (index = 0; index < 14; index++) {
        BattleActorChooseAndQueueCommandObject *object = battle_character_tasks[index];

        if (object != 0 && object->inner_24->state_4C->id_00 == id) {
            return battle_character_tasks[index];
        }
    }
    return 0;
}

static inline BattleActorChooseAndQueueCommandObject *find_leader(void)
{
    s8 index;

    for (index = 0; index < 14; index++) {
        if (battle_character_tasks[index] != 0 && battle_character_tasks[index]->inner_24->state_4C->id_00 == 0) {
            return battle_character_tasks[index];
        }
    }
    return 0;
}

static inline BattleActorChooseAndQueueCommandObject *find_owner(s32 id)
{
    BattleActorChooseAndQueueCommandObject *found;

    found = find_actor(id);
    if (found != 0) {
        return found;
    }
    return find_leader();
}

static inline s32 owns_turn(s16 id)
{
    BattleActorChooseAndQueueCommandObject *found;
    s16 owner;
    s16 other;

    if (current_battle_phase == 7) {
        found = find_owner(id);
        if ((found->inner_24->state_4C->flags_F0 & 0x8000) == 0) {
            return 1;
        }
    }
    battle_selection_pair_resolved(&owner, &other);
    if (owner == id) {
        return 1;
    }
    return 0;
}

static inline s32 special_alternate(BattleActorChooseAndQueueCommandState *state)
{
    s32 result;

    if (state->id_00 >= 12) {
        result = 0x23;
    } else if (battle_slot_status_bits(state->id_00, 0x400) != 0) {
        result = 0x23;
    } else if (battle_slot_status_bits(state->id_00, 0x800) != 0) {
        switch (state->state_24) {
        default:
            result = 0x24;
            break;
        case 1:
        case 3:
            result = 0x25;
            break;
        }
    } else {
        result = 0x23;
    }

    return result;
}

static inline s32 queues_type(s16 type)
{
    s32 queue = 1;

    switch (type) {
    case 2:
    case 7:
        queue = 0;
        break;
    }
    return queue;
}

s32 battle_actor_choose_and_queue_command(BattleActorChooseAndQueueCommandObject *object)
{
    s32 id;
    BattleActorChooseAndQueueCommandState *state;
    BattleActorChooseAndQueueCommandInner *inner;
    BattleActorChooseAndQueueCommandState *actor;
    s16 entry;
    s16 type;
    s16 alternate;
    s16 kind;
    s32 chosen;
    s16 target;
    s16 second;

    alternate = kind = -1;
    inner = object->inner_24;
    actor = state = inner->state_4C;
    if (state->flags_EC & 0x40000000) {
        type = state->script_type_18;
        switch (type) {
        case 0x18:
        case 0x19:
        case 0x1D:
        case 0x1E:
            alternate = actor->script_alternate_1A;
            break;
        default:
            alternate = -1;
            break;
        }
    } else {
        kind = choose_kind(state, kind);
        type = kind;
        switch (kind) {
        case 0x18:
            alternate = battle_slots[actor->id_00].alternate_06;
            break;
        case 0x19:
            alternate = battle_slots[actor->id_00].alternate_06;
            break;
        case 0x1D:
            alternate = battle_slots[actor->id_00].alternate_06;
            break;
        case 0x1E:
            alternate = special_alternate(actor);
            break;
        default:
            alternate = -1;
            break;
        }
    }
    if (battle_actor_may_start_action(object, type) == 0) {
        return 0;
    }
    actor->rank_20 = actor->state_24;
    target = type;
    second = alternate;
    if (battle_actor_find_record_with_callback(inner, type, alternate, 1) >= 0) {
        battle_actor_substitute_action(&type, &alternate, object);
    }
    entry = battle_actor_find_record_with_callback(inner, type, alternate, 0);
    if (entry >= 0) {
        if (battle_character_must_change_motion(actor, entry, type, alternate) != 0) {
            actor->state_26 = actor->rank_20;
            if (actor->mode_14 == 0x18) {
                actor->stored_10 = type;
            }
            actor->flags_50 &= ~0x200000U;
            actor->flags_EC &= ~0x8U;
            if (actor->flags_EC & 0x100000) {
                actor->previous_0A = actor->type_06;
            }
            if (actor->entries_1DC != 0) {
                actor->turn_04 = battle_slots[actor->id_00].turn_04;
                battle_actor_derive_request_bits(object);
            }
            switch (type) {
            case 0x10:
            case 0x17:
                target = actor->mode_14;
                second = actor->value_16;
                break;
            case 0x1D:
                if (battle_route_key_classify(0x1D, second) != 0) {
                    target = actor->mode_14;
                    second = actor->value_16;
                }
                break;
            }
            id = actor->id_00;
            chosen = owns_turn(id);
            if (chosen && battle_state.resource_68 == 0) {
                if (queues_type(type)) {
                    actor->queued_type_20C = type;
                    actor->queued_alternate_20E = alternate;
                    actor->queued_target_210 = target;
                    actor->queued_target_212 = second;
                    actor->flags_F0 |= 0x20;
                    battle_resources_finish_cleanup();
                    if (battle_action_collect_candidates(object, battle_resource_registry, target, second) != 0) {
                        battle_start_character_file_loader();
                    }
                }
            }
            actor->last_1C = actor->type_06;
            actor->type_06 = type;
            actor->alternate_08 = alternate;
            actor->target_0C = target;
            actor->target_0E = second;
            actor->field_12 = 0;
            actor->entry_E8 = actor->entry_E4;
            if (battle_actor_classify_state_record(actor) != 2) {
                actor->entry_E4 = entry;
            }
            actor->counter_134 = 0;
            actor->flags_EC &= ~0x20000U;
            return 1;
        }
    } else {
        if (actor->entries_1DC != 0) {
            battle_character_history_push(actor, (s8)actor->rank_20);
            battle_slots[actor->id_00].flag_09 = 1;
        }
    }
    if (actor->flags_EC & 0x8000) {
        actor->flags_EC &= ~0x8000U;
    }
    return 0;
}
