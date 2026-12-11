typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleActorStartFollowUpRouteState BattleActorStartFollowUpRouteState;
typedef struct BattleActorStartFollowUpRouteInner BattleActorStartFollowUpRouteInner;
typedef struct BattleActorStartFollowUpRouteOwner BattleActorStartFollowUpRouteOwner;

struct BattleActorStartFollowUpRouteState {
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

struct BattleActorStartFollowUpRouteInner {
    u8 pad_00[0x10];
    void *field_10;
    u8 pad_14[0x38];
    BattleActorStartFollowUpRouteState *state_4C;
};

struct BattleActorStartFollowUpRouteOwner {
    u8 pad_00[0x24];
    BattleActorStartFollowUpRouteInner *inner_24;
};

extern void *battle_state[];
extern u32 battle_route_key_classify(s16 selector, s16 value);
extern s32 battle_character_action_motion_id(BattleActorStartFollowUpRouteOwner *, s16, s16);
extern s8 battle_slot_status_code(u32, BattleActorStartFollowUpRouteState *);
extern s32 battle_match_table_count(void *, s32, s32, s16, s16);
extern void battle_work_task_create_derived(BattleActorStartFollowUpRouteOwner *);

static inline int coordinate_match(BattleActorStartFollowUpRouteOwner *owner) {
    BattleActorStartFollowUpRouteState *current;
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

extern s8 battle_object_collect_responders(BattleActorStartFollowUpRouteOwner *, u32 *);
/* Retail passes sign-extended coordinates and the mode in full registers. */
extern void battle_work_task_create(BattleActorStartFollowUpRouteOwner *, s32, s32, s8);
static inline int eligible(BattleActorStartFollowUpRouteOwner *owner) {
    switch (owner->inner_24->state_4C->selector_10) {
    case 0x10:
    case 0x17:
    case 0x1D:
        return 0;
    default:
        return 1;
    }
}
void battle_actor_start_follow_up_route(BattleActorStartFollowUpRouteOwner *owner) {
    u32 flags = 0;
    BattleActorStartFollowUpRouteState *state = owner->inner_24->state_4C;
    s8 mode = battle_object_collect_responders(owner, &flags);
    int valid;
    s32 first, second;
    if (!eligible(owner))
        flags &= ~0x20000000u;
    if (mode == 2)
        mode = 1;
    if (battle_slot_status_code(flags, state)) {
        if (eligible(owner))
            goto coordinate_check;
        valid = 0;
        goto coordinate_result;
    coordinate_check:
        valid = coordinate_match(owner);
    coordinate_result:
        if (valid) {
            BattleActorStartFollowUpRouteState *current = owner->inner_24->state_4C;
            if (current->flags_EC & 0x8000u) {
                first = current->coordinate_14;
                second = current->coordinate_16;
            } else {
                first = current->coordinate_06;
                second = current->coordinate_08;
            }
            if ((s16)battle_match_table_count(battle_state[4], first, second, -1, -1) == 0)
                return;
            battle_work_task_create(owner, first, second, mode);
            state->flags_EC &= ~0x8000u;
            return;
        }
    }
    {
        BattleActorStartFollowUpRouteState *current = owner->inner_24->state_4C;
        if (current->flags_EC & 0x8000u) {
            first = current->coordinate_14;
            second = current->coordinate_16;
        } else {
            first = current->coordinate_06;
            second = current->coordinate_08;
        }
        if ((s16)battle_match_table_count(battle_state[4], first, second, -1, -1)) {
            battle_work_task_create_derived(owner);
            state->flags_EC |= 0x80000u;
        }
    }
}
