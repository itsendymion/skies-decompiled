typedef signed short s16;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleActorRouteStateEligibleState BattleActorRouteStateEligibleState;
typedef struct BattleActorRouteStateEligibleInner BattleActorRouteStateEligibleInner;
typedef struct BattleActorRouteStateEligibleOwner BattleActorRouteStateEligibleOwner;

struct BattleActorRouteStateEligibleState {
    u8 pad_00[6];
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

struct BattleActorRouteStateEligibleInner {
    u8 pad_00[0x4C];
    BattleActorRouteStateEligibleState* state_4C;
};

struct BattleActorRouteStateEligibleOwner {
    u8 pad_00[0x24];
    BattleActorRouteStateEligibleInner* inner_24;
};

extern u32 battle_route_key_classify(s16 selector, s16 value);
extern int battle_character_action_motion_id(void* object, s16 mode, s16 value);

int battle_actor_route_state_eligible(BattleActorRouteStateEligibleOwner* owner) {
    BattleActorRouteStateEligibleState* state = owner->inner_24->state_4C;
    int invalid;
    s16 first;
    s16 second;

    switch (state->selector_10) {
    case 0x10:
    case 0x17:
    case 0x1D:
        invalid = 0;
        break;
    default:
        invalid = 1;
        break;
    }

    if (invalid == 0) {
        return 0;
    }

    if ((state->flags_EC & 0x8000) != 0) {
        first = state->coordinate_14;
        second = state->coordinate_16;
    } else {
        first = state->coordinate_06;
        second = state->coordinate_08;
    }

    switch (state->selector_20C) {
    case 0x1D:
        if (battle_route_key_classify(0x1D, state->value_20E) != 0) {
            return 1;
        }
        break;
    default:
        break;
    }

    if (first != 0x18) {
        return 0;
    }

    {
        int first_result = battle_character_action_motion_id(owner, 21, -1);
        int second_result = battle_character_action_motion_id(owner, first, second);

        if ((s16)first_result != (s16)second_result) {
            goto comparison_failed;
        }

        return 1;

    comparison_failed:
        return 0;
    }
}
