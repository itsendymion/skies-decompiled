typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleActorRouteDispatchState BattleActorRouteDispatchState;
typedef struct BattleActorRouteDispatchInner BattleActorRouteDispatchInner;
typedef struct BattleActorRouteDispatchOwner BattleActorRouteDispatchOwner;

struct BattleActorRouteDispatchState {
    s8 value_00;
    u8 pad_01[5];
    s16 coordinate_06;
    s16 coordinate_08;
    u8 pad_0A[6];
    s16 selector_10;
    u8 pad_12[2];
    s16 coordinate_14;
    s16 coordinate_16;
    u8 pad_18[0x38];
    u32 flags_50;
    u8 pad_54[0x98];
    u32 flags_EC;
    u8 pad_F0[0x11C];
    s16 selector_20C;
    s16 value_20E;
    u8 pad_210[0x88];
    void *field_298;
};

struct BattleActorRouteDispatchInner {
    u8 pad_00[0x10];
    void *field_10;
    u8 pad_14[0x38];
    BattleActorRouteDispatchState *state_4C;
};

struct BattleActorRouteDispatchOwner {
    u8 pad_00[0x24];
    BattleActorRouteDispatchInner *inner_24;
};

typedef struct BattleActorRouteDispatchGlobalState {
    u8 pad_00[0x3C];
    u32 flags_3C;
} BattleActorRouteDispatchGlobalState;

typedef struct BattleActorRouteDispatchGlobal {
    u8 pad_00[0x24];
    BattleActorRouteDispatchGlobalState *state_24;
} BattleActorRouteDispatchGlobal;

extern void *battle_state[];
extern BattleActorRouteDispatchGlobal *battle_debug_root;
extern s32 battle_actor_state_allows_mode(BattleActorRouteDispatchOwner *owner);
extern s16 battle_match_dispatch_list_nodes(BattleActorRouteDispatchOwner *owner, s32 arg1, s32 arg2, s32 arg3,
                       void *arg4);
extern void battle_field_transition_start(BattleActorRouteDispatchOwner *owner);
extern u32 battle_route_key_classify(s16 selector, s16 value);
extern s32 battle_character_action_motion_id(BattleActorRouteDispatchOwner *owner, s16 mode, s16 value);
extern s32 battle_move_targeting_code(s32 value);
extern s32 battle_command_source_classify(BattleActorRouteDispatchOwner *owner);
extern void battle_actor_start_follow_up_route(BattleActorRouteDispatchOwner *owner);
extern void battle_object_response_flags(BattleActorRouteDispatchOwner *owner, u32 *result);
extern s8 battle_slot_status_code(u32 flags, BattleActorRouteDispatchState *state);
extern s32 battle_match_table_count(void *path, s32 arg1, s32 arg2, s16 arg3, s16 arg4);
extern void battle_work_task_create_derived(BattleActorRouteDispatchOwner *owner);

static inline int coordinate_match(BattleActorRouteDispatchOwner *owner)
{
    BattleActorRouteDispatchState *current;
    s16 first;
    s16 second;
    int valid;
    current = owner->inner_24->state_4C;
    if ((current->flags_EC & 0x8000u) != 0) {
        first = current->coordinate_14;
        second = current->coordinate_16;
    } else {
        first = current->coordinate_06;
        second = current->coordinate_08;
    }

    switch (current->selector_20C) {
    case 0x1D:
        if (battle_route_key_classify(0x1D, current->value_20E) != 0) {
            valid = 1;
            break;
        }
        goto compare_first;
    default:
    compare_first:
        if (first != 0x18) {
            valid = 0;
            break;
        }

        {
            s32 first_result = battle_character_action_motion_id(owner, 21, -1);
            s32 second_result = battle_character_action_motion_id(owner, first, second);

            if ((s16)first_result == (s16)second_result) {
                valid = 1;
            } else {
                valid = 0;
            }
        }
        break;
    }

    return valid;
}

void battle_actor_route_dispatch(BattleActorRouteDispatchOwner *owner)
{
    u32 flags = 0;
    BattleActorRouteDispatchState *state = owner->inner_24->state_4C;
    int valid;
    s32 first;
    s32 second;

    if (state->coordinate_06 == 2) {
        if ((state->flags_50 & 0x08000000u) != 0) {
            state->flags_50 &= ~0x08000000u;
            return;
        }
    }

    switch (state->coordinate_06) {
    case 2:
    case 7:
        return;
    case 30:
        switch (state->coordinate_08) {
        case 35:
        case 36:
        case 37:
            return;
        default:
            break;
        }
        break;
    default:
        break;
    }

    if (battle_actor_state_allows_mode(owner) != 0) {
        battle_match_dispatch_list_nodes(owner, 30, 42, (s32)battle_state[4], battle_state[0x61]);
    } else {
        battle_match_dispatch_list_nodes(owner, state->coordinate_06, state->coordinate_08,
                    *(s32 *)((u8 *)owner->inner_24->field_10 + 0x30), state->field_298);
        battle_field_transition_start(owner);
    }

    if ((state->flags_EC & 0x00100000u) != 0) {
        return;
    }

    switch (state->coordinate_06) {
    case 12:
    case 6:
    case 13:
        return;
    }

    battle_match_dispatch_list_nodes(owner, state->coordinate_06, state->coordinate_08, (s32)battle_state[4],
                battle_state[0x61]);

    valid = coordinate_match(owner);

    if (valid != 0) {
        goto global_check;
    }
    valid = 0;
    goto first_final;

global_check:
    if (battle_debug_root != 0) {
        if ((battle_debug_root->state_24->flags_3C & 0x40000u) != 0) {
            valid = 1;
        } else {
            goto invalid_global;
        }
    } else {
        switch ((u8)battle_move_targeting_code(owner->inner_24->state_4C->value_00)) {
        case 2:
        case 4:
        case 6:
            valid = 1;
            break;
        default:
        invalid_global:
            valid = 0;
            break;
        }
    }

first_final:
    if (valid != 0) {
        battle_command_source_classify(owner);
        battle_actor_start_follow_up_route(owner);
        state->flags_50 |= 0x00020000u;
        return;
    }

    state->flags_50 &= ~0x00020000u;

    if ((owner->inner_24->state_4C->flags_EC & 0x8000u) != 0) {
        first = owner->inner_24->state_4C->coordinate_14;
        second = owner->inner_24->state_4C->coordinate_16;
    } else {
        first = owner->inner_24->state_4C->coordinate_06;
        second = owner->inner_24->state_4C->coordinate_08;
    }

    flags = 0;
    if (battle_command_source_classify(owner) != 0) {
        battle_object_response_flags(owner, &flags);
    }

    if (battle_slot_status_code(flags, state) != 0) {
        switch (owner->inner_24->state_4C->selector_10) {
        case 0x17:
        case 0x10:
        case 0x1D:
            valid = 0;
            break;
        default:
            valid = 1;
            break;
        }

        if (valid != 0) {
            goto second_check;
        }
        valid = 0;
        goto second_result;

    second_check:
        valid = coordinate_match(owner);

    second_result:
        if (valid != 0) {
            return;
        }
    }

    if ((s16)battle_match_table_count(battle_state[4], first, second, -1, -1) == 0) {
        return;
    }
    battle_work_task_create_derived(owner);
    state->flags_EC |= 0x00080000u;
    return;
}
