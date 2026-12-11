typedef signed short s16;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleActorRouteAvailableState BattleActorRouteAvailableState;
typedef struct BattleActorRouteAvailableInner BattleActorRouteAvailableInner;
typedef struct BattleActorRouteAvailableOwner BattleActorRouteAvailableOwner;

struct BattleActorRouteAvailableState {
    u8 pad_00[0x20C];
    s16 selector_20C;
    s16 value_20E;
};

struct BattleActorRouteAvailableInner {
    u8 pad_00[0x4C];
    BattleActorRouteAvailableState* state_4C;
};

struct BattleActorRouteAvailableOwner {
    u8 pad_00[0x24];
    BattleActorRouteAvailableInner* inner_24;
};

extern u32 battle_route_key_classify(s16 selector, s16 value);
extern int battle_character_action_motion_id(void* object, s16 mode, s16 value);

int battle_actor_route_available(s16 arg0, s16 arg1, BattleActorRouteAvailableOwner* owner) {
    BattleActorRouteAvailableState* state = owner->inner_24->state_4C;

    switch (state->selector_20C) {
    case 0x1D:
        if (battle_route_key_classify(0x1D, state->value_20E) != 0) {
            return 1;
        }
        break;
    default:
        break;
    }

    if (arg0 != 0x18) {
        return 0;
    }

    {
        int first = battle_character_action_motion_id(owner, 21, -1);
        int second = battle_character_action_motion_id(owner, arg0, arg1);

        return (s16)first == (s16)second;
    }
}
