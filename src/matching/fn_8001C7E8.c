typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleActorRouteResultFlagsState BattleActorRouteResultFlagsState;
typedef struct BattleActorRouteResultFlagsInner BattleActorRouteResultFlagsInner;
typedef struct BattleActorRouteResultFlagsOwner BattleActorRouteResultFlagsOwner;

struct BattleActorRouteResultFlagsState {
    s8 value_00;
    u8 pad_01[5];
    s16 coordinate_06;
    s16 coordinate_08;
    u8 pad_0A[6];
    s16 selector_10;
    u8 pad_12[2];
    s16 coordinate_14;
    s16 coordinate_16;
    u8 pad_18[0xD4];
    u32 flags_EC;
    u8 pad_F0[0x11C];
    s16 selector_20C;
    s16 value_20E;
};

struct BattleActorRouteResultFlagsInner {
    u8 pad_00[0x4C];
    BattleActorRouteResultFlagsState* state_4C;
};

struct BattleActorRouteResultFlagsOwner {
    u8 pad_00[0x24];
    BattleActorRouteResultFlagsInner* inner_24;
};

typedef struct BattleActorRouteResultFlagsGlobalState {
    u8 pad_00[0x3C];
    u32 flags_3C;
} BattleActorRouteResultFlagsGlobalState;

typedef struct BattleActorRouteResultFlagsGlobal {
    u8 pad_00[0x24];
    BattleActorRouteResultFlagsGlobalState* state_24;
} BattleActorRouteResultFlagsGlobal;

extern BattleActorRouteResultFlagsGlobal* battle_debug_root;
extern u32 battle_route_key_classify(s16 selector, s16 value);
extern int battle_character_action_motion_id(void* object, s16 mode, s16 value);
extern int battle_slot_status_bits(u8 value, u32 mask);
extern s32 battle_move_targeting_code(s32 value);
extern s8 battle_object_collect_responders(BattleActorRouteResultFlagsOwner* owner, u32* result);
extern void battle_object_response_flags(BattleActorRouteResultFlagsOwner* owner, u32* result);

int battle_actor_route_result_flags(BattleActorRouteResultFlagsOwner* owner) {
    u32 flags = 0;
    BattleActorRouteResultFlagsState* state = owner->inner_24->state_4C;
    int valid;
    s16 first;
    s16 second;

    if ((state->flags_EC & 0x8000u) != 0) {
        first = state->coordinate_14;
        second = state->coordinate_16;
    } else {
        first = state->coordinate_06;
        second = state->coordinate_08;
    }

    switch (state->selector_20C) {
    case 0x1D:
        if (battle_route_key_classify(0x1D, state->value_20E) != 0) {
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
            int first_result = battle_character_action_motion_id(owner, 21, -1);
            int second_result = battle_character_action_motion_id(owner, first, second);

            if ((s16)first_result == (s16)second_result) {
                valid = 1;
            } else {
                valid = 0;
            }
        }
        break;
    }

    if (valid == 0) {
        return 1;
    }

    switch (owner->inner_24->state_4C->selector_10) {
    case 0x10:
    case 0x17:
    case 0x1D:
        valid = 0;
        break;
    default:
        valid = 1;
        break;
    }

    if (valid == 0) {
        return 1;
    }

    if (battle_slot_status_bits((u8)state->value_00, 0x200) != 0) {
        return 0;
    }

    if ((owner->inner_24->state_4C->flags_EC & 0x8000u) != 0) {
        second = owner->inner_24->state_4C->coordinate_14;
        first = owner->inner_24->state_4C->coordinate_16;
    } else {
        second = owner->inner_24->state_4C->coordinate_06;
        first = owner->inner_24->state_4C->coordinate_08;
    }

    switch (owner->inner_24->state_4C->selector_20C) {
    case 0x1D:
        if (battle_route_key_classify(0x1D, owner->inner_24->state_4C->value_20E) != 0) {
            valid = 1;
            break;
        }
        goto compare_second;
    default:
    compare_second:
        if (second != 0x18) {
            valid = 0;
            break;
        }

        {
            int first_result = battle_character_action_motion_id(owner, 21, -1);
            int second_result = battle_character_action_motion_id(owner, second, first);

            if ((s16)first_result == (s16)second_result) {
                valid = 1;
            } else {
                valid = 0;
            }
        }
        break;
    }

    if (valid != 0) {
        goto global_check;
    }
    valid = 0;
    goto final_checks;

global_check:
    if (battle_debug_root != 0) {
        if ((battle_debug_root->state_24->flags_3C & 0x40000u) != 0) {
            valid = 1;
        } else {
            goto invalid_result;
        }
    } else {
        switch ((u8)battle_move_targeting_code(owner->inner_24->state_4C->value_00)) {
        case 2:
        case 4:
        case 6:
            valid = 1;
            break;
        default:
        invalid_result:
            valid = 0;
            break;
        }
    }

final_checks:
    if (valid != 0) {
        if ((s8)battle_object_collect_responders(owner, &flags) == 1) {
            return 0;
        }
    } else {
        battle_object_response_flags(owner, &flags);
        if ((flags & 0x20000000u) != 0) {
            return 0;
        }
    }

    return 1;
}
